#include "GC_MemoryUnit.hpp"

extern "C" {
extern void *__nw__FUi(unsigned int);
extern void *fn_80008508(void *, char *);
extern int fn_8000868C(void *, char *);
extern void fn_80008894(void *);

extern void __builtin_vec_delete(void *);
extern void __builtin_delete(void *);
extern void __dt__8CPosTypeFv(void *);
extern void MC_PRINT__FUcPce(const char *fmt, ...);
extern void *x_memset__FPvii(void *, int, int);
extern void x_strncpy__FPcPCcUi(char *, const char *, unsigned int);
extern int fn_8000B02C(void *, int);
extern void fn_8000ADE8(void *, void *);
extern int fn_8001D514(int);
extern void fn_8000B054(void *);
extern int fn_8000AF48(void *);
extern void fn_8000B0C0(void *, int, int, void *);
extern const char *fn_8000B104(void *, int);
extern int fn_8000ACD4(void *);
extern void fn_8000ACEC(void *, int);

extern const char lbl_80258270[];
extern const char lbl_8025827C[];
extern const char lbl_8025829C[];
extern const char lbl_802582B8[];
}

// 0x80009F5C
int fn_80009F5C(char *appName)
{
    void **p = &_gpGCNMemoryUnitManager;
    void *mem = __nw__FUi(0x210);
    *p = fn_80008508(mem, appName);
    if (*p) {
        return 1;
    } else {
        return 0;
    }
}

// 0x80009FAC
int fn_80009FAC(char *filename)
{
    if (fn_8000868C(_gpGCNMemoryUnitManager, filename)) {
        return 1;
    } else {
        return 0;
    }
}

// 0x80009FE8
void MEMORY_UNIT_Destroy__Fv(void)
{
    if (_gpGCNMemoryUnitManager) {
        fn_8000A4D8(_gpGCNMemoryUnitManager, 3);
        _gpGCNMemoryUnitManager = 0;
    }
}

// 0x8000A02C
void MEMORY_UNIT_Update__Fv(void)
{
    if (_gpGCNMemoryUnitManager && *reinterpret_cast<int *>(static_cast<char *>(_gpGCNMemoryUnitManager) + 0x30)) {
        fn_80008894(_gpGCNMemoryUnitManager);
    }
}

// 0x8000A068
void MEMORY_UNIT_EnableScanning__Fv(void)
{
    *reinterpret_cast<int *>(static_cast<char *>(_gpGCNMemoryUnitManager) + 0x30) = 1;
}

// 0x8000A07C
int MEMORY_UNIT_IsConnected__Fi(int unitId)
{
    if (unitId == -1) {
        return fn_8000A614(_gpGCNMemoryUnitManager);
    } else {
        return fn_8000A604(_gpGCNMemoryUnitManager, unitId);
    }
}

// 0x8000A0C0
int fn_8000A0C0(int unitId)
{
    return fn_8000A62C(_gpGCNMemoryUnitManager, unitId);
}

// 0x8000A0EC
int fn_8000A0EC(int unitId)
{
    return fn_8000A680(_gpGCNMemoryUnitManager, unitId);
}

// 0x8000A118
int MEMORY_UNIT_GetSaveGameUserDataSizeInBytes__Fi(int saveType)
{
    return fn_8000A92C(_gpGCNMemoryUnitManager, saveType);
}

// 0x8000A144
int MEMORY_UNIT_SelectActiveMemoryUnit__FiPUci(int unitId, unsigned char *buf, int size)
{
    return fn_8000A700(_gpGCNMemoryUnitManager, unitId, buf, size);
}

// 0x8000A180
int MEMORY_UNIT_ReleaseActiveMemoryUnit__Fv(void)
{
    return fn_8000A810(_gpGCNMemoryUnitManager);
}

// 0x8000A1A8
int fn_8000A1A8(void)
{
    return fn_8000A6D0(_gpGCNMemoryUnitManager);
}

// 0x8000A1D0
int fn_8000A1D0(void)
{
    return fn_8000A6E8(_gpGCNMemoryUnitManager);
}

