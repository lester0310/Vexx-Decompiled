"""Puts matching drafts into a source file with code by hand. Only empty stubs are replaced; every declaration of the file stays."""
import json, os, re
from emit import *
import score


def split(a):
    """arguments of a call, split at the commas of the outer level"""
    r = ['']; d = 0
    for c in a.replace('->', '\0'):
        if c in '(<[': d += 1
        if c in ')>]': d -= 1
        if c == ',' and d == 0: r.append('')
        else: r[-1] += c
    return [x.replace('\0', '->').strip() for x in r if x.strip()]


def kinds(params):
    """types of a parameter list, without the parameter names"""
    return [re.sub(r'(?<=[\s*&])(?!(?:int|char|short|long|float|void|unsigned)\b)\w+$', '', p).strip() for p in split(params) if p != 'void']


def stub(old, n):
    """the empty function n of the file"""
    m = re.search(r'(?m)^(extern "C" )?[\w* ]+?[ *]' + re.escape(n) + r'\(([^()]*)\)[^;{}]*\{((?:\s|//[^\n]*\n|return 0(?:\.0f)?;)*)\}', old)
    return m


def adapt(text, sigs):
    """casts the arguments and results of calls to functions that the file declares in its own way"""
    head, body = text.split('{', 1)
    for n, (ret, ps, mine) in sigs.items():
        at = 0
        while True:
            m = re.compile(r'\b' + n + r'\(').search(body, at)
            if not m: break
            d = 1; e = m.end()
            while d: d += {'(': 1, ')': -1}.get(body[e], 0); e += 1
            args = split(body[m.end():e - 1])
            if len(args) != len(ps): return None
            args = [a if t == s else f'reinterpret_cast<{t}>({a})' if '*' in t else a for a, t, s in zip(args, ps, mine[1])]
            new = f'{n}({", ".join(args)})'
            if '*' in ret + mine[0] and ret != mine[0] and mine[0] != 'void': new = f'reinterpret_cast<{mine[0]}>({new})'
            body = body[:m.start()] + new + body[e:]; at = m.start() + new.index(n + '(') + len(n) + 1
    return head + '{' + body


def signature(d):
    m = re.match(r'(?:extern "C" |extern )*(.*?)\b(\w+)\(([^()]*)\)', d)
    return m and (m[2], m[1].strip(), kinds(m[3]))


