# T-Warped (`NTHTWARP.DLL`)

Unified MajorBBS / Worldgroup source repository (DOS + NT + support utilities).

## Status Summary

| Field | Value |
|---|---|
| **Module / Game** | T-Warped |
| **DLL / Binary ID(s)** | `NTHTWARP.DLL` |
| **Version(s)** | 2.01h |
| **DOS Platform** | Yes (BC++ 3.1 NE16) |
| **NT Platform** | No |
| **DOS Byte-Exact** | Whole-DLL Exact |
| **NT Byte-Exact** | N/A |
| **Humanization** | Full (terse comments) |
| **Source Unification** | Single-platform clean repository |
| **Support Utilities** | 1 attached utility pack(s) |

## Build & Verification

```bash
python3 build.py                 # build & verify all targets (DOS, NT, utils)
python3 build.py --target dos    # DOS only (or BUILD_TARGET=dos)
python3 build.py --target nt     # NT only  (or BUILD_TARGET=nt)
python3 build.py --target utils  # support utilities only
```

Original per-target handoff and recovery notes are preserved in `dos/`, `nt/`, `utils/`, or `docs/`.

## Known Original Bugs & DOS/NT Divergences (For Future Light-Patch Pass)

> Kept verbatim in this repository to preserve byte-exactness (`cmp -s` exit 0). Planned for cleanup in a future light-patch branch.

- **Documented match-only forms, quirks & divergences (from original handoff/recovery docs):**
  - *Not rebuilt:*
    - Nothing reads the `unused_...` variables, and nothing calls the `unused_...` functions, `load_settings_file()`,
    - Field names of the TradeWars records in `TWARPED.H` are guesses from how T-Warped uses them, above all the


## Release Notes (Patched / Dual-Platform)

See [`RELEASE_NOTES.md`](./RELEASE_NOTES.md) for the full sysop changelog, bug fixes, and DOS/NT design choices.
- **New Worldgroup 3.x NT Port:** Added Worldgroup 3.x NT build (`NTHTWARP.DLL`, 32,768 B) with `NTHTWARP.H` and `wg3_compat.c`.
