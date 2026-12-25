#include "GC_MemoryUnit.hpp"

extern "C" {
extern void *__nw__FUi(unsigned int);
extern void *MC_ConstructManager__FP19GCMemoryUnitManagerPc(void *, char *);
extern int MC_LoadResourceFile__FP19GCMemoryUnitManagerPc(void *, char *);
extern void MC_Update__FP19GCMemoryUnitManager(void *);

extern void __builtin_vec_delete(void *);
extern void __builtin_delete(void *);
extern void __dt__8CPosTypeFv(void *);
extern void MC_PRINT__FUcPce(const char *fmt, ...);
extern void *x_memset__FPvii(void *, int, int);
extern void x_strncpy__FPcPCcUi(char *, const char *, unsigned int);
extern int MC_GetUnitOfSlot__FPci(void *, int);
extern void MC_ProcessCardDisconnected__FPcPc(void *, void *);
extern int CARDUnmount(int);
extern void MC_ClearAvailableGamesList__FPc(void *);
extern int MC_CompareSerialNumber__FPc(void *);
extern void MC_MakeSavedGameFileName__FPciiPc(void *, int, int, void *);
extern const char *MC_GetCommandName__FPcUi(void *, int);
extern int MC_IsCommandInProgress__FPc(void *);
extern void MC_SetRequestedCommandHandler__FPci(void *, int);

extern const char lbl_80258270[];
extern const char lbl_8025827C[];
extern const char lbl_8025829C[];
extern const char lbl_802582B8[];
}

// 0x80009F5C
int MEMORY_UNIT_Create__FPc(char *appName)
{
    void **p = &_gpGCNMemoryUnitManager;
    void *mem = __nw__FUi(0x210);
    *p = MC_ConstructManager__FP19GCMemoryUnitManagerPc(mem, appName);
    if (*p) {
        return 1;
    } else {
        return 0;
    }
}

// 0x80009FAC
int MEMORY_UNIT_Initialize__FPc(char *filename)
{
    if (MC_LoadResourceFile__FP19GCMemoryUnitManagerPc(_gpGCNMemoryUnitManager, filename)) {
        return 1;
    } else {
        return 0;
    }
}

// 0x80009FE8
void MEMORY_UNIT_Destroy__Fv(void)
{
    if (_gpGCNMemoryUnitManager) {
        MC_DestroyManager__FPvi(_gpGCNMemoryUnitManager, 3);
        _gpGCNMemoryUnitManager = 0;
    }
}

// 0x8000A02C
void MEMORY_UNIT_Update__Fv(void)
{
    if (_gpGCNMemoryUnitManager && *reinterpret_cast<int *>(static_cast<char *>(_gpGCNMemoryUnitManager) + 0x30)) {
        MC_Update__FP19GCMemoryUnitManager(_gpGCNMemoryUnitManager);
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
        return MC_IsActiveUnitConnected__FPv(_gpGCNMemoryUnitManager);
    } else {
        return MC_IsUnitConnected__FPvi(_gpGCNMemoryUnitManager, unitId);
    }
}

// 0x8000A0C0
// Name INFERRED (not recovered): describes what the code does.
int MEMORY_UNIT_EnableSerialCheck__Fi(int unitId)
{
    return MC_EnableSerialCheck__FPvi(_gpGCNMemoryUnitManager, unitId);
}

// 0x8000A0EC
// Name INFERRED (not recovered): describes what the code does.
int MEMORY_UNIT_DisableSerialCheck__Fi(int unitId)
{
    return MC_DisableSerialCheck__FPvi(_gpGCNMemoryUnitManager, unitId);
}

// 0x8000A118
int MEMORY_UNIT_GetSaveGameUserDataSizeInBytes__Fi(int saveType)
{
    return MC_GetSavedGameDataSize__FPvi(_gpGCNMemoryUnitManager, saveType);
}

// 0x8000A144
int MEMORY_UNIT_SelectActiveMemoryUnit__FiPUci(int unitId, unsigned char *buf, int size)
{
    return MC_SelectActiveUnit__FPviPUci(_gpGCNMemoryUnitManager, unitId, buf, size);
}

// 0x8000A180
int MEMORY_UNIT_ReleaseActiveMemoryUnit__Fv(void)
{
    return MC_ReleaseActiveUnit__FPv(_gpGCNMemoryUnitManager);
}

// 0x8000A1A8
int MEMORY_UNIT_GetFreeBlocks__Fv(void)
{
    return MC_GetFreeBlocks__FPv(_gpGCNMemoryUnitManager);
}

