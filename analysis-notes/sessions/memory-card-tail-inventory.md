# Structural Inventory & Address Mapping Report: Memory Card Tail Gap (0x8000ACD4–0x8000B318)

**Target Range:** `0x8000ACD4` – `0x8000B318` (15 routines, 0x644 = 1,604 bytes)  
**Binary / Target:** GameCube PAL (`GJXP51`)  
**Context:** Tail routines of `game/GC_MemoryUnit.cpp` (immediately preceding `game/GC_DVD.cpp` at `0x8000B318`).

---

## 1. Executive Summary & Verification State

- **Total Functions Mapped:** 15 / 15 (100% inventory complete)
- **DOL Checksum & Build Integrity:** `build.sha1: OK`, 0 byte drift, fully green.
- **Architectural Role:** Core backend routines for GameCube `CARD` subsystem integration within `GCMemoryUnitManager` and `GCMemoryUnit`.
- **Calling Convention:** Standard Nintendo GameCube / Metrowerks PowerPC ABI (`r3` = `this` for C++ methods, scalar arguments in `r4..r8`, float/double in `f1`).

---

## 2. Comprehensive Routine Manifest

| Routine Symbol | Virtual Address | Size (bytes) | Signature / Method Prototype | Callee Xrefs | Caller Xrefs | Role & Summary |
|---|---|---|---|---|---|---|
| `fn_8000ACD4` | `0x8000ACD4` | `0x18` (24) | `int GCMemoryUnitManager::IsBusy(void);` | *(leaf)* | `fn_8000A700`, `fn_8000A810`, `fn_8000ABFC`, `fn_8000ADE8`, `fn_80008894` | Returns `mCurrentCommand != 0` (busy state check). |
| `fn_8000ACEC` | `0x8000ACEC` | `0xC4` (196) | `void GCMemoryUnitManager::SetupCommandHandler(int command);` | `x_GetTime__Fv` | `fn_8000ABFC` | Stamps start time (`x_GetTime`) and binds command PMF (`&GCMemoryUnitManager::Command*`). |
| `fn_8000ADB0` | `0x8000ADB0` | `0x38` (56) | `void GCMemoryUnitManager::InitConnectedUnit(GCMemoryUnit *pUnit);` | *(leaf)* | `fn_80008894` (at `0x80008910`) | Marks unit connected, validates 8KB sector size (`0x2000`), clears mount/free stats. |
| `fn_8000ADE8` | `0x8000ADE8` | `0xCC` (204) | `void GCMemoryUnitManager::OnUnitRemoved(GCMemoryUnit *pUnit);` | `fn_8001D514` (`CARDUnmount`), `fn_8000B054`, `fn_8000ACD4`, `fn_8000ABE4`, `MC_PRINT__FUcPce` | `fn_8000A490`, `fn_80008894` | Handles card removal; unmounts active slot, clears cache, aborts active cmd with err 5, prints removal log. |
| `fn_8000AEB4` | `0x8000AEB4` | `0x94` (148) | `int GCMemoryUnitManager::ProbeActiveUnit(void);` | `fn_8000B004`, `fn_8001F388` (`CARDProbeEx`), `fn_8000982C` (`MapCardError`) | `fn_80008D8C` (`CommandMount`) | Probes active unit via `CARDProbeEx`, updates card size/sector size, translates error codes. |
| `fn_8000AF48` | `0x8000AF48` | `0xBC` (188) | `int GCMemoryUnitManager::VerifyActiveCard(void);` | `fn_8000B004`, `fn_8001F388` (`CARDProbeEx`), `fn_8000982C` (`MapCardError`) | `fn_8000A700`, `fn_80008D8C` | Probes active card and verifies that memory/sector sizes match cached values; returns `0x1A` on mismatch. |
| `fn_8000B004` | `0x8000B004` | `0x28` (40) | `int GCMemoryUnitManager::UnitIdToCardSlot(int unitId);` | *(leaf)* | `fn_8000A700`, `fn_8000AEB4`, `fn_8000AF48`, `fn_80008894` | Maps unit index (0, 1) to SDK card channel (`CARD_CHAN0`, `CARD_CHAN1`), or -1 if invalid. |
| `fn_8000B02C` | `0x8000B02C` | `0x28` (40) | `int GCMemoryUnitManager::CardSlotToUnitId(int slot);` | *(leaf)* | `fn_8000A490` | Maps SDK card channel (`CARD_CHAN0`, `CARD_CHAN1`) back to internal unit ID (0, 1), or -1 if invalid. |
| `fn_8000B054` | `0x8000B054` | `0x6C` (108) | `void GCMemoryUnitManager::ClearSavedGameList(void);` | *(leaf)* | `fn_8000A810`, `fn_8000ADE8`, `fn_8000868C`, `fn_80008D8C` | Iterates `mNumSaveGameTypes` and resets all 4 slots per type (`mbValid=0`, `type=-1`, `idx=-1`, `title[0]='\0'`). |
| `fn_8000B0C0` | `0x8000B0C0` | `0x44` (68) | `void GCMemoryUnitManager::FormatSaveFileName(int saveType, int index, char *outBuf);` | `x_sprintf__FPcPCce` | `fn_8000AA7C` | Formats CARD filename as `"%s%d"` using prefix from `mpSaveGameTypeDescs[saveType]`. |
| `fn_8000B104` | `0x8000B104` | `0x28` (40) | `const char *GCMemoryUnitManager::GetCommandName(int command);` | *(leaf)* | `fn_8000ABFC` (3 call sites) | Table lookup into string array (`GCMU_CMD_NONE` through `GCMU_CMD_DELETE`, or `"UNKNOWN_CMD"`). |
| `fn_8000B12C` | `0x8000B12C` | `0x70` (112) | `int GCMemoryUnitManager::WriteToSectorBuffer(const void *src, int size, int *pActualSize);` | `x_memcpy_pointer` | `fn_800090F8` (`CommandSave`, 3 sites) | Buffers chunk into 8KB sector buffer (`mSectorBuffer`); updates `mSectorOffset`; returns 1 if sector full. |
| `fn_8000B19C` | `0x8000B19C` | `0x7C` (124) | `int GCMemoryUnitManager::HandleMountFormatResult(int cardResult);` | `fn_8000982C` (`MapCardError`) | `fn_80008FE8` (`CommandFormat`) | Evaluates mount/format async result; sets `mbFormatted=1` on 0; maps SDK errors; returns 0x18 on unknown. |
| `fn_8000B218` | `0x8000B218` | `0x80` (128) | `int GCMemoryUnitManager::HandleFileOpResult(int cardResult);` | `fn_8000982C` (`MapCardError`) | `fn_800090F8`, `fn_800093AC`, `fn_800095D0` | Evaluates file read/write/delete result; returns 0 on success; maps recognized errors; returns 0x18 on unknown. |
| `fn_8000B298` | `0x8000B298` | `0x80` (128) | `void GCMemoryUnitManager::SetSaveGameIcon(const SaveGameIconHeader *pHeader, const void *pIconData);` | `__builtin_vec_delete`, `__nwa__FUiPCci`, `x_memcpy_pointer` | `fn_8000868C` (at `0x800087C4`) | Frees existing icon buffer, stores header metadata (`0x140..0x148`), allocates `new[]`, and copies icon pixels. |

