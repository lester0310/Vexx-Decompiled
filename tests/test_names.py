"""The naming tools: spelling conversion, renaming, and the check against the PS2 code."""
import collections
import csv
import json
import sys
import tempfile
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools/names"))
import mangle  # noqa: E402
import mark_inferred  # noqa: E402
import match_ps2_gc_functions as matcher  # noqa: E402
import rename  # noqa: E402
import verify_names  # noqa: E402

SYMBOLS = """\
fn_80000010 = .text:0x80000010; // type:function size:0x10 scope:global
fn_80000020 = .text:0x80000020; // type:function size:0x10 scope:global
Known__6CActorFv = .text:0x80000030; // type:function size:0x10 scope:global
"""


def row(address, name):
    return dict(address=address, name=name, evidence="PS2", confidence="high", date="2026-12-25", note="")


class Mangle(unittest.TestCase):
    def test_spellings(self):
        for gcc, ps2 in {
            "SetHideTime__6CActorf": "SetHideTime__6CActorFf",
            "Setup__6CActor": "Setup__6CActorFv",
            "WorldPosition__C6CActorRC7vector3": "WorldPosition__6CActorCFRC7vector3",
            "__6CActorPCcN21": "__ct__6CActorFPCcPCcPCc",
            "_._7CSounds": "__dt__7CSoundsFv",
            "x_sincos__FfRfT1": "x_sincos__FfRfRf",
            "Bounce__16CBounceBehaviourR6CActorT1RC10CCollision":
                "Bounce__16CBounceBehaviourFR6CActorR6CActorRC10CCollision",
            "SetColor__11CFogManagerG5color": "SetColor__11CFogManagerF5color",
            "__as__11CStringHashPCc": "__as__11CStringHashFPCc",
            "push_back__Q25x_stdt6vector2ZPC6CLevelZQ25x_stdt9allocator1ZPC6CLevelRCPC6CLevel":
                "push_back__Q25x_std48vector<PC6CLevel,Q25x_std20allocator<PC6CLevel>>FRCPC6CLevel",
        }.items():
            self.assertEqual(mangle.convert(gcc), ps2)

    def test_class_and_method(self):
        self.assertEqual(mangle.split("Info__Q25CGame9CMenuInfoFv"), ("Q25CGame9CMenuInfo", "Info"))
        self.assertEqual(mangle.split("ParseMin__FR13CParsingState"), ("", "ParseMin"))
        self.assertEqual(mangle.split("memset"), (None, "memset"))
        self.assertEqual(mangle.readable("Q25CGame9CMenuInfo"), "CGame::CMenuInfo")

    def test_parameters(self):
        for name, count in {"Reset__5TimerFv": 1, "Get__5TimerCFfPCc": 3, "x_sincos__FfRfRf": 3, "memset": None,
                            "Set__Q25x_std34vector<Ui,Q25x_std13allocator<Ui>>FRCQ25x_std6stringUi": 3}.items():
            self.assertEqual(mangle.parameters(name), count, name)

    def test_unknown_forms_are_refused(self):
        for name in ("memset", "__main", "fill__H1ZP4Face_PX01T0RCX01_v", "Broken__9CActor"):
            with self.assertRaises(mangle.Unsupported):
                mangle.convert(name)