// 0x8000A1D0
int MEMORY_UNIT_GetFreeFiles__Fv(void)
{
    return MC_GetFreeFiles__FPv(_gpGCNMemoryUnitManager);
}

// 0x8000A1F8
// Name INFERRED (not recovered): describes what the code does.
int MEMORY_UNIT_GetRequiredBlocks(int saveType, int *pRequiredBlocks, int worstCase)
{
    return MC_GetRequiredBlocks__FPviPii(_gpGCNMemoryUnitManager, saveType, pRequiredBlocks, worstCase);
}

// 0x8000A234
int MEMORY_UNIT_Format__Fv(void)
{
    return MC_FormatCard__FPv(_gpGCNMemoryUnitManager);
}

// 0x8000A25C
int MEMORY_UNIT_SaveGame__FiiPvPci(int type, int offset, void *data, char *browserInfo, int breakOffset)
{
    return MC_SaveGame__FPviiPvPc(_gpGCNMemoryUnitManager, type, offset, data, browserInfo);
}

// 0x8000A2A0
int MEMORY_UNIT_LoadGame__FiiPv(int type, int offset, void *data)
{
    return MC_LoadGame__FPviiPv(_gpGCNMemoryUnitManager, type, offset, data);
}

// 0x8000A2DC
int MEMORY_UNIT_DeleteGame__Fii(int type, int offset)
{
    return MC_DeleteGame__FPvii(_gpGCNMemoryUnitManager, type, offset);
}

// 0x8000A310
int MEMORY_UNIT_GetSaveGameList__FiPiPP19SingleSavedGameInfo(int type, int *pMax, void *pListings)
{
    return MC_GetSavedGameList__FPviPiPv(_gpGCNMemoryUnitManager, type, pMax, pListings);
}

// 0x8000A34C
int MEMORY_UNIT_GetNextEvent__FP15MemoryUnitEvent(MemoryUnitEvent *pEvent)
{
    if (MC_IsCommandComplete__FPv(_gpGCNMemoryUnitManager)) {
        if (MC_IsActiveUnitConnected__FPv(_gpGCNMemoryUnitManager)) {
            MC_GetLastCommandValues__FPvPiPi(_gpGCNMemoryUnitManager, &pEvent->mReturnValue, &pEvent->mErrorCode);
            if (pEvent->mErrorCode == 0) {
                pEvent->mEventType = 0;
            } else {
                pEvent->mEventType = 1;
            }
        } else {
            MC_GetLastCommandValues__FPvPiPi(_gpGCNMemoryUnitManager, 0, 0);
            pEvent->mEventType = 1;
            pEvent->mReturnValue = 0;
            pEvent->mErrorCode = 5;
        }
        return 1;
    }
    return 0;
}

// 0x8000A3F8
void MEMORY_UNIT_SetBrowserTitleText__FPc(char *name)
{
    SetName__13GCNMemoryUnitFPc(_gpGCNMemoryUnitManager, name);
}

struct GCConsoleIconData {
    void *mpIconData;
    int mIconDataSize;
};

// 0x8000A424
// Name INFERRED (not recovered): describes what the code does.
void MC_ReleaseIconData__FPv(void *this_)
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

// Name INFERRED (not recovered): describes what the code does.
void MC_ResetUnit__FPv(void *this_)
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
// Name INFERRED (not recovered): describes what the code does.
void MC_CardRemovedCallback__Fii(int slot, int result)
{
    int unitId = MC_GetUnitOfSlot__FPci(_gpGCNMemoryUnitManager, slot);
    char *unit = (char *)_gpGCNMemoryUnitManager + 0x1a0 + unitId * 0x68;
    MC_ProcessCardDisconnected__FPcPc(_gpGCNMemoryUnitManager, unit);
}

// 0x8000A4D8
// Name INFERRED (not recovered): describes what the code does.
void MC_DestroyManager__FPvi(void *this_, int flags)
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
    MC_ReleaseIconData__FPv(self + 0x13c);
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
// Name INFERRED (not recovered): describes what the code does.
void MC_SetComment__FPvPCc(void *this_, const char *pBrowserInfo)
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
// Name INFERRED (not recovered): describes what the code does.
int MC_IsUnitConnected__FPvi(void *this_, int unitId)
{
    char *self = (char *)this_;
    self += unitId * 0x68;
    return *(int *)(self + 0x1d4);
}

