# raymanM-pc-decomp

A decompilation of the PC version of **Rayman M** (released as *Rayman Arena* in North America;
`RaymanM.exe`, MD5 `1798d6f2b4deb04894622f735b9c12b0`). The goal is C source that rebuilds a
**byte-identical** `RaymanM.exe` with the original toolchain (Visual C++ 6.0 SP5 + Processor Pack,
LINK 6.00.8447, `-O2 -Gy`).

## Status

**`RaymanM.exe`**: 7360 game functions (1,282,496 bytes; C++ unwind funclets, import thunks and the statically linked D3DX8 and IJG JPEG libraries excluded). **6319 are byte-exact** (68.78% of the code) and 1 more are written but not yet exact.

| Module | Written | Byte-exact | Exact bytes |
|---|---:|---:|---:|
| NET | 1872 | 1872 | 201,672 |
| SND | 1171 | 1171 | 130,044 |
| AI | 957 | 957 | 196,564 |
| GAM | 835 | 834 | 84,860 |
| GLI | 308 | 308 | 40,987 |
| ORB | 189 | 189 | 14,594 |
| IPT | 175 | 175 | 16,835 |
| AGO | 128 | 128 | 54,559 |
| MEC | 95 | 95 | 33,874 |
| INO | 62 | 62 | 12,421 |
| GEO | 51 | 51 | 9,905 |
| COL | 49 | 49 | 12,009 |
| HIE | 46 | 46 | 9,037 |
| FIL | 42 | 42 | 4,871 |
| SCT | 40 | 40 | 4,496 |
| INT | 30 | 30 | 15,732 |
| Mat | 28 | 28 | 11,474 |
| PLD | 25 | 25 | 5,125 |
| HMU | 24 | 24 | 1,624 |
| VID | 21 | 21 | 3,153 |
| SAI | 20 | 20 | 1,112 |
| TMR | 17 | 17 | 3,149 |
| GMT | 16 | 16 | 322 |
| IPO | 16 | 16 | 2,301 |
| MMG | 16 | 16 | 1,441 |
| VIG | 16 | 16 | 1,992 |
| TXT | 15 | 15 | 1,010 |
| ISI | 11 | 11 | 858 |
| MOR | 10 | 10 | 932 |
| ERM | 8 | 8 | 818 |
| SHW | 6 | 6 | 2,536 |
| SPO | 6 | 6 | 725 |
| RND | 5 | 5 | 351 |
| MTH | 4 | 4 | 353 |
| MNC | 3 | 3 | 133 |
| GliGlou | 2 | 2 | 31 |
| PIC | 1 | 1 | 259 |

_Generated on 2026-12-25._

Progress is also published as an objdiff report (`docs/progress/report.json`) for
[recomp.fyi](https://recomp.fyi).

## How it works

- Rayman M runs on the same engine as Rayman 2 (Ubisoft's CPA / OpenSpace), one generation later.
  The [Rayman 2 decompilation](https://github.com/Torisutan/rayman2-pc-decomp) gives a byte-exact C
  body for almost every Rayman 2 function; the working tree's tooling finds each Rayman M function's
  Rayman 2 sibling (by recompiling Rayman 2's C with Rayman M's compiler and comparing bytes, then by
  instruction-shape similarity, call-graph and link-order evidence).
- Every function is compiled with the retail compiler and compared byte for byte with the same
  function in your `RaymanM.exe`, with relocated operands (calls, globals) masked.
  *Byte-exact* means identical instruction bytes. `docs/ledger.json` lists every placed function.
- The source follows the engine's module layout and names (AI, GAM, GLI, IPT, MTH, SND, ...).
- Nothing from the game is stored here: the tools read your own copy of the executable.

## Building and checking

See [BUILDING.md](BUILDING.md). In short: put your own `RaymanM.exe` in `retail/PC/`, point
`local.json` at a Visual C++ 6.0 SP5 + Processor Pack install, then

```
python tools/check.py                       # re-measure every function in docs/ledger.json
python tools/match.py SYM --addr 0x00401234 --src src/MOD/File.c
```

This repository is generated from the working tree by an export (comments stripped, one
`/* 0xADDRESS */` per function); progress lands here with each sync.