class Plan(unittest.TestCase):
    def plan(self, rows, source="", fixups=None, symbols=SYMBOLS, correct=False):
        return rename.plan(rows, symbols, [source], fixups or {}, correct=correct)

    def refused(self, text, *args, **kwargs):
        with self.assertRaisesRegex(rename.NameErrors, text):
            self.plan(*args, **kwargs)

    def test_open_and_finished_rows(self):
        rows = [row("0x80000010", "Reset__5TimerFv"), row("0x80000030", "Known__6CActorFv")]
        self.assertEqual(self.plan(rows), {"fn_80000010": "Reset__5TimerFv"})

    def test_refusals(self):
        a, b = "0x80000010", "0x80000020"
        self.refused("no function", [row("0x80000099", "A")])
        self.refused("more than one", [row(a, "A"), row(b, "A")])
        self.refused("more than one", [row(a, "A<i>"), row(b, "A_i_")])
        self.refused("already names it", [row("0x80000030", "Other")])
        self.refused("another address", [row(a, "Known__6CActorFv")])
        self.refused("already use", [row(a, "Taken")], source="void Taken();")
        self.refused("uses the spelling for", [row(a, "Taken")], fixups={"x.o": [["Taken", "fn_80000020"]]})

    def test_a_correction(self):
        rows = [row("0x80000030", "Better__6CActorFv")]
        self.assertEqual(self.plan(rows, correct=True), {"Known__6CActorFv": "Better__6CActorFv"})
        plain = SYMBOLS.replace("Known__6CActorFv", "memset")
        self.refused("already names it", rows, symbols=plain, correct=True)

    def test_two_functions_with_the_same_old_name(self):
        symbols = "".join("CParser::Get = .text:0x8000000%d; // type:function size:0x4 scope:local\n" % i for i in (0, 4))
        rows = [{"address": "0x80000000", "name": "Get__7CParserFPi"}]
        with self.assertRaisesRegex(rename.NameErrors, "more than one function has the old name"):
            rename.plan(rows, symbols, [], {}, correct=True, reviewed={"0x80000000": "x"})

    def test_a_reviewed_function(self):
        plain = SYMBOLS.replace("Known__6CActorFv", "Exit")
        rows = [row("0x80000010", "Taken"), row("0x80000030", "exit")]
        mapping = rename.plan(rows, plain, ["Taken(); exit();"], {}, correct=True, reviewed={"0x80000010": "x", "0x80000030": "x"})
        self.assertEqual(mapping, {"fn_80000010": "Taken", "Exit": "exit"})
        self.refused("already names it", rows[1:], symbols=plain, correct=True)

    def test_an_old_name_with_a_class(self):
        symbols = SYMBOLS.replace("Known__6CActorFv", "CLevel::Add")
        rows = [row("0x80000030", "Set__6CLevelFi")]
        self.refused("already names it", rows, symbols=symbols, correct=True)  # not reviewed
        self.assertEqual(rename.plan(rows, symbols, [], {}, correct=True, reviewed={"0x80000030": "x"}),
                         {"CLevel::Add": "Set__6CLevelFi"})
        self.assertEqual(
            rename.scoped_spellings({"a.o": [["my_CLevel_Add", "CLevel::Add"], ["Add__6CLeveli", "CLevel::Add"]]},
                                    {"CLevel::Add": "Set__6CLevelFi"}),
            {"my_CLevel_Add": "my_CLevel_Set"})
        # Only the arguments are new, so the short spelling stays: that is no clash with the sources.
        self.assertEqual(rename.scoped_spellings({"a.o": [["CLevel_Add", "CLevel::Add"]]}, {"CLevel::Add": "Add__6CLevelFi"}),
                         {"CLevel_Add": "CLevel_Add"})
        table = {"CLevel::Add": ("Set__6CLevelFi", "0x80000030")}
        source = "// 0x80000030 (8 bytes): CLevel::Add\n// CLevel::Add is old\nvoid CLevel::Add(int) {}"
        self.assertEqual(rename.scoped_text(source, table, True)[0], source.replace("CLevel::Add", "Set__6CLevelFi", 1))
        self.assertEqual(rename.scoped_text("CLevel::Add = 1;\nCLevel::AddMore = 2;", table, False)[0],
                         "Set__6CLevelFi = 1;\nCLevel::AddMore = 2;")

    def test_two_functions_can_swap_their_names(self):
        symbols = SYMBOLS.replace("fn_80000010", "Stop__6CActorFv")
        rows = [row("0x80000010", "Known__6CActorFv"), row("0x80000030", "Stop__6CActorFv")]
        source = "Known__6CActorFv(); Stop__6CActorFv();"
        mapping = self.plan(rows, source=source, symbols=symbols, correct=True)
        self.assertEqual(rename.rename_text(source, mapping)[0], "Stop__6CActorFv(); Known__6CActorFv();")
        self.refused("another address", rows[:1], symbols=symbols, correct=True)

    def test_the_other_spelling_of_an_address(self):
        symbols = SYMBOLS.replace("fn_80000010", "fn_0x80000010")
        self.assertEqual(self.plan([row("0x80000010", "A")], symbols=symbols), {"fn_0x80000010": "A"})

    def test_a_comment_does_not_count_as_a_use(self):
        self.plan([row("0x80000010", "Taken")], source="// Taken\n/* Taken */")

    def test_the_pair_of_the_same_function_is_not_a_conflict(self):
        self.plan([row("0x80000010", "Taken")], source="Taken();", fixups={"x.o": [["Taken", "fn_80000010"]]})