// 0x8000A614
// Name INFERRED (not recovered): describes what the code does.
int MC_IsActiveUnitConnected__FPv(void *this_)
{
    char *pActive = *(char **)((char *)this_ + 0x208);
    if (!pActive) return 0;
    return *(int *)(pActive + 0x34);
}

// 0x8000A62C
// Name INFERRED (not recovered): describes what the code does.
int MC_EnableSerialCheck__FPvi(void *this_, int unitId)
{
    char *self = (char *)this_;
    if (unitId == 0) {
        *(int *)(self + 0x1e4) = 1;
        return 1;
    }
    if (unitId == -1) {
        char *active = *(char **)(self + 0x208);
        if (active) {
            int id = *(int *)active;
            int offset = id * 0x68;
            char *target = self + offset;
            *(int *)(target + 0x1e4) = 1;
            return 1;
        }
    }
    return 0;
}

// 0x8000A680
// Name INFERRED (not recovered): describes what the code does.
int MC_DisableSerialCheck__FPvi(void *this_, int unitId)
{
    char *self = (char *)this_;
    if (unitId == 0) {
        *(int *)(self + 0x1e4) = 0;
        return 1;
    }
    if (unitId == -1) {
        char *active = *(char **)(self + 0x208);
        if (active) {
            int id = *(int *)active;
            int offset = id * 0x68;
            char *target = self + offset;
            *(int *)(target + 0x1e4) = 0;
            return 1;
        }
    }
    return 0;
}

// 0x8000A6D0
// Name INFERRED (not recovered): describes what the code does.
int MC_GetFreeBlocks__FPv(void *this_)
{
    char *pActive = *(char **)((char *)this_ + 0x208);
    if (!pActive) return 0;
    return *(int *)(pActive + 0x54);
}

// 0x8000A6E8
// Name INFERRED (not recovered): describes what the code does.
int MC_GetFreeFiles__FPv(void *this_)
{
    char *pActive = *(char **)((char *)this_ + 0x208);
    if (!pActive) return 0;
    return *(int *)(pActive + 0x58);
}

