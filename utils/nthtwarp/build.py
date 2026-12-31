"""Clean build of the six offline utilities from source, then the comparison with the released files.

    python3 build.py              # all six; exit 0 only if every one is byte-identical to the released file
    python3 build.py WHLEDIT DH200     # only these

Deletes obj/, ref/ and out/.  Reads the released EXEs from the vendor archives (never written to) into ref/, compiles and
links the sources of this directory in obj/, copies the linkers' output to out/ and runs `cmp -s ref/X out/X`.  Nothing is
changed after the link, and nothing of a released EXE goes into a build.

Needs dosbox-staging and wine.  Compilers that are not in toolchain/ are read from elsewhere in the workspace, mounted
read-only; every tool, start-up object and library is checked against its SHA-256 before anything is built.
"""
import io, os, re, shutil, subprocess, sys, time, zipfile
from hashlib import sha256
from pathlib import Path

HERE = Path(__file__).resolve().parent
ROOT = Path(os.environ.get('RETRO_WORKSPACE', '.'))
OBJ, REF, OUT = HERE / 'obj', HERE / 'ref', HERE / 'out'
VENDOR = Path.home().joinpath('Claude/ibw/bbs/software/MAJORBBS-WORLDGROUP')

TC15 = Path(os.environ.get('RETRO_WORKSPACE', '.')) / 'reconstructions/games/module-maint-utils/toolchain/TC15'
BP70 = Path(os.environ.get('RETRO_WORKSPACE', '.')) / 'reconstructions/games/module-maint-utils/toolchain/BP70'
TP55 = ROOT / 'toolchains/tp55'
KIT = ROOT / 'research/point-patches-fromtag/work/td/build/drive'
BC31LIB = ROOT / 'reconstructions/games/return-to-zork-dos/toolchain/BC31/LIB'
BC5 = ROOT / 'research/nt-gsbl/toolchain/BC5'
WGINC = ROOT / 'reconstructions/wg-cs-gcspcli/donor/full/wg-3.00/server/inc'
WGLIB = ROOT / 'research/wg-astring/ref/kits/k300'
FAKETIME = ROOT / 'research/elwynor-rebuilds/ezedmpst/classic/EZEDMPST/libfaketime.so.1'

TOOLS = {
    TC15 / 'BIN/TCC.EXE': '982355f37e5743f6', TC15 / 'BIN/TLINK.EXE': '52146509617d9d94',
    TC15 / 'LIB/C0H.OBJ': 'c1eb3456ac62772d', TC15 / 'LIB/CH.LIB': 'a66333f2cdd91fdb',
    BP70 / 'bpc.exe': 'd85081bb6052b8f1', BP70 / 'tpw.tpl': '62fe6a7ef556b65d', BP70 / 'lzexpand.tpw': '74ea4cb71796ef84',
    TP55 / 'TPC.EXE': '3155758683fc9936', TP55 / 'TURBO.TPL': '98d24b53817139cb',
    KIT / 'BC31/BIN/BCC.EXE': '87c6dfbad817eeca', KIT / 'BC31/BIN/TLINK.EXE': 'ab8b8b96c1bde5ff',
    KIT / 'BC31/LIB/CH.LIB': '2c8121e4a0c462fc', KIT / 'BBSV6/SRC/GCOMM.H': '41e3bbdfbdf8fc69',
    BC31LIB / 'C0FH.OBJ': '00a9511a402afabc',
    BC5 / 'BIN/BCC32.EXE': '34a8deaee43b94d2', BC5 / 'BIN/TLINK32.EXE': '03d8266d0440887f',
    BC5 / 'LIB/C0X32.OBJ': '3c288af0a75f39bb', BC5 / 'LIB/CW32MTI.LIB': '11b4d505c65a933b',
    BC5 / 'LIB/IMPORT32.LIB': '56cae9cce5fb49f6', WGLIB / 'ntgcomm.lib': '39658be091755570',
    WGINC / 'gcomm.h': 'd633a7c18a006945', WGINC / 'excphand.h': 'd635f36e35f371e1', FAKETIME: '3d522c40cd551231',
}
LGCOMM = ('4 Source Code & Development/MajorBBS/MajorBBS 6.25 Dev Kit.zip', 'MBBS_SDK/INSTALLB.ZIP', 'LGCOMM.LIB')
LGCOMM_SHA = '663b99f6533bdfee2461d77224618aa7e50e99a9f00970b0fb2a325ec415d5c5'

