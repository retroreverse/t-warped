# Module maintenance and offline utilities / module-maint-utils: HANDOFF (2026-12-24)

**Status: all six EXEs are byte-identical.** `out/*.EXE` is what the compilers and linkers wrote; there is no post-link
step, no machine code as data, and nothing is taken from the released EXEs.

    python3 build.py                 # deletes obj/, ref/, out/, rebuilds and compares all six; exit 0 = all identical
    python3 build.py WHLEDIT DH200   # only these

About one minute. Needs `dosbox-staging` (0.83.1 used) and `wine` (11.23 used).

| EXE | bytes | SHA-256, built and released | `cmp -s` |
|---|---|---|---|
| `WHLEDIT.EXE` | 81,811 | `4d5ec9281132f4d8cb6bcd46ac98ced979db25668f16a51506c342e4ae9a0ce8` | exit 0 |
| `LCCONV.EXE` | 43,946 | `c27d21d30691193d259fb594657508dca3c17b30c1fbac4e34599e3f99b95080` | exit 0 |
| `NTHTWARP.EXE` | 7,472 | `e87f6352bb32cb30daf4f7e3692f29a211a2c9d080a2ab97d2c6e7cc37e7eb4e` | exit 0 |
| `DH200.EXE` | 12,544 | `a7621d47a4dd01b64b539e2b3087200ca22ed6c9629475b96ed886163de4b6a7` | exit 0 |
| `INFIBIN.EXE` | 65,536 | `daecad1345ed488bdf37669494572fd692965cdbc92b17afc9946aae25ee57bf` | exit 0 |
| `INFIBOUT.EXE` | 61,440 | `28bd1ae7a83b6fa1385cbab617a4cb30ffaf137cba05cb6b88582369fcecac09` | exit 0 |

## Reference archives (only read)

Under `/home/retroreverse/Claude/ibw/bbs/software/MAJORBBS-WORLDGROUP/2 Modules/`. Nothing from a `_Cracks` folder is used.

| EXE | archive ! member | file date |
|---|---|---|
| `WHLEDIT.EXE` | `Games/Wheel of Fame/wheel3d 5.00.zip` ! `WHEEL_D.ZIP` | 1995-09-11 |
| `LCCONV.EXE` | `Games/Lost Caverns/Lost Caverns 1.14 DOS.zip` ! `CHRGAME.ZIP` | 1995-01-28 |
| `NTHTWARP.EXE` | `Games/T-Warped/T-Warped 2.01h DOS.zip` | 1996-12-10 |
| `DH200.EXE` | `Games/Hangman/Hangman 2.0 DOS [aa5f9b].zip` ! `HANGINST.ZIP` ! `DANHANG/` | 1995-03-24 |
| `INFIBIN.EXE`, `INFIBOUT.EXE` | `Fun & Information/InfiBase/InfiBase 9.00 DOS.zip` ! `INFIB.ZIP` | 1996-11-16 |

`WHEEL_D.ZIP` is encrypted with a fixed switch that the vendor's `INSTALL.EXE` passes for everyone. `build.py` reads the
switch from there, as the installer does; it is not written down here.

Other releases of these programs exist and are **not** rebuilt: `NTHTWARP.EXE` of 1995-12-18 (32,240 bytes), and
`INFIBIN.EXE`/`INFIBOUT.EXE` of InfiBase 7.07 (173,168/176,960) and 8.00 (99,802/95,122).

## Source

| | |
|---|---|
| `whledit/` | `WHLEDIT.C` the phrase editor, `BTVFILE.C/.H` the Btrieve file layer, `TXTWIN.C/.H` the text screen layer |
| `lcconv/` | `LCCONV.C`: moves the rooms from `CHRGAME.DAT` to `CHRROOM.DAT` |
| `nthtwarp/` | `NTHTWARP.PAS`: merges T-Warped's sector map into the TradeWars sector file |
| `dh200/` | `DH001.PAS` starts `HANG200.EXE` (expands it first if need be), `DHSTR.PAS`, `DHDPMI.PAS` |
| `infibin/` | `INFIBIN.C` imports ads, `IBTEXT.C` text helpers, `IBASE.H` records |
| `infibout/` | `INFIBOUT.C` exports ads, `IBASE.H` records |

`BTVFILE.C` and `TXTWIN.C` were not written from nothing: they come from the workspace's Mutants! reconstruction
(`reconstructions/forgejo-byte-exact/Mutants/SOURCE/SHARED/`, `reconstructions/games/mutants-utils/src/`), the same
vendor's library. `TXTWIN.C` was adapted, as WHLEDIT has another version of it.

The only assembly is in `DHDPMI.PAS`: two short `assembler` functions, in mnemonics, that call DPMI.

