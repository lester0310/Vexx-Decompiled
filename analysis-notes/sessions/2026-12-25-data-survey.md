# Open data of main.dol: what it is and who owns it (2026-12-25, research only)

Research by a subagent for step 5b of [`2026-12-25-naming-phase.md`](2026-12-25-naming-phase.md). Step 5b itself has not started and needs the owner's go-ahead.
The picture of the debug font was checked by the coordinating session (drawn, it shows letters); the rest is the subagent's own result.

Files, only on the owner's computer in `analysis-notes/runs/data-survey-2026-12-25/` (git-ignored; the scripts make them again): `data_map.tsv` (6,745 rows), `holdout.txt` (accuracy test), `totals.txt` (all totals), scripts (`db.py`, `names.py`, `build.py`, `own.py`, `holdout.py`, `batches.py`).
Nothing was built or linked. "Measured" = counted from the files; "guess" is marked.

## Totals (measured)

593,284 bytes in the open ranges (.data 279,316, .rodata 123,724, .bss 188,220, small sections 2,024). 581,456 are in symbols, the rest is padding.
The kinds were sorted by a script (pointers from relocations, floats from the instruction that loads them); "other" was only read for the larger blocks.

| Kind | Symbols | Bytes |
|---|---:|---:|
| bss (starts at zero) | 559 | 188,928 |
| method table | 428 | 176,880 |
| other (65,536 = the font) | 118 | 95,043 |
| text | 2,205 | 57,052 |
| pointer table (mode tables, property lists) | 462 | 35,024 |
| mixed: header text and numbers in one oversized symbol | 82 | 13,204 |
| float | 2,583 | 11,912 |
| zero | 282 | 3,205 |
| double | 26 | 208 |

No open jump tables were found.

| Owner confidence | Symbols | Bytes |
|---|---:|---:|
| high | 4,741 | 363,164 |
| medium | 570 | 141,332 (129,592 are method tables) |
| low | 1,434 | 76,960 |

Low is mostly strings that only a table points to, and tables read by a function that stands later in the code (player, creatures, particle formulas).
For low rows the reason column gives the two files between which the owner lies.

PS2 names suggested: 690 symbols (395 high, 246 medium, 49 low). 341 of the 428 method tables have a class name (316 high, 21 medium, 4 low).

## How the owner is found

1. **Data follows the code order.** The 479 .rodata, 38 .data and 71 .bss ranges that units already own have 0 inversions against the order of their code.
2. The files that read a symbol are the candidates; the longest chain in link order picks one. Readers outside that order are mostly shared inline copies.
3. A symbol without a usable reader takes the file of its neighbours when both sides agree, otherwise a rule (first caller, table that points to it, "OS HALTED" text that starts a file).

## Test: owned ranges hidden, owner predicted

| Section | Right (symbols) | Right (bytes) |
|---|---:|---:|
| .rodata | 6,345 of 6,393 (99.2%) | 98.8% |
| .data | 175 of 176 (99.4%) | 98.7% |
| .bss | 267 of 283 (94.3%) | 99.9% |
| .sbss / .sdata / .sdata2 | 103/103, 32/32, 65/65 | 100% |

Hiding all ranges or 10% at a time gives the same result. By rule in .rodata: one reading file 99.7%, same file on both sides 98.0% (95.6% when the reader is out of order),
file start text 92-100%, "between two files" 64% (9 of 14) and 90% (9 of 10), string that goes with a table 1 of 3.

Limits of this test:
- The ranges that units own are the easy ones; the open data has far more low rows (21% of symbols). Do not read 99% as the accuracy for the open data.
- I adjusted the rules after seeing misses in the same test (rodata 98.8% before, 99.2% after), so it is slightly optimistic.
- No unit owns a method table yet. The owner of the 428 tables is **not tested**.
- "Owner" is a file of today's split. Several of them can be pieces of one original file.

Names: two routes for method tables (same methods as the PS2 table; class of the constructor) agree in 209 of 210 cases, but share part of their evidence.
For other data, all 24 values that could be compared are equal in both builds. Many medium names rest on one reading function and an equal size.

## The large blocks (method tables left out)