class Data(unittest.TestCase):
    """Objects use the same rules, with their own placeholder names."""
    SYMBOLS = (SYMBOLS + "lbl_80000040 = .data:0x80000040; // type:object size:0x4\n"
               "lbl_80000044 = .rodata:0x80000044; // type:object size:0x4 data:float\n"
               "g_Known = .bss:0x80000048; // type:object size:0x4\n")

    def plan(self, rows, source="", **kwargs):
        return rename.plan(rows, self.SYMBOLS, [source], {}, kind="object", **kwargs)

    def test_open_and_finished_rows(self):
        rows = [row("0x80000040", "m_Table__6CActor"), row("0x80000048", "g_Known")]
        self.assertEqual(self.plan(rows), {"lbl_80000040": "m_Table__6CActor"})

    def test_refusals(self):
        for text, rows, source in (
                ("no object", [row("0x80000010", "A")], ""),  # a function
                ("more than one object", [row("0x80000040", "A"), row("0x80000044", "A")], ""),
                ("already names it", [row("0x80000048", "g_Other")], ""),
                ("another address", [row("0x80000040", "Known__6CActorFv")], ""),  # the name of a function
                ("already use", [row("0x80000040", "size")], "struct A { int size; };")):
            with self.assertRaisesRegex(rename.NameErrors, text):
                self.plan(rows, source)

    def test_a_data_row_is_no_function_row(self):
        with self.assertRaisesRegex(rename.NameErrors, "no function"):
            rename.plan([row("0x80000040", "A")], self.SYMBOLS, [], {})

    def test_a_name_with_other_characters_gets_a_pair(self):
        mapping = {"lbl_80000040": "Tasks__22@unnamed@Creature_cpp@"}
        table = rename.rename_fixups({}, mapping, {"lbl_80000040": {"a.o"}})
        self.assertEqual(table, {"a.o": [["Tasks__22_unnamed_Creature_cpp_", "Tasks__22@unnamed@Creature_cpp@"]]})

    def test_data_that_no_source_reads_needs_no_pair(self):
        mapping = {"lbl_80000040": "Tasks__22@unnamed@Creature_cpp@"}
        with self.assertRaisesRegex(rename.NameErrors, "build first"):
            rename.rename_fixups({}, mapping, {})
        self.assertEqual(rename.rename_fixups({}, mapping, {}, unread={"lbl_80000040"}), {})

    def test_the_initialiser_is_named_after_the_first_object(self):
        table = rename.rename_fixups({"a.o": [["_GLOBAL_.I.lbl_80000040", "fn_80000010", "ctor"]]}, {"lbl_80000040": "First"}, {})
        self.assertEqual(table, {"a.o": [["_GLOBAL_.I.First", "fn_80000010", "ctor"]]})


