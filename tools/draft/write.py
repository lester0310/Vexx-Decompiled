"""Joins the matching functions of a unit into one source file with one set of declarations."""
import json, re
from emit import *
import score

HEADER = """// Vexx (GJXP51): {unit}
// {done} of {total} functions written. The others are empty stubs.
//
// INFERRED: a name such as field324, Slot76 or Argument1_... only tells the place: the byte offset of a field, the number of a virtual
// function or the position of an argument. The types come from how the code uses the values.

"""


def only_stubs(text):
    """true for a file with nothing but empty functions, or one that this tool wrote"""
    if text.startswith('// Vexx (GJXP51): ') and '// INFERRED: a name such as field324, Slot76' in text: return True
    text = re.sub(r'/\*.*?\*/|//[^\n]*', '', text, flags=re.S)
    text = re.sub(r'extern "C"', '', text)
    text = re.sub(r'\b\w[\w:*& ]*\([^;{}]*\)\s*\{\s*(return 0;)?\s*\}', '', text)
    for _ in range(4):  # declarations of the classes that stubs belong to
        text = re.sub(r'\b(class|struct) \w+ \{[^{}=]*\};', '', text)
    text = re.sub(r'\bnamespace \w+', '', text)
    text = re.sub(r'\bvoid \w+\(\);', '', text)
    return not re.sub(r'[{}\s]', '', text)


def write(U, CLS, F, RET, DONE, selfs, OPTS, out, TREE, comp, PS):
    path = f'src/game/{U}.cpp'
    old = open(path).read()
    if not only_stubs(old):
        print('not written: the file has code by hand')
        return False
    choice = {n: OPTS[v['variant']] for n, v in out['functions'].items()}
    dropped = set()
    for attempt in range(20):
        T = Types(); fns = {}; tree = {}
        for _ in range(3):
            for n in choice:
                if n in dropped: continue
                f = Fn(n, F[n], T, lambda x: x in selfs, choice[n])
                try: b = f.run()
                except Bail: dropped.add(n); continue
                fns[n] = f; tree[n] = b
        fns = {n: f for n, f in fns.items() if n not in dropped}
        for _ in range(3):
            P = Out(T, CLS, fns); text = {}
            for n, f in fns.items():
                o = f.o
                if n in TREE: f.o = dict(o, tidy=0)
                try: text[n] = P.func(f, TREE.get(n, tree[n]))
                except Bail: dropped.add(n)
                f.o = o
            fns = {n: f for n, f in fns.items() if n in text}
        decl = P.decls(); structs = P.structs()
        sigs = {re.search(r'(\w+)\(', d)[1]: d for d in decl if not d.startswith('extern')}
        helpers = ''.join(f'inline {t} {nm}(const {P.name(i)}* object) {{ return {"object ? object->"+fl+" : "+d if nm.endswith("Of") else "HasNone(object) ? "+d+" : object->"+fl}; }}\n' for i, nm, t, fl, d in sorted(P.helpers))
        if helpers: helpers = 'inline int HasNone(const void* object) { return object == 0; }\n' + helpers
        src = structs + '\nextern "C" {\n' + '\n'.join(decl) + '\n}\n\n' + helpers + '\n'.join(P.inl) + '\n\nextern "C" {\n'
        lines = {}
        for n in RET:
            a = src.count('\n') + 1
            if n in text: src += text[n] + '\n'
            else:
                nm = P.sym(n); d = sigs.get(nm)
                if d is None: src += f'void {nm}() {{\n    // not written yet\n}}\n\n'
                else:
                    r = re.match(r'(.*?)\b' + nm + r'\(', d)[1].strip()
                    src += d[:-1] + ' {\n    // not written yet\n' + ('' if r == 'void' else '    return 0.0f;\n' if r == 'float' else '    return 0;\n') + '}\n\n'
            lines[n] = (a, src.count('\n'))
        src = src.rstrip('\n') + '\n}\n'
        o, err = comp(src, 'w')
        if not o:
            at = [int(m[1]) for m in re.finditer(r'\.cpp:(\d+): (?!warning)', err)]
            hit = {n for n, (a, b) in lines.items() for x in at if a <= x <= b and n in text}
            if err == 'CRASH':
                print('the compiler crashes on the joined file')
                return False
            print('compile', len(hit), [l.split('.cpp:')[-1][:140] for l in err.splitlines() if re.search(r'cpp:\d+: (?!warning|In)', l)][:3])
            if not hit: return False
            dropped |= hit
            continue
        back = {v: k for k, v in T.ren.items()}
        got = {back.get(n, n): c for n, c in score.score(o).items()}; good = score.good(RET, got)
        bad = {n for n in text if n not in good}
        if bad:
            print('no longer equal when joined:', len(bad), sorted(bad)[:6])
            # try the other forms before giving a function up
            for n in list(bad):
                k = tried.setdefault(n, [choice[n]])
                rest = [q for q in OPTS if q not in k and n not in TREE]
                if rest and len(k) < (len(OPTS) if n in DONE else 6): choice[n] = rest[0]; k.append(rest[0])
                else: dropped.add(n)
            continue
        break
    else:
        return False
    behind = DONE - good
    if behind:
        print('not written: these functions would be lost:', sorted(behind)[:8])
        return False
    open(path, 'w').write(HEADER.format(unit=U, done=len(good), total=len(RET)) + src)
    ren = {v: k for k, v in T.ren.items()}
    json.dump({'ps_float': PS[0], 'rename': ren, 'dropped': sorted(dropped)}, open(f'build/draft/{U}.write.json', 'w'), indent=1)
    print('written', path, 'equal', len(good), 'of', len(RET), 'dropped', len(dropped), 'renamed symbols', len(ren), 'ps_float', PS[0])
    return True


tried = {}