// 0x8000A1F8
int MEMORY_UNIT_GetSaveGameList(int saveType, int *pRequiredBlocks, int worstCase)
{
    return fn_8000A8A4(_gpGCNMemoryUnitManager, saveType, pRequiredBlocks, worstCase);
}

// 0x8000A234
int MEMORY_UNIT_Format__Fv(void)
{
    return fn_8000A940(_gpGCNMemoryUnitManager);
}

// 0x8000A25C
int MEMORY_UNIT_SaveGame__FiiPvPci(int type, int offset, void *data, char *browserInfo, int breakOffset)
{
    return fn_8000A974(_gpGCNMemoryUnitManager, type, offset, data, browserInfo);
}

// 0x8000A2A0
int MEMORY_UNIT_LoadGame__FiiPv(int type, int offset, void *data)
{
    return fn_8000AA0C(_gpGCNMemoryUnitManager, type, offset, data);
}

// 0x8000A2DC
int MEMORY_UNIT_DeleteGame__Fii(int type, int offset)
{
    return fn_8000AA7C(_gpGCNMemoryUnitManager, type, offset);
}

// 0x8000A310
int MEMORY_UNIT_GetSaveGameList__FiPiPP19SingleSavedGameInfo(int type, int *pMax, void *pListings)
{
    return fn_8000AADC(_gpGCNMemoryUnitManager, type, pMax, pListings);
}

// 0x8000A34C
int MEMORY_UNIT_GetNextEvent__FP15MemoryUnitEvent(MemoryUnitEvent *pEvent)
{
    if (fn_8000AB44(_gpGCNMemoryUnitManager)) {
        if (fn_8000A614(_gpGCNMemoryUnitManager)) {
            fn_8000AB78(_gpGCNMemoryUnitManager, &pEvent->mReturnValue, &pEvent->mErrorCode);
            if (pEvent->mErrorCode == 0) {
                pEvent->mEventType = 0;
            } else {
                pEvent->mEventType = 1;
            }
        } else {
            fn_8000AB78(_gpGCNMemoryUnitManager, 0, 0);
            pEvent->mEventType = 1;
            pEvent->mReturnValue = 0;
            pEvent->mErrorCode = 5;
        }
        return 1;
    }
    return 0;
}

// 0x8000A3F8
void fn_8000A3F8(char *name)
{
    SetName__13GCNMemoryUnitFPc(_gpGCNMemoryUnitManager, name);
}

struct GCConsoleIconData {
    void *mpIconData;
    int mIconDataSize;
};

// 0x8000A424
void fn_8000A424(void *this_)
{
    GCConsoleIconData *icon = (GCConsoleIconData *)this_;
    if (icon->mpIconData) {
        __builtin_vec_delete(icon->mpIconData);
        icon->mpIconData = 0;
        icon->mIconDataSize = 0;
    }
}

// 0x8000A468
struct GCMemoryUnit_layout {
    char pad[0x34];
    int mbConnected;
    int pad2;
    int mbFormatted;
    int mbMounted;
    int pad3;
    int mTotalSize;
    int mSectorSize;
    int mFreeBytes;
    int mFreeBlocks;
    int mFreeFiles;
};

void fn_8000A468(void *this_)
{
    GCMemoryUnit_layout *p = (GCMemoryUnit_layout *)this_;
    p->mbConnected = 0;
    p->mbFormatted = 0;
    p->mbMounted   = 0;
    p->mTotalSize  = 0;
    p->mSectorSize = 0;
    p->mFreeBytes  = 0;
    p->mFreeBlocks = 0;
    p->mFreeFiles  = 0;
}

// 0x8000A490
void fn_8000A490(int slot, int result)
{
    int unitId = fn_8000B02C(_gpGCNMemoryUnitManager, slot);
    char *unit = (char *)_gpGCNMemoryUnitManager + 0x1a0 + unitId * 0x68;
    fn_8000ADE8(_gpGCNMemoryUnitManager, unit);
}

