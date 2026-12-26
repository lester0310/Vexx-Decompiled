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

class GCMemoryUnitManager;

extern "C" {
extern GCMemoryUnitManager* _gpGCNMemoryUnitManager;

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
}

#endif