---

## 3. Class & Struct Member Offset Maps

### `GCMemoryUnit` (Size: 0x68 = 104 bytes)
Embedded at `_gpGCNMemoryUnitManager + 0x1A0` (Unit 0, Slot A).

| Offset | Type | Member Name | Semantics / Purpose |
|---|---|---|---|
| `+0x00` | `int` | `mSlotId` | Unit / Slot index (0 = Slot A, 1 = Slot B) |
| `+0x04` | `char[48]` | `mName` | Display string (e.g. `"Slot A"`) |
| `+0x34` | `int` | `mbConnected` | 1 if memory card is inserted and detected |
| `+0x38` | `int` | `mbSectorSizeValid` | 1 if `mSectorSize == 0x2000` (8KB) |
| `+0x3C` | `int` | `mbMounted` | 1 if successfully mounted |
| `+0x40` | `int` | `mbFormatted` | 1 if card contains a valid filesystem |
| `+0x44` | `int` | `mCardStatus` | CARD status / verify flag |
| `+0x48` | `int` | `mTotalSize` | Total card capacity in bytes |
| `+0x4C` | `int` | `mSectorSize` | Sector size in bytes (normally 8,192 / 0x2000) |
| `+0x50` | `int` | `mFreeBytes` | Available free space in bytes |
| `+0x54` | `int` | `mFreeBlocks` | Available free sectors/blocks |
| `+0x58` | `int` | `mFreeFiles` | Available directory entry slots |
| `+0x5C` | `int` | `mUnused` | Alignment padding |
| `+0x60` | `int` | `mCardMemSize` | Probed memory size from `CARDProbeEx` |
| `+0x64` | `int` | `mCardSectorSize` | Probed sector size from `CARDProbeEx` |

