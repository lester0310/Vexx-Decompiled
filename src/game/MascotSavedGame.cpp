// Vexx (GJXP51) - CMascotSavedGame: the saved game and options buffers of the memory card
// Range: 0x80158588 - 0x801591C4 (3132 bytes, 25 functions)
#include "game/jinxed_game.hpp"

// The saved game stream is 512 words. The history items that are saved follow a header of 8 words.
union SavedGameWord {
    int value;
    float time;
};
enum { STREAM_TIME = 0, STREAM_HEARTS = 1, STREAM_ITEMS = 8 };

struct CMascotSavedGame {
    SavedGameWord* savedGame;
    int* options;
    int itemCount;
    int savedItemCount;
    int checkedSlot;  // 16
    int checking;     // 20
    int unknown24;
    int slotHearts[4];  // 28
    CLinkEvent* loadEvent;  // 44
};

// An object with a constructor that many source files have, from a shared header. INFERRED: everything but the 0 in its second word (lbl_8031D014).
struct StaticObject {
    int unknown0;
    int m_value;
};
static StaticObject staticObject;

extern "C" {
void x_memset__FPvii(void*, int, int);
int x_sprintf__FPcPCce(char*, const char*, ...);
void* x_fn_malloc__FiPCci(unsigned int size, const char* file, int line);
void x_free__FPv(void*);
int TotalSavedHistoryItems__5CGameFv(CGame*);                                                // CGame::TotalSavedHistoryItems
void SetHistoryItem__5CGameFUiiiiiP6CLevel(CGame*, void* item, int value, int, int, int, CLevel*);  // CGame::SetHistoryItem
int HistoryItemValue__5CGameFUi(CGame*, void* item);                                    // CGame::HistoryItemValue
CHistory* Find__10CHistoriesCFPCc(CHistories*, const char*);                        // CHistories::FindHistory
void* FindHistoryItem__10CHistoriesCFPCcUs(const CHistories*, const char*, unsigned short);
void CMemoryUnitLinkEvent__SetActions(CLinkEvent*, int, const char*);
void SetTotalHeartsCollected__11CJinxedGameFi(CJinxedGame*, int);  // CJinxedGame::SetTotalHeartsCollected
int GetTotalHeartsCollected__11CJinxedGameFv(CJinxedGame*);        // total hearts collected
void SetSaveGamesHeartsChecked__11CJinxedGameFv(CJinxedGame*);       // CJinxedGame::SetSaveGamesHeartsChecked
extern const char emptyText80273B0C[] __asm__("lbl_80273B0C");
extern const char text_80273B10[] __asm__("lbl_80273B10");
extern const char OptionsHistory__13ResourceNames[];  // "$\\Data\\History\\Options.hst"
extern const char MemoryUnitHistory__13ResourceNames[];  // "$\\Data\\History\\MemoryUnit.hst"

void SaveHistory__16CMascotSavedGameFv(CMascotSavedGame*);
void LoadHistory__16CMascotSavedGameFv(CMascotSavedGame*);
int GetHeartsCollectedFromSavedGameStream__16CMascotSavedGameFv(CMascotSavedGame*);
int GetHeartsCollectedFromHistories__16CMascotSavedGameFv(CMascotSavedGame*);
void CMascotSavedGame__Initialize(CMascotSavedGame*);
float GetSavedGameTime__16CMascotSavedGameFv(CMascotSavedGame*);
void SetSavedGameTime__16CMascotSavedGameFf(CMascotSavedGame*, float);
void CMascotSavedGame__SetSavedHeartsCollected(CMascotSavedGame*, int);
void ClearSavedGameStream__16CMascotSavedGameFv(CMascotSavedGame*);
void CMascotSavedGame__SetUpNextCheckSaveGameHeartsCollected(CMascotSavedGame*);
void SetSaveGamesHeartsCollected__16CMascotSavedGameFii(CMascotSavedGame*, int, int);
void CMascotSavedGame__RequestLoadForSavedGame(CMascotSavedGame*, int);

// 0x80158588 (332 bytes): CMascotSavedGame::SaveHistory
void SaveHistory__16CMascotSavedGameFv(CMascotSavedGame* self) {
    if (_g_JinxedGame->HistoriesExist()) {
        x_memset__FPvii(self->savedGame + STREAM_ITEMS, 0, self->savedItemCount * 4);
        int hearts = GetHeartsCollectedFromHistories__16CMascotSavedGameFv(self);
        SetTotalHeartsCollected__11CJinxedGameFi(_g_JinxedGame, hearts);
        int saved = 0;
        int count = _g_JinxedGame->histories->NumberOfHistories();
        for (int i = 0; i < count; i++) {
            int items = _g_JinxedGame->histories->histories[i]->NumberOfItems();
            for (int j = 0; j < items; j++) {
                if (ItemSaveFlagSet__8CHistoryCFi(_g_JinxedGame->histories->histories[i], j + 1)) {
                    self->savedGame[STREAM_ITEMS + saved].value = _g_JinxedGame->histories->histories[i]->values[j].value;
                    saved++;
                }
            }
        }
    }
}

// 0x801586D4 (440 bytes): CMascotSavedGame::LoadHistory
void LoadHistory__16CMascotSavedGameFv(CMascotSavedGame* self) {
    if (_g_JinxedGame->HistoriesExist()) {
        int saved = 0;
        int count = _g_JinxedGame->histories->NumberOfHistories();
        for (int i = 0; i < count; i++) {
            int items = _g_JinxedGame->histories->histories[i]->NumberOfItems();
            for (int j = 1; j <= items; j++) {
                if (ItemSaveFlagSet__8CHistoryCFi(_g_JinxedGame->histories->histories[i], j)) {
                    if (i == 19) {
                        saved++;
                    } else {
                        CHistoryValue& item = _g_JinxedGame->histories->histories[i]->values[j - 1];
                        item.value = self->savedGame[STREAM_ITEMS + saved].value;
                        LimitTo__13CHistoryValueFi(&item, item.limit);
                        saved++;
                    }
                }
            }
        }
        int hearts = GetHeartsCollectedFromSavedGameStream__16CMascotSavedGameFv(self);
        SetTotalHeartsCollected__11CJinxedGameFi(_g_JinxedGame, hearts);
        for (int slot = 0; slot < 4; slot++)
            SetHistoryItem__5CGameFUiiiiiP6CLevel(_g_Game, FindHistoryItem__10CHistoriesCFPCcUs(_g_JinxedGame->histories, MemoryUnitHistory__13ResourceNames, slot + 20), self->slotHearts[slot], 0, 0, 1, 0);
    }
}

// 0x8015888C (312 bytes): CMascotSavedGame::GetHeartsCollectedFromSavedGameStream
int GetHeartsCollectedFromSavedGameStream__16CMascotSavedGameFv(CMascotSavedGame* self) {
    int hearts = 0;
    if (_g_JinxedGame->HistoriesExist()) {
        int saved = 0;
        int count = _g_JinxedGame->histories->NumberOfHistories();
        for (int i = 0; i < count; i++) {
            int items = _g_JinxedGame->histories->histories[i]->NumberOfItems();
            for (int j = 1; j <= items; j++) {
                if (ItemSaveFlagSet__8CHistoryCFi(_g_JinxedGame->histories->histories[i], j)) {
                    if (i == 22 && j > 0 && j <= 81) {
                        if (self->savedGame[STREAM_ITEMS + saved++].value) hearts++;
                    } else {
                        saved++;
                    }
                }
            }
        }
    }
    return hearts;
}

// 0x801589C4 (308 bytes): CMascotSavedGame::GetHeartsCollectedFromHistories
int GetHeartsCollectedFromHistories__16CMascotSavedGameFv(CMascotSavedGame*) {
    int hearts = 0;
    if (_g_JinxedGame->HistoriesExist()) {
        int count = _g_JinxedGame->histories->NumberOfHistories();
        for (int i = 0; i < count; i++) {
            int items = _g_JinxedGame->histories->histories[i]->NumberOfItems();
            for (int j = 1; j <= items; j++) {
                if (ItemSaveFlagSet__8CHistoryCFi(_g_JinxedGame->histories->histories[i], j)) {
                    if (i == 22 && j > 0 && j <= 81) {
                        if (_g_JinxedGame->histories->histories[22]->values[j - 1].value) hearts++;
                    }
                }
            }
        }
    }
    return hearts;
}

extern "C" {
extern const char lbl_80273A9C[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_80273AC8[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_80273AE4[] = "Filename not saved in release builds.";
extern const char lbl_80273B0C[] = "";
extern const char lbl_80273B10[] = "game%d";
}

// 0x80158AF8 (252 bytes): CMascotSavedGame::RequestLoadForSavedGame
void CMascotSavedGame__RequestLoadForSavedGame(CMascotSavedGame* self, int slot) {
    char name[24];
    x_sprintf__FPcPCce(name, text_80273B10, slot);
    x_memset__FPvii(self->savedGame, 0, 2048);
    self->savedGame[STREAM_TIME].time = 0.0f;
    self->savedGame[STREAM_HEARTS].value = -1;
    CLinkEvent* event = _g_JinxedGame->CreateLinkEvent("MemU.");
    delete self->loadEvent;
    self->loadEvent = event;
    CMemoryUnitLinkEvent__SetActions(event, 1, name);
    self->loadEvent->Apply(0, 0, 0);
}

// 0x80158BF4 (40 bytes): static initialisation of the event list
void __sinit_MascotSavedGame_cpp(int initialize, int priority) {
    if (priority == 0xFFFF && initialize) staticObject.m_value = 0;
}

// 0x80158C1C (132 bytes): CMascotSavedGame::CMascotSavedGame
CMascotSavedGame* CMascotSavedGame____ct(CMascotSavedGame* self) {
    self->loadEvent = 0;
    self->savedItemCount = self->itemCount = TotalSavedHistoryItems__5CGameFv(_g_Game);
    self->savedGame = static_cast<SavedGameWord*>(x_fn_malloc__FiPCci(2048, emptyText80273B0C, 0));
    self->options = static_cast<int*>(x_fn_malloc__FiPCci(2048, emptyText80273B0C, 0));
    CMascotSavedGame__Initialize(self);
    ClearSavedGameStream__16CMascotSavedGameFv(self);
    return self;
}

// 0x80158CA0 (132 bytes): CMascotSavedGame::~CMascotSavedGame
void __dt__16CMascotSavedGameFv(CMascotSavedGame* self, int flags) {
    CMascotSavedGame__Initialize(self);
    x_free__FPv(self->savedGame);
    self->savedGame = 0;
    x_free__FPv(self->options);
    self->options = 0;
    delete self->loadEvent;
    if (flags & 1) operator delete(self);
}

// 0x80158D24 (164 bytes): CMascotSavedGame::FillOptionsSaveBuffer
void FillOptionsSaveBuffer__16CMascotSavedGameFv(CMascotSavedGame* self) {
    x_memset__FPvii(self->options, 0, 2048);
    CHistory* history = Find__10CHistoriesCFPCc(_g_Game->histories, OptionsHistory__13ResourceNames);
    for (int i = 0; i < history->NumberOfItems(); i++) self->options[i] = history->values[i].value;
}

// 0x80158DC8 (176 bytes): CMascotSavedGame::ProcessOptionsSaveBuffer
int ProcessOptionsSaveBuffer__16CMascotSavedGameFv(CMascotSavedGame* self) {
    CHistory* history = Find__10CHistoriesCFPCc(_g_Game->histories, OptionsHistory__13ResourceNames);
    for (int i = 0; i < history->NumberOfItems(); i++) {
        if (i != 5) {
            CHistoryValue& item = history->values[i];
            item.value = self->options[i];
            LimitTo__13CHistoryValueFi(&item, item.limit);
        }
    }
    return 1;
}

// 0x80158E78 (104 bytes): CMascotSavedGame::FillSavedGameBuffer
void FillSavedGameBuffer__16CMascotSavedGameFv(CMascotSavedGame* self) {
    x_memset__FPvii(self->savedGame, 0, 2048);
    SaveHistory__16CMascotSavedGameFv(self);
    SetSavedGameTime__16CMascotSavedGameFf(self, _g_JinxedGame->playTime);
    CMascotSavedGame__SetSavedHeartsCollected(self, GetTotalHeartsCollected__11CJinxedGameFv(_g_JinxedGame));
}

// 0x80158EE0 (140 bytes): CMascotSavedGame::ProcessSavedGameBuffer
int ProcessSavedGameBuffer__16CMascotSavedGameFv(CMascotSavedGame* self) {
    if (_g_Game->mode->mode == 2 && self->checking) {
        int hearts = GetHeartsCollectedFromSavedGameStream__16CMascotSavedGameFv(self);
        SetSaveGamesHeartsCollected__16CMascotSavedGameFii(self, self->checkedSlot, hearts);
        CMascotSavedGame__SetUpNextCheckSaveGameHeartsCollected(self);
    } else {
        LoadHistory__16CMascotSavedGameFv(self);
        CJinxedGame* game = _g_JinxedGame;
        game->playTime = GetSavedGameTime__16CMascotSavedGameFv(self);
    }
    return 1;
}

// 0x80158F6C (20 bytes): CMascotSavedGame::Initialize
void CMascotSavedGame__Initialize(CMascotSavedGame* self) {
    self->checking = 1;
    self->unknown24 = 0;
}

// 0x80158F80 (8 bytes): CMascotSavedGame::SavedGameBuffer
SavedGameWord* CMascotSavedGame__SavedGameBuffer(CMascotSavedGame* self) { return self->savedGame; }

// 0x80158F88 (8 bytes): CMascotSavedGame::OptionsSaveBuffer
int* CMascotSavedGame__OptionsSaveBuffer(CMascotSavedGame* self) { return self->options; }

// 0x80158F90 (12 bytes): CMascotSavedGame::GetSavedGameTime
float GetSavedGameTime__16CMascotSavedGameFv(CMascotSavedGame* self) { return self->savedGame[STREAM_TIME].time; }

// 0x80158F9C (12 bytes): CMascotSavedGame::SetSavedGameTime
void SetSavedGameTime__16CMascotSavedGameFf(CMascotSavedGame* self, float time) { self->savedGame[STREAM_TIME].time = time; }

// 0x80158FA8 (12 bytes): CMascotSavedGame::SetSavedHeartsCollected
void CMascotSavedGame__SetSavedHeartsCollected(CMascotSavedGame* self, int hearts) { self->savedGame[STREAM_HEARTS].value = hearts; }

// No code of the game reads these
extern "C" {
extern const char lbl_80273B24[] = "game1";
extern const float lbl_80273B2C = 0.0f;
extern const char lbl_80273B30[] = "Blocking on an async load for CRC=%x.\n";
}

// 0x80158FB4 (84 bytes): CMascotSavedGame::ClearSavedGameStream
void ClearSavedGameStream__16CMascotSavedGameFv(CMascotSavedGame* self) {
    x_memset__FPvii(self->savedGame, 0, 2048);
    self->savedGame[STREAM_TIME].time = 0.0f;
    self->savedGame[STREAM_HEARTS].value = -1;
}

// 0x80159008 (228 bytes): CMascotSavedGame::SetUpNextCheckSaveGameHeartsCollected
void CMascotSavedGame__SetUpNextCheckSaveGameHeartsCollected(CMascotSavedGame* self) {
    bool requested = false;
    self->checkedSlot++;
    while (self->checkedSlot <= 3 && !requested) {
        if (HistoryItemValue__5CGameFUi(_g_Game, FindHistoryItem__10CHistoriesCFPCcUs(_g_JinxedGame->histories, MemoryUnitHistory__13ResourceNames, self->checkedSlot + 2))) {
            CMascotSavedGame__RequestLoadForSavedGame(self, self->checkedSlot);
            requested = true;
        } else {
            SetSaveGamesHeartsCollected__16CMascotSavedGameFii(self, self->checkedSlot, -1);
            self->checkedSlot++;
        }
    }
    if (self->checkedSlot == 4) {
        SetSaveGamesHeartsChecked__11CJinxedGameFv(_g_JinxedGame);
        self->checking = 0;
    }
}

// 0x801590EC (128 bytes): CMascotSavedGame::SetSaveGamesHeartsCollected
void SetSaveGamesHeartsCollected__16CMascotSavedGameFii(CMascotSavedGame* self, int slot, int hearts) {
    self->slotHearts[slot] = hearts;
    SetHistoryItem__5CGameFUiiiiiP6CLevel(_g_Game, FindHistoryItem__10CHistoriesCFPCcUs(_g_JinxedGame->histories, MemoryUnitHistory__13ResourceNames, slot + 20), hearts, 0, 0, 1, 0);
}

// 0x8015916C (88 bytes): CMascotSavedGame::GetSaveGamesHeartsCollected
int CMascotSavedGame__GetSaveGamesHeartsCollected(CMascotSavedGame*, int slot) {
    return HistoryItemValue__5CGameFUi(_g_Game, FindHistoryItem__10CHistoriesCFPCcUs(_g_JinxedGame->histories, MemoryUnitHistory__13ResourceNames, slot + 20));
}
}
