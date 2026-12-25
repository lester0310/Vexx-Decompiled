// GameCube memory card manager: initialization and the command state machines (0x800084BC - 0x80009F5C)
#include "GC_MemoryUnit.hpp"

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
extern s32 (*lbl_802A6738)(s32 file, void* pBuffer, s32 size);    // read
extern s32 (*_STDIO_Seek)(s32 file, s32 offset, s32 origin);

void* fn_801386E4(s32 size, const char* pFile, s32 line);
void* __nwa__FUiPCci(u32 size);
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

extern const char lbl_80258150[];    // "Memory Card in Memory Card Slot %c"
extern const char lbl_80258174[];    // ""
extern const char lbl_80258178[];    // "Constructing"
extern const char lbl_80258188[];    // "Browser Comment"
extern const char lbl_80258198[];    // "Initializing"
extern const char lbl_802581A8[];    // "rb"
extern const char lbl_802581AC[];    // "Couldn't read entire resource file"
extern const char lbl_802581D0[];    // "Resource File is not for GameCube"
extern const char lbl_802581F4[];    // "Couldn't read resource file header"
extern const char lbl_80258218[];    // "Couldn't open the resource file %s"
extern const char lbl_8025823C[];    // "Initialization Successful"
extern const char lbl_80258258[];    // "Initialization Failed"
extern const char lbl_8025832C[];    // "Trying to get Free blocks and files for when there is no active memory card."
extern const char lbl_8025837C[];    // "%s has been mounted, now checking...\n"
extern const f64 lbl_802583A8;       // 1.0
extern const f64 lbl_802583B0;       // 0.1
extern const f64 lbl_802583B8;       // 0.1
extern const char lbl_802583D0[];    // "%s%d"

void MC_PRINT__FUcPce(const char* pFormat, ...);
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
        pSector = (char*)fn_801386E4(CARD_SECTOR_SIZE, lbl_80258174, 0);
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
s32 MC_AppendToSector__FPcPCviPi(GCMemoryUnitManager* pManager, const char* pData, s32 size, s32* pLeft);
s32 MC_CheckOpenResult__FPci(GCMemoryUnitManager* pManager, s32 result);
s32 MC_CheckTransferResult__FPci(GCMemoryUnitManager* pManager, s32 result);
void MC_SetIconData__FPcPCiPCv(GCMemoryUnitManager* pManager, char* pIcon, char* pPalette);

s32 MC_MountHandlerGetSavedGames__FP19GCMemoryUnitManager(GCMemoryUnitManager* pManager);
s32 MC_ConvertCardResult__FP19GCMemoryUnitManageri(GCMemoryUnitManager* pManager, s32 result);
s32 MC_PrepareTransfer__FP19GCMemoryUnitManagerii(GCMemoryUnitManager* pManager, s32 bWrite, s32 bHeaderOnly);
s32 MC_OpenSavedGameFile__FP19GCMemoryUnitManageri(GCMemoryUnitManager* pManager, s32 bCreate);
s32 MC_ContinueRead__FP19GCMemoryUnitManagerPi(GCMemoryUnitManager* pManager, s32* pError);
s32 MC_ContinueWrite__FP19GCMemoryUnitManagerPi(GCMemoryUnitManager* pManager, s32* pError);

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
    pWork = fn_801386E4(CARD_WORK_SIZE, lbl_80258174, 0);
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
    return lbl_802A6738(file, pBuffer, size * count) / size;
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
                pResource = (char*)__nwa__FUiPCci(header.fileSize);
                _STDIO_Seek(file, 0, 0);
                if (ReadFile(pResource, header.fileSize, 1, file) == 1)
                {
                    pManager->nTypes = header.nTypes;
                    pManager->pTypes = (SaveGameType*)__nwa__FUiPCci(header.nTypes * sizeof(SaveGameType));
                    x_memcpy_pointer(pManager->pTypes, pResource + header.typesOffset, pManager->nTypes * sizeof(SaveGameType));
                    pManager->pSaved = (SavedGames*)__nwa__FUiPCci(pManager->nTypes * sizeof(SavedGames));
                    MC_ClearAvailableGamesList__FPc(pManager);
                    MC_SetIconData__FPcPCiPCv(pManager, pResource + header.iconOffset, pResource + header.iconPaletteOffset);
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
            if (elapsed > lbl_802583A8)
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
            if (elapsed > lbl_802583B0)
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
            if (elapsed > lbl_802583B8)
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