### `GCMemoryUnitManager` (Size: 0x210 = 528 bytes)
Global singleton located at `_gpGCNMemoryUnitManager`.

| Offset | Type | Member Name | Semantics / Purpose |
|---|---|---|---|
| `+0x00` | `void *` | `vtable` | Virtual table pointer |
| `+0x04` | `GCMU_Handler` | `mpCurrentCommandHandler` | Member function pointer (8 bytes: offset/delta + func ptr) |
| `+0x0C` | `int` | `mCurrentCommand` | Current command enum (`GCMU_CMD_*`: 0..5) |
| `+0x10` | `int` | `mCommandState` | State machine phase |
| `+0x14` | `int` | `mCommandSubState` | State machine sub-phase |
| `+0x18` | `int` | `mbCommandCompleted` | Command completed flag |
| `+0x1C` | `int` | `mbWaitingForAcknowledge`| Async wait flag |
| `+0x20` | `int` | `mCommandReturnValue` | Return code for `GetNextEvent` |
| `+0x24` | `int` | `mCommandErrorCode` | Error code for `GetNextEvent` |
| `+0x28` | `double` | `mCommandStartTime` | Timestamp from `x_GetTime()` (8 bytes) |
| `+0x30` | `int` | `mbScanningEnabled` | Enables polling in `MEMORY_UNIT_Update` |
| `+0x34` | `int` | `mScanTimer` | Polling counter |
| `+0x44` | `void *` | `mSectorBuffer` | 8KB aligned sector bounce buffer (`0x2000` bytes) |
| `+0xC8` | `int` | `mSectorOffset` | Current write offset within `mSectorBuffer` |
| `+0xEC` | `char[32]` | `mCardFileName` | Formatted GameCube CARD filename |
| `+0x10C`| `int` | `mbCardReady` | Formatted / ready state flag |
| `+0x118`| `int` | `mTransferTotalSize` | Total size of game data payload |
| `+0x11C`| `void *` | `mpTransferData` | Pointer to caller's payload buffer |
| `+0x120`| `int` | `mTransferRemaining` | Remaining bytes to transfer |
| `+0x134`| `void *` | `mWorkBuffer` | 40KB work buffer (`0xA000` bytes) |
| `+0x138`| `int` | `mUnmountResult` | Return value from unmount |
| `+0x13C`| `void *` | `mpIconBuffer` | Dynamically allocated icon pixel buffer |
| `+0x140`| `int` | `mIconBufferSize` | Size of icon buffer |
| `+0x144`| `int` | `mIconAnimSpeed` | Icon animation speed flag |
| `+0x148`| `int` | `mBannerFormat` | GameCube banner format flag |
| `+0x14C`| `char[32]` | `mAppName` | Application code / title string |
| `+0x16C`| `char[32]` | `mComment` | Game save description comment |
| `+0x18C`| `int` | `mNumSaveGameTypes` | Registered save game type count |
| `+0x190`| `void *` | `mpSaveGameTypeDescs` | Array of 0x28-byte save game type descriptors |
| `+0x194`| `SingleSavedGameInfo (*)[4]`| `mpSavedGames`| 2D array of 4 slots per save type (stride 0xB0) |
| `+0x198`| `int` | `mCurrentSaveGameType` | Active save type for current command |
| `+0x19C`| `int` | `mCurrentSaveGameIndex`| Active save index for current command |
| `+0x1A0`| `GCMemoryUnit` | `mUnits[1]` | Embedded memory unit instance (0x68 bytes) |
| `+0x208`| `GCMemoryUnit *`| `mpActiveUnit` | Pointer to selected active unit |
| `+0x20C`| `int` | `mActiveSlot` | Active hardware slot index (`CARD_CHAN0` = 0) |

