// Retail text 0x800846D0..0x80085F78.
// INFERRED: the file name, from the class.
inline void* operator new(unsigned int, void* p) { return p; }
struct XString;
extern "C" { extern char* m_EmptyData__Q25x_std6string; void clear__Q25x_std6stringFv(XString*); void Delete__Q25x_std6stringFv(XString*); }
struct XString {
    char* data;
    XString() : data(m_EmptyData__Q25x_std6string) {}
    ~XString() { if (data != m_EmptyData__Q25x_std6string) Delete__Q25x_std6stringFv(this); }
    void clear() { clear__Q25x_std6stringFv(this); }
    char* c_str() const { return data; }
};

struct SingleSavedGameInfo {
    int valid;       // 0x00
    int field04;     // 0x04
    int field08;     // 0x08
    char name[32];   // 0x0C..0x2B -> sizeof == 0x2C (44)
};

struct SaveRequest {
    int saveType;                 // 0x00 (this + 0x04)
    int slotIndex;                // 0x04 (this + 0x08)
    int unitId;                   // 0x08 (this + 0x0C)
    void* userData;               // 0x0C (this + 0x10)
    XString str1;                 // 0x10 (this + 0x14)
    int breakOffset;              // 0x14 (this + 0x18)
    XString str2;                 // 0x18 (this + 0x1C)
    int unk1C;                    // 0x1C (this + 0x20)
    int resultError;              // 0x20 (this + 0x24)
    SingleSavedGameInfo slots[4]; // 0x24..0xD3 (this + 0x28..0xD7)
    int numSavedGames;            // 0xD4 (this + 0xD8)
    int maxSavedGames;            // 0xD8 (this + 0xDC)
    int blocksNeeded;             // 0xDC (this + 0xE0)
    int totalSavedGames;          // 0xE0 (this + 0xE4)
    int checkAllSlots;            // 0xE4 (this + 0xE8) -> sizeof == 0xE8 (232)
    SaveRequest& operator=(const SaveRequest&);
    SaveRequest() { unitId=0; saveType=0; slotIndex=0; userData=0; str1.clear(); breakOffset=0; str2.clear(); resultError=24; unk1C=0; numSavedGames=0; maxSavedGames=0; blocksNeeded=0; totalSavedGames=0; checkAllSlots=0; }
};

struct CommandInfo {
    int cmdId;      // 0x00 (this + 0xEC)
    int resultVal;  // 0x04 (this + 0xF0)
    int errorCode;  // 0x08 (this + 0xF4)
    int unk0C;      // 0x0C (this + 0xF8)
    XString cmdStr; // 0x10 (this + 0xFC)
    int inProgress; // 0x14 (this + 0x100) -> sizeof == 0x18 (24)
};

typedef void (*MemUnitCallback)(SaveRequest*, void*);

struct CMemoryUnitManagerData {
    int state;                     // 0x000
    SaveRequest req;               // 0x004..0x0EB
    CommandInfo cmd;               // 0x0EC..0x103
    MemUnitCallback callback;      // 0x104
    void* callbackData;            // 0x108
    unsigned char* workBuf;        // 0x10C
    int freeBlocks;                // 0x110
    int freeFiles;                 // 0x114
    int requiredBlocks;            // 0x118
    int userDataSize;              // 0x11C
    SingleSavedGameInfo* listings; // 0x120
    int isConnected;               // 0x124
    int isInitialized;             // 0x128
};

struct GCNMemUnitManagerStub {
    char unknown0[0x40];
    int busy; // 0x40
};

struct MemoryUnitEvent {
    int type;      // 0x00
    int unitId;    // 0x04
    int errorCode; // 0x08
    int pad0C;     // 0x0C -> sizeof == 0x10
};

struct GameEventPayload {
    int flags; // 0x00
    int size;  // 0x04
};

struct SaveHeader {
    int dataSize;          // 0x00
    unsigned int checksum; // 0x04
    unsigned int pad[5];   // 0x08..0x1B -> sizeof == 0x1C (28)
};