// 0x8000A4D8
void fn_8000A4D8(void *this_, int flags)
{
    char *self = (char *)this_;
    MC_PRINT__FUcPce(lbl_80258270);
    void *p134 = *(void **)(self + 0x134);
    if (p134) {
        __dt__8CPosTypeFv(p134);
        *(void **)(self + 0x134) = 0;
    }
    void *p190 = *(void **)(self + 0x190);
    if (p190) {
        __builtin_vec_delete(p190);
        *(int *)(self + 0x18c) = (int)(*(void **)(self + 0x190) = 0);
    }
    void *p194 = *(void **)(self + 0x194);
    if (p194) {
        __builtin_vec_delete(p194);
        *(void **)(self + 0x194) = 0;
    }
    fn_8000A424(self + 0x13c);
    void *p44 = *(void **)(self + 0x44);
    if (p44) {
        __dt__8CPosTypeFv(p44);
        *(void **)(self + 0x44) = 0;
    }
    if (flags & 1) {
        __builtin_delete(this_);
    }
}

// 0x8000A590
void fn_8000A590(void *this_, const char *pBrowserInfo)
{
    char *comment = (char *)this_ + 0x16c;
    x_memset__FPvii(comment, 0, 32);
    x_strncpy__FPcPCcUi(comment, pBrowserInfo, 32);
}

// 0x8000A5DC
void SetName__13GCNMemoryUnitFPc(void *this_, char *pName)
{
    x_strncpy__FPcPCcUi((char *)this_ + 0x14c, pName, 32);
}

// 0x8000A604
int fn_8000A604(void *this_, int unitId)
{
    register char *self asm("r3") = (char *)this_;
    self += unitId * 0x68;
    return *(int *)(self + 0x1d4);
}

// 0x8000A614
int fn_8000A614(void *this_)
{
    char *pActive = *(char **)((char *)this_ + 0x208);
    if (!pActive) return 0;
    return *(int *)(pActive + 0x34);
}

// 0x8000A62C
int fn_8000A62C(void *this_, int unitId)
{
    register char *self asm("r11") = (char *)this_;
    if (unitId == 0) {
        *(int *)(self + 0x1e4) = 1;
        return 1;
    }
    if (unitId == -1) {
        char *active = *(char **)(self + 0x208);
        if (active) {
            int id = *(int *)active;
            register int offset asm("r9") = id * 0x68;
            register char *target asm("r9") = self + offset;
            *(int *)(target + 0x1e4) = 1;
            return 1;
        }
    }
    return 0;
}

// 0x8000A680
int fn_8000A680(void *this_, int unitId)
{
    register char *self asm("r11") = (char *)this_;
    if (unitId == 0) {
        *(int *)(self + 0x1e4) = 0;
        return 1;
    }
    if (unitId == -1) {
        char *active = *(char **)(self + 0x208);
        if (active) {
            int id = *(int *)active;
            register int offset asm("r9") = id * 0x68;
            register char *target asm("r9") = self + offset;
            *(int *)(target + 0x1e4) = 0;
            return 1;
        }
    }
    return 0;
}

// 0x8000A6D0
int fn_8000A6D0(void *this_)
{
    char *pActive = *(char **)((char *)this_ + 0x208);
    if (!pActive) return 0;
    return *(int *)(pActive + 0x54);
}

// 0x8000A6E8
int fn_8000A6E8(void *this_)
{
    char *pActive = *(char **)((char *)this_ + 0x208);
    if (!pActive) return 0;
    return *(int *)(pActive + 0x58);
}

// 0x8000A700
int fn_8000A700(void *this_, int unitId, unsigned char *buf, int size)
{
    char *self = (char *)this_;
    int offset = unitId * 0x68;
    char *target = self + offset;
    if (*(int *)(target + 0x1d4)) {
        if (fn_8000ACD4(this_) == 0) {
            if (unitId == 0) {
                char *active = *(char **)(self + 0x208);
                if (active == 0) {
                    *(char **)(self + 0x208) = self + 0x1a0;
                    *(int *)(self + 0x20c) = fn_8000B004(this_, 0);
                    *(unsigned char **)(self + 0x11c) = buf;
                    *(int *)(self + 0x120) = size;
                    int res = fn_8000ABFC(this_, 1);
                    if (res != 0) {
                        if (res != 7) {
                            fn_8000A810(this_);
                        }
                    }
                    return res;
                } else if (active != self + 0x1a0) {
                    return 2;
                } else if (*(int *)(active + 0x3c) == 0) {
                    return 7;
                } else if (*(int *)(active + 0x44) != 0) {
                    return fn_8000AF48(this_);
                } else {
                    return 0;
                }
            } else {
                return 3;
            }
        } else {
            return 4;
        }
    } else {
        return 5;
    }
}

