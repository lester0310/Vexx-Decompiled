#!/usr/bin/env python3
"""Convert a GameCube symbol (GCC 2.95 mangling) to the PS2 spelling (CodeWarrior mangling).

    SetHideTime__6CActorf         -> SetHideTime__6CActorFf
    WorldPosition__C6CActorRC7vector3 -> WorldPosition__6CActorCFRC7vector3
    __6CActorPCcN21               -> __ct__6CActorFPCcPCcPCc
    _._7CSounds                   -> __dt__7CSoundsFv

`symbols.txt` uses the PS2 spelling. The source compiles to the GCC one, and
tools/sym_fixups.json pairs the two.
"""
import re
import sys

BASIC = set("vbcswilxfdre")
CLASS = re.compile(r"(\d+)")


class Unsupported(ValueError):
    """The symbol is not a GCC name that this module understands."""


class Reader:
    def __init__(self, text):
        self.text, self.at, self.types = text, 0, []

    def peek(self):
        return self.text[self.at:self.at + 1]

    def take(self, wanted=None):
        c = self.peek()
        if not c or (wanted and c != wanted):
            raise Unsupported(self.text)
        self.at += 1
        return c

    def number(self):
        m = CLASS.match(self.text, self.at)
        if not m:
            raise Unsupported(self.text)
        self.at = m.end()
        return int(m[1])

    def count(self):
        """One digit, or _NN_ for a number of two digits or more."""
        if self.peek() == "_":
            self.take()
            n = self.number()
            self.take("_")
            return n
        c = self.take()
        if not c.isdigit():
            raise Unsupported(self.text)
        return int(c)

    def index(self):
        """T and N: one digit, or several digits that end with an underscore."""
        m = re.match(r"(\d\d+)_", self.text[self.at:])
        if m:
            self.at += m.end()
            return int(m[1])
        c = self.take()
        if not c.isdigit():
            raise Unsupported(self.text)
        return int(c)

    def plain(self):
        size = self.number()
        name = self.text[self.at:self.at + size]
        if not size or len(name) != size or not re.fullmatch(r"[A-Za-z_]\w*", name):
            raise Unsupported(self.text)
        self.at += size
        return name

    def part(self):
        """One class name, without its length."""
        if self.peek() != "t":
            return self.plain()
        self.take()
        name, args = self.plain(), []
        for _ in range(self.count()):
            if self.peek() == "Z":
                self.take()
                args.append(self.type())
            else:
                self.type()
                m = re.match(r"m?\d+", self.text[self.at:])
                if not m:
                    raise Unsupported(self.text)
                self.at += m.end()
                args.append(m[0].replace("m", "-"))
        return "%s<%s>" % (name, ",".join(args))

    def klass(self):
        """A class with its length, nested or not: 6CActor, Q25x_std6string."""
        if self.peek() == "Q":
            self.take()
            parts = [self.part() for _ in range(self.count())]
            return "Q%d%s" % (len(parts), "".join("%d%s" % (len(p), p) for p in parts))
        name = self.part()
        return "%d%s" % (len(name), name)

    def type(self):
        c = self.peek()
        if c and c in "PRCVUS":
            self.take()
            return c + self.type()
        if c == "G":  # a class passed by value, not marked in the PS2 spelling
            self.take()
            return self.type()
        if c == "A":
            self.take()
            size = self.number()
            self.take("_")
            return "A%d_%s" % (size, self.type())
        if c == "F":
            self.take()
            args = self.arguments("_")
            self.take("_")
            return "F%s_%s" % (args, self.type())
        if c and c in BASIC:
            return self.take()
        if c.isdigit() or c in ("Q", "t") and c:
            return self.klass()
        raise Unsupported(self.text)

    def arguments(self, end=""):
        out = []
        while self.peek() != end:
            c = self.peek()
            if c == "T":
                self.take()
                out.append(self.known(self.index()))
            elif c == "N":
                self.take()
                times = self.index()
                out += [self.known(self.index())] * times
                continue
            else:
                out.append(self.type())
            self.types.append(out[-1])
        return "".join(out) or "v"

    def known(self, index):
        if index >= len(self.types):
            raise Unsupported(self.text)
        return self.types[index]


def member(method, rest):
    reader = Reader(rest)
    const = ""
    if reader.peek() == "C":
        reader.take()
        const = "C"
    klass = reader.klass()
    reader.types.append(klass)
    return "%s__%s%sF%s" % (method, klass, const, reader.arguments())


def convert(name):
    """Return the PS2 spelling of a GCC symbol, or raise Unsupported."""
    if name.startswith("_._"):
        reader = Reader(name[3:])
        klass = reader.klass()
        if reader.peek():
            raise Unsupported(name)
        return "__dt__%sFv" % klass
    if re.match(r"__[\dQt]", name):
        try:
            return member("__ct", name[2:])
        except Unsupported:
            pass
    for m in re.finditer(r"(?=__)", name):
        method, rest = name[:m.start()], name[m.start() + 2:]
        if not method or method.endswith("_") and not rest:
            continue
        try:
            if rest.startswith("F"):
                reader = Reader(rest[1:])
                return "%s__F%s" % (method, reader.arguments())
            return member(method, rest)
        except Unsupported:
            continue
    raise Unsupported(name)


def split(name):
    """Return (class, method) of a PS2 name. The class is "" for a plain function, None if there is none."""
    at = name.find("__", 2 if name.startswith("__") else 0)
    if at < 0:
        return None, name
    method, rest = name[:at], name[at + 2:]
    if rest.startswith("F"):
        return "", method
    reader = Reader(rest)

    def part():
        size = reader.number()
        text = reader.text[reader.at:reader.at + size]
        reader.at += size
        return "%d%s" % (size, text)

    try:
        if reader.peek() != "Q":
            return part(), method
        reader.take()
        count = int(reader.take())
        return "Q%d%s" % (count, "".join(part() for _ in range(count))), method
    except ValueError:
        return None, name


class Ps2Reader(Reader):
    """In a PS2 name a template is part of the text of the class, so the length says where it ends."""

    def klass(self):
        parts = 1
        if self.peek() == "Q":
            self.take()
            parts = self.count()
        for _ in range(parts):
            size = self.number()  # moves self.at, so read it first
            self.at += size
        return "x"


def parameters(name):
    """Number of parameters of a PS2 name, with `this`. None when the name does not say it."""
    klass, method = split(name)
    if klass is None:
        return None
    rest = name[len(method) + 2 + len(klass):]
    rest = rest[1:] if rest.startswith("CF") else rest
    reader, count = Ps2Reader(rest[1:]), 1 if klass else 0
    try:
        while reader.peek():
            count += reader.type() != "v"
    except Unsupported:
        return None
    return count


def readable(klass):
    """6CActor -> CActor, Q25CGame18CLevelCreationInfo -> CGame::CLevelCreationInfo."""
    reader, out = Reader(klass), []
    if reader.peek() == "Q":
        reader.at = 2
    while reader.peek():
        size = reader.number()
        out.append(reader.text[reader.at:reader.at + size])
        reader.at += size
    return "::".join(out)


def main():
    for name in sys.argv[1:]:
        try:
            print(name, convert(name))
        except Unsupported:
            print(name, "-")


if __name__ == "__main__":
    main()