def merge(U, CLS, F, RET, DONE, selfs, OPTS, out, TREE, comp, PS):
    path = f'src/game/{U}.cpp'; old = open(path).read()
    choice = {n: OPTS[v['variant']] for n, v in out['functions'].items() if n not in DONE}
    for n in list(choice):
        if not stub(old, n): print('has code by hand, kept:', n); del choice[n]
    theirs = {}
    for l in re.findall(r'(?m)^(?:extern "C" )?(?!return\b| )[\w* ]+?\b\w+\([^()\n]*\);', old):
        s = signature(l)
        if s: theirs[s[0]] = s[1:]
    for m in re.finditer(r'(?m)^(?:extern "C" )?(?! )[\w* ]+?\b\w+\([^()\n]*\)(?= *\{)', old):
        s = signature(m[0])
        if s and not stub(old, s[0]): theirs[s[0]] = s[1:]
    data = set(re.findall(r'(?m)^extern (?!"C" .*\()[^\n(]*?\b(\w+)(?:\[\w*\])*;', old))
    why = {}; bad_ = None; DEBUG = os.environ.get('MERGE_DEBUG')
    for attempt in range(30):
        T = Types(); fns = {}
        for _ in range(3):
            tree = {}
            for n in choice:
                f = Fn(n, F[n], T, lambda x: x in selfs, choice[n]); tree[n] = f.run(); fns[n] = f
        for _ in range(3):
            P = Out(T, CLS, fns); text = {}
            for n, f in fns.items():
                o = f.o
                if n in TREE: f.o = dict(o, tidy=0)
                text[n] = P.func(f, TREE.get(n, tree[n])); f.o = o
        decl = P.decls(); structs = P.structs(); mine = {}
        for d in decl:
            s = signature(d)
            if s: mine[s[0]] = s[1:]
        for n, t in text.items():
            s = signature(t); mine[s[0]] = s[1:]
        clash = {n: theirs[n] + (mine[n],) for n in mine if n in theirs}
        if DEBUG: print(attempt, {k: v for k, v in clash.items()}, bad_)
        keep = []
        for d in decl:
            s = signature(d); v = re.search(r'\b(\w+)(?:\[\w*\])*;$', d)
            if s and (s[0] in theirs or s[0] in {P.sym(n) for n in text}) or not s and v and v[1] in data: continue
            keep.append(d)
        helpers = ''.join(f'inline {t} {nm}(const {P.name(i)}* object) {{ return {"object ? object->"+fl+" : "+d if nm.endswith("Of") else "HasNone(object) ? "+d+" : object->"+fl}; }}\n' for i, nm, t, fl, d in sorted(P.helpers))
        if helpers: helpers = 'inline int HasNone(const void* object) { return object == 0; }\n' + helpers
        protos = [d for d in decl if (signature(d) or [0])[0] in {P.sym(n) for n in text} - set(theirs)]
        new = '// INFERRED (from here to the first function): a name such as field324, Slot76 or Argument1_... only tells the place: the byte offset\n// of a field, the number of a virtual function or the position of an argument. The types come from how the code uses the values.\n' + structs + '\nextern "C" {\n' + '\n'.join(keep + protos) + '\n}\n\n' + helpers + '\n'.join(P.inl) + '\n\n'
        # a type name that the file already uses gets another ending
        taken = set(re.findall(r'(?m)^(?:struct|class) (\w+)', old)) & set(re.findall(r'(?m)^struct (\w+)', new))
        for q in taken:
            r = re.compile(r'\b' + q + r'\b'); new = r.sub(q + 'View', new)
            text = {n: r.sub(q + 'View', t) for n, t in text.items()}
            clash = {k: (a, b, (r.sub(q + 'View', c[0]), [r.sub(q + 'View', y) for y in c[1]])) for k, (a, b, c) in clash.items()}
        src = old; bad = {}
        for n in text:
            t = adapt(text[n], {k: v for k, v in clash.items() if k != P.sym(n)})
            if t is None: bad[n] = 'argument count'; continue
            s = P.sym(n)
            if s in clash and clash[s][1] != clash[s][2][1]:
                r, ps, (mr, mp) = clash[s]
                if len(ps) != len(mp) or r != mr: bad[n] = 'declared in another way'; continue
                names = [re.search(r'(\w+)$', p)[1] for p in split(re.search(r'\((.*?)\)', t)[1])]
                h = ', '.join(f'{a} {"object" + str(i) if a != b else x}' for i, (a, b, x) in enumerate(zip(ps, mp, names)))
                b_ = ''.join(f'    {b} {x} = reinterpret_cast<{b}>(object{i});\n' for i, (a, b, x) in enumerate(zip(ps, mp, names)) if a != b)
                t = f'{mr} {s}({h}) {{\n{b_}' + t.split('{\n', 1)[1]
            m = stub(src, n)
            if '::' in n or m[1]: t = 'extern "C" ' + t if '::' not in n else 'extern "C" {\n' + t.rstrip('\n') + '\n}'
            src = src[:m.start()] + f'/*<{n}>*/' + t.rstrip('\n') + '/*>*/' + src[m.end():]
        # the declarations go before the first function
        m = re.search(r'(?m)^(?:// 0x[0-9A-Fa-f]{8} \([^\n]*\n)(?:extern "C" \{\n)?', src)
        i = m.start() if m else src.index('extern "C" {')
        if src[:i].endswith('extern "C" {\n'): i -= 13
        src = src[:i] + new + src[i:]
        lines = {m[1]: (src.count('\n', 0, m.start()) + 1, src.count('\n', 0, m.end()) + 1) for m in re.finditer(r'/\*<(.*?)>\*/.*?/\*>\*/', src, re.S)}
        src = re.sub(r'/\*<.*?>\*/|/\*>\*/', '', src)
        if not bad:
            o, err = comp(src, 'm')
            if not o:
                E = [(int(m[1]), m[2]) for m in re.finditer(r'\.cpp:(\d+): (?!warning)(.*)', err)]
                bad = {n: q for n, (a, b) in lines.items() for x, q in E if a <= x <= b}
                if not bad:
                    print('not merged:', err[:200] if err == 'CRASH' else [f'{x}: {src.splitlines()[x-1][:90]} | {q[:120]}' for x, q in E][:6]); return False
            else:
                back = {v: k for k, v in T.ren.items()}
                got = {back.get(n, n): c for n, c in score.score(o).items()}; good = score.good(RET, got)
                bad = {n: 'not equal in this file' for n in text if n not in good}
                if not bad:
                    if DONE - good: print('not merged: these functions would be lost:', sorted(DONE - good)[:8]); return False
                    break
        bad_ = bad
        for n, q in bad.items():
            k = tried.setdefault(n, [choice[n]]); rest = [q2 for q2 in OPTS if q2 not in k and n not in TREE]
            if q == 'not equal in this file' and rest: choice[n] = rest[0]; k.append(rest[0])
            else: why[n] = q; del choice[n]
    else: return False
    open(path, 'w').write(src)
    json.dump({'ps_float': PS[0], 'rename': {v: k for k, v in T.ren.items()}, 'dropped': sorted(why)}, open(f'build/draft/{U}.write.json', 'w'), indent=1)
    print('merged', len(text), 'functions into', path, 'equal', len(good), 'before', len(DONE), 'left out', why)
    return True


tried = {}
