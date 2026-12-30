"""Stage the inputs of the NTHTWARP.DLL (T-Warped 2.01h, DOS) build in obj/ and ref/.

The sources come from SRC/.  Compiler options are those of the Major BBS 6.2 SDK's MAKDLL.CFG, link options those of
its link step.  Every other input is a genuine vendor file that DOS reads from the build kit (K:, see dos.py).
"""
import zipfile
from hashlib import sha256
from pathlib import Path

HERE = Path(__file__).resolve().parent
SRC, OBJ, REF, OUT = (HERE / d for d in ('SRC', 'obj', 'ref', 'out'))
ARCHIVE = Path.home().joinpath('Claude/ibw/bbs/software/MAJORBBS-WORLDGROUP/2 Modules/Games/T-Warped/'
               'T-Warped 2.01h DOS.zip')
DLL, MSGFILE = 'NTHTWARP.DLL', 'NTHTWARP.MSG'
SHA = '1545208d725805ecacd721e8672a5c137518407792530699d7f01d821243c8d2'
OBJECTS = ['NTHTWARP']
CFG = ['-2 -P-c -d -mh! -h -Tt', '-O -DTSC_C -DPHARLAP -K -c', '-O -Ob -Oe -Os -k- -Ol -Op',
       '-weas -wpin -wamb -wamp -wdef -wnod -w-pro', '-wstv -wuse -wcln -wsig -wucp -g255',
       r'-I.;K:\BBSV6\SRC;K:\BC31\INCLUDE;K:\RUN286\INC']
START = r'K:\RUN286\BC3\LIB\C0PHDLL'
LIBS = [r'K:\RUN286\BC3\LIB\PHAPI', r'K:\BBSV6\DLIB\GALIMP', r'K:\BBSV6\DLIB\GSBLIMP']


def member(name):
    """One file straight from the release archive (read only)."""
    with zipfile.ZipFile(ARCHIVE) as z: return z.read(name)


def put(name, lines):
    (OBJ / name).write_bytes(('\r\n'.join(lines) + '\r\n').encode('ascii'))


def main():
    """Fill ref/ and obj/: the original, sources as DOS text (code page 437), the message file, batch files."""
    for d in (REF, OBJ): d.mkdir(exist_ok=True)
    original = member(DLL)
    assert sha256(original).hexdigest() == SHA, 'not the 2.01h DLL'
    (REF / DLL).write_bytes(original)
    (OBJ / MSGFILE).write_bytes(member(MSGFILE))         # BBSMSX makes the message numbers, NTHTWARP.H, of it
    for f in SRC.iterdir(): (OBJ / f.name).write_bytes(f.read_text('utf-8').replace('\n', '\r\n').encode('cp437'))
    put('CC.CFG', CFG)
    put('BUILD.LNK', [START + ' +'] + [o + ' +' for o in OBJECTS[:-1]] + [
        OBJECTS[-1], DLL, 'NTHTWARP.MAP', ' '.join(LIBS) + ' /Twd /s /n', 'NTHTWARP.DEF'])
    put('RUN.BAT', ['@echo off', r'path k:\bc31\bin', r'k:\bbsv6\bbsmsx NTHTWARP > MSX.LOG'] +
        [f'bcc +CC.CFG {o}.C > {o}.LOG' for o in OBJECTS] +
        ['tlink @BUILD.LNK > LINK.LOG', 'if errorlevel 1 goto done', 'echo ok > LINK.OK', ':done', 'exit'])