class Texts(unittest.TestCase):
    MAP = {"fn_80000010": "A__1BFv", "fn_80000020": "f<i>__Fv"}

    def test_only_symbols_change(self):
        text = 'fn_80000010(); "game/fn_80000010" fn_80000010.o fn_80000010x my_fn_80000010 fn_80000020;'
        self.assertEqual(
            rename.rename_text(text, self.MAP),
            ('A__1BFv(); "game/fn_80000010" fn_80000010.o fn_80000010x my_fn_80000010 f_i___Fv;', 2))

    def test_correcting_a_common_word(self):
        table = {"Exit": ("Leave__Fv", "0x80000030")}
        source = '// 0x80000030: Exit\n// Exit of a state\nvoid Exit(); int a asm("Exit");'
        self.assertEqual(rename.correct_text(source, table, True)[0],
                         '// 0x80000030: Leave__Fv\n// Exit of a state\nvoid Leave(); int a asm("Leave__Fv");')
        self.assertEqual(rename.correct_text('"""Exit status"""\n"Exit": 28, `Exit`', table, False)[0],
                         '"""Exit status"""\n"Leave__Fv": 28, `Leave__Fv`')

    def test_fixups_of_a_cpp_declaration(self):
        fixups = {"a.o": [["fn_80000010__Fv", "fn_80000010"], ["Exit__Fv", "Exit"]]}
        table = rename.rename_fixups(fixups, {"fn_80000010": "Flush", "Exit": "Leave__Fv"}, {"Exit": {"b.o"}}, {"Exit": 0})
        self.assertEqual(table, {"b.o": [["Leave", "Leave__Fv"]], "a.o": [["Flush__Fv", "Flush"]]})

    def test_fixups(self):
        table = {
            "fn_80000010.o": [["A__1B", "fn_80000010"], ["f__Fv", "fn_80000020", "ctor"]],
            "same.o": [["A__1BFv", "fn_80000010"], ["x", "y"]],
            "stub.o": [["_GLOBAL_.I.fn_80000010", "fn_80000099", "ctor"]],
            "empty.o": [],
        }
        uses = {"fn_80000020": {"user.o", "fn_80000010.o"}, "fn_80000010": {"user.o"}}
        self.assertEqual(rename.rename_fixups(table, self.MAP, uses), {
            "fn_80000010.o": [["A__1B", "A__1BFv"], ["f__Fv", "f<i>__Fv", "ctor"],
                              ["f_i___Fv", "f<i>__Fv"]],
            "same.o": [["x", "y"]],  # the pair of equal names is gone
            "stub.o": [["_GLOBAL_.I.A__1BFv", "fn_80000099", "ctor"]],
            "empty.o": [],
            "user.o": [["f_i___Fv", "f<i>__Fv"]],  # only a template name needs a pair
        })

    def test_a_template_name_needs_an_object(self):
        with self.assertRaisesRegex(rename.NameErrors, "build first"):
            rename.rename_fixups({}, self.MAP, {})


