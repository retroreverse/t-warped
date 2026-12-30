"""Compact listing with DGROUP strings:  fold.py START END   (hex).  The activation check is never shown."""
import re, sys
from pathlib import Path
sys.dont_write_bytecode = True
HERE = Path(__file__).resolve().parent
sys.path[:0] = [str(HERE), str(HERE.parent)]
from nedis import listing
from ne import NE
LICENCE = range(0x1aa, 0x2ee)
dll = HERE.parent / 'ref/NTHTWARP.DLL'
D = NE(dll).segs[2]['data']


def lit(o):
    if o >= len(D): return ''
    e = D.find(b'\0', o); s = D[o:e]
    if len(s) and all(32 <= c < 127 or c in (7, 8, 9, 10, 13, 27) or c > 127 for c in s):
        return repr(s.decode('cp437'))[:90]
    return ''


lo, hi = (int(x, 16) for x in sys.argv[1:3])
rows = [r for r in listing(dll, 2) if lo <= r[0] < hi]
for off, n, text, note in rows:
    if off in LICENCE: continue
    text = re.sub(r'\b(WORD|DWORD|BYTE) PTR ', lambda m: m[1][0].lower() + ':', text).replace('0x', '')
    m = re.match(r'push ([0-9a-f]+)$', text)
    s = lit(int(m[1], 16)) if m and int(m[1], 16) > 0x20 else ''
    print(f'{off:04x} {text}' + (f' ;{note}' if note else '') + (f' {s}' if s else ''))
