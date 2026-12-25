#ifndef GAME_GC_MEMORY_UNIT_HPP
#define GAME_GC_MEMORY_UNIT_HPP

struct SingleSavedGameInfo {
    int mbValid;
    int mSaveGameType;
    int mSaveGameTypeIndex;
    char mSaveGameTitle[32];
};

struct MemoryUnitEvent {
    int mEventType;
    int mReturnValue;
    int mErrorCode;
};

extern "C" {
extern void *_gpGCNMemoryUnitManager;

int MEMORY_UNIT_Create__FPc(char *appName);
int MEMORY_UNIT_Initialize__FPc(char *filename);
void MEMORY_UNIT_Destroy__Fv(void);
void MEMORY_UNIT_Update__Fv(void);
void MEMORY_UNIT_EnableScanning__Fv(void);
int MEMORY_UNIT_IsConnected__Fi(int unitId);
int MEMORY_UNIT_EnableSerialCheck__Fi(int unitId);
int MEMORY_UNIT_DisableSerialCheck__Fi(int unitId);
int MEMORY_UNIT_GetSaveGameUserDataSizeInBytes__Fi(int saveType);
int MEMORY_UNIT_SelectActiveMemoryUnit__FiPUci(int unitId, unsigned char *buf, int size);
int MEMORY_UNIT_ReleaseActiveMemoryUnit__Fv(void);
int MEMORY_UNIT_GetFreeBlocks__Fv(void);
int MEMORY_UNIT_GetFreeFiles__Fv(void);
int MEMORY_UNIT_GetRequiredBlocks(int saveType, int *pRequiredBlocks, int worstCase);
int MEMORY_UNIT_Format__Fv(void);
int MEMORY_UNIT_SaveGame__FiiPvPci(int type, int offset, void *data, char *browserInfo, int breakOffset);
int MEMORY_UNIT_LoadGame__FiiPv(int type, int offset, void *data);
int MEMORY_UNIT_DeleteGame__Fii(int type, int offset);
int MEMORY_UNIT_GetSaveGameList__FiPiPP19SingleSavedGameInfo(int type, int *pMax, void *pListings);
int MEMORY_UNIT_GetNextEvent__FP15MemoryUnitEvent(MemoryUnitEvent *pEvent);
void MEMORY_UNIT_SetBrowserTitleText__FPc(char *name);

void MC_ReleaseIconData__FPv(void *this_);
void MC_ResetUnit__FPv(void *this_);
void MC_CardRemovedCallback__Fii(int slot, int result);
void MC_DestroyManager__FPvi(void *this_, int flags);
void MC_SetComment__FPvPCc(void *this_, const char *pBrowserInfo);
void SetName__13GCNMemoryUnitFPc(void *this_, char *pName);
int MC_IsUnitConnected__FPvi(void *this_, int unitId);
int MC_IsActiveUnitConnected__FPv(void *this_);
int MC_EnableSerialCheck__FPvi(void *this_, int unitId);
int MC_DisableSerialCheck__FPvi(void *this_, int unitId);
int MC_GetFreeBlocks__FPv(void *this_);
int MC_GetFreeFiles__FPv(void *this_);
int MC_SelectActiveUnit__FPviPUci(void *this_, int unitId, unsigned char *buf, int size);
int MC_ReleaseActiveUnit__FPv(void *this_);
int MC_GetRequiredBlocks__FPviPii(void *this_, int saveType, int *pRequiredBlocks, int worstCase);
int MC_GetSavedGameDataSize__FPvi(void *this_, int saveType);
int MC_FormatCard__FPv(void *this_);
int MC_SaveGame__FPviiPvPc(void *this_, int type, int offset, void *data, char *browserInfo);
int MC_LoadGame__FPviiPv(void *this_, int type, int offset, void *data);
int MC_DeleteGame__FPvii(void *this_, int type, int offset);
int MC_GetSavedGameList__FPviPiPv(void *this_, int type, int *pMax, void *pListings);
int MC_IsCommandComplete__FPv(void *this_);
int MC_GetLastCommandValues__FPvPiPi(void *this_, int *pReturnValue, int *pErrorCode);
int fn_8000ABDC(void *this_);
void MC_CompleteCommand__FPvii(void *this_, int returnVal, int errorCode);
int MC_RequestNewCommand__FPvi(void *this_, int newCommand);

int MC_GetSlotOfUnit__FPci(void *this_, int slot);
}

#endif