extern "C" {
extern void* _g_Game;
extern GCNMemUnitManagerStub* _gpGCNMemoryUnitManager;
extern char* m_EmptyData__Q25x_std6string;

void MEMORY_UNIT_Initialize__FPc(void*);
void MEMORY_UNIT_EnableScanning__Fv(void);
void MEMORY_UNIT_SetBrowserTitleText__FPc(int);
int MEMORY_UNIT_GetNextEvent__FP15MemoryUnitEvent(MemoryUnitEvent*);
int MEMORY_UNIT_IsConnected__Fi(int);
int MEMORY_UNIT_EnableSerialCheck__Fi(int);
int MEMORY_UNIT_DisableSerialCheck__Fi(int);
int MEMORY_UNIT_GetSaveGameUserDataSizeInBytes__Fi(int);
int MEMORY_UNIT_SelectActiveMemoryUnit__FiPUci(int, unsigned char*, int);
int MEMORY_UNIT_ReleaseActiveMemoryUnit__Fv(void);
int MEMORY_UNIT_GetFreeBlocks__Fv(void);
int MEMORY_UNIT_GetFreeFiles__Fv(void);
int MEMORY_UNIT_GetRequiredBlocks(int, int*, int);
int MEMORY_UNIT_Format__Fv(void);
int MEMORY_UNIT_SaveGame__FiiPvPci(int, int, void*, char*, int);
int MEMORY_UNIT_LoadGame__FiiPv(int, int, void*);
int MEMORY_UNIT_DeleteGame__Fii(int, int);
int MEMORY_UNIT_GetSaveGameList__FiPiPP19SingleSavedGameInfo(int, int*, SingleSavedGameInfo**);

void TriggerLinks__5CGameFsP6CActorPCv(void*, int, int, GameEventPayload*, int);
void LogWarning__5CGameFPCce(void*, const char*, ...);
void clear__Q25x_std6stringFv(XString*);
void Delete__Q25x_std6stringFv(XString*);
void __as__15CMemoryUnitDataFRC15CMemoryUnitData(SaveRequest*, const SaveRequest*);
void Reset__Q218CMemoryUnitManager11CommandInfoFv(CommandInfo*);
void Reset__18CMemoryUnitManagerFv(CMemoryUnitManagerData*);
void* __nwa__FUi(unsigned int);
void __builtin_vec_delete(void*);
void __builtin_delete(void*);
void x_memcpy_pointer(void*, const void*, int);
void x_memset__FPvii(void*, int, int);
char* x_strcpy__FPcPCc(char*, const char*);

// Intra-TU forward declarations
int ProcessSaveDataState__18CMemoryUnitManagerFv(CMemoryUnitManagerData*);
int ProcessDeleteDataState__18CMemoryUnitManagerFv(CMemoryUnitManagerData*);
int ProcessLoadDataState__18CMemoryUnitManagerFv(CMemoryUnitManagerData*);
int ProcessFormatState__18CMemoryUnitManagerFv(CMemoryUnitManagerData*);
int ProcessCheckAvailableSpaceState__18CMemoryUnitManagerFv(CMemoryUnitManagerData*);
int ProcessCheckFileExistState__18CMemoryUnitManagerFv(CMemoryUnitManagerData*);
void HandleStateComplete__18CMemoryUnitManagerFv(CMemoryUnitManagerData*);
int CMemoryUnitManager_BeginCommand(CMemoryUnitManagerData*, int);
int UpdateState__18CMemoryUnitManagerFv(CMemoryUnitManagerData*);
int TestLoadedData__18CMemoryUnitManagerFPv(CMemoryUnitManagerData*, const void*);
void BuildChecksum__18CMemoryUnitManagerFP14ChecksumHeaderPUci(CMemoryUnitManagerData*, SaveHeader*, const void*, int);
int TestChecksum__18CMemoryUnitManagerFP14ChecksumHeaderPUci(CMemoryUnitManagerData*, const SaveHeader*, const void*, int);
}

static inline void InitSaveRequest(SaveRequest* r) {
    r->str1.data = m_EmptyData__Q25x_std6string;
    r->str2.data = m_EmptyData__Q25x_std6string;
    r->saveType = 0;
    r->slotIndex = 0;
    r->unitId = 0;
    r->userData = 0;
    clear__Q25x_std6stringFv(&r->str1);
    r->breakOffset = 0;
    clear__Q25x_std6stringFv(&r->str2);
    r->unk1C = 0;
    r->resultError = 24;
    r->numSavedGames = 0;
    r->maxSavedGames = 0;
    r->blocksNeeded = 0;
    r->totalSavedGames = 0;
    r->checkAllSlots = 0;
}

static inline void DestroyXString(XString* s) {
    if (s->data != m_EmptyData__Q25x_std6string)
        Delete__Q25x_std6stringFv(s);
}

static inline void ResetCommandInfo(CommandInfo* c) {
    c->cmdId = 0;
    c->resultVal = 24;
    c->errorCode = 24;
    c->unk0C = 0;
    clear__Q25x_std6stringFv(&c->cmdStr);
    c->inProgress = 0;
}

static inline int DoGetSaveGameList(CMemoryUnitManagerData* self, int saveType, int* maxOut, SingleSavedGameInfo** listOut) {
    self->cmd.resultVal = 0;
    if (CMemoryUnitManager_BeginCommand(self, 13) == 1)
        self->cmd.resultVal = MEMORY_UNIT_GetSaveGameList__FiPiPP19SingleSavedGameInfo(saveType, maxOut, listOut);
    self->cmd.errorCode = 0;
    return self->cmd.resultVal;
}