// 0x8000A700
// Name INFERRED (not recovered): describes what the code does.
int MC_SelectActiveUnit__FPviPUci(void *this_, int unitId, unsigned char *buf, int size)
{
    char *self = (char *)this_;
    int offset = unitId * 0x68;
    char *target = self + offset;
    if (*(int *)(target + 0x1d4)) {
        if (MC_IsCommandInProgress__FPc(this_) == 0) {
            if (unitId == 0) {
                char *active = *(char **)(self + 0x208);
                if (active == 0) {
                    *(char **)(self + 0x208) = self + 0x1a0;
                    *(int *)(self + 0x20c) = MC_GetSlotOfUnit__FPci(this_, 0);
                    *(unsigned char **)(self + 0x11c) = buf;
                    *(int *)(self + 0x120) = size;
                    int res = MC_RequestNewCommand__FPvi(this_, 1);
                    if (res != 0) {
                        if (res != 7) {
                            MC_ReleaseActiveUnit__FPv(this_);
                        }
                    }
                    return res;
                } else if (active != self + 0x1a0) {
                    return 2;
                } else if (*(int *)(active + 0x3c) == 0) {
                    return 7;
                } else if (*(int *)(active + 0x44) != 0) {
                    return MC_CompareSerialNumber__FPc(this_);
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
// Name INFERRED (not recovered): describes what the code does.
int MC_ReleaseActiveUnit__FPv(void *this_)
{
    char *self = (char *)this_;
    if (*(char **)(self + 0x208) != 0) {
        do {
            int r = CARDUnmount(*(int *)(self + 0x20c));
            *(int *)(self + 0x138) = r;
        } while (*(int *)(self + 0x138) == -1);
        char *act = *(char **)(self + 0x208);
        *(int *)(act + 0x40) = 0;
        *(char **)(self + 0x208) = 0;
        *(int *)(self + 0x20c) = -1;
        MC_ClearAvailableGamesList__FPc(this_);
        if (MC_IsCommandInProgress__FPc(this_)) {
            MC_CompleteCommand__FPvii(this_, 0, 5);
        }
        return 0;
    }
    return 1;
}

// 0x8000A8A4
// Name INFERRED (not recovered): describes what the code does.
int MC_GetRequiredBlocks__FPviPii(void *this_, int saveType, int *pRequiredBlocks, int worstCase)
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
// Name INFERRED (not recovered): describes what the code does.
int MC_GetSavedGameDataSize__FPvi(void *this_, int saveType)
{
    char *types = *(char **)((char *)this_ + 0x190);
    return *(int *)(types + saveType * 0x28 + 0x24);
}

// 0x8000A940
// Name INFERRED (not recovered): describes what the code does.
int MC_FormatCard__FPv(void *this_)
{
    int res = MC_RequestNewCommand__FPvi(this_, 2);
    if (res == 0) return 0;
    return res;
}

// 0x8000A974
// Name INFERRED (not recovered): describes what the code does.
int MC_SaveGame__FPviiPvPc(void *this_, int type, int offset, void *data, char *browserInfo)
{
    int res = MC_RequestNewCommand__FPvi(this_, 3);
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
// Name INFERRED (not recovered): describes what the code does.
int MC_LoadGame__FPviiPv(void *this_, int type, int offset, void *data)
{
    int res = MC_RequestNewCommand__FPvi(this_, 4);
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
// Name INFERRED (not recovered): describes what the code does.
int MC_DeleteGame__FPvii(void *this_, int type, int offset)
{
    int res = MC_RequestNewCommand__FPvi(this_, 5);
    if (res != 0) return res;
    char *self = (char *)this_;
    *(int *)(self + 0x198) = type;
    *(int *)(self + 0x19c) = offset;
    MC_MakeSavedGameFileName__FPciiPc(this_, type, offset, self + 0xec);
    return 0;
}

struct AvailableSavedGames {
    SingleSavedGameInfo mSavedGames[4];
};

// 0x8000AADC
// Name INFERRED (not recovered): describes what the code does.
int MC_GetSavedGameList__FPviPiPv(void *this_, int type, int *pMax, void *pListings)
{
    void *self = this_;
    int ValidCount = 0;
    if (pMax) {
        *pMax = *(int *)(*(char **)((char *)self + 0x190) + type * 0x28);
    }
    int offset = type * 0xb0;
    AvailableSavedGames *pAvailable = *(AvailableSavedGames **)((char *)self + 0x194);
    SingleSavedGameInfo *pInfo = (SingleSavedGameInfo *)((char *)offset + (int)pAvailable);
    for (int index = 0; index < 4; index++) {
        if ((pInfo++)->mbValid) {
            ValidCount++;
        }
    }
    if (ValidCount) {
        void *ret = (char *)pAvailable + offset;
        *(void **)pListings = ret;
    } else {
        void *ret = 0;
        *(void **)pListings = ret;
    }
    return ValidCount;
}

// 0x8000AB44
// Name INFERRED (not recovered): describes what the code does.
int MC_IsCommandComplete__FPv(void *this_)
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
// Name INFERRED (not recovered): describes what the code does.
int MC_GetLastCommandValues__FPvPiPi(void *this_, int *pReturnValue, int *pErrorCode)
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
// Name INFERRED (not recovered): describes what the code does.
void MC_CompleteCommand__FPvii(void *this_, int returnVal, int errorCode)
{
    GCMU_ManagerLayout *self = (GCMU_ManagerLayout *)this_;
    self->mbCommandCompleted = 1;
    self->mbWaitingForCommandCompleteAcknowledged = 1;
    self->mCommandReturnValue = returnVal;
    self->mCommandError = errorCode;
}

// 0x8000ABFC
// Name INFERRED (not recovered): describes what the code does.
int MC_RequestNewCommand__FPvi(void *this_, int newCommand)
{
    char *self = (char *)this_;
    if (*(void **)(self + 0x208)) {
        if (MC_IsCommandInProgress__FPc(this_) == 0) {
            *(int *)(self + 0x0c) = newCommand;
            *(int *)(self + 0x10) = 0;
            *(int *)(self + 0x14) = 0;
            *(int *)(self + 0x18) = 0;
            *(int *)(self + 0x1c) = 0;
            MC_SetRequestedCommandHandler__FPci(this_, newCommand);
            const char *cmdName = MC_GetCommandName__FPcUi(this_, newCommand);
            MC_PRINT__FUcPce(lbl_8025827C, cmdName);
            return 0;
        } else {
            const char *cmdName = MC_GetCommandName__FPcUi(this_, newCommand);
            MC_PRINT__FUcPce(lbl_8025829C, cmdName);
            return 4;
        }
    } else {
        const char *cmdName = MC_GetCommandName__FPcUi(this_, newCommand);
        MC_PRINT__FUcPce(lbl_802582B8, cmdName);
        return 1;
    }
}