// 0x8000A810
int fn_8000A810(void *this_)
{
    char *self = (char *)this_;
    if (*(char **)(self + 0x208) != 0) {
        do {
            int r = fn_8001D514(*(int *)(self + 0x20c));
            *(int *)(self + 0x138) = r;
        } while (*(int *)(self + 0x138) == -1);
        char *act = *(char **)(self + 0x208);
        *(int *)(act + 0x40) = 0;
        *(char **)(self + 0x208) = 0;
        *(int *)(self + 0x20c) = -1;
        fn_8000B054(this_);
        if (fn_8000ACD4(this_)) {
            fn_8000ABE4(this_, 0, 5);
        }
        return 0;
    }
    return 1;
}

// 0x8000A8A4
int fn_8000A8A4(void *this_, int saveType, int *pRequiredBlocks, int worstCase)
{
    char *self = (char *)this_;
    int type = saveType;
    int sectorSize;
    if (worstCase == 0) {
        char *active = *(char **)(self + 0x208);
        if (active == 0) {
            *pRequiredBlocks = 0;
            return 1;
        }
        sectorSize = *(int *)(active + 0x4c);
    } else {
        sectorSize = 0x2000;
    }
    int overhead = (*(int *)(self + 0x148) << 10) + 0x240;
    int dataSize = *(int *)(*(char **)(self + 0x190) + type * 0x28 + 0x24);
    int total = overhead + dataSize;
    total += sectorSize - (total % sectorSize);
    *pRequiredBlocks = total / sectorSize;
    if (worstCase == 0) {
        char *active = *(char **)(self + 0x208);
        if (*pRequiredBlocks <= *(int *)(active + 0x54)) {
            return 0;
        }
    }
    return 0xe;
}

// 0x8000A92C
int fn_8000A92C(void *this_, int saveType)
{
    char *types = *(char **)((char *)this_ + 0x190);
    return *(int *)(types + saveType * 0x28 + 0x24);
}

// 0x8000A940
int fn_8000A940(void *this_)
{
    int res = fn_8000ABFC(this_, 2);
    if (res == 0) return 0;
    return res;
}

// 0x8000A974
int fn_8000A974(void *this_, int type, int offset, void *data, char *browserInfo)
{
    int res = fn_8000ABFC(this_, 3);
    if (res != 0) return res;
    char *self = (char *)this_;
    int type_idx = type;
    *(int *)(self + 0x19c) = offset;
    *(void **)(self + 0x11c) = data;
    char *comment = self + 0x16c;
    *(int *)(self + 0x198) = type_idx;
    *(int *)(self + 0x120) = *(int *)(*(char **)(self + 0x190) + type_idx * 0x28 + 0x24);
    *(int *)(self + 0x118) = *(int *)(*(char **)(self + 0x190) + type_idx * 0x28 + 0x24);
    x_memset__FPvii(comment, 0, 32);
    x_strncpy__FPcPCcUi(comment, browserInfo, 32);
    return 0;
}

// 0x8000AA0C
int fn_8000AA0C(void *this_, int type, int offset, void *data)
{
    int res = fn_8000ABFC(this_, 4);
    if (res != 0) return res;
    char *self = (char *)this_;
    *(int *)(self + 0x198) = type;
    *(int *)(self + 0x19c) = offset;
    *(void **)(self + 0x11c) = data;
    *(int *)(self + 0x120) = *(int *)(*(char **)(self + 0x190) + type * 0x28 + 0x24);
    *(int *)(self + 0x118) = *(int *)(*(char **)(self + 0x190) + type * 0x28 + 0x24);
    return 0;
}

// 0x8000AA7C
int fn_8000AA7C(void *this_, int type, int offset)
{
    int res = fn_8000ABFC(this_, 5);
    if (res != 0) return res;
    char *self = (char *)this_;
    *(int *)(self + 0x198) = type;
    *(int *)(self + 0x19c) = offset;
    fn_8000B0C0(this_, type, offset, self + 0xec);
    return 0;
}

