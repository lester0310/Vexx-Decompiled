#include "GC_MemoryUnit.hpp"

extern "C" {
extern void *__nw__FUi(unsigned int);
extern void *fn_80008508(void *, char *);
extern int fn_8000868C(void *, char *);
extern void fn_8000A4D8(void *, int);
extern void fn_80008894(void *);
extern int fn_8000A604(void *, int);
extern int fn_8000A614(void *);
extern int fn_8000A62C(void *, int);
extern int fn_8000A680(void *, int);
extern int fn_8000A92C(void *, int);
extern int fn_8000A700(void *, int, unsigned char *, int);
extern int fn_8000A810(void *);
extern char *fn_8000A6D0(void *);
extern int fn_8000A6E8(void *);
extern int fn_8000A8A4(void *, int, int *, int);
extern int fn_8000A940(void *);
extern int fn_8000A974(void *, int, int, void *, char *);
extern int fn_8000AA0C(void *, int, int, void *);
extern int fn_8000AA7C(void *, int, int);
extern int fn_8000AADC(void *, int, int *, void *);
extern int fn_8000AB44(void *);
extern void fn_8000AB78(void *, int *, int *);
extern void SetName__13GCNMemoryUnitFPc(void *, char *);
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
char *fn_8000A1A8(void)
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
