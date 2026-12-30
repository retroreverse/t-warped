"""Compare the built code segment with the original, function by function:  fdiff.py [FUNCTION-NUMBER ...]

Without numbers: one line per differing function.  With numbers: the differing instructions of those functions.
The activation check is reported only as same or different, never shown."""
import difflib, re, sys
from pathlib import Path
sys.dont_write_bytecode = True
HERE = Path(__file__).resolve().parent
sys.path[:0] = [str(HERE), str(HERE.parent)]
from nedis import listing
LICENCE = 1                     # the second function


def functions(path):
    rows = listing(path, 2)
    out, cur = [], []
    for off, n, text, note in rows:
        if cur and cur[-1][1] in ('retf',) : pass
        cur.append((off, text, note))
        if text == 'retf': out.append(cur); cur = []
    if cur:                     # a switch table belongs to the function before it
        out.append(cur)
    fixed = []
    for f in out:
        while f and fixed and (f[0][1].startswith(('dw', 'db')) ): fixed[-1].append(f.pop(0))
        if f: fixed.append(f)
    return fixed


def norm(f):
    base, res = f[0][0], []
    for off, text, note in f:
        text = re.sub(r'^(j\w+|loop\w*|dw) 0x([0-9a-f]+)$', lambda m: f'{m[1]} +{int(m[2], 16) - base:x}', text)
        text = re.sub(r'^call 0x([0-9a-f]+)$', 'call near', text)
        res.append(text + (' ;' + note if note and 'S2' not in note else ''))
    return res


def main():
    a, b = functions(HERE.parent / 'ref/NTHTWARP.DLL'), functions(HERE.parent / 'obj/NTHTWARP.DLL')
    pick = [int(x) for x in sys.argv[1:]]
    print(len(a), 'and', len(b), 'functions')
    for i, (f, g) in enumerate(zip(a, b)):
        x, y = norm(f), norm(g)
        if pick and i in pick and i != LICENCE:
            for l in difflib.unified_diff(x, y, lineterm='', n=2): print(l)
        elif not pick and x != y:
            d = sum(1 for l in difflib.ndiff(x, y) if l[0] in '+-')
            print(f'{i:3} at {f[0][0]:04x}/{g[0][0]:04x}: {len(x)}/{len(y)} instructions, {d} lines differ')


if __name__ == '__main__': main()
