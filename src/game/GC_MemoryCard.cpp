// GameCube memory card manager: initialization and the command state machines (0x800084BC - 0x8000B318)
#include "game/GC_MemoryUnit.hpp"

GCMemoryUnitManager* _gpGCNMemoryUnitManager;

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef int s32;
typedef long long s64;
typedef double f64;

struct CARDFileInfo
{
    s32 chan;
    s32 fileNo;
    s32 offset;
    s32 length;
    u16 iBlock;
};

struct CARDStat
{
    char fileName[32];
    u32 length;
    u32 time;
    u8 gameName[4];
    u8 company[2];
    u8 bannerFormat;
    u32 iconAddr;
    u16 iconFormat;
    u16 iconSpeed;
    u32 commentAddr;
    u32 offsetBanner;
    u32 offsetBannerTlut;
    u32 offsetIcon[8];
    u32 offsetIconTlut;
    u32 offsetData;
};

class GCMemoryUnitManager;
typedef void (GCMemoryUnitManager::*CommandHandler)(void);

extern "C" {
extern s32 (*_STDIO_Open)(const char* pName, const char* pMode);
extern void (*_STDIO_Close)(s32 file);
extern s32 (*_STDIO_Read)(s32 file, void* pBuffer, s32 size);    // read
extern s32 (*_STDIO_Seek)(s32 file, s32 offset, s32 origin);

void* x_fn_malloc__FiPCci(s32 size, const char* pFile, s32 line);
void* __nwa__FUi(u32 size);
void __builtin_vec_delete(void* p);
void* x_memcpy_pointer(void* pDest, const void* pSource, s32 size);
char* x_strncpy__FPcPCcUi(char* pDest, const char* pSource, u32 size);
s32 x_sprintf__FPcPCce(char* pDest, const char* pFormat, ...);
f64 x_GetTime__Fv(void);

// Dolphin SDK, memory card
void CARDInit(void);                                                       // CARDInit
s32 CARDGetResultCode(s32 chan);                                                    // CARDGetResultCode
s32 CARDFreeBlocks(s32 chan, s32* pBytes, s32* pFiles);                          // CARDFreeBlocks
s32 CARDCheckAsync(s32 chan, void* pCallback);                                   // CARDCheckAsync
s32 CARDProbeEx(s32 chan, s32* pMemSize, s32* pSectorSize);                   // CARDProbeEx
s32 CARDMountAsync(s32 chan, void* pWork, void (*pDetach)(s32, s32), void* pAttach);    // CARDMountAsync
s32 CARDFormatAsync(s32 chan, void* pCallback);                                   // CARDFormatAsync
s32 CARDOpen(s32 chan, const char* pName, CARDFileInfo* pFile);            // CARDOpen
s32 CARDClose(CARDFileInfo* pFile);                                         // CARDClose
s32 CARDCreate(s32 chan, const char* pName, u32 size, CARDFileInfo* pFile);  // CARDCreate
s32 CARDReadAsync(CARDFileInfo* pFile, void* pBuffer, s32 length, s32 offset, void* pCallback);    // CARDReadAsync
s32 CARDWriteAsync(CARDFileInfo* pFile, void* pBuffer, s32 length, s32 offset, void* pCallback);    // CARDWriteAsync
s32 CARDDeleteAsync(s32 chan, const char* pName, void* pCallback);                // CARDDeleteAsync
s32 CARDGetStatus(s32 chan, s32 fileNo, CARDStat* pStat);                       // CARDGetStatus
s32 CARDSetStatus(s32 chan, s32 fileNo, CARDStat* pStat);                       // CARDSetStatus

// The texts. They stand here in the order of the retail game, because the original had some of these functions in another order.
extern const char lbl_80258108[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_80258134[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_80258150[] = "Memory Card in Memory Card Slot %c";
extern const char lbl_80258174[] = "";
extern const char lbl_80258178[] = "Constructing";
extern const char lbl_80258188[] = "Browser Comment";
extern const char lbl_80258198[] = "Initializing";
extern const char lbl_802581A8[] = "rb";
extern const char lbl_802581AC[] = "Couldn't read entire resource file";
extern const char lbl_802581D0[] = "Resource File is not for GameCube";
extern const char lbl_802581F4[] = "Couldn't read resource file header";
extern const char lbl_80258218[] = "Couldn't open the resource file %s";
extern const char lbl_8025823C[] = "Initialization Successful";
extern const char lbl_80258258[] = "Initialization Failed";
extern const char lbl_80258270[] = "Destroying";
extern const char lbl_8025827C[] = "Requests %s. Request GRANTED";
extern const char lbl_8025829C[] = "Requests %s. Request FAILED";
extern const char lbl_802582B8[] = "Requests %s, but there was no active memory card selected.  Request FAILED";

extern const char lbl_8025832C[];    // defined below, in the order of the retail game

void MC_PRINT__FUcPce(const char* pFormat, ...);
void MC_ResetUnit__FPv(struct MemoryUnit* pUnit);
}

enum
{
    CARD_SECTOR_SIZE = 8192,
    CARD_WORK_SIZE   = 40960,
    CARD_MAX_FILES   = 127,
    CARD_ICON_SIZE   = 1024,
    CARD_HEADER_SIZE = 576
};

enum CardResult
{
    CARD_READY       = 0,
    CARD_BUSY        = -1,
    CARD_WRONGDEVICE = -2,
    CARD_NOCARD      = -3,
    CARD_NOFILE      = -4,
    CARD_IOERROR     = -5,
    CARD_BROKEN      = -6,
    CARD_EXIST       = -7,
    CARD_NOENT       = -8,
    CARD_INSSPACE    = -9,
    CARD_NOPERM      = -10,
    CARD_LIMIT       = -11,
    CARD_NAMETOOLONG = -12,
    CARD_ENCODING    = -13,
    CARD_CANCELED    = -14,
    CARD_FATAL_ERROR = -128
};

enum MemoryUnitError
{
    MU_OK             = 0,
    MU_NOT_SELECTED   = 1,
    MU_BUSY           = 4,
    MU_NOT_CONNECTED  = 5,
    MU_WRONG_DEVICE   = 9,
    MU_WRONG_ENCODING = 10,
    MU_BROKEN         = 11,
    MU_IO_ERROR       = 12,
    MU_NO_ENTRY       = 13,
    MU_NO_SPACE       = 14,
    MU_NAME_TOO_LONG  = 15,
    MU_NO_FILE        = 16,
    MU_EXISTS         = 17,
    MU_NO_PERMISSION  = 18,
    MU_LIMIT          = 22,
    MU_FATAL          = 24,
    MU_NOT_A_CARD     = 25
};

static inline s32 Min(s32 a, s32 b)
{
    return a > b ? b : a;
}

struct SaveGameType
{
    s32 maxSaves;
    char name[32];
    s32 dataSize;
};

struct SavedGames
{
    SingleSavedGameInfo games[4];

    void Set(s32 i, s32 bValid, s32 gameType, s32 gameIndex)
    {
        games[i].mbValid = bValid;
        games[i].mSaveGameType = gameType;
        games[i].mSaveGameTypeIndex = gameIndex;
        games[i].mSaveGameTitle[0] = 0;
    }
};

struct ResourceHeader
{
    s32 platform;
    s32 nTypes;
    s32 typesOffset;
    s32 iconOffset;
    s32 iconPaletteOffset;
    s32 fileSize;
};

struct MemoryUnit
{
    s32 id;
    char name[48];
    s32 bConnected;
    s32 bMemoryCard;
    s32 bFormatted;
    s32 bMounted;
    s32 bScanned;
    s32 totalSize;
    s32 sectorSize;
    s32 freeBytes;
    s32 freeBlocks;
    s32 freeFiles;
    s32 unknown5C;
    s64 serialNumber;    // name is a guess: only its reset is known

    MemoryUnit()
    {
        id = -1;
        bScanned = 0;
        serialNumber = 0;
        MC_ResetUnit__FPv(this);
    }
};

struct IconData
{
    char* pData;
    s32 size;
    s32 speed;
    s32 nIcons;

    IconData()
    {
        pData = 0;
        size = 0;
        speed = 2;
        nIcons = 0;
    }
};

struct FileTransfer
{
    char* pSector;
    CARDFileInfo file;
    CARDStat stat;
    s32 sectorOffset;       // 200
    s32 sector;             // 204
    s32 headerLeft;         // 208
    s32 dataLeft;           // 212
    s32 cardOffset;         // 216
    s32 passSize;           // 220
    s32 bSectorDone;        // 224
    s32 bHeaderOnly;        // 228
    s32 state;              // 232
    char fileName[32];      // 236
    s32 unknown268;
    s32 bCreate;            // 272
    s32 fileSize;           // 276
    s32 dataSize;           // 280
    char* pData;            // 284
    s32 bufferSize;         // 288
    s32 dataOffset;         // 292
    s32 unknown296[3];

    FileTransfer()
    {
        pSector = (char*)x_fn_malloc__FiPCci(CARD_SECTOR_SIZE, lbl_80258174, 0);
    }

    void Reset()
    {
        fileName[0] = 0;
        unknown268 = 0;
        bCreate = 0;
        fileSize = 0;
        dataSize = 0;
        pData = 0;
        bufferSize = 0;
    }

    void Clear()
    {
        fileName[0] = 0;
        unknown268 = 0;
        bCreate = 0;
        fileSize = 0;
        dataSize = 0;
    }
};

class GCMemoryUnitManager
{
public:
    s32 bInitialized;           // 0
    CommandHandler handler;     // 4
    s32 command;                // 12
    s32 state;                  // 16
    s32 subState;               // 20
    s32 bCompleted;             // 24
    s32 bWaitingForAcknowledge; // 28
    s32 returnValue;            // 32
    s32 error;                  // 36
    f64 startTime;              // 40
    s32 bScanning;              // 48
    s32 unknown52;
    s32 unknown56;
    s32 unknown60;
    s32 unknown64;
    FileTransfer io;            // 68
    void* pWork;                // 308
    s32 result;                 // 312
    IconData icon;              // 316
    char title[32];             // 332
    char comment[32];           // 364
    s32 nTypes;                 // 396
    SaveGameType* pTypes;       // 400
    SavedGames* pSaved;         // 404
    s32 type;                   // 408
    s32 index;                  // 412
    MemoryUnit units[1];        // 416
    MemoryUnit* pActive;        // 520
    s32 slot;                   // 524

    GCMemoryUnitManager(char* pName);

    void Finish(s32 value, s32 errorCode)
    {
        bCompleted = 1;
        bWaitingForAcknowledge = 1;
        returnValue = value;
        error = errorCode;
    }

    s32 GetDataSize(s32 saveType)
    {
        return pTypes[saveType].dataSize;
    }

    void CloseFile()
    {
        CARDClose(&io.file);
        io.Clear();
    }

    s32 IsConnected()
    {
        if (!pActive)
            return 0;
        return pActive->bConnected;
    }

    void UpdateFreeSpace()
    {
        if (pActive)
        {
            if (pActive->bMounted && pActive->bFormatted)
            {
                if (CARDFreeBlocks(slot, &pActive->freeBytes, &pActive->freeFiles))
                {
                    pActive->freeBytes = 0;
                    pActive->freeBlocks = 0;
                    pActive->freeFiles = 0;
                }
                if (pActive->sectorSize)
                    pActive->freeBlocks = pActive->freeBytes / pActive->sectorSize;
                else
                    pActive->freeBlocks = 0;


                s32 nFreeFiles = pActive->freeFiles;
                s32 nExtra = Min(pActive->totalSize / pActive->sectorSize - 5, CARD_MAX_FILES);
                nExtra -= CARD_MAX_FILES;
                pActive->freeFiles = nExtra + nFreeFiles;
            }
        }
        else
        {
            MC_PRINT__FUcPce(lbl_8025832C);
        }
    }

    s32 GetRequiredBlocks(s32 saveType, s32* pBlocks)
    {
        if (!pActive)
        {
            *pBlocks = 0;
            return MU_NOT_SELECTED;
        }
        s32 sectorSize = pActive->sectorSize;
        s32 headerSize = icon.nIcons * CARD_ICON_SIZE + CARD_HEADER_SIZE;
        s32 size = headerSize + pTypes[saveType].dataSize;
        size += sectorSize - size % sectorSize;
        *pBlocks = size / sectorSize;
        if (*pBlocks <= pActive->freeBlocks)
            return MU_OK;
        return MU_NO_SPACE;
    }
};

extern "C" {

s32 MC_IsCommandInProgress__FPc(GCMemoryUnitManager* pManager);
void MC_ProcessCardConnected__FiPc(GCMemoryUnitManager* pManager, MemoryUnit* pUnit);
void MC_ProcessCardDisconnected__FPcPc(GCMemoryUnitManager* pManager, MemoryUnit* pUnit);
s32 MC_StoreSerialNumber__FPc(GCMemoryUnitManager* pManager);
s32 MC_CompareSerialNumber__FPc(GCMemoryUnitManager* pManager);
void MC_ClearAvailableGamesList__FPc(GCMemoryUnitManager* pManager);
s32 MC_AppendToSector__FPcPCviPi(GCMemoryUnitManager* pManager, const char* pData, int size, int* pLeft);
s32 MC_CheckOpenResult__FPci(GCMemoryUnitManager* pManager, s32 result);
s32 MC_CheckTransferResult__FPci(GCMemoryUnitManager* pManager, s32 result);
void MC_SetIconData__FPcPCiPCv(GCMemoryUnitManager* pManager, const int* pInfo, const char* pData);

s32 MC_MountHandlerGetSavedGames__FP19GCMemoryUnitManager(GCMemoryUnitManager* pManager);
s32 MC_ConvertCardResult__FP19GCMemoryUnitManageri(GCMemoryUnitManager* pManager, s32 result);
s32 MC_PrepareTransfer__FP19GCMemoryUnitManagerii(GCMemoryUnitManager* pManager, s32 bWrite, s32 bHeaderOnly);
s32 MC_OpenSavedGameFile__FP19GCMemoryUnitManageri(GCMemoryUnitManager* pManager, s32 bCreate);
s32 MC_ContinueRead__FP19GCMemoryUnitManagerPi(GCMemoryUnitManager* pManager, s32* pError);
s32 MC_ContinueWrite__FP19GCMemoryUnitManagerPi(GCMemoryUnitManager* pManager, s32* pError);
void MC_ReleaseIconData__FPv(IconData* pIcon);
void MC_CardRemovedCallback__Fii(int slot, int result);
void MC_DestroyManager__FPvi(GCMemoryUnitManager* pManager, int flags);
void MC_SetComment__FPvPCc(GCMemoryUnitManager* pManager, const char *pBrowserInfo);
void SetName__13GCNMemoryUnitFPc(GCMemoryUnitManager* pManager, char *pName);
int MC_IsUnitConnected__FPvi(GCMemoryUnitManager* pManager, int unitId);
int MC_IsActiveUnitConnected__FPv(GCMemoryUnitManager* pManager);
int MC_EnableSerialCheck__FPvi(GCMemoryUnitManager* pManager, int unitId);
int MC_DisableSerialCheck__FPvi(GCMemoryUnitManager* pManager, int unitId);
int MC_GetFreeBlocks__FPv(GCMemoryUnitManager* pManager);
int MC_GetFreeFiles__FPv(GCMemoryUnitManager* pManager);
int MC_SelectActiveUnit__FPviPUci(GCMemoryUnitManager* pManager, int unitId, char *buf, int size);
int MC_ReleaseActiveUnit__FPv(GCMemoryUnitManager* pManager);
int MC_GetRequiredBlocks__FPviPii(GCMemoryUnitManager* pManager, int saveType, int *pRequiredBlocks, int worstCase);
int MC_GetSavedGameDataSize__FPvi(GCMemoryUnitManager* pManager, int saveType);
int MC_FormatCard__FPv(GCMemoryUnitManager* pManager);
int MC_SaveGame__FPviiPvPc(GCMemoryUnitManager* pManager, int type, int offset, char *data, char *browserInfo);
int MC_LoadGame__FPviiPv(GCMemoryUnitManager* pManager, int type, int offset, char *data);
int MC_DeleteGame__FPvii(GCMemoryUnitManager* pManager, int type, int offset);
int MC_GetSavedGameList__FPviPiPv(GCMemoryUnitManager* pManager, int type, int *pMax, void *pListings);
int MC_IsCommandComplete__FPv(GCMemoryUnitManager* pManager);
int MC_GetLastCommandValues__FPvPiPi(GCMemoryUnitManager* pManager, int *pReturnValue, int *pErrorCode);
int MC_IsCardMounted__FPv(GCMemoryUnitManager* pManager);
void MC_CompleteCommand__FPvii(GCMemoryUnitManager* pManager, int returnVal, int errorCode);
int MC_RequestNewCommand__FPvi(GCMemoryUnitManager* pManager, int newCommand);

int MC_GetSlotOfUnit__FPci(GCMemoryUnitManager* pManager, int slot);
int MC_GetUnitOfSlot__FPci(GCMemoryUnitManager* pManager, int slot);
void MC_MakeSavedGameFileName__FPciiPc(GCMemoryUnitManager* pManager, int type, int index, char* pName);
const char* MC_GetCommandName__FPcUi(GCMemoryUnitManager* pManager, unsigned int command);
void MC_SetRequestedCommandHandler__FPci(GCMemoryUnitManager* pManager, int newCommand);
int MC_LoadResourceFile__FP19GCMemoryUnitManagerPc(GCMemoryUnitManager* pManager, char* pFileName);
void MC_Update__FP19GCMemoryUnitManager(GCMemoryUnitManager* pManager);
s32 CARDUnmount(s32 chan);
s32 CARDGetSerialNo(s32 chan, s64* pSerialNumber);
void x_free__FPv(void* pMemory);
void __builtin_delete(void* pMemory);
void* x_memset__FPvii(void* pMemory, int value, int size);

void MC_MountHandler__FP19GCMemoryUnitManager(GCMemoryUnitManager* pManager);
void MC_FormatHandler__FP19GCMemoryUnitManager(GCMemoryUnitManager* pManager);
void MC_SaveGameHandler__FP19GCMemoryUnitManager(GCMemoryUnitManager* pManager);
void MC_LoadGameHandler__FP19GCMemoryUnitManager(GCMemoryUnitManager* pManager);
void MC_DeleteGameHandler__FP19GCMemoryUnitManager(GCMemoryUnitManager* pManager);

// A pointer to a method, as the compiler stores it. The handlers of the commands 1 to 5.
struct HandlerWords {
    short delta;
    short index;
    void (*function)(GCMemoryUnitManager*);
};
static inline HandlerWords& Words(CommandHandler& handler) { return reinterpret_cast<HandlerWords&>(handler); }
extern const HandlerWords lbl_80258304[5] = {
    {0, -1, MC_MountHandler__FP19GCMemoryUnitManager},
    {0, -1, MC_FormatHandler__FP19GCMemoryUnitManager},
    {0, -1, MC_SaveGameHandler__FP19GCMemoryUnitManager},
    {0, -1, MC_LoadGameHandler__FP19GCMemoryUnitManager},
    {0, -1, MC_DeleteGameHandler__FP19GCMemoryUnitManager},
};
extern const char lbl_8025832C[] = "Trying to get Free blocks and files for when there is no active memory card.";
extern const char lbl_8025837C[] = "%s has been mounted, now checking...\n";

extern const char lbl_802583C0[];   // "%s was Removed"
extern const char lbl_802583D0[];   // "%s%d"
extern const char* s_CommandNames[6]; // the names of the commands
extern const char* s_UnknownCommandName;

// 0x800084BC: debug output, removed in the retail build
void MC_PRINT__FUcPce(const char*, ...)
{
}

}

// 0x80008508
// Name INFERRED (not recovered): describes what the code does.
GCMemoryUnitManager::GCMemoryUnitManager(char* pName)
{
    MC_PRINT__FUcPce(lbl_80258178);
    CARDInit();
    units[0].id = 0;
    x_sprintf__FPcPCce(units[0].name, lbl_80258150, 'A');
    pWork = x_fn_malloc__FiPCci(CARD_WORK_SIZE, lbl_80258174, 0);
    handler = 0;
    command = 0;
    bCompleted = 1;
    bWaitingForAcknowledge = 0;
    unknown52 = 0;
    unknown56 = 0;
    unknown60 = -1;
    nTypes = 0;
    pTypes = 0;
    pSaved = 0;
    type = 0;
    index = 0;
    pActive = 0;
    slot = -1;
    io.Reset();
    x_strncpy__FPcPCcUi(title, pName, sizeof(title));
    MC_SetComment__FPvPCc(this, lbl_80258188);
    bScanning = 0;
    unknown64 = 0;
}

static inline s32 ReadFile(void* pBuffer, s32 size, s32 count, s32 file)
{
    return _STDIO_Read(file, pBuffer, size * count) / size;
}

extern "C" {

// 0x8000868C: load the resource file with the save game types and the icons
// Name INFERRED (not recovered): describes what the code does.
s32 MC_LoadResourceFile__FP19GCMemoryUnitManagerPc(GCMemoryUnitManager* pManager, char* pFileName)
{
    ResourceHeader header;
    char* pResource = 0;
    s32 bSuccess = 0;

    MC_PRINT__FUcPce(lbl_80258198);
    s32 file = _STDIO_Open(pFileName, lbl_802581A8);
    if (file)
    {
        if (ReadFile(&header, sizeof(header), 1, file) == 1)
        {
            if (header.platform == 1)
            {
                pResource = (char*)__nwa__FUi(header.fileSize);
                _STDIO_Seek(file, 0, 0);
                if (ReadFile(pResource, header.fileSize, 1, file) == 1)
                {
                    pManager->nTypes = header.nTypes;
                    pManager->pTypes = (SaveGameType*)__nwa__FUi(header.nTypes * sizeof(SaveGameType));
                    x_memcpy_pointer(pManager->pTypes, pResource + header.typesOffset, pManager->nTypes * sizeof(SaveGameType));
                    pManager->pSaved = (SavedGames*)__nwa__FUi(pManager->nTypes * sizeof(SavedGames));
                    MC_ClearAvailableGamesList__FPc(pManager);
                    MC_SetIconData__FPcPCiPCv(pManager, (const int*)(pResource + header.iconOffset), pResource + header.iconPaletteOffset);
                    bSuccess = 1;
                }
                else
                {
                    MC_PRINT__FUcPce(lbl_802581AC);
                }
            }
            else
            {
                MC_PRINT__FUcPce(lbl_802581D0);
            }
        }
        else
        {
            MC_PRINT__FUcPce(lbl_802581F4);
        }
    }
    else
    {
        MC_PRINT__FUcPce(lbl_80258218, pFileName);
    }

    if (file)
        _STDIO_Close(file);
    if (pResource)
        __builtin_vec_delete(pResource);

    if (bSuccess)
    {
        MC_PRINT__FUcPce(lbl_8025823C);
        pManager->bInitialized = 1;
    }
    else
    {
        MC_PRINT__FUcPce(lbl_80258258);
    }
    return bSuccess;
}

// 0x80008894: look for inserted and removed cards, or continue the current command
// Name INFERRED (not recovered): describes what the code does.
void MC_Update__FP19GCMemoryUnitManager(GCMemoryUnitManager* pManager)
{
    if (!MC_IsCommandInProgress__FPc(pManager))
    {
        for (u32 i = 0; i < 1; i++)
        {
            MemoryUnit* pUnit = &pManager->units[i];
            s32 result = CARDProbeEx(MC_GetSlotOfUnit__FPci(pManager, pUnit->id), &pUnit->totalSize, &pUnit->sectorSize);
            pUnit->totalSize <<= 17;
            if (result == CARD_READY || result == CARD_WRONGDEVICE)
            {
                if (!pUnit->bConnected)
                {
                    MC_ProcessCardConnected__FiPc(pManager, pUnit);
                    if (result == CARD_WRONGDEVICE)
                        pUnit->bMemoryCard = 1;
                }
            }
            else if (pUnit->bConnected)
            {
                MC_ProcessCardDisconnected__FPcPc(pManager, pUnit);
            }
        }
    }
    else if (!pManager->pActive)
    {
        MC_CompleteCommand__FPvii(pManager, 0, MU_NOT_CONNECTED);
    }
    else if (pManager->handler)
    {
        (pManager->*pManager->handler)();
    }
}

// 0x800089A8: command 1, mount the card and list its saved games
// Name INFERRED (not recovered): describes what the code does.
void MC_MountHandler__FP19GCMemoryUnitManager(GCMemoryUnitManager* pManager)
{
    switch (pManager->state)
    {
    case 0:
        if (pManager->IsConnected())
        {
            if (pManager->pActive->bMemoryCard)
            {
                if (!pManager->pActive->bMounted)
                    pManager->state = 1;
            }
            else
            {
                pManager->Finish(0, MU_WRONG_DEVICE);
            }
        }
        else
        {
            pManager->Finish(0, MU_NOT_CONNECTED);
        }
        break;

    case 1:
        CARDMountAsync(pManager->slot, pManager->pWork, MC_CardRemovedCallback__Fii, 0);
        pManager->state = 2;
        break;

    case 2:
    {
        s32 bMounted = 0;
        s32 error = MU_OK;
        pManager->result = CARDGetResultCode(pManager->slot);
        if (pManager->result == CARD_BUSY)
            break;
        switch (pManager->result)
        {
        case CARD_READY:
        case CARD_BROKEN:
        case CARD_ENCODING:
            pManager->pActive->bMounted = 1;
            bMounted = 1;
            break;
        case CARD_BUSY:
        case CARD_WRONGDEVICE:
        case CARD_NOCARD:
        case CARD_IOERROR:
        case CARD_FATAL_ERROR:
            error = MC_ConvertCardResult__FP19GCMemoryUnitManageri(pManager, pManager->result);
            break;
        default:
            error = MU_FATAL;
            break;
        }
        if (bMounted)
        {
            MC_PRINT__FUcPce(lbl_8025837C, pManager->pActive->name);
            CARDCheckAsync(pManager->slot, 0);
            pManager->state = 3;
            pManager->subState = 0;
        }
        else
        {
            pManager->Finish(0, error);
        }
        break;
    }

    case 3:
    {
        s32 error = MU_OK;
        s32 bChecked = 0;
        pManager->result = CARDGetResultCode(pManager->slot);
        if (pManager->result == CARD_BUSY)
            break;
        switch (pManager->result)
        {
        case CARD_READY:
            bChecked = 1;
            pManager->pActive->bFormatted = 1;
            break;
        case CARD_ENCODING:
            bChecked = 1;
            error = MU_WRONG_ENCODING;
            break;
        case CARD_BROKEN:
            bChecked = 1;
            error = MU_BROKEN;
            break;
        case CARD_BUSY:
        case CARD_WRONGDEVICE:
        case CARD_NOCARD:
        case CARD_IOERROR:
        case CARD_FATAL_ERROR:
            error = MC_ConvertCardResult__FP19GCMemoryUnitManageri(pManager, pManager->result);
            break;
        default:
            error = MU_FATAL;
            break;
        }
        if (!bChecked)
        {
            pManager->Finish(0, error);
        }
        else if (error == MU_OK)
        {
            pManager->state = 4;
            pManager->subState = 0;
        }
        else
        {
            pManager->Finish(0, error);
        }
        break;
    }

    case 4:
        if (MC_MountHandlerGetSavedGames__FP19GCMemoryUnitManager(pManager))
        {
            pManager->state = 5;
            pManager->subState = 0;
        }
        break;

    case 5:
    {
        s32 error = MU_OK;
        pManager->UpdateFreeSpace();
        if (pManager->pActive->bScanned && pManager->pActive->id != -1)
            error = MC_CompareSerialNumber__FPc(pManager);
        else
            error = MC_StoreSerialNumber__FPc(pManager);
        pManager->Finish(1, error);
        break;
    }
    }
}

// 0x80008D8C: read the comment of every saved game; true when all are done
// Name INFERRED (not recovered): describes what the code does.
s32 MC_MountHandlerGetSavedGames__FP19GCMemoryUnitManager(GCMemoryUnitManager* pManager)
{
    s32 error;

    switch (pManager->subState)
    {
    case 0:
        pManager->type = 0;
        pManager->index = 0;
        pManager->subState = 1;
        MC_ClearAvailableGamesList__FPc(pManager);
        break;

    case 1:
        if (pManager->index == pManager->pTypes[pManager->type].maxSaves)
        {
            pManager->type++;
            if (pManager->type == pManager->nTypes)
            {
                pManager->subState = 8;
                break;
            }
            pManager->index = 0;
        }
        pManager->subState = 2;
        break;

    case 2:
    {
        s32 result = MC_OpenSavedGameFile__FP19GCMemoryUnitManageri(pManager, 0);
        switch (result)
        {
        case MU_OK:
            pManager->subState = 3;
            break;
        case MU_NO_FILE:
        case MU_NO_PERMISSION:
            pManager->subState = 7;
            break;
        default:
            pManager->Finish(0, result);
            break;
        }
        break;
    }

    case 3:
    {
        s32 result = MC_PrepareTransfer__FP19GCMemoryUnitManagerii(pManager, 0, 1);
        if (result == MU_OK)
            pManager->subState = 4;
        else
            pManager->Finish(0, result);
        break;
    }

    case 4:
        if (MC_ContinueRead__FP19GCMemoryUnitManagerPi(pManager, &error))
        {
            if (error == MU_OK)
            {
                x_strncpy__FPcPCcUi(pManager->comment, pManager->io.pData + 32, sizeof(pManager->comment));
                SingleSavedGameInfo* pInfo = &pManager->pSaved[pManager->type].games[pManager->index];
                pInfo->mbValid = 1;
                pInfo->mSaveGameType = pManager->type;
                pInfo->mSaveGameTypeIndex = pManager->index;
                x_memcpy_pointer(pInfo->mSaveGameTitle, pManager->comment, 31);
                pInfo->mSaveGameTitle[31] = 0;
                pManager->subState = 7;
            }
            else
            {
                pManager->Finish(0, error);
            }
            pManager->CloseFile();
        }
        break;

    case 7:
        pManager->index++;
        pManager->subState = 1;
        break;

    case 8:
        return 1;
    }
    return 0;
}

// 0x80008FE8: command 2, format the card
// Name INFERRED (not recovered): describes what the code does.
void MC_FormatHandler__FP19GCMemoryUnitManager(GCMemoryUnitManager* pManager)
{
    switch (pManager->state)
    {
    case 0:
        pManager->result = CARDFormatAsync(pManager->slot, 0);
        pManager->state = 1;
        break;

    case 1:
        pManager->result = CARDGetResultCode(pManager->slot);
        if (pManager->result == CARD_BUSY)
            break;
        switch (pManager->result)
        {
        case CARD_READY:
            pManager->pActive->bFormatted = 1;
            pManager->Finish(1, MU_OK);
            break;
        case CARD_BUSY:
        case CARD_NOCARD:
        case CARD_IOERROR:
        case CARD_BROKEN:
        case CARD_ENCODING:
        case CARD_FATAL_ERROR:
            pManager->Finish(0, MC_ConvertCardResult__FP19GCMemoryUnitManageri(pManager, pManager->result));
            break;
        default:
            pManager->Finish(0, MU_FATAL);
            break;
        }
        break;
    }
}

// 0x800090F8: command 3, save a game
// Name INFERRED (not recovered): describes what the code does.
void MC_SaveGameHandler__FP19GCMemoryUnitManager(GCMemoryUnitManager* pManager)
{
    s32 error;

    switch (pManager->state)
    {
    case 0:
        if (pManager->pSaved[pManager->type].games[pManager->index].mbValid)
        {
            pManager->Finish(0, MU_EXISTS);
        }
        else
        {
            s32 result = MC_OpenSavedGameFile__FP19GCMemoryUnitManageri(pManager, 1);
            if (result == MU_OK)
            {
                result = MC_PrepareTransfer__FP19GCMemoryUnitManagerii(pManager, 1, 0);
                if (result == MU_OK)
                    pManager->state = 1;
                else
                    pManager->Finish(0, result);
            }
            else
            {
                pManager->Finish(0, result);
            }
        }
        break;

    case 1:
        if (MC_ContinueWrite__FP19GCMemoryUnitManagerPi(pManager, &error))
        {
            if (error == MU_OK)
            {
                SingleSavedGameInfo* pInfo = &pManager->pSaved[pManager->type].games[pManager->index];
                pInfo->mbValid = 1;
                pInfo->mSaveGameType = pManager->type;
                pInfo->mSaveGameTypeIndex = pManager->index;
                x_strncpy__FPcPCcUi(pInfo->mSaveGameTitle, pManager->comment, sizeof(pInfo->mSaveGameTitle));
                pManager->UpdateFreeSpace();
                pManager->state = 2;
            }
            else
            {
                pManager->Finish(0, error);
            }
            CARDSetStatus(pManager->slot, pManager->io.file.fileNo, &pManager->io.stat);
            pManager->CloseFile();
        }
        break;

    case 2:
    {
        f64 elapsed = x_GetTime__Fv() - pManager->startTime;
        if (MC_IsActiveUnitConnected__FPv(_gpGCNMemoryUnitManager))
        {
            if (elapsed > 1.0)
                pManager->Finish(1, MU_OK);
        }
        else
        {
            pManager->Finish(1, MU_NOT_CONNECTED);
        }
        break;
    }
    }
}

// 0x800093AC: command 4, load a game
// Name INFERRED (not recovered): describes what the code does.
void MC_LoadGameHandler__FP19GCMemoryUnitManager(GCMemoryUnitManager* pManager)
{
    s32 error;

    switch (pManager->state)
    {
    case 0:
    {
        s32 result = MC_OpenSavedGameFile__FP19GCMemoryUnitManageri(pManager, 0);
        if (result == MU_OK)
        {
            result = MC_PrepareTransfer__FP19GCMemoryUnitManagerii(pManager, 0, 0);
            if (result == MU_OK)
                pManager->state = 1;
            else
                pManager->Finish(0, result);
        }
        else
        {
            pManager->Finish(0, result);
        }
        break;
    }

    case 1:
        if (MC_ContinueRead__FP19GCMemoryUnitManagerPi(pManager, &error))
        {
            if (error == MU_OK)
            {
                pManager->UpdateFreeSpace();
                pManager->state = 2;
            }
            else
            {
                pManager->Finish(0, error);
            }
            pManager->CloseFile();
        }
        break;

    case 2:
    {
        f64 elapsed = x_GetTime__Fv() - pManager->startTime;
        if (MC_IsActiveUnitConnected__FPv(_gpGCNMemoryUnitManager))
        {
            if (elapsed > 0.1)
                pManager->Finish(1, MU_OK);
        }
        else
        {
            pManager->Finish(1, MU_NOT_CONNECTED);
        }
        break;
    }
    }
}

// 0x800095D0: command 5, delete a saved game
// Name INFERRED (not recovered): describes what the code does.
void MC_DeleteGameHandler__FP19GCMemoryUnitManager(GCMemoryUnitManager* pManager)
{
    switch (pManager->state)
    {
    case 0:
        pManager->result = CARDDeleteAsync(pManager->slot, pManager->io.fileName, 0);
        pManager->state = 1;
        break;

    case 1:
    {
        s32 result = CARDGetResultCode(pManager->slot);
        pManager->result = result;
        if (result == CARD_BUSY)
            break;
        switch (result)
        {
        case CARD_READY:
            pManager->state = 2;
            pManager->UpdateFreeSpace();
            break;
        case CARD_BUSY:
        case CARD_NOCARD:
        case CARD_NOFILE:
        case CARD_IOERROR:
        case CARD_BROKEN:
        case CARD_NOPERM:
        case CARD_ENCODING:
        case CARD_FATAL_ERROR:
            pManager->Finish(0, MC_ConvertCardResult__FP19GCMemoryUnitManageri(pManager, pManager->result));
            break;
        }
        break;
    }

    case 2:
    {
        f64 elapsed = x_GetTime__Fv() - pManager->startTime;
        s32 none = -1;
        if (MC_IsActiveUnitConnected__FPv(_gpGCNMemoryUnitManager))
        {
            if (elapsed > 0.1)
            {
                pManager->pSaved[pManager->type].Set(pManager->index, 0, none, none);
                pManager->Finish(1, MU_OK);
            }
        }
        else
        {
            pManager->Finish(1, MU_NOT_CONNECTED);
        }
        break;
    }
    }
}

// 0x8000982C: the error code for a result of the card library
// Name INFERRED (not recovered): describes what the code does.
s32 MC_ConvertCardResult__FP19GCMemoryUnitManageri(GCMemoryUnitManager*, s32 result)
{
    switch (result)
    {
    case CARD_READY:
        return MU_OK;
    case CARD_BUSY:
        return MU_BUSY;
    case CARD_WRONGDEVICE:
        return MU_NOT_A_CARD;
    case CARD_NOCARD:
        return MU_NOT_CONNECTED;
    case CARD_NOFILE:
        return MU_NO_FILE;
    case CARD_IOERROR:
        return MU_IO_ERROR;
    case CARD_BROKEN:
        return MU_BROKEN;
    case CARD_EXIST:
        return MU_EXISTS;
    case CARD_NOENT:
        return MU_NO_ENTRY;
    case CARD_INSSPACE:
        return MU_NO_SPACE;
    case CARD_NOPERM:
        return MU_NO_PERMISSION;
    case CARD_LIMIT:
        return MU_LIMIT;
    case CARD_NAMETOOLONG:
        return MU_NAME_TOO_LONG;
    case CARD_ENCODING:
        return MU_WRONG_ENCODING;
    case CARD_CANCELED:
    case CARD_FATAL_ERROR:
        return MU_FATAL;
    default:
        return MU_FATAL;
    }
}

// 0x80009924: prepare to read or write the open file
// Name INFERRED (not recovered): describes what the code does.
s32 MC_PrepareTransfer__FP19GCMemoryUnitManagerii(GCMemoryUnitManager* pManager, s32 bWrite, s32 bHeaderOnly)
{
    CARDFileInfo* pFile = &pManager->io.file;
    CARDStat* pStat = &pManager->io.stat;
    s32 result;

    pManager->io.sector = 0;
    pManager->io.sectorOffset = 0;
    pManager->io.dataOffset = 0;
    pManager->io.cardOffset = 0;
    pManager->io.passSize = 0;
    pManager->io.bHeaderOnly = bHeaderOnly;

    if (bWrite)
    {
        result = CARDGetStatus(pManager->slot, pFile->fileNo, pStat);
        if (result)
            return MC_CheckTransferResult__FPci(pManager, result);

        pStat->bannerFormat &= 0xF8;
        pStat->commentAddr = 0;
        pStat->iconAddr = 64;
        for (s32 i = 0; i < pManager->icon.nIcons; i++)
        {
            pStat->iconFormat = (pStat->iconFormat & ~(3 << (i * 2))) | (1 << (i * 2));
            pStat->iconSpeed = (pStat->iconSpeed & ~(3 << (i * 2))) | (pManager->icon.speed << (i * 2));
        }

        s32 left;
        MC_AppendToSector__FPcPCviPi(pManager, pManager->title, sizeof(pManager->title), &left);
        MC_AppendToSector__FPcPCviPi(pManager, pManager->comment, sizeof(pManager->comment), &left);
        MC_AppendToSector__FPcPCviPi(pManager, pManager->icon.pData, pManager->icon.size, &left);
        pManager->io.headerLeft = pManager->icon.size - left;
        pManager->io.dataLeft = pManager->io.dataSize;
        pManager->io.bSectorDone = 0;
        pManager->io.state = 2;
    }
    else
    {
        result = CARDGetStatus(pManager->slot, pFile->fileNo, pStat);
        if (result)
            return MC_CheckTransferResult__FPci(pManager, result);

        if (bHeaderOnly)
        {
            pManager->io.sectorOffset = 0;
            pManager->io.dataLeft = 64;
        }
        else
        {
            pManager->io.sectorOffset = pStat->offsetData;
            pManager->io.dataLeft = pManager->io.dataSize;
        }
        pManager->io.bSectorDone = 1;
        pManager->io.state = 0;
    }
    return MU_OK;
}

// 0x80009AE0: open or create the file of the current saved game
// Name INFERRED (not recovered): describes what the code does.
s32 MC_OpenSavedGameFile__FP19GCMemoryUnitManageri(GCMemoryUnitManager* pManager, s32 bCreate)
{
    s32 result;

    x_sprintf__FPcPCce(pManager->io.fileName, lbl_802583D0, pManager->pTypes[pManager->type].name, pManager->index);
    pManager->io.dataSize = pManager->GetDataSize(pManager->type);
    pManager->io.bCreate = bCreate;
    if (bCreate)
    {
        if (pManager->GetRequiredBlocks(pManager->type, &pManager->io.fileSize) == MU_OK)
        {
            pManager->io.fileSize *= CARD_SECTOR_SIZE;
            result = CARDCreate(pManager->slot, pManager->io.fileName, pManager->io.fileSize, &pManager->io.file);
        }
        else
        {
            return MU_NO_SPACE;
        }
    }
    else
    {
        result = CARDOpen(pManager->slot, pManager->io.fileName, &pManager->io.file);
    }
    pManager->result = result;
    return MC_CheckOpenResult__FPci(pManager, result);
}

// 0x80009C10: continue reading; true when it has ended
// Name INFERRED (not recovered): describes what the code does.
s32 MC_ContinueRead__FP19GCMemoryUnitManagerPi(GCMemoryUnitManager* pManager, s32* pError)
{
    switch (pManager->io.state)
    {
    case 0:
        pManager->result = CARDReadAsync(&pManager->io.file, pManager->io.pSector, CARD_SECTOR_SIZE, pManager->io.cardOffset, 0);
        pManager->io.state = 1;
        break;

    case 1:
    {
        s32 result = CARDGetResultCode(pManager->slot);
        pManager->result = result;
        if (result == CARD_BUSY)
            break;
        if (result == CARD_READY)
        {
            pManager->io.sector++;
            pManager->io.cardOffset = pManager->io.sector * CARD_SECTOR_SIZE;
            if (pManager->io.sectorOffset >= CARD_SECTOR_SIZE)
            {
                pManager->io.sectorOffset -= CARD_SECTOR_SIZE;
                pManager->io.bSectorDone = 1;
            }
            else
            {
                char* pDest = pManager->io.pData + pManager->io.dataOffset;
                s32 left = CARD_SECTOR_SIZE - pManager->io.sectorOffset;
                s32 size = pManager->io.dataLeft;
                if (size > left)
                    size = left;
                x_memcpy_pointer(pDest, pManager->io.pSector + pManager->io.sectorOffset, size);
                pManager->io.bSectorDone = left == size;
                pManager->io.dataLeft -= size;
                pManager->io.dataOffset += size;
                pManager->io.sectorOffset = 0;
            }
            if (pManager->io.dataLeft == 0)
            {
                *pError = MU_OK;
                return 1;
            }
            if (pManager->io.dataLeft > 0)
                pManager->io.state = 0;
        }
        else
        {
            *pError = MC_CheckTransferResult__FPci(pManager, result);
            return 1;
        }
        break;
    }
    }
    return 0;
}

// 0x80009D6C: continue writing; true when it has ended
// Name INFERRED (not recovered): describes what the code does.
s32 MC_ContinueWrite__FP19GCMemoryUnitManagerPi(GCMemoryUnitManager* pManager, s32* pError)
{
    switch (pManager->io.state)
    {
    case 2:
        if (pManager->io.dataLeft)
        {
            if (pManager->io.headerLeft)
            {
                char* pSource = pManager->icon.pData + (pManager->icon.size - pManager->io.headerLeft);
                s32 left = CARD_SECTOR_SIZE - pManager->io.sectorOffset;
                s32 size = pManager->io.headerLeft;
                if (size > left)
                    size = left;
                x_memcpy_pointer(pManager->io.pSector + pManager->io.sectorOffset, pSource, size);
                pManager->io.bSectorDone = left == size;
                pManager->io.sectorOffset += size;
                pManager->io.headerLeft -= size;
            }
            if (!pManager->io.bSectorDone)
            {
                char* pSource = pManager->io.pData + pManager->io.dataOffset;
                s32 left = CARD_SECTOR_SIZE - pManager->io.sectorOffset;
                s32 size = pManager->io.dataLeft;
                if (size > left)
                    size = left;
                pManager->io.passSize = size;
                x_memcpy_pointer(pManager->io.pSector + pManager->io.sectorOffset, pSource, size);
                pManager->io.bSectorDone = left == size;
                pManager->io.sectorOffset += size;
            }
            if (pManager->io.bSectorDone || pManager->io.dataLeft == pManager->io.passSize)
            {
                pManager->io.cardOffset = pManager->io.sector * CARD_SECTOR_SIZE;
                pManager->result = CARDWriteAsync(&pManager->io.file, pManager->io.pSector, CARD_SECTOR_SIZE, pManager->io.cardOffset, 0);
                pManager->io.state = 3;
            }
            break;
        }
        // fall through

    case 3:
    {
        s32 result = CARDGetResultCode(pManager->slot);
        pManager->result = result;
        if (result == CARD_BUSY)
            break;
        if (result == CARD_READY)
        {
            pManager->io.sector++;
            pManager->io.dataLeft -= pManager->io.passSize;
            pManager->io.dataOffset += pManager->io.passSize;
            pManager->io.sectorOffset = 0;
            if (pManager->io.dataLeft == 0)
            {
                *pError = MU_OK;
                return 1;
            }
            if (pManager->io.dataLeft > 0)
                pManager->io.state = 2;
        }
        else
        {
            *pError = MC_CheckTransferResult__FPci(pManager, result);
            return 1;
        }
        break;
    }
    }
    return 0;
}

}

extern "C" {
extern const char lbl_802583C0[] = "%s was Removed";
extern const char lbl_802583D0[] = "%s%d";
const char* s_CommandNames[6] = {"GCMU_CMD_NONE", "GCMU_CMD_MOUNT", "GCMU_CMD_FORMAT", "GCMU_CMD_SAVE", "GCMU_CMD_LOAD", "GCMU_CMD_DELETE"};
const char* s_UnknownCommandName = "UNKNOWN_CMD";

// 0x80009F5C
int MEMORY_UNIT_Create__FPc(char *appName)
{
    _gpGCNMemoryUnitManager = new GCMemoryUnitManager(appName);
    if (_gpGCNMemoryUnitManager) {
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
    if (_gpGCNMemoryUnitManager && _gpGCNMemoryUnitManager->bScanning) {
        MC_Update__FP19GCMemoryUnitManager(_gpGCNMemoryUnitManager);
    }
}

// 0x8000A068
void MEMORY_UNIT_EnableScanning__Fv(void)
{
    _gpGCNMemoryUnitManager->bScanning = 1;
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
    return MC_SelectActiveUnit__FPviPUci(_gpGCNMemoryUnitManager, unitId, (char*)buf, size);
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
    return MC_SaveGame__FPviiPvPc(_gpGCNMemoryUnitManager, type, offset, (char*)data, browserInfo);
}

// 0x8000A2A0
int MEMORY_UNIT_LoadGame__FiiPv(int type, int offset, void *data)
{
    return MC_LoadGame__FPviiPv(_gpGCNMemoryUnitManager, type, offset, (char*)data);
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

// 0x8000A424
// Name INFERRED (not recovered): describes what the code does.
void MC_ReleaseIconData__FPv(IconData* pIcon)
{
    if (pIcon->pData) {
        __builtin_vec_delete(pIcon->pData);
        pIcon->pData = 0;
        pIcon->size = 0;
    }
}

// 0x8000A468
// Name INFERRED (not recovered): describes what the code does.
void MC_ResetUnit__FPv(MemoryUnit* pUnit)
{
    pUnit->bConnected = 0;
    pUnit->bFormatted = 0;
    pUnit->bMounted = 0;
    pUnit->totalSize = 0;
    pUnit->sectorSize = 0;
    pUnit->freeBytes = 0;
    pUnit->freeBlocks = 0;
    pUnit->freeFiles = 0;
}

// 0x8000A490
// Name INFERRED (not recovered): describes what the code does.
void MC_CardRemovedCallback__Fii(int slot, int result)
{
    int unitId = MC_GetUnitOfSlot__FPci(_gpGCNMemoryUnitManager, slot);
    MC_ProcessCardDisconnected__FPcPc(_gpGCNMemoryUnitManager, &_gpGCNMemoryUnitManager->units[unitId]);
}

// 0x8000A4D8
// Name INFERRED (not recovered): describes what the code does.
void MC_DestroyManager__FPvi(GCMemoryUnitManager* pManager, int flags)
{
    MC_PRINT__FUcPce(lbl_80258270);
    if (pManager->pWork) {
        x_free__FPv(pManager->pWork);
        pManager->pWork = 0;
    }
    if (pManager->pTypes) {
        delete[] pManager->pTypes;
        pManager->pTypes = 0;
        pManager->nTypes = 0;
    }
    if (pManager->pSaved) {
        delete[] pManager->pSaved;
        pManager->pSaved = 0;
    }
    MC_ReleaseIconData__FPv(&pManager->icon);
    if (pManager->io.pSector) {
        x_free__FPv(pManager->io.pSector);
        pManager->io.pSector = 0;
    }
    if (flags & 1) {
        __builtin_delete(pManager);
    }
}

// 0x8000A590
// Name INFERRED (not recovered): describes what the code does.
void MC_SetComment__FPvPCc(GCMemoryUnitManager* pManager, const char *pBrowserInfo)
{
    char *comment = pManager->comment;
    x_memset__FPvii(comment, 0, 32);
    x_strncpy__FPcPCcUi(comment, pBrowserInfo, 32);
}

// 0x8000A5DC
void SetName__13GCNMemoryUnitFPc(GCMemoryUnitManager* pManager, char *pName)
{
    x_strncpy__FPcPCcUi(pManager->title, pName, 32);
}

// 0x8000A604
// Name INFERRED (not recovered): describes what the code does.
int MC_IsUnitConnected__FPvi(GCMemoryUnitManager* pManager, int unitId)
{
    return pManager->units[unitId].bConnected;
}

// 0x8000A614
// Name INFERRED (not recovered): describes what the code does.
int MC_IsActiveUnitConnected__FPv(GCMemoryUnitManager* pManager)
{
    if (!pManager->pActive) return 0;
    return pManager->pActive->bConnected;
}

// 0x8000A62C
// Name INFERRED (not recovered): describes what the code does.
int MC_EnableSerialCheck__FPvi(GCMemoryUnitManager* pManager, int unitId)
{
    if (unitId == 0) {
        pManager->units[0].bScanned = 1;
        return 1;
    }
    if (unitId == -1) {
        if (pManager->pActive) {
            pManager->units[pManager->pActive->id].bScanned = 1;
            return 1;
        }
    }
    return 0;
}

// 0x8000A680
// Name INFERRED (not recovered): describes what the code does.
int MC_DisableSerialCheck__FPvi(GCMemoryUnitManager* pManager, int unitId)
{
    if (unitId == 0) {
        pManager->units[0].bScanned = 0;
        return 1;
    }
    if (unitId == -1) {
        if (pManager->pActive) {
            pManager->units[pManager->pActive->id].bScanned = 0;
            return 1;
        }
    }
    return 0;
}

// 0x8000A6D0
// Name INFERRED (not recovered): describes what the code does.
int MC_GetFreeBlocks__FPv(GCMemoryUnitManager* pManager)
{
    if (!pManager->pActive) return 0;
    return pManager->pActive->freeBlocks;
}

// 0x8000A6E8
// Name INFERRED (not recovered): describes what the code does.
int MC_GetFreeFiles__FPv(GCMemoryUnitManager* pManager)
{
    if (!pManager->pActive) return 0;
    return pManager->pActive->freeFiles;
}

// 0x8000A700
// Name INFERRED (not recovered): describes what the code does.
int MC_SelectActiveUnit__FPviPUci(GCMemoryUnitManager* pManager, int unitId, char *buf, int size)
{
    if (pManager->units[unitId].bConnected) {
        if (MC_IsCommandInProgress__FPc(pManager) == 0) {
            if (unitId == 0) {
                MemoryUnit* active = pManager->pActive;
                if (active == 0) {
                    pManager->pActive = &pManager->units[0];
                    pManager->slot = MC_GetSlotOfUnit__FPci(pManager, 0);
                    pManager->io.pData = buf;
                    pManager->io.bufferSize = size;
                    int res = MC_RequestNewCommand__FPvi(pManager, 1);
                    if (res != 0) {
                        if (res != 7) {
                            MC_ReleaseActiveUnit__FPv(pManager);
                        }
                    }
                    return res;
                } else if (active != &pManager->units[0]) {
                    return 2;
                } else if (active->bFormatted == 0) {
                    return 7;
                } else if (active->bScanned != 0) {
                    return MC_CompareSerialNumber__FPc(pManager);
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
int MC_ReleaseActiveUnit__FPv(GCMemoryUnitManager* pManager)
{
    if (pManager->pActive != 0) {
        do {
            int r = CARDUnmount(pManager->slot);
            pManager->result = r;
        } while (pManager->result == -1);
        MemoryUnit* act = pManager->pActive;
        act->bMounted = 0;
        pManager->pActive = 0;
        pManager->slot = -1;
        MC_ClearAvailableGamesList__FPc(pManager);
        if (MC_IsCommandInProgress__FPc(pManager)) {
            MC_CompleteCommand__FPvii(pManager, 0, 5);
        }
        return 0;
    }
    return 1;
}

// 0x8000A8A4
// Name INFERRED (not recovered): describes what the code does.
int MC_GetRequiredBlocks__FPviPii(GCMemoryUnitManager* pManager, int saveType, int *pRequiredBlocks, int worstCase)
{
    int type = saveType;
    int sectorSize;
    if (worstCase == 0) {
        MemoryUnit* active = pManager->pActive;
        if (active == 0) {
            *pRequiredBlocks = 0;
            return 1;
        }
        sectorSize = active->sectorSize;
    } else {
        sectorSize = 0x2000;
    }
    int overhead = (pManager->icon.nIcons << 10) + 0x240;
    int dataSize = pManager->pTypes[type].dataSize;
    int total = overhead + dataSize;
    total += sectorSize - (total % sectorSize);
    *pRequiredBlocks = total / sectorSize;
    if (worstCase == 0) {
        MemoryUnit* active = pManager->pActive;
        if (*pRequiredBlocks <= active->freeBlocks) {
            return 0;
        }
    }
    return 0xe;
}

// 0x8000A92C
// Name INFERRED (not recovered): describes what the code does.
int MC_GetSavedGameDataSize__FPvi(GCMemoryUnitManager* pManager, int saveType)
{
    return pManager->GetDataSize(saveType);
}

// 0x8000A940
// Name INFERRED (not recovered): describes what the code does.
int MC_FormatCard__FPv(GCMemoryUnitManager* pManager)
{
    int res = MC_RequestNewCommand__FPvi(pManager, 2);
    if (res == 0) return 0;
    return res;
}

// 0x8000A974
// Name INFERRED (not recovered): describes what the code does.
int MC_SaveGame__FPviiPvPc(GCMemoryUnitManager* pManager, int type, int offset, char *data, char *browserInfo)
{
    int res = MC_RequestNewCommand__FPvi(pManager, 3);
    if (res != 0) return res;
    int type_idx = type;
    pManager->index = offset;
    pManager->io.pData = data;
    char *comment = pManager->comment;
    pManager->type = type_idx;
    pManager->io.bufferSize = pManager->pTypes[type_idx].dataSize;
    pManager->io.dataSize = pManager->pTypes[type_idx].dataSize;
    x_memset__FPvii(comment, 0, 32);
    x_strncpy__FPcPCcUi(comment, browserInfo, 32);
    return 0;
}

// 0x8000AA0C
// Name INFERRED (not recovered): describes what the code does.
int MC_LoadGame__FPviiPv(GCMemoryUnitManager* pManager, int type, int offset, char *data)
{
    int res = MC_RequestNewCommand__FPvi(pManager, 4);
    if (res != 0) return res;
    pManager->type = type;
    pManager->index = offset;
    pManager->io.pData = data;
    pManager->io.bufferSize = pManager->pTypes[type].dataSize;
    pManager->io.dataSize = pManager->pTypes[type].dataSize;
    return 0;
}

// 0x8000AA7C
// Name INFERRED (not recovered): describes what the code does.
int MC_DeleteGame__FPvii(GCMemoryUnitManager* pManager, int type, int offset)
{
    int res = MC_RequestNewCommand__FPvi(pManager, 5);
    if (res != 0) return res;
    pManager->type = type;
    pManager->index = offset;
    MC_MakeSavedGameFileName__FPciiPc(pManager, type, offset, pManager->io.fileName);
    return 0;
}

// 0x8000AADC
// Name INFERRED (not recovered): describes what the code does.
int MC_GetSavedGameList__FPviPiPv(GCMemoryUnitManager* pManager, int type, int *pMax, void *pListings)
{
    int ValidCount = 0;
    if (pMax) {
        *pMax = pManager->pTypes[type].maxSaves;
    }
    for (int index = 0; index < 4; index++) {
        if (pManager->pSaved[type].games[index].mbValid) {
            ValidCount++;
        }
    }
    if (ValidCount) {
        *(SavedGames**)pListings = &pManager->pSaved[type];
    } else {
        *(SavedGames**)pListings = 0;
    }
    return ValidCount;
}

// 0x8000AB44
// Name INFERRED (not recovered): describes what the code does.
int MC_IsCommandComplete__FPv(GCMemoryUnitManager* pManager)
{
    int res = 0;
    if (pManager->bCompleted != 0 &&
        pManager->bWaitingForAcknowledge == 1 &&
        pManager->command != 0) {
        res = 1;
    }
    return res;
}

// 0x8000AB78
// Name INFERRED (not recovered): describes what the code does.
int MC_GetLastCommandValues__FPvPiPi(GCMemoryUnitManager* pManager, int *pReturnValue, int *pErrorCode)
{
        if (pManager->bWaitingForAcknowledge) {
        if (pReturnValue) {
            *pReturnValue = pManager->returnValue;
        }
        if (pErrorCode) {
            *pErrorCode = pManager->error;
        }
        pManager->bWaitingForAcknowledge = 0;
        pManager->bCompleted = 1;
        pManager->handler = 0;
        pManager->command = 0;
        return 1;
    } else {
        return 0;
    }
}

// 0x8000ABDC
// Name INFERRED (not recovered): describes what the code does.
int MC_IsCardMounted__FPv(GCMemoryUnitManager* pManager)
{
    return pManager->unknown64;
}

// 0x8000ABE4
// Name INFERRED (not recovered): describes what the code does.
void MC_CompleteCommand__FPvii(GCMemoryUnitManager* pManager, int returnVal, int errorCode)
{
        pManager->bCompleted = 1;
    pManager->bWaitingForAcknowledge = 1;
    pManager->returnValue = returnVal;
    pManager->error = errorCode;
}

// 0x8000ABFC
// Name INFERRED (not recovered): describes what the code does.
int MC_RequestNewCommand__FPvi(GCMemoryUnitManager* pManager, int newCommand)
{
    if (pManager->pActive) {
        if (MC_IsCommandInProgress__FPc(pManager) == 0) {
            pManager->command = newCommand;
            pManager->state = 0;
            pManager->subState = 0;
            pManager->bCompleted = 0;
            pManager->bWaitingForAcknowledge = 0;
            MC_SetRequestedCommandHandler__FPci(pManager, newCommand);
            const char *cmdName = MC_GetCommandName__FPcUi(pManager, newCommand);
            MC_PRINT__FUcPce(lbl_8025827C, cmdName);
            return 0;
        } else {
            const char *cmdName = MC_GetCommandName__FPcUi(pManager, newCommand);
            MC_PRINT__FUcPce(lbl_8025829C, cmdName);
            return 4;
        }
    } else {
        const char *cmdName = MC_GetCommandName__FPcUi(pManager, newCommand);
        MC_PRINT__FUcPce(lbl_802582B8, cmdName);
        return 1;
    }
}

// Name INFERRED (not recovered): describes what the code does.
int MC_IsCommandInProgress__FPc(GCMemoryUnitManager* pManager)
{
    return pManager->command != 0;
}

// Name INFERRED (not recovered): describes what the code does.
void MC_SetRequestedCommandHandler__FPci(GCMemoryUnitManager* pManager, int newCommand)
{
    pManager->startTime = x_GetTime__Fv();
    switch (newCommand) {
    case 1: Words(pManager->handler) = lbl_80258304[0]; break;
    case 2: Words(pManager->handler) = lbl_80258304[1]; break;
    case 3: Words(pManager->handler) = lbl_80258304[2]; break;
    case 4: Words(pManager->handler) = lbl_80258304[3]; break;
    case 5: Words(pManager->handler) = lbl_80258304[4]; break;
    default: Words(pManager->handler) = HandlerWords(); break;
    }
}

// Name INFERRED (not recovered): describes what the code does.
void MC_ProcessCardConnected__FiPc(GCMemoryUnitManager*, MemoryUnit* pUnit)
{
    pUnit->bMemoryCard = pUnit->sectorSize == CARD_SECTOR_SIZE;
    pUnit->bFormatted = 0;
    pUnit->bMounted = 0;
    pUnit->freeFiles = 0;
    pUnit->freeBytes = 0;
    pUnit->freeBlocks = 0;
    pUnit->bConnected = 1;
}

// Name INFERRED (not recovered): describes what the code does.
void MC_ProcessCardDisconnected__FPcPc(GCMemoryUnitManager* pManager, MemoryUnit* pUnit)
{
    if (pUnit == pManager->pActive && pUnit) {
        do {
            pManager->result = CARDUnmount(pManager->slot);
        } while (pManager->result == CARD_BUSY);
        pManager->pActive->bMounted = 0;
        pManager->pActive = 0;
        pManager->slot = -1;
        MC_ClearAvailableGamesList__FPc(pManager);
        if (MC_IsCommandInProgress__FPc(pManager)) MC_CompleteCommand__FPvii(pManager, 0, MU_NOT_CONNECTED);
    }
    MC_PRINT__FUcPce(lbl_802583C0, pUnit->name);
    pUnit->bConnected = 0;
    pUnit->bFormatted = 0;
    pUnit->bMounted = 0;
    pUnit->totalSize = 0;
    pUnit->sectorSize = 0;
    pUnit->freeBytes = 0;
    pUnit->freeBlocks = 0;
    pUnit->freeFiles = 0;
}

// Name INFERRED (not recovered): describes what the code does.
int MC_StoreSerialNumber__FPc(GCMemoryUnitManager* pManager)
{
    MemoryUnit* active = pManager->pActive;
    if (!active) return MU_NOT_SELECTED;
    int result = CARDGetSerialNo(MC_GetSlotOfUnit__FPci(pManager, active->id), &pManager->pActive->serialNumber);
    switch (result) {
    case CARD_READY: break;
    case CARD_BUSY:
    case CARD_NOCARD:
    case CARD_FATAL_ERROR: result = MC_ConvertCardResult__FP19GCMemoryUnitManageri(pManager, result); break;
    default: result = MU_FATAL; break;
    }
    return result;
}

// Name INFERRED (not recovered): describes what the code does.
int MC_CompareSerialNumber__FPc(GCMemoryUnitManager* pManager)
{
    MemoryUnit* active = pManager->pActive;
    if (!active) return MU_NOT_SELECTED;
    s64 serialNumber;
    int result = CARDGetSerialNo(MC_GetSlotOfUnit__FPci(pManager, active->id), &serialNumber);
    switch (result) {
    case CARD_READY:
        if (pManager->pActive->serialNumber != serialNumber) result = 26;
        break;
    case CARD_BUSY:
    case CARD_NOCARD:
    case CARD_FATAL_ERROR: result = MC_ConvertCardResult__FP19GCMemoryUnitManageri(pManager, result); break;
    default: result = MU_FATAL; break;
    }
    return result;
}

// Name INFERRED (not recovered): describes what the code does.
int MC_GetSlotOfUnit__FPci(GCMemoryUnitManager*, int unitId)
{
    int result = -1;
    switch (unitId) {
    case 0: result = 0; break;
    case 1: result = 1; break;
    }
    return result;
}

// Name INFERRED (not recovered): describes what the code does.
int MC_GetUnitOfSlot__FPci(GCMemoryUnitManager*, int slot)
{
    int result = -1;
    switch (slot) {
    case 0: result = 0; break;
    case 1: result = 1; break;
    }
    return result;
}

// Name INFERRED (not recovered): describes what the code does.
void MC_ClearAvailableGamesList__FPc(GCMemoryUnitManager* pManager)
{
    for (int i = 0; i < pManager->nTypes; ++i)
        for (int j = 0; j < 4; ++j) {
            SavedGames* saved = pManager->pSaved;
            saved[i].games[j].mbValid = 0;
            saved[i].games[j].mSaveGameType = -1;
            saved[i].games[j].mSaveGameTypeIndex = -1;
            saved[i].games[j].mSaveGameTitle[0] = 0;
        }
}

// Name INFERRED (not recovered): describes what the code does.
void MC_MakeSavedGameFileName__FPciiPc(GCMemoryUnitManager* pManager, int type, int index, char* pName)
{
    x_sprintf__FPcPCce(pName, lbl_802583D0, pManager->pTypes[type].name, index);
}

// Name INFERRED (not recovered): describes what the code does.
const char* MC_GetCommandName__FPcUi(GCMemoryUnitManager*, unsigned int command)
{
    if (command <= 5)
        return s_CommandNames[command];
    else
        return s_UnknownCommandName;
}

// Name INFERRED (not recovered): describes what the code does.
int MC_AppendToSector__FPcPCviPi(GCMemoryUnitManager* pManager, const char* pData, int size, int* pLeft)
{
    int available = CARD_SECTOR_SIZE - pManager->io.sectorOffset;
    if (size > available) size = available;
    *pLeft = size;
    x_memcpy_pointer(pManager->io.pSector + pManager->io.sectorOffset, pData, size);
    pManager->io.sectorOffset += size;
    return available == size;
}

// Name INFERRED (not recovered): describes what the code does.
int MC_CheckOpenResult__FPci(GCMemoryUnitManager* pManager, int result)
{
    switch (result) {
    case CARD_READY:
        pManager->io.unknown268 = 1;
        return 0;
    case CARD_BUSY:
    case CARD_NOCARD:
    case CARD_NOFILE:
    case CARD_IOERROR:
    case CARD_BROKEN:
    case CARD_EXIST:
    case CARD_NOENT:
    case CARD_INSSPACE:
    case CARD_NOPERM:
    case CARD_NAMETOOLONG:
    case CARD_ENCODING:
    case CARD_FATAL_ERROR: return MC_ConvertCardResult__FP19GCMemoryUnitManageri(pManager, result);
    default: return MU_FATAL;
    }
}

// Name INFERRED (not recovered): describes what the code does.
int MC_CheckTransferResult__FPci(GCMemoryUnitManager* pManager, int result)
{
    switch (result) {
    case CARD_READY: return result;
    case CARD_BUSY:
    case CARD_NOCARD:
    case CARD_NOFILE:
    case CARD_IOERROR:
    case CARD_BROKEN:
    case CARD_NOPERM:
    case CARD_LIMIT:
    case CARD_ENCODING:
    case CARD_CANCELED:
    case CARD_FATAL_ERROR: return MC_ConvertCardResult__FP19GCMemoryUnitManageri(pManager, result);
    default: return MU_FATAL;
    }
}

// Name INFERRED (not recovered): describes what the code does.
void MC_SetIconData__FPcPCiPCv(GCMemoryUnitManager* pManager, const int* pInfo, const char* pData)
{
    IconData* pIcon = &pManager->icon;
    if (pIcon->pData) {
        delete[] pIcon->pData;
        pIcon->pData = 0;
        pIcon->size = 0;
    }
    pManager->icon.size = pInfo[2];
    pManager->icon.speed = pInfo[1];
    pManager->icon.nIcons = pInfo[0];
    pManager->icon.pData = new char[pManager->icon.size];
    x_memcpy_pointer(pManager->icon.pData, pData, pManager->icon.size);
}
}