**Do not publish or commit:** `infibin/IBTEXT.C` (it compares card numbers with a built-in literal), `out/`, `ref/`,
`obj/` (vendor files) and `toolchain/` (Borland's files).

## Compilers and flags

`build.py` checks the SHA-256 of the main tools, start-up objects and libraries first, and mounts all of them read-only.

| EXE | compiler | command |
|---|---|---|
| `WHLEDIT` | Turbo C 1.5, huge model | `TCC -mh -O -K -d -c`, then `TLINK /m C0H BTVFILE TXTWIN WHLEDIT,,,CH` |
| `LCCONV` | Borland C++ 3.1 | `BCC -ml -P-c -d -DTSC_C -Tt -K -c -g255`, then `TLINK C0FH LCCONV,,,LGCOMM CH /m /s /n` |
| `NTHTWARP` | Turbo Pascal 5.5 | `TPC /B /GD`; `{$A-,B+,F+,I+,R-,S+,V-}` `{$M 9000,180000,180000}` |
| `DH200` | Borland Pascal 7.0, Windows target | `BPC /CW /B /GD`; `{$A-,B-,F-,G+,I+,K+,R-,S-,V-,W+,X+}` (`S+` in the program), `{$S 1}`, `{$M 16384,16384}` |
| `INFIB*` | Borland C++ 5.0, 32-bit, under Wine | `BCC32 -c -w -w-pro -w-sig -w-par -3 -a8 -WM -D_RTLDLL -DGCWINNT -d -K -k- -N- -Ob -Oe -Ot -Ol -Oc -Z -Om`, then `TLINK32 -Tpe -ap -c -m` with `C0X32`, `ntgcomm`, `CW32MTI`, `IMPORT32` |

Where they are:

- In `toolchain/`: `TC15` (copied from `reconstructions/games/mutants-utils/toolchain/TC15`) and `BP70` (from a Borland
  Pascal 7.0 disk set another session had unpacked).
- Elsewhere in the workspace: `toolchains/tp55`; `research/point-patches-fromtag/work/td/build/drive` (`BC31`, `BBSV6`);
  `reconstructions/games/return-to-zork-dos/toolchain/BC31/LIB` (`C0FH.OBJ`); `research/nt-gsbl/toolchain/BC5`;
  `reconstructions/wg-cs-gcspcli/donor/full/wg-3.00/server/inc`; `research/wg-astring/ref/kits/k300/ntgcomm.lib`;
  `research/elwynor-rebuilds/ezedmpst/classic/EZEDMPST/libfaketime.so.1`. If one of these moves, the build stops there.
- `LGCOMM.LIB` (99,840 bytes, `663b99f6533b`) is unpacked in the build from the vendor's
  `4 Source Code & Development/MajorBBS/MajorBBS 6.25 Dev Kit.zip` ! `MBBS_SDK/INSTALLB.ZIP`.

The clock for `INFIB*` stands still at 1996-11-16 16:19:56 and 12:31:06, the file times in the archive. TLINK32 writes the
time into the PE header, and at any other time those bytes differ.

## What is certain and what is not

The match proves code and data, not names, comments or layout.

- How space that no code uses was divided is a guess: `unused_...` in `INFIBIN.C` and `INFIBOUT.C` (also the local `unused`
  in `write_ascii_ad()`), `Unused1`-`Unused10` in `NTHTWARP.PAS`.
- Do not rename the globals of `TXTWIN.C`: Turbo C 1.5 orders those without a value by their names.
- `WHLEDIT.C` must not include `string.h`; the original compares `strlen()` as a signed number.
- `DH200.EXE` calls itself `dh001.EXE` in its header. `{$D dh001.EXE}` makes that; the original may have got it from how the
  file name was given to the compiler. BP 7.01 makes the same file, so 7.0 and 7.01 cannot be told apart.

## Found in the originals, and kept

- `DHSTR.PAS`: `FindCaseMap` has `or $FF` where `and $FF` was surely meant. It always leaves early, so DOS's table of
  national capitals is never used.
- `INFIBOUT.C`: `count` is an unsigned char and starts again at 0 after 255 ads.
- `INFIBIN.C`, `INFIBOUT.C`: nothing calls `show_usage()`, the dBase routines are empty, and `INFIBIN` never sets
  `next_in_sequence`.
- `NTHTWARP.PAS`: reads 91-byte records into 87-byte buffers; sets `Enforced` and never uses it.
- `TXTWIN.C`: `save_screen()` lets slots up to 9 through, but there is room for 6.

## Not done

- None of the six was run. Identity with the released file is the only test.
- Nothing was committed or pushed, and no archive was changed.
