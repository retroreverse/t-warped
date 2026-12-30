# T-Warped 2.01h (DOS) / t-warped-dos: HANDOFF (2026-12-23)

**Status: `NTHTWARP.DLL` is byte-identical.** `out/NTHTWARP.DLL` is TLINK's own output, 30,869 bytes, `cmp -s` exit 0.
No post-link step. SHA-256, built and released:
`1545208d725805ecacd721e8672a5c137518407792530699d7f01d821243c8d2`.

    python3 build.py        # deletes obj/, ref/ and out/, rebuilds everything, compares; exit 0 = identical
    python3 compare.py      # whole file against a fresh extraction, then segment by segment

| segment | bytes (original/built) | differing bytes | relocations | differing |
|---|---|---|---|---|
| header and NE tables | 512 | 0 | | |
| 1 code (Phar Lap start-up) | 424/424 | 0 | 12/12 | 0 |
| 2 code (T-Warped) | 16,065/16,065 | 0 | 652/652 | 0 |
| 3 data (T-Warped) | 5,897/5,897 | 0 | 42/42 | 0 |
| 4 data (start-up) | 149/149 | 0 | 0/0 | 0 |
| 5 stack | 0/0 | 0 | 0/0 | 0 |

Archive (only read): `2 Modules/Games/T-Warped/T-Warped 2.01h DOS.zip`, DLL dated 1996-12-10. Original vendor, Nth Degree
Software; no Elwynor text in either archive.

## Not rebuilt

- **`NTHTWARP.EXE` of 2.01h** (7,472 bytes, the external half of the cleanup). It has the Turbo Pascal run-time error
  text, so it is a Pascal program and not a target for C source. It would be a separate job.
- **The 1995-12-18 archive.** It is the older release and has another source: its DLL has 4,811 bytes of module code in
  17 functions (2.01h: 16,065 bytes, 55 functions). Of its 16 functions longer than 12 instructions none has the same
  code as one in 2.01h. 32 of its 39 longer strings are still there, so 2.01h grew out of it, but one source cannot make both.

## Files

- `SRC/NTHTWARP.C`, `SRC/TWARPED.H`, `SRC/NTHTWARP.DEF`: the module, in C, no inline assembly, no byte arrays. UTF-8 here;
  `prepare.py` converts to code page 437 for the compiler.
- `SRC/LICENSE.H`: the activation check, included by `NTHTWARP.C`. **Do not publish or commit it.** The same goes for
  `out/`, `ref/` and `obj/` (vendor files, and a copy of it).
- `prepare.py` (staging, options), `dos.py` (DOSBox runner), `ne.py` (NE reader).
- `tools/fold.py START END` lists the original, `tools/fdiff.py [N]` compares function by function; neither shows the
  activation check. `tools/nedis.py` is the plain disassembler: do not run it over segment 2, 01AA-02D5.
- `NTHTWARP.H` (message numbers) is made in the build by `BBSMSX` from the release's `NTHTWARP.MSG`.

## Toolchain

All vendor tools, run in DOSBox Staging from the read-only kit `research/point-patches-fromtag/work/td/build/drive`;
`build.py` checks the hashes.

| | |
|---|---|
| Compiler | Borland C++ 3.1 `BCC.EXE` (`87c6dfbad817`), options of the SDK's `MAKDLL.CFG` (`prepare.py`, `CFG`) |
| Linker | TLINK 5.1 (`ab8b8b96c1bd`), `/Twd /s /n` |
| Start-up object | Phar Lap 286 `C0PHDLL.OBJ` (`6a22aed8ab93`) |
| Libraries | Phar Lap `PHAPI.LIB` (`9a3858381611`); Major BBS 6.2 `GALIMP.LIB` (`f2dbdf67b221`), `GSBLIMP.LIB` (`b2d1d7eba42b`) |

## What is certain and what is not

The match proves code and data, not names, comments or layout.

- Some spellings only follow the compiler: `register int first` in `rewarp_sectors()`, the assignment inside the `if` in
  `draw_bar()`, and the order of the global variables (the compiler places those without a value in reverse order).
- Nothing reads the `unused_...` variables, and nothing calls the `unused_...` functions, `load_settings_file()`,
  `change_warp()`, `remove_letter()` and `restore_stardock()`. How the unused space was divided is not known.
- Field names of the TradeWars records in `TWARPED.H` are guesses from how T-Warped uses them, above all the
  small ones in `struct planet` and `struct ferrenghi`.

## Found in the original, and kept (marked "Original:" in the source)

- The rewarp option swaps nothing: `rewarp_sectors()` writes a report and then deletes it.
- `nightly_cleanup()` records 0 fighters for every sector, so ports and StarDock can land on fighters.
- `check_settings()` returns 1 for wrong settings too, so the user leaves the panel and nothing is saved.
- `move_class0_ports()` stores a variable that was never set (overwritten right after).
- `move_ferrenghi()` changes a ship's `mood` after the record has been written.
- `redraw_panel()` leaves out the last four settings.
- `deploy_aliens()` closes a file that is closed already, and counts a deployment twice.

Not done: the DLL was not run on a BBS. Nothing outside this directory was changed, apart from scratch files. Nothing committed.