# name: SHA-256 of the released file, archive, members to go through
RELEASED = {
    'WHLEDIT': ('4d5ec9281132f4d8cb6bcd46ac98ced979db25668f16a51506c342e4ae9a0ce8',
                '2 Modules/Games/Wheel of Fame/wheel3d 5.00.zip', 'WHEEL_D.ZIP', 'WHLEDIT.EXE'),
    'LCCONV': ('c27d21d30691193d259fb594657508dca3c17b30c1fbac4e34599e3f99b95080',
               '2 Modules/Games/Lost Caverns/Lost Caverns 1.14 DOS.zip', 'CHRGAME.ZIP', 'LCCONV.EXE'),
    'NTHTWARP': ('e87f6352bb32cb30daf4f7e3692f29a211a2c9d080a2ab97d2c6e7cc37e7eb4e',
                 '2 Modules/Games/T-Warped/T-Warped 2.01h DOS.zip', 'NTHTWARP.EXE'),
    'DH200': ('a7621d47a4dd01b64b539e2b3087200ca22ed6c9629475b96ed886163de4b6a7',
              '2 Modules/Games/Hangman/Hangman 2.0 DOS [aa5f9b].zip', 'HANGINST.ZIP', 'DANHANG/DH200.EXE'),
    'INFIBIN': ('daecad1345ed488bdf37669494572fd692965cdbc92b17afc9946aae25ee57bf',
                '2 Modules/Fun & Information/InfiBase/InfiBase 9.00 DOS.zip', 'INFIB.ZIP', 'INFIBIN.EXE'),
    'INFIBOUT': ('28bd1ae7a83b6fa1385cbab617a4cb30ffaf137cba05cb6b88582369fcecac09',
                 '2 Modules/Fun & Information/InfiBase/InfiBase 9.00 DOS.zip', 'INFIB.ZIP', 'INFIBOUT.EXE'),
}


def digest(data): return sha256(data).hexdigest()


def fetch(archive, *members):
    """A file out of a (nested) zip.  WHEEL_D.ZIP is encrypted with one fixed PKUNZIP switch, which the vendor's
    INSTALL.EXE passes for every user without asking for anything; like the installer, this takes it from there."""
    data, switch = (VENDOR / archive).read_bytes(), None
    for m in members:
        with zipfile.ZipFile(io.BytesIO(data)) as z:
            name = next(n for n in z.namelist() if n.upper() == m.upper() or n.upper().endswith('/' + m.upper()))
            data = z.read(name, pwd=switch)
            if m == 'WHEEL_D.ZIP':
                switch = re.search(rb'PKUNZIP -o -s(\w+) ', z.read('INSTALL.EXE')).group(1)
    return data


def stage(name):
    """obj/<name> with the sources of <name>/ in it, lines ended as DOS does."""
    work = OBJ / name
    work.mkdir(parents=True)
    for f in sorted((HERE / name.lower()).iterdir()):
        (work / f.name).write_bytes(f.read_bytes().replace(b'\r\n', b'\n').replace(b'\n', b'\r\n'))
    return work