static inline int DoGetUserDataSize(CMemoryUnitManagerData* self, int saveType) {
    self->cmd.resultVal = -1;
    if (CMemoryUnitManager_BeginCommand(self, 2) == 1)
        self->cmd.resultVal = MEMORY_UNIT_GetSaveGameUserDataSizeInBytes__Fi(saveType);
    self->cmd.errorCode = 0;
    return self->cmd.resultVal;
}

static inline void DoDeleteGame(CMemoryUnitManagerData* self, int saveType, int slotIndex) {
    self->cmd.errorCode = 24;
    if (CMemoryUnitManager_BeginCommand(self, 12) == 1)
        self->cmd.errorCode = MEMORY_UNIT_DeleteGame__Fii(saveType, slotIndex);
}

static inline void DoSaveGame(CMemoryUnitManagerData* self, int saveType, int slotIndex, void* buf, char* browserInfo, int breakOffset) {
    self->cmd.errorCode = 24;
    if (CMemoryUnitManager_BeginCommand(self, 10) == 1)
        self->cmd.errorCode = MEMORY_UNIT_SaveGame__FiiPvPci(saveType, slotIndex, buf, browserInfo, breakOffset);
}

static inline void DoLoadGame(CMemoryUnitManagerData* self, int saveType, int slotIndex, void* buf) {
    self->cmd.errorCode = 24;
    if (CMemoryUnitManager_BeginCommand(self, 11) == 1)
        self->cmd.errorCode = MEMORY_UNIT_LoadGame__FiiPv(saveType, slotIndex, buf);
}

static inline void DoFormat(CMemoryUnitManagerData* self) {
    self->cmd.errorCode = 24;
    if (CMemoryUnitManager_BeginCommand(self, 9) == 1)
        self->cmd.errorCode = MEMORY_UNIT_Format__Fv();
}

static inline void DoReleaseActive(CMemoryUnitManagerData* self) {
    self->cmd.errorCode = 0;
    if (CMemoryUnitManager_BeginCommand(self, 4) == 1)
        self->cmd.errorCode = MEMORY_UNIT_ReleaseActiveMemoryUnit__Fv();
}

static inline int DoGetFreeFiles(CMemoryUnitManagerData* self) {
    self->cmd.resultVal = 0;
    if (CMemoryUnitManager_BeginCommand(self, 7) == 1)
        self->cmd.resultVal = MEMORY_UNIT_GetFreeFiles__Fv();
    self->cmd.errorCode = 0;
    return self->cmd.resultVal;
}

static inline int DoGetFreeBlocks(CMemoryUnitManagerData* self) {
    self->cmd.resultVal = 0;
    if (CMemoryUnitManager_BeginCommand(self, 6) == 1)
        self->cmd.resultVal = MEMORY_UNIT_GetFreeBlocks__Fv();
    self->cmd.errorCode = 0;
    return self->cmd.resultVal;
}

static inline void DoGetRequiredBlocks(CMemoryUnitManagerData* self, int saveType, int* outBlocks, int worstCase) {
    self->cmd.errorCode = 24;
    if (CMemoryUnitManager_BeginCommand(self, 8) == 1)
        self->cmd.errorCode = MEMORY_UNIT_GetRequiredBlocks(saveType, outBlocks, worstCase);
    self->cmd.errorCode = 0;
}

static inline void DoSelectActive(CMemoryUnitManagerData* self, int unitId, unsigned char* buf, int size) {
    self->cmd.errorCode = 24;
    if (CMemoryUnitManager_BeginCommand(self, 3) == 1)
        self->cmd.errorCode = MEMORY_UNIT_SelectActiveMemoryUnit__FiPUci(unitId, buf, size);
}

static inline void ComputeChecksumInline(SaveHeader* hdr, const void* data, int size) {
    unsigned int sum = 0x41534233;
    int nWords = size / 4;
    int wordBytes = nWords * 4;
    int remBytes = size - wordBytes;
    unsigned int i;
    for (i = 0; i < (unsigned int)nWords; ++i) sum += static_cast<const unsigned int*>(data)[i];
    for (i = 0; i < (unsigned int)remBytes; ++i) sum += static_cast<const signed char*>(data)[wordBytes + i];
    hdr->checksum = sum;
}