class Tree(unittest.TestCase):
    """A dry run changes nothing, --write changes everything once."""

    def setUp(self):
        self.temp = tempfile.TemporaryDirectory()
        self.addCleanup(self.temp.cleanup)
        self.root = Path(self.temp.name)
        files = {f: "" for f in rename.OTHER_FILES}
        files.update({
            rename.SYMBOLS: SYMBOLS,
            rename.FIXUPS: json.dumps({"a.o": [["Reset__5Timer", "fn_80000010"]]}, indent=1) + "\n",
            "src/game/a.cpp": 'void f() asm("fn_80000010");\r\n// caf\xe9\n',
            "src/game/old.cpp": "fn_80000010();",
        })
        for name, text in files.items():
            path = self.root / name
            path.parent.mkdir(parents=True, exist_ok=True)
            path.write_bytes(text.encode("latin-1"))
        old = rename.object_symbols
        rename.object_symbols = lambda root, wanted: {}
        self.addCleanup(setattr, rename, "object_symbols", old)

    def contents(self):
        return {p: p.read_bytes() for p in self.root.rglob("*") if p.is_file()}

    def test_run(self):
        rows = [row("0x80000010", "Reset__5TimerFv")]
        before = self.contents()
        mapping, changed, _ = rename.run(self.root, rows, exclude=["src/game/old.cpp"])
        self.assertEqual((len(mapping), len(changed)), (1, 3))
        self.assertEqual(self.contents(), before)
        rename.run(self.root, rows, write=True, exclude=["src/game/old.cpp"])
        after = self.contents()
        self.assertEqual(after[self.root / "src/game/a.cpp"], b'void f() asm("Reset__5TimerFv");\r\n// caf\xe9\n')
        self.assertEqual(after[self.root / "src/game/old.cpp"], b"fn_80000010();")
        self.assertIn(b"Reset__5TimerFv = .text:0x80000010;", after[self.root / rename.SYMBOLS])
        self.assertEqual(json.loads(after[self.root / rename.FIXUPS]), {"a.o": [["Reset__5Timer", "Reset__5TimerFv"]]})
        self.assertEqual(rename.run(self.root, rows, write=True)[0], {})

    def test_a_wrong_template_name_is_taken_back(self):
        table, source, symbols = self.root / rename.FIXUPS, self.root / "src/game/a.cpp", self.root / rename.SYMBOLS
        source.write_text('void f() asm("Setup__6CAI_5Rings_Fv");')
        symbols.write_text(symbols.read_text().replace("fn_80000010 =", "Setup__6CAI<5Rings>Fv ="))
        table.write_text(json.dumps({"a.o": [["Setup__6CAI_5Rings_Fv", "Setup__6CAI<5Rings>Fv"], ["Setup__3Own", "Setup__6CAI<5Rings>Fv"]]}))
        right = [row("0x80000010", "Setup__5CRealFv")]
        self.assertEqual(rename.retract(self.root, right, {}, write=True), ({}, {}))  # nobody has reviewed it
        back, _ = rename.retract(self.root, right, {"0x80000010": "read"}, write=True)
        self.assertEqual(back, {"Setup__6CAI<5Rings>Fv": "fn_80000010"})
        self.assertIn(b'asm("fn_80000010")', source.read_bytes())
        self.assertEqual(json.loads(table.read_text()), {"a.o": [["Setup__3Own", "fn_80000010"]]})
        self.assertEqual(rename.retract(self.root, right, {"0x80000010": "read"}), ({}, {}))


class Verify(unittest.TestCase):
    @staticmethod
    def side(**changes):
        base = dict(size=100, strings=[], callees=[], callers=[], constants=collections.Counter())
        base.update(changes)
        return base

    def grade(self, gc, ps2):
        return verify_names.compare(self.side(**gc), self.side(**ps2))[0]

    def test_grades(self):
        numbers = collections.Counter("abcdefgh")
        self.assertEqual(self.grade(dict(strings=["x"]), dict(strings=["x"])), "agrees")
        self.assertEqual(self.grade(dict(callees=["a", "b"]), dict(callees=["a", "b", "c"])), "agrees")
        self.assertEqual(self.grade({}, {}), "unclear")
        self.assertEqual(self.grade(dict(callees=["a", "b"]), dict(callees=["c", "d"])), "differs")
        self.assertEqual(self.grade(dict(size=20), dict(size=100)), "differs")
        self.assertEqual(self.grade(dict(constants=numbers), dict(constants=collections.Counter("stuvwxyz"))), "differs")


class Judge(unittest.TestCase):
    def test_trust(self):
        a = Verify.side(callees=["a", "b", "c"], callers=["d", "e"], constants=collections.Counter("abcdefgh"))
        far = Verify.side(size=300, callees=["a", "b", "c"])
        self.assertEqual(verify_names.judge("callee", a, a), "strong")
        self.assertEqual(verify_names.judge("callee", a, a, "other"), "weak")
        one, two = (Verify.side(callees=["x_sin"], constants=collections.Counter([n])) for n in ("F300", "F120"))
        self.assertEqual(verify_names.judge("vtable", one, one), "strong")
        self.assertEqual(verify_names.judge("vtable", one, two), "weak")
        self.assertEqual(verify_names.judge("callee", a, far), "weak")
        self.assertEqual(verify_names.judge("callee", a, a, "none", True), "weak")
        self.assertEqual(verify_names.judge("table", Verify.side(), Verify.side()), "strong")
        self.assertEqual(verify_names.judge("callee", Verify.side(), Verify.side()), "weak")