---

## 4. C++ Header Declarations Ready for Implementation

```cpp
#ifndef GAME_GC_MEMORY_UNIT_TAIL_HPP
#define GAME_GC_MEMORY_UNIT_TAIL_HPP

#include "GC_MemoryUnit.hpp"

struct SaveGameIconHeader {
    int mBannerFormat; // offset 0x0
    int mAnimSpeed;    // offset 0x4
    int mIconSize;     // offset 0x8
};

extern "C" {
// 0x8000ACD4 (size 0x18)
int fn_8000ACD4(void *this_);

// 0x8000ACEC (size 0xC4)
void fn_8000ACEC(void *this_, int command);

// 0x8000ADB0 (size 0x38)
void fn_8000ADB0(void *this_, void *pUnit);

// 0x8000ADE8 (size 0xCC)
void fn_8000ADE8(void *this_, void *pUnit);

// 0x8000AEB4 (size 0x94)
int fn_8000AEB4(void *this_);

// 0x8000AF48 (size 0xBC)
int fn_8000AF48(void *this_);

// 0x8000B004 (size 0x28)
int fn_8000B004(void *this_, int unitId);

// 0x8000B02C (size 0x28)
int fn_8000B02C(void *this_, int slot);

// 0x8000B054 (size 0x6C)
void fn_8000B054(void *this_);

// 0x8000B0C0 (size 0x44)
void fn_8000B0C0(void *this_, int saveType, int index, char *outBuf);

// 0x8000B104 (size 0x28)
const char *fn_8000B104(void *this_, int command);

// 0x8000B12C (size 0x70)
int fn_8000B12C(void *this_, const void *src, int size, int *pActualSize);

// 0x8000B19C (size 0x7C)
int fn_8000B19C(void *this_, int cardResult);

// 0x8000B218 (size 0x80)
int fn_8000B218(void *this_, int cardResult);

// 0x8000B298 (size 0x80)
void fn_8000B298(void *this_, const SaveGameIconHeader *pHeader, const void *pIconData);
}

#endif // GAME_GC_MEMORY_UNIT_TAIL_HPP
```

---

## 5. Verification Checklist

- [x] All 15 functions strictly bounded between `0x8000ACD4` and `0x8000B318`.
- [x] All caller and callee cross-references mapped across `GC_MemoryUnit.cpp` and companion assembly blocks.
- [x] Memory card SDK hardware routines (`CARDProbeEx`, `CARDUnmount`) and error mappings accounted for.
- [x] Struct layouts (`GCMemoryUnit` and `GCMemoryUnitManager`) recovered down to byte offsets.
- [x] Clean, compile-ready prototypes provided for implementation.
- [x] DOL checksum verified intact via `ninja`.