struct AvailableSavedGames {
    SingleSavedGameInfo mSavedGames[4];
};

// 0x8000AADC
int fn_8000AADC(void *this_, int type, int *pMax, void *pListings)
{
    register void *self asm("r10") = this_;
    register int ValidCount asm("r3") = 0;
    if (pMax) {
        *pMax = *(int *)(*(char **)((char *)self + 0x190) + type * 0x28);
    }
    register int offset asm("r4") = type * 0xb0;
    register AvailableSavedGames *pAvailable asm("r10") = *(AvailableSavedGames **)((char *)self + 0x194);
    register SingleSavedGameInfo *pInfo asm("r11") = (SingleSavedGameInfo *)((char *)offset + (int)pAvailable);
    for (int index = 0; index < 4; index++) {
        if ((pInfo++)->mbValid) {
            ValidCount++;
        }
    }
    if (ValidCount) {
        register void *ret asm("r0") = (char *)pAvailable + offset;
        *(void **)pListings = ret;
    } else {
        register void *ret asm("r0") = 0;
        *(void **)pListings = ret;
    }
    return ValidCount;
}

// 0x8000AB44
int fn_8000AB44(void *this_)
{
    char *self = (char *)this_;
    int res = 0;
    if (*(int *)(self + 0x18) != 0 &&
        *(int *)(self + 0x1c) == 1 &&
        *(int *)(self + 0x0c) != 0) {
        res = 1;
    }
    return res;
}

class GCMemoryUnitManager;
typedef void (GCMemoryUnitManager::*GCMU_Handler)(void);
struct GCMU_ManagerLayout {
    void *vtable;
    GCMU_Handler mpCurrentCommandHandler;
    int mCurrentCommand;
    int mCommandState;
    int mCommandSubState;
    int mbCommandCompleted;
    int mbWaitingForCommandCompleteAcknowledged;
    int mCommandReturnValue;
    int mCommandError;
};

// 0x8000AB78
int fn_8000AB78(void *this_, int *pReturnValue, int *pErrorCode)
{
    GCMU_ManagerLayout *self = (GCMU_ManagerLayout *)this_;
    if (self->mbWaitingForCommandCompleteAcknowledged) {
        if (pReturnValue) {
            *pReturnValue = self->mCommandReturnValue;
        }
        if (pErrorCode) {
            *pErrorCode = self->mCommandError;
        }
        self->mbWaitingForCommandCompleteAcknowledged = 0;
        self->mbCommandCompleted = 1;
        self->mpCurrentCommandHandler = 0;
        self->mCurrentCommand = 0;
        return 1;
    } else {
        return 0;
    }
}

// 0x8000ABDC
int fn_8000ABDC(void *this_)
{
    return *(int *)((char *)this_ + 0x40);
}

// 0x8000ABE4
void fn_8000ABE4(void *this_, int returnVal, int errorCode)
{
    GCMU_ManagerLayout *self = (GCMU_ManagerLayout *)this_;
    self->mbCommandCompleted = 1;
    self->mbWaitingForCommandCompleteAcknowledged = 1;
    self->mCommandReturnValue = returnVal;
    self->mCommandError = errorCode;
}

// 0x8000ABFC
int fn_8000ABFC(void *this_, int newCommand)
{
    char *self = (char *)this_;
    if (*(void **)(self + 0x208)) {
        if (fn_8000ACD4(this_) == 0) {
            *(int *)(self + 0x0c) = newCommand;
            *(int *)(self + 0x10) = 0;
            *(int *)(self + 0x14) = 0;
            *(int *)(self + 0x18) = 0;
            *(int *)(self + 0x1c) = 0;
            fn_8000ACEC(this_, newCommand);
            const char *cmdName = fn_8000B104(this_, newCommand);
            MC_PRINT__FUcPce(lbl_8025827C, cmdName);
            return 0;
        } else {
            const char *cmdName = fn_8000B104(this_, newCommand);
            MC_PRINT__FUcPce(lbl_8025829C, cmdName);
            return 4;
        }
    } else {
        const char *cmdName = fn_8000B104(this_, newCommand);
        MC_PRINT__FUcPce(lbl_802582B8, cmdName);
        return 1;
    }
}