class Side:
    """The parts of matcher.Side that the table pass needs."""

    def __init__(self, names, methods, size=40):
        self.f = [(i * 64, size, n) for i, n in enumerate(names)]
        self.methods = methods


class MethodTables(unittest.TestCase):
    def test_unknown_slots_between_known_ones(self):
        gc = Side(["fn_%08X" % i for i in range(6)], [[0, 1, 2, 3, 4]])
        ps2 = Side("abcdef", [[0, 1, 2, 3, 4], [5, 5, 5]])
        self.assertEqual(matcher.table_pass(gc, ps2, {0: 0, 2: 2, 4: 4}), {1: 1, 3: 3})

    def test_an_override_does_not_get_the_name_of_the_base_class(self):
        gc = Side(["fn_%08X" % i for i in range(6)], [[0, 1, 2], [0, 3, 2], [0, 4, 2]])
        ps2 = Side("abcdef", [[0, 1, 2], [0, 1, 2], [0, 1, 2]])
        self.assertEqual(matcher.table_pass(gc, ps2, {0: 0, 2: 2}), {})

    def test_a_gap_of_another_length_gives_nothing(self):
        gc = Side(["fn_%08X" % i for i in range(6)], [[0, 1, 2]])
        ps2 = Side("abcdef", [[0, 1, 3, 2]])
        self.assertEqual(matcher.table_pass(gc, ps2, {0: 0, 2: 2}), {})

    def test_a_contradiction_or_one_known_method_gives_nothing(self):
        gc = Side(["fn_%08X" % i for i in range(6)], [[0, 1, 2, 3]])
        ps2 = Side("abcdef", [[0, 1, 2, 5]])
        self.assertEqual(matcher.table_pass(gc, ps2, {0: 0, 2: 2, 3: 4}), {})
        self.assertEqual(matcher.table_pass(gc, ps2, {0: 0}), {})

    def test_other_spellings_are_known_names(self):
        ps2 = Side(["Stop__6CActorFv", "Go__6CActorFf", "Go__6CActorFi", "Reset__5TimerFv"], [])
        gc = Side(["CActor::Stop", "CActor::Go", "Reset__5Timer", "fn_0x80001234"], [])
        self.assertEqual(matcher.known_names(gc, ps2), {0: 0, 2: 3})


class Comments(unittest.TestCase):
    CLASS = mark_inferred.INFERRED + "class from the PS2 build, method name is ours."

    def update(self, source, *names, evidence="INFERRED", note="class is in the PS2 build, the method name is ours"):
        rows = [dict(row("0x8000%04X" % (16 * (i + 1)), n), evidence=evidence, note=note) for i, n in enumerate(names)]
        path = Path("a.cpp")
        new, lost = mark_inferred.update(rows, {path: source}, {})
        return new.get(path, source), lost

    def test_the_line_stands_above_the_definition(self):
        text, lost = self.update("void A::Go();\nvoid f() { a.Go(); }\n// 0x80000010\nvoid A::Go() {\n}\n", "Go__1AFv")
        self.assertEqual(text, "void A::Go();\nvoid f() { a.Go(); }\n// 0x80000010\n" + self.CLASS + "\nvoid A::Go() {\n}\n")
        self.assertEqual(lost, [])
        self.assertEqual(self.update(text, "Go__1AFv")[0], text)  # a second run changes nothing

    def test_other_spellings(self):
        for source, name in {
            "A::A(int x) : b(x), c(2) {}\n": "__ct__1AFi",
            "A::~A() {}\n": "__dt__1AFv",
            "void Go__1AFv(void* self) {}\n": "Go__1AFv",
            "    static int Go(int x) { return x; }\n": "Go__Fi",
        }.items():
            text, lost = self.update(source, name)
            self.assertEqual((text.count(self.CLASS + "\n"), lost), (1, []), source)

    def test_a_recovered_name_loses_the_line(self):
        self.assertEqual(self.update(self.CLASS + "\nvoid A::Go() {}\n", "Go__1AFv", evidence="PS2")[0], "void A::Go() {}\n")

    def test_overloads_need_as_many_definitions(self):
        source = "void A::Go(int x) {}\nvoid A::Go(float x) {}\n"
        self.assertEqual(self.update(source, "Go__1AFi", "Go__1AFf")[0].count(self.CLASS), 2)
        self.assertEqual(self.update(source, "Go__1AFi"), (source, ["0x80000010 Go__1AFi"]))

    def test_a_member_of_a_template_copy(self):
        source = "template <> void List<A::B, C>::Node::Go() {}\n"
        text, lost = self.update(source, "Go__Q215List<Q21A1B,1C>4NodeFv", note="x")
        self.assertEqual((text.count("// Name INFERRED"), lost), (1, []))

    def test_library_functions(self):
        text, _ = self.update("UDItype\n__udivdi3 (UDItype n, UDItype d)\n{\n}\n", "__udivdi3", note="library function; x")
        self.assertEqual(text.split("\n")[:2], [mark_inferred.LIBRARY, "UDItype"])

    def test_the_sources_are_up_to_date(self):
        new, lost = mark_inferred.run(ROOT)
        self.assertEqual(([str(p.relative_to(ROOT)) for p in new], lost), ([], []))