def dos(work, lines, mounts):
    (work / 'RUN.BAT').write_bytes('\r\n'.join(['@echo off', *lines, '']).encode('cp437'))
    env = dict(os.environ, SDL_VIDEODRIVER='dummy', SDL_AUDIODRIVER='dummy', TZ='UTC')
    for v in ('DISPLAY', 'WAYLAND_DISPLAY'): env.pop(v, None)
    cmd = ['timeout', '300', 'dosbox-staging', '--noprimaryconf', '--nolocalconf']
    for s in ('output=surface', 'nosound=true', 'cpu_cycles=max', 'memsize=32'): cmd += ['-set', s]
    for drive, path in mounts.items(): cmd += ['-c', f'mount {drive} "{path}" -ro']
    cmd += ['-c', f'mount c "{work}"', '-c', 'c:', '-c', 'call RUN.BAT', '-c', 'exit']
    with open(work / 'dosbox.log', 'w') as log: subprocess.run(cmd, env=env, stdout=log, stderr=subprocess.STDOUT)


def whledit():
    """Turbo C 1.5, huge model."""
    work = stage('WHLEDIT')
    units = ['BTVFILE', 'TXTWIN', 'WHLEDIT']
    dos(work, ['set PATH=T:\\BIN', *(f'T:\\BIN\\TCC -mh -O -K -d -c -IT:\\INCLUDE {u}.C > {u}.LOG' for u in units),
               'T:\\BIN\\TLINK /m T:\\LIB\\C0H BTVFILE TXTWIN WHLEDIT,WHLEDIT,WHLEDIT,T:\\LIB\\CH > LINK.LOG'], {'t': TC15})
    return work / 'WHLEDIT.EXE'


def lcconv():
    """Borland C++ 3.1, large model, linked with the LGCOMM.LIB of the MajorBBS 6.25 Dev Kit."""
    work = stage('LCCONV')
    lib = OBJ / 'LGCOMM'
    lib.mkdir()
    data = fetch(*LGCOMM)
    assert digest(data) == LGCOMM_SHA, 'LGCOMM.LIB is not the expected file'
    (lib / 'LGCOMM.LIB').write_bytes(data)
    (work / 'CC.CFG').write_bytes(b'-ml -P-c -d -DTSC_C -Tt -K -c -g255\r\n-IK:\\SRC;B:\\INCLUDE\r\n')
    (work / 'L.LNK').write_bytes(b'L:\\C0FH LCCONV\r\nLCCONV.EXE\r\nLCCONV.MAP\r\nG:\\LGCOMM B:\\LIB\\CH /m /s /n\r\n')
    dos(work, ['path B:\\BIN', 'bcc +CC.CFG LCCONV.C > CC.LOG', 'tlink @L.LNK > LINK.LOG'],
        {'b': KIT / 'BC31', 'k': KIT / 'BBSV6', 'l': BC31LIB, 'g': lib})
    return work / 'LCCONV.EXE'


def nthtwarp():
    """Turbo Pascal 5.5."""
    work = stage('NTHTWARP')
    dos(work, ['T:\\TPC /B /GD NTHTWARP.PAS > TPC.LOG'], {'t': TP55})
    return work / 'NTHTWARP.EXE'


def dh200():
    """Borland Pascal 7.0, Windows target.  The program is DH001; the vendor renamed the EXE for each release."""
    work = stage('DH200')
    dos(work, ['T:\\BPC /CW /B /GD /UT:\\ dh001 > BPC.LOG'], {'t': BP70})
    return work / 'DH001.EXE'


def win(path): return 'Z:' + str(path).replace('/', '\\')


