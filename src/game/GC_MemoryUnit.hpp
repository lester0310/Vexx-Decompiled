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
int fn_8000A0C0(int unitId);
int fn_8000A0EC(int unitId);
int MEMORY_UNIT_GetSaveGameUserDataSizeInBytes__Fi(int saveType);
int MEMORY_UNIT_SelectActiveMemoryUnit__FiPUci(int unitId, unsigned char *buf, int size);
int MEMORY_UNIT_ReleaseActiveMemoryUnit__Fv(void);
int fn_8000A1A8(void);
int fn_8000A1D0(void);
int MEMORY_UNIT_GetRequiredBlocks(int saveType, int *pRequiredBlocks, int worstCase);
int MEMORY_UNIT_Format__Fv(void);
int MEMORY_UNIT_SaveGame__FiiPvPci(int type, int offset, void *data, char *browserInfo, int breakOffset);
int MEMORY_UNIT_LoadGame__FiiPv(int type, int offset, void *data);
int MEMORY_UNIT_DeleteGame__Fii(int type, int offset);
int MEMORY_UNIT_GetSaveGameList__FiPiPP19SingleSavedGameInfo(int type, int *pMax, void *pListings);
int MEMORY_UNIT_GetNextEvent__FP15MemoryUnitEvent(MemoryUnitEvent *pEvent);
void fn_8000A3F8(char *name);

void fn_8000A424(void *this_);
void fn_8000A468(void *this_);
void fn_8000A490(int slot, int result);
void fn_8000A4D8(void *this_, int flags);
void fn_8000A590(void *this_, const char *pBrowserInfo);
void SetName__13GCNMemoryUnitFPc(void *this_, char *pName);
int fn_8000A604(void *this_, int unitId);
int fn_8000A614(void *this_);
int fn_8000A62C(void *this_, int unitId);
int fn_8000A680(void *this_, int unitId);
int fn_8000A6D0(void *this_);
int fn_8000A6E8(void *this_);
int fn_8000A700(void *this_, int unitId, unsigned char *buf, int size);
int fn_8000A810(void *this_);
int fn_8000A8A4(void *this_, int saveType, int *pRequiredBlocks, int worstCase);
int fn_8000A92C(void *this_, int saveType);
int fn_8000A940(void *this_);
int fn_8000A974(void *this_, int type, int offset, void *data, char *browserInfo);
int fn_8000AA0C(void *this_, int type, int offset, void *data);
int fn_8000AA7C(void *this_, int type, int offset);
int fn_8000AADC(void *this_, int type, int *pMax, void *pListings);
int fn_8000AB44(void *this_);
int fn_8000AB78(void *this_, int *pReturnValue, int *pErrorCode);
int fn_8000ABDC(void *this_);
void fn_8000ABE4(void *this_, int returnVal, int errorCode);
int fn_8000ABFC(void *this_, int newCommand);

int fn_8000B004(void *this_, int slot);
}

#endif