| Address | Bytes | What | Read by | Keep out of the repository? |
|---|---:|---|---|---|
| 0x8028B4E0 | 65,536 | **Picture of the debug font**, 256 x 256, one byte per pixel (only values 0 and 1). Decoded as 8x4 tiles it shows letters. The PS2 build has its own, different `FontPixel` | `GC_Font` (already named `s_FontPixels` there) | yes, artwork |
| 0x8029B500 | 5,408 | Glyph table of that font; header 4, 19, 256, 256 | `GC_Font` (`s_FontData`) | yes, with the font |
| 0x8029E6A0 | 7,968 | DSP program of Nintendo's AX library (handed over as program address) | `sdk_ax_output` | yes, Nintendo's binary code |
| 0x8029CC60 | 6,720 | AX compressor table, 3,360 numbers | `sdk_ax_command` | ask the owner; Nintendo's table |
| 0x80277FAC | 7,104 | Mode table of the player: names and functions; `m_ModeTable__13CPlayerObject` | `ModeTable__13CPlayerObjectCFv` | no, code needs it |
| 0x802A2E94 | 2,836 | Looks like the character tables of the OS font code (guess). Nothing reads it | nobody | ask; Nintendo |
| 0x8027EFD8 | 2,360 | 295 pairs of formula name and function | `particle_formula` | no |
| 0x8027B5E0 | 2,264 | Property list of the player | `ParseProperty__13CPlayerObject...` | no |
| 0x802A3A28 | 2,176 | Reset function record, then messages of the OS thread code: symbol too large | `sdk_os_memory` | no |
| 0x802A2170 | 1,408 | Messages of `OSCheckAlarmQueue`; nothing reads them | nobody | no |
| 0x80271E58 | 1,168 | Standard CRC-32 table (1,024 bytes), then header text | `x_crc32` | no, can be computed |
| 0x80283B54 | 1,056 | Property list of `CCreature` | two enemy files | no |
| 0x802806A0 | 1,032 | One float, then only repeated header text: symbol too large | `fn_801aa3b4` | no |
| 0x802A74A8 | 1,032 | Free lists of `malloc` | `crt_malloc` | no |

.bss needs only a size and a type: DVD read buffer 65,573 (0x802D649B), two audio stream buffers of 32 KB (0x8030B720, 0x80313740), actor lists 12,000 and 4,000,
mixer channels 6,144, debugger state 5,848, player state table 3,884, THP audio 1,280, camera memory 1,340, text buffers 1,008 and 1,004, resource cache 1,032.
**Unknown:** 0x80301140 (4,088 bytes, nothing reads it) and 0x802D34C0 (4,096 bytes; `__start` only uses its address as the start of .bss).

So about 80,000 bytes (font, glyph table, DSP program) should stay out, up to about 89,000 with the two tables to ask about.

## What a script could move

- **.rodata:** 1,080 files have open constants. In 893 files (2,684 symbols, 38,339 bytes) everything is text, numbers or zeros without a low row.
  The safest group: 797 files, 2,194 symbols, 22,526 bytes: high confidence, read by the owner alone, nothing unread.
- **.bss and .sbss:** 125 file entries, 502 symbols, about 173,400 bytes without a low row; only size and type.
- **.data without method tables:** 90 files, 91,939 bytes, but 85,632 of that are the font and the AX blocks.
- **Method tables:** 176,880 bytes, not a script job: the compiler makes them from the classes of step 5a.
- "Movable" means the owner and the kind are clear. That the file still matches with a literal in place of `extern const` is not tested and must be checked per file.

## Link-order problems to expect

1. **Method tables are not next to their file's data.** All 428 lie in one block after the data of all files (0x802A8190-0x802D3470); 401 of the 429 symbols there follow the code order again.
   This looks like shared (linkonce) data. A unit that owns its code and also its table there would probably give the cyclic link order of `AGENTS.md` (inferred, not tried).
   **Solve this with one class before the rest of step 5a**, for example with separate units that own only tables, or by letting `symfix.py` point to the retail table.
2. **Shared inline copies:** 307 .rodata symbols (29,813 bytes) are read only by files other than the predicted owner. They need a name, or a `"rodata"` entry.
3. **Unread constants:** 1,599 .rodata symbols (32,405 bytes) are read by no code directly; many are strings of tables, others header text. They must be written out in the right order.
4. **One run per file:** in 15 files (goobeast, Yabu, `fn_80160...`) today's split would give more than one .rodata run. Join or split them first.
5. **Oversized symbols:** at least the 82 mixed ones must be cut in `symbols.txt` first.
6. 507 rows belong to the 8 units that are not complete; leave them for later.

## Recommended order

1. .bss and .sbss with high confidence: most bytes for the least risk.
2. The 797 safe .rodata files, 20 to 50 per batch, SHA-1 after each batch. Start with 20 to learn how often a literal changes the code.
3. Cut the mixed symbols; then the other 96 simple .rodata files.
4. Trial with one method table, then all tables together with step 5a.
5. Mode tables and property lists with their strings, one class at a time (creatures, bosses, player last).
6. Record the font, the glyph table and the DSP program in the plan as blocks to read from the player's copy; ask the owner about the two Nintendo tables.
7. Low rows, by reading.

## Decisions that are open (owner)

- 0x8029CC60 (6,720 bytes, AX compressor table) and 0x802A2E94 (2,836 bytes, probably OS font tables): in the source or read from the player's copy?