def infibase(name, when):
    """Borland C++ 5.0, 32-bit console program.  TLINK32 writes the time of day into the PE header, so the clock stands
    at the time the vendor linked the file."""
    work = stage(name)
    env = dict(os.environ, DISPLAY='', WAYLAND_DISPLAY='', WINEDEBUG='-all', WINEPREFIX=str(OBJ / 'wine'), TZ='UTC',
               WINEDLLOVERRIDES='winemenubuilder.exe=d')
    quiet = dict(stdin=subprocess.DEVNULL, stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
    if not (OBJ / 'wine/system.reg').exists():
        (OBJ / 'wine').mkdir()
        subprocess.run(['wineboot', '-u'], env=env, timeout=300, **quiet)
    subprocess.run(['wineserver', '-k'], env=env, **quiet)
    env.update(LD_PRELOAD=str(FAKETIME), FAKETIME=when, FAKETIME_DONT_FAKE_MONOTONIC='1')
    subprocess.Popen(['wineserver', '-p'], env=env, start_new_session=True, **quiet)
    time.sleep(.5)

    def tool(exe, log, *args):
        with open(work / log, 'wb') as f:
            subprocess.run(['wine', str(BC5 / 'BIN' / exe), *args], env=env, stdin=subprocess.DEVNULL, stdout=f,
                           stderr=subprocess.STDOUT, timeout=300)
    flags = '-c -w -w-pro -w-sig -w-par -3 -a8 -WM -D_RTLDLL -DGCWINNT -d -K -k- -N- -Ob -Oe -Ot -Ol -Oc -Z -Om'.split()
    exe = work / f'{name.lower()}.EXE'
    (work / 'L.RSP').write_text(
        f'-Tpe -ap -c -m {win(BC5 / "LIB/C0X32.OBJ")} {win(work / name)}.OBJ,{win(exe)},{win(work / name)}.MAP,+\n'
        f'{win(WGLIB / "ntgcomm.lib")} {win(BC5 / "LIB/CW32MTI.LIB")} {win(BC5 / "LIB/IMPORT32.LIB")}\n')
    try:
        tool('BCC32.EXE', 'CC.LOG', *flags, *('-I' + win(d) for d in (work, WGINC, BC5 / 'INCLUDE')),
             '-o' + win(work / f'{name}.OBJ'), win(work / f'{name}.C'))
        tool('TLINK32.EXE', 'LINK.LOG', '@' + win(work / 'L.RSP'))
    finally:
        subprocess.run(['wineserver', '-k'], env=env, **quiet)
    return exe


BUILD = {'WHLEDIT': whledit, 'LCCONV': lcconv, 'NTHTWARP': nthtwarp, 'DH200': dh200,
         'INFIBIN': lambda: infibase('INFIBIN', '1996-11-16 16:19:56'),
         'INFIBOUT': lambda: infibase('INFIBOUT', '1996-11-16 12:31:06')}


def main():
    names = [a.upper() for a in sys.argv[1:]] or list(BUILD)
    if unknown := set(names) - set(BUILD): sys.exit(f'unknown: {", ".join(sorted(unknown))}')
    for tool, sha in TOOLS.items():
        assert digest(tool.read_bytes()).startswith(sha), f'{tool} is not the expected file'
    for d in (OBJ, REF, OUT): shutil.rmtree(d, ignore_errors=True); d.mkdir()
    same = 0
    for name in names:
        sha, *where = RELEASED[name]
        ref, out = REF / f'{name}.EXE', OUT / f'{name}.EXE'
        ref.write_bytes(fetch(*where))
        assert digest(ref.read_bytes()) == sha, f'{ref} is not the expected release'
        made = BUILD[name]()
        if not made.exists():
            print(f'{name}.EXE: NOT BUILT, see {OBJ / name}/*.LOG'); continue
        shutil.copyfile(made, out)
        rc = subprocess.run(['cmp', '-s', ref, out]).returncode
        ok = rc == 0 and digest(out.read_bytes()) == sha
        same += ok
        print(f'{name + ".EXE":13}{out.stat().st_size:7,} bytes  sha256 {digest(out.read_bytes())}  cmp -s exit {rc}'
              f'  {"IDENTICAL" if ok else "DIFFERENT"}', flush=True)
    shutil.rmtree(OBJ / 'wine', ignore_errors=True)
    print(f'{same} of {len(names)} identical')
    return 0 if same == len(names) else 1


if __name__ == '__main__':
    sys.exit(main())