extern "C" {

void Update__18CMemoryUnitManagerFv(CMemoryUnitManagerData* self) {
    if (self->cmd.inProgress == 1) {
        switch (self->cmd.cmdId) {
            case 1:
            case 2:
            case 4:
            case 6:
            case 7:
            case 8:
            case 13:
                self->cmd.inProgress = 0;
                break;
            case 3:
            case 9:
            case 10:
            case 11:
            case 12:
                if (self->cmd.errorCode != 0) {
                    self->cmd.inProgress = 0;
                } else {
                    MemoryUnitEvent ev;
                    if (MEMORY_UNIT_GetNextEvent__FP15MemoryUnitEvent(&ev) == 1) {
                        self->cmd.inProgress = 0;
                        self->cmd.errorCode = ev.errorCode;
                    }
                }
                break;
        }
        UpdateState__18CMemoryUnitManagerFv(self);
    } else {
        int connected = MEMORY_UNIT_IsConnected__Fi(0);
        if (connected != self->isConnected) {
            if (connected == 1) {
                GameEventPayload payload;
                payload.flags = 128;
                payload.size = 4;
                TriggerLinks__5CGameFsP6CActorPCv(_g_Game, 29, 0, &payload, 0);
            } else {
                GameEventPayload payload;
                payload.flags = 64;
                payload.size = 4;
                TriggerLinks__5CGameFsP6CActorPCv(_g_Game, 29, 0, &payload, 0);
            }
            self->isConnected = connected;
        }
    }
}

int ProcessSaveDataState__18CMemoryUnitManagerFv(CMemoryUnitManagerData* self) {
    int done = 0;
    if (self->cmd.inProgress == 0) {
        _gpGCNMemoryUnitManager->busy = 1;
        if (self->cmd.errorCode == 0) {
            switch (self->cmd.cmdId) {
                case 3:
                    self->req.numSavedGames = DoGetSaveGameList(self, self->req.saveType, &self->req.maxSavedGames, &self->listings);
                    break;
                case 13: {
                    int sz = DoGetUserDataSize(self, self->req.saveType);
                    self->userDataSize = sz;
                    SaveHeader hdr;
                    hdr.dataSize = sz;
                    BuildChecksum__18CMemoryUnitManagerFP14ChecksumHeaderPUci(self, &hdr, self->req.userData, sz);
                    x_memcpy_pointer(self->workBuf, &hdr, sizeof(SaveHeader));
                    x_memcpy_pointer(self->workBuf + sizeof(SaveHeader), self->req.userData, hdr.dataSize);
                    break;
                }
                case 2:
                    if (self->req.numSavedGames > 0) {
                        if (self->listings[self->req.slotIndex].valid != 0)
                            DoDeleteGame(self, self->req.saveType, self->req.slotIndex);
                        else
                            DoSaveGame(self, self->req.saveType, self->req.slotIndex, self->workBuf, self->req.str1.c_str(), self->req.breakOffset);
                        break;
                    }
                case 12:
                    DoSaveGame(self, self->req.saveType, self->req.slotIndex, self->workBuf, self->req.str1.c_str(), self->req.breakOffset);
                    break;
                case 10:
                    done = 1;
                    self->req.resultError = self->cmd.errorCode;
                    DoReleaseActive(self);
                    break;
            }
        } else if (self->cmd.errorCode != 4) {
            self->req.resultError = self->cmd.errorCode;
            DoReleaseActive(self);
            done = 1;
        }
    }
    if (done == 1) {
        HandleStateComplete__18CMemoryUnitManagerFv(self);
        _gpGCNMemoryUnitManager->busy = 0;
    }
    return 1;
}

int ProcessDeleteDataState__18CMemoryUnitManagerFv(CMemoryUnitManagerData* self) {
    int done = 0;
    if (self->cmd.inProgress == 0) {
        if (self->cmd.errorCode == 0) {
            switch (self->cmd.cmdId) {
                case 3:
                    self->req.numSavedGames = DoGetSaveGameList(self, self->req.saveType, &self->req.maxSavedGames, &self->listings);
                    break;
                case 13: {
                    int deleted = 0;
                    if (self->req.numSavedGames > 0 && self->listings[self->req.slotIndex].valid != 0) {
                        DoDeleteGame(self, self->req.saveType, self->req.slotIndex);
                        deleted = 1;
                    }
                    if (!deleted) {
                        self->req.resultError = self->cmd.errorCode;
                        done = 1;
                        DoReleaseActive(self);
                    }
                    break;
                }
                case 12:
                    done = 1;
                    self->req.resultError = self->cmd.errorCode;
                    DoReleaseActive(self);
                    break;
            }
        } else if (self->cmd.errorCode != 4) {
            self->req.resultError = self->cmd.errorCode;
            DoReleaseActive(self);
            done = 1;
        }
    }
    if (done == 1)
        HandleStateComplete__18CMemoryUnitManagerFv(self);
    return 1;
}

int ProcessLoadDataState__18CMemoryUnitManagerFv(CMemoryUnitManagerData* self) {
    SaveHeader hdr;
    int done = 0;
    if (self->cmd.inProgress == 0) {
        if (self->cmd.errorCode == 0) {
            switch (self->cmd.cmdId) {
                case 3:
                    self->req.numSavedGames = DoGetSaveGameList(self, self->req.saveType, &self->req.maxSavedGames, &self->listings);
                    break;
                case 13:
                    self->userDataSize = DoGetUserDataSize(self, self->req.saveType);
                    break;
                case 2: {
                    int started = 0;
                    if (self->req.numSavedGames > 0 && self->listings[self->req.slotIndex].valid != 0) {
                        DoLoadGame(self, self->req.saveType, self->req.slotIndex, self->workBuf);
                        started = 1;
                    } else {
                        self->cmd.errorCode = 16;
                    }
                    if (!started) {
                        self->req.resultError = self->cmd.errorCode;
                        done = 1;
                        DoReleaseActive(self);
                    }
                    break;
                }
                case 11:
                    done = 1;
                    if (TestLoadedData__18CMemoryUnitManagerFPv(self, self->workBuf) == 0) {
                        self->cmd.errorCode = 23;
                    } else {
                        x_memcpy_pointer(self->req.userData, self->workBuf + sizeof(SaveHeader), self->userDataSize);
                    }
                    self->req.resultError = self->cmd.errorCode;
                    DoReleaseActive(self);
                    break;
            }
        } else if (self->cmd.errorCode != 4) {
            self->req.resultError = self->cmd.errorCode;
            DoReleaseActive(self);
            done = 1;
        }
    }
    if (done == 1)
        HandleStateComplete__18CMemoryUnitManagerFv(self);
    return 1;
}

int ProcessFormatState__18CMemoryUnitManagerFv(CMemoryUnitManagerData* self) {
    int done = 0;
    if (self->cmd.inProgress == 0) {
        if (self->cmd.errorCode == 0 || self->cmd.errorCode == 7 || self->cmd.errorCode == 11 || self->cmd.errorCode == 10) {
            switch (self->cmd.cmdId) {
                case 3:
                    DoFormat(self);
                    break;
                case 9:
                    self->req.resultError = self->cmd.errorCode;
                    done = 1;
                    DoReleaseActive(self);
                    break;
            }
        } else if (self->cmd.errorCode != 4) {
            self->req.resultError = self->cmd.errorCode;
            DoReleaseActive(self);
            done = 1;
        }
    }
    if (done == 1)
        HandleStateComplete__18CMemoryUnitManagerFv(self);
    return 1;
}

int ProcessCheckAvailableSpaceState__18CMemoryUnitManagerFv(CMemoryUnitManagerData* self) {
    int done = 0;
    if (self->cmd.inProgress == 0) {
        if (self->cmd.errorCode == 0) {
            switch (self->cmd.cmdId) {
                case 3: {
                    self->req.numSavedGames = DoGetSaveGameList(self, self->req.saveType, &self->req.maxSavedGames, &self->listings);
                    if (self->req.numSavedGames > 0) {
                        for (int i = 0; i < 4; ++i) {
                            self->req.slots[i].valid = self->listings[i].valid;
                            self->req.slots[i].field04 = self->listings[i].field04;
                            self->req.slots[i].field08 = self->listings[i].field08;
                            x_strcpy__FPcPCc(self->req.slots[i].name, self->listings[i].name);
                        }
                    }
                    int dummyMax = 0;
                    SingleSavedGameInfo* dummyList;
                    int otherCount = MEMORY_UNIT_GetSaveGameList__FiPiPP19SingleSavedGameInfo(1, &dummyMax, &dummyList);
                    self->req.totalSavedGames = self->req.numSavedGames + otherCount;
                    break;
                }
                case 13:
                    self->freeFiles = DoGetFreeFiles(self);
                    break;
                case 7:
                    self->freeBlocks = DoGetFreeBlocks(self);
                    break;
                case 6:
                    DoGetRequiredBlocks(self, self->req.saveType, &self->requiredBlocks, 0);
                    break;
                case 8: {
                    done = 1;
                    self->req.blocksNeeded = self->requiredBlocks;
                    int reqFiles = 1;
                    int reqBlocks = self->requiredBlocks;
                    if (self->req.checkAllSlots == 1) {
                        reqFiles = 5 - self->req.totalSavedGames;
                        reqBlocks *= reqFiles;
                    }
                    if (self->freeFiles >= reqFiles && self->freeBlocks >= reqBlocks) {
                        self->req.resultError = self->cmd.errorCode;
                    } else {
                        self->req.resultError = 14;
                        self->req.blocksNeeded = self->requiredBlocks - self->freeBlocks;
                    }
                    DoReleaseActive(self);
                    break;
                }
            }
        } else if (self->cmd.errorCode != 4) {
            self->req.resultError = self->cmd.errorCode;
            DoReleaseActive(self);
            done = 1;
        }
    }
    if (done == 1)
        HandleStateComplete__18CMemoryUnitManagerFv(self);
    return 1;
}

int ProcessCheckFileExistState__18CMemoryUnitManagerFv(CMemoryUnitManagerData* self) {
    int done = 0;
    if (self->cmd.inProgress == 0) {
        if (self->cmd.errorCode == 0) {
            switch (self->cmd.cmdId) {
                case 3:
                    self->req.numSavedGames = DoGetSaveGameList(self, self->req.saveType, &self->req.maxSavedGames, &self->listings);
                    break;
                case 13:
                    done = 1;
                    if (self->req.numSavedGames > 0 && self->listings[self->req.slotIndex].valid != 0)
                        self->req.resultError = self->cmd.errorCode;
                    else
                        self->req.resultError = 16;
                    DoReleaseActive(self);
                    break;
            }
        } else if (self->cmd.errorCode != 4) {
            self->req.resultError = self->cmd.errorCode;
            DoReleaseActive(self);
            done = 1;
        }
    }
    if (done == 1)
        HandleStateComplete__18CMemoryUnitManagerFv(self);
    return 1;
}

void HandleStateComplete__18CMemoryUnitManagerFv(CMemoryUnitManagerData* self) {
    SaveRequest reqCopy;
    void* cbData = self->callbackData;
    MemUnitCallback cb = self->callback;
    reqCopy = self->req;

    self->state = 0;
    self->callback = 0;
    self->callbackData = 0;
    self->freeBlocks = 0;
    self->freeFiles = 0;
    self->requiredBlocks = 0;
    self->userDataSize = 0;
    ResetCommandInfo(&self->cmd);
    if (self->workBuf != 0)
        __builtin_vec_delete(self->workBuf);
    self->workBuf = 0;

    if (cb != 0)
        cb(&reqCopy, cbData);

}

CMemoryUnitManagerData* __ct__18CMemoryUnitManagerFv(CMemoryUnitManagerData* self) {
    new (&self->req) SaveRequest;
    self->cmd.cmdStr.data = m_EmptyData__Q25x_std6string;
    Reset__Q218CMemoryUnitManager11CommandInfoFv(&self->cmd);
    self->workBuf = 0;
    Reset__18CMemoryUnitManagerFv(self);
    self->isConnected = 0;
    self->isInitialized = 0;
    return self;
}

void __dt__18CMemoryUnitManagerFv(CMemoryUnitManagerData* self, int flags) {
    DestroyXString(&self->cmd.cmdStr);
    DestroyXString(&self->req.str2);
    DestroyXString(&self->req.str1);
    if (flags & 1)
        __builtin_delete(self);
}

void CMemoryUnitManager_Initialize(CMemoryUnitManagerData* self, void* arg) {
    MEMORY_UNIT_Initialize__FPc(arg);
    MEMORY_UNIT_EnableScanning__Fv();
    self->isInitialized = 1;
}

void SetBrowserTitleText__18CMemoryUnitManagerFPc(CMemoryUnitManagerData* self, int arg) {
    MEMORY_UNIT_SetBrowserTitleText__FPc(arg);
}

// Strings of the inline functions in x_debug.hpp, not used in this build
extern "C" {
extern const char lbl_80262B1C[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_80262B48[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_80262B64[] = "Filename not saved in release builds.";
}

int CMemoryUnitManager_BeginCommand(CMemoryUnitManagerData* self, int cmdId) {
    int ok = 0;
    if (self->cmd.inProgress == 0) {
        ResetCommandInfo(&self->cmd);
        self->cmd.inProgress = 1;
        self->cmd.cmdId = cmdId;
        ok = 1;
    } else {
        LogWarning__5CGameFPCce(_g_Game, "Memory Unit Begin Command %d while Command %d is in progress!", cmdId, self->cmd.cmdId);
    }
    return ok;
}

int SaveData__18CMemoryUnitManagerFR15CMemoryUnitDataPFR15CMemoryUnitDataPCv_vPCv(CMemoryUnitManagerData* self, const SaveRequest* req, MemUnitCallback cb, void* cbData) {
    if (self->state == 0) {
        SaveHeader hdr;
        _gpGCNMemoryUnitManager->busy = 1;
        self->state = 1;
        __as__15CMemoryUnitDataFRC15CMemoryUnitData(&self->req, req);
        self->callback = cb;
        self->callbackData = cbData;
        int sz = MEMORY_UNIT_GetSaveGameUserDataSizeInBytes__Fi(self->req.saveType);
        int allocSz = sz + sizeof(hdr) + 10;
        self->workBuf = static_cast<unsigned char*>(__nwa__FUi(allocSz));
        x_memset__FPvii(self->workBuf, 0, allocSz);
        DoSelectActive(self, self->req.unitId, self->workBuf, sz);
    } else {
        LogWarning__5CGameFPCce(_g_Game, "Memory Unit State SAVE called while State %d is in progress!", self->state);
    }
    return 1;
}

int DeleteData__18CMemoryUnitManagerFR15CMemoryUnitDataPFR15CMemoryUnitDataPCv_vPCv(CMemoryUnitManagerData* self, const SaveRequest* req, MemUnitCallback cb, void* cbData) {
    if (self->state == 0) {
        SaveHeader hdr;
        self->state = 3;
        __as__15CMemoryUnitDataFRC15CMemoryUnitData(&self->req, req);
        self->callback = cb;
        self->callbackData = cbData;
        int sz = MEMORY_UNIT_GetSaveGameUserDataSizeInBytes__Fi(self->req.saveType);
        int allocSz = sz + sizeof(hdr) + 10;
        self->workBuf = static_cast<unsigned char*>(__nwa__FUi(allocSz));
        x_memset__FPvii(self->workBuf, 0, allocSz);
        DoSelectActive(self, self->req.unitId, self->workBuf, sz);
    } else {
        LogWarning__5CGameFPCce(_g_Game, "Memory Unit State DELETE called while State %d is in progress!", self->state);
    }
    return 1;
}

int LoadData__18CMemoryUnitManagerFR15CMemoryUnitDataPFR15CMemoryUnitDataPCv_vPCv(CMemoryUnitManagerData* self, const SaveRequest* req, MemUnitCallback cb, void* cbData) {
    if (self->state == 0) {
        SaveHeader hdr;
        self->state = 2;
        __as__15CMemoryUnitDataFRC15CMemoryUnitData(&self->req, req);
        self->callback = cb;
        self->callbackData = cbData;
        int sz = MEMORY_UNIT_GetSaveGameUserDataSizeInBytes__Fi(self->req.saveType);
        int allocSz = sz + sizeof(hdr) + 10;
        self->workBuf = static_cast<unsigned char*>(__nwa__FUi(allocSz));
        x_memset__FPvii(self->workBuf, 0, allocSz);
        DoSelectActive(self, self->req.unitId, self->workBuf, sz);
    } else {
        LogWarning__5CGameFPCce(_g_Game, "Memory Unit State LOAD called while State %d is in progress!", self->state);
    }
    return 1;
}

int FormatUnit__18CMemoryUnitManagerFR15CMemoryUnitDataPFR15CMemoryUnitDataPCv_vPCv(CMemoryUnitManagerData* self, const SaveRequest* req, MemUnitCallback cb, void* cbData) {
    if (self->state == 0) {
        SaveHeader hdr;
        self->state = 4;
        __as__15CMemoryUnitDataFRC15CMemoryUnitData(&self->req, req);
        self->callback = cb;
        self->callbackData = cbData;
        int sz = MEMORY_UNIT_GetSaveGameUserDataSizeInBytes__Fi(self->req.saveType);
        int allocSz = sz + sizeof(hdr) + 10;
        self->workBuf = static_cast<unsigned char*>(__nwa__FUi(allocSz));
        x_memset__FPvii(self->workBuf, 0, allocSz);
        DoSelectActive(self, self->req.unitId, self->workBuf, sz);
    } else {
        LogWarning__5CGameFPCce(_g_Game, "Memory Unit State FORMAT called while State %d is in progress!", self->state);
    }
    return 1;
}

int CheckAvailableSpace__18CMemoryUnitManagerFR15CMemoryUnitDataPFR15CMemoryUnitDataPCv_vPCv(CMemoryUnitManagerData* self, const SaveRequest* req, MemUnitCallback cb, void* cbData) {
    if (self->state == 0) {
        SaveHeader hdr;
        self->state = 5;
        __as__15CMemoryUnitDataFRC15CMemoryUnitData(&self->req, req);
        self->callback = cb;
        self->callbackData = cbData;
        int sz = MEMORY_UNIT_GetSaveGameUserDataSizeInBytes__Fi(self->req.saveType);
        int allocSz = sz + sizeof(hdr) + 10;
        self->workBuf = static_cast<unsigned char*>(__nwa__FUi(allocSz));
        x_memset__FPvii(self->workBuf, 0, allocSz);
        DoSelectActive(self, self->req.unitId, self->workBuf, sz);
    } else {
        LogWarning__5CGameFPCce(_g_Game, "Memory Unit State CHECK SPACE called while State %d is in progress!", self->state);
    }
    return 1;
}

int CheckFileExist__18CMemoryUnitManagerFR15CMemoryUnitDataPFR15CMemoryUnitDataPCv_vPCv(CMemoryUnitManagerData* self, const SaveRequest* req, MemUnitCallback cb, void* cbData) {
    if (self->state == 0) {
        SaveHeader hdr;
        self->state = 6;
        __as__15CMemoryUnitDataFRC15CMemoryUnitData(&self->req, req);
        self->callback = cb;
        self->callbackData = cbData;
        int sz = MEMORY_UNIT_GetSaveGameUserDataSizeInBytes__Fi(self->req.saveType);
        int allocSz = sz + sizeof(hdr) + 10;
        self->workBuf = static_cast<unsigned char*>(__nwa__FUi(allocSz));
        x_memset__FPvii(self->workBuf, 0, allocSz);
        DoSelectActive(self, self->req.unitId, self->workBuf, sz);
    } else {
        LogWarning__5CGameFPCce(_g_Game, "Memory Unit State CHECK EXIST called while State %d is in progress!", self->state);
    }
    return 1;
}

// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
int EnableSerialCheck__18CMemoryUnitManagerFR15CMemoryUnitDataPFR15CMemoryUnitDataPCv_vPCv(CMemoryUnitManagerData* self, const SaveRequest* req, MemUnitCallback cb, void* cbData) {
    if (self->state == 0) {
        __as__15CMemoryUnitDataFRC15CMemoryUnitData(&self->req, req);
        self->callback = cb;
        self->callbackData = cbData;
        if (MEMORY_UNIT_EnableSerialCheck__Fi(self->req.unitId) != 0)
            self->req.resultError = 0;
        else
            self->req.resultError = 1;
        HandleStateComplete__18CMemoryUnitManagerFv(self);
    } else {
        LogWarning__5CGameFPCce(_g_Game, "Memory Unit State CHECK EXIST called while State %d is in progress!", self->state);
    }
    return 1;
}

// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
int DisableSerialCheck__18CMemoryUnitManagerFR15CMemoryUnitDataPFR15CMemoryUnitDataPCv_vPCv(CMemoryUnitManagerData* self, const SaveRequest* req, MemUnitCallback cb, void* cbData) {
    __as__15CMemoryUnitDataFRC15CMemoryUnitData(&self->req, req);
    self->callback = cb;
    self->callbackData = cbData;
    if (MEMORY_UNIT_DisableSerialCheck__Fi(self->req.unitId) != 0)
        self->req.resultError = 0;
    else
        self->req.resultError = 1;
    HandleStateComplete__18CMemoryUnitManagerFv(self);
    return 1;
}

int UpdateState__18CMemoryUnitManagerFv(CMemoryUnitManagerData* self) {
    switch (self->state) {
        case 0: break;
        case 1: ProcessSaveDataState__18CMemoryUnitManagerFv(self); break;
        case 3: ProcessDeleteDataState__18CMemoryUnitManagerFv(self); break;
        case 2: ProcessLoadDataState__18CMemoryUnitManagerFv(self); break;
        case 4: ProcessFormatState__18CMemoryUnitManagerFv(self); break;
        case 5: ProcessCheckAvailableSpaceState__18CMemoryUnitManagerFv(self); break;
        case 6: ProcessCheckFileExistState__18CMemoryUnitManagerFv(self); break;
    }
    return 1;
}

int TestLoadedData__18CMemoryUnitManagerFPv(CMemoryUnitManagerData* self, const void* buf) {
    SaveHeader hdr;
    x_memcpy_pointer(&hdr, buf, sizeof(SaveHeader));
    int ok = 0;
    if (hdr.dataSize == self->userDataSize)
        ok = TestChecksum__18CMemoryUnitManagerFP14ChecksumHeaderPUci(self, &hdr, static_cast<const unsigned char*>(buf) + sizeof(SaveHeader), hdr.dataSize);
    int ret = 0;
    if (ok != 0) ret = 1;
    return ret;
}

void BuildChecksum__18CMemoryUnitManagerFP14ChecksumHeaderPUci(CMemoryUnitManagerData* self, SaveHeader* hdr, const void* data, int size) {
    ComputeChecksumInline(hdr, data, size);
}

int TestChecksum__18CMemoryUnitManagerFP14ChecksumHeaderPUci(CMemoryUnitManagerData* self, const SaveHeader* hdr, const void* data, int size) {
    SaveHeader localHdr;
    ComputeChecksumInline(&localHdr, data, size);
    return (localHdr.checksum == hdr->checksum);
}

}

// Strings of the inline functions in x_debug.hpp, not used in this build
extern "C" {
extern const char lbl_80262D54[] = "Blocking on an async load for CRC=%x.\n";
}