class Slots(unittest.TestCase):
    NAMES = {0: "Go__1AFv", 1: "Stop__1AFv", 2: "End__1AFv", 3: "Stop__1BFv", 4: "Go__1BFv", 5: "fn_80001234"}

    def conflicts(self, *tables):
        return verify_names.slot_conflicts(tables, self.NAMES)

    def test_related_tables_agree(self):
        self.assertEqual(self.conflicts([0, 1, 2], [4, 3, 2], [5, 1, 2]), [])
        self.assertEqual(self.conflicts([0, 1, 2], [0, 4, 2]), [(1, "Go__1BFv", "Stop__1AFv")])

    def test_a_placeholder_does_not_relate_classes(self):
        self.assertEqual(self.conflicts([0, 5, 5], [1, 5, 5]), [])

    def test_other_branches_are_not_compared(self):
        self.assertEqual(self.conflicts([2, 0], [2, 1]), [])  # after the last shared slot each class goes its own way

    @unittest.skipUnless((ROOT / "orig/GJXP51/sys/main.dol").exists(), "needs the game")
    def test_the_names_agree_with_the_method_tables_of_the_game(self):
        self.assertEqual(verify_names.slot_conflicts(*verify_names.named_tables()), [])


class Table(unittest.TestCase):
    def test_names_tsv_and_symbols_agree(self):
        rows = rename.read_names(ROOT / rename.NAMES)
        current = rename.functions(rename.read(ROOT / rename.SYMBOLS))
        for r in rows:
            open_names = ("fn_" + r["address"][2:], "fn_" + r["address"])
            self.assertIn(current.get(r["address"]), (r["name"],) + open_names, r["address"])
        self.assertEqual(len({r["name"] for r in rows}), len(rows))

    def test_data_names_tsv_and_symbols_agree(self):
        rows = rename.read_names(ROOT / rename.DATA_NAMES)
        current = rename.functions(rename.read(ROOT / rename.SYMBOLS), "object")
        for r in rows:
            self.assertIn(current.get(r["address"]), (r["name"], "lbl_" + r["address"][2:]), r["address"])
        self.assertEqual(len({r["name"] for r in rows}), len(rows))

    def test_a_rejected_name_is_not_applied(self):
        names = {(r["address"], r["name"]) for r in rename.read_names(ROOT / rename.NAMES)}
        with open(verify_names.REJECTED, newline="") as f:
            rejected = list(csv.DictReader(f, delimiter="\t"))
        self.assertEqual([r for r in rejected if (r["address"], r["name"]) in names or not r["reason"]], [])


if __name__ == "__main__":
    unittest.main()
