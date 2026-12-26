// Vexx (GJXP51) - CHistoryItem, CHistory and CHistories: the numbered values that the game remembers
// Range: 0x80045EFC - 0x80046F80. Owns .rodata 0x80259CF0-0x80259DFC and .data 0x802A4A50-0x802A4A60.
#pragma implementation "history.hpp"
#include "game/history_types.hpp"

// Strings of the inline functions in x_debug.hpp, not used in this build
extern "C" {
extern const char lbl_80259C80[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_80259CAC[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_80259CC8[] = "Filename not saved in release builds.";
}

extern "C" {
int x_atoi__FPCc(const char*);
int ParseKeyValuePairs(const char* text, int* count, x_std::strings* pairs) __asm__("ParseKeyValuePairs__13TextKeyValuesFPCcRiPQ25x_std7strings");
CHistory* Find__10CHistoriesCFPCc(const CHistories* self, const char* name);
extern const char lbl_80259CF0[] = "";  // the name of an item that has none; the first string of the file in retail
// Marks in the item names
extern const char* HISTORY_ITEM_SAVE_STRING;
extern const char* HISTORY_ITEM_PERSISTENT_STRING;
extern const char* HISTORY_ITEM_DEFAULT_OPEN_PARENTHESIS;
extern const char* HISTORY_ITEM_DEFAULT_CLOSE_PARENTHESIS;
const char* HISTORY_ITEM_SAVE_STRING = "(save";
const char* HISTORY_ITEM_PERSISTENT_STRING = "(persistent)";
const char* HISTORY_ITEM_DEFAULT_OPEN_PARENTHESIS = "<";
const char* HISTORY_ITEM_DEFAULT_CLOSE_PARENTHESIS = ">";

// CHistoryItem::ParseProperty
int ParseProperty__12CHistoryItemFR15CTextFileParserPCcPCc(CHistoryItem* self, CTextFileParser* parser, const char* historyKey, const char* itemKey) {
    int parsed = 0;
    if (parser->KeyIs(historyKey)) {
        parsed = 1;
        if (*parser->Value()) {
            CHistory* history = Find__10CHistoriesCFPCc(_g_Game->histories, parser->Value());
            if (history)
                self->history = history->id;
            else
                self->history = 0;
            if (self->history == 0) {
                LogWarning__5CGameFPCce(_g_Game, "History property - history file not found: %s", parser->Value());
                self->id = self->item;
            } else {
                self->id = (history->id << 16) | self->item;
            }
        }
    } else if (parser->KeyIs(itemKey)) {
        parsed = 1;
        int value;
        if (*parser->Value())
            value = x_atoi__FPCc(parser->Value());
        else if (!parser->GetNextInt(&value))
            value = 0;
        self->item = value;
        self->id = (self->history << 16) | self->item;
    }
    return parsed;
}
}

// Reads the flags and the default values from the item names, such as "score (save) <10>".
void CHistory::InitializeItemFlags() {
    savedItems = 0;
    x_std::string text;
    text.reserve(256);
    x_std::string number;
    number.reserve(256);
    for (int i = 1; i <= NumberOfItems(); i++) {
        text = ItemName(i);
        text.x_to_lower();
        if (text.find(HISTORY_ITEM_SAVE_STRING, 0) != npos__Q25x_std6string) {
            SetItemSaveFlag(i);
            savedItems++;
        }
        if (text.find(HISTORY_ITEM_PERSISTENT_STRING, 0) != npos__Q25x_std6string)
            SetItemPersistentFlag(i);
        int value = 0;
        unsigned int open = text.rfind(HISTORY_ITEM_DEFAULT_OPEN_PARENTHESIS, npos__Q25x_std6string);
        if (open != npos__Q25x_std6string) {
            unsigned int close = text.rfind(HISTORY_ITEM_DEFAULT_CLOSE_PARENTHESIS, npos__Q25x_std6string);
            if (close != npos__Q25x_std6string && open < close - 1) {
                number = x_std::string(text, open + 1, close - open - 1);
                value = x_atoi__FPCc(number.c_str());
            }
        }
        SetItemDefaultValue(i, value);
        Item(i).Set(value);
    }
}

extern "C" {
// CHistories::Set
int Set__10CHistoriesFUiiii(CHistories* self, unsigned int id, int value, int useDefaults, int keepFlagged) {
    unsigned short item = id;
    CHistory* history = self->History(id);
    if (history) {
        if (item == 0) {
            for (int i = 1; i <= history->NumberOfItems(); i++) {
                if (useDefaults) {
                    if (!keepFlagged || (!history->IsItemSaved(i) && !history->IsItemPersistent(i)))
                        history->Item(i).Set(history->ItemDefaultValue(i));
                } else if (!history->IsItemSaved(i) && !history->IsItemPersistent(i)) {
                    history->Item(i).Set(value);
                }
            }
            return 1;
        }
        if (!keepFlagged || (!history->IsItemSaved(item) && !history->IsItemPersistent(item))) {
            int count = history->NumberOfItems();
            if (item <= count) {
                history->Item(item).Set(value);
                self->StoreLastChangedHistoryDetails(id);
                _g_Game->HandleHistoryChange();
                return 1;
            }
            LogWarning__5CGameFPCce(_g_Game, "Attempt to set non-existent history item %i (last available one is %i)", item, count);
        }
    }
    return 0;
}

// CHistories::Add
int Add__10CHistoriesFUii(CHistories* self, unsigned int id, int amount) {
    unsigned short item = id;
    CHistory* history = self->History(id);
    if (history) {
        if (item == 0) {
            for (int i = 1; i <= history->NumberOfItems(); i++)
                history->Item(i).Set(history->Item(i).value + amount);
        } else {
            history->Item(item).Set(history->Item(item).value + amount);
            self->StoreLastChangedHistoryDetails(id);
            _g_Game->HandleHistoryChange();
        }
        return 1;
    }
    return 0;
}

// CHistories::Value
int Value__10CHistoriesFUi(CHistories* self, unsigned int id) {
    unsigned short item = id;
    CHistory* history = self->History(id);
    if (history && item) {
        int count = history->NumberOfItems();
        if (item <= count)
            return history->Item(item).value;
        LogWarning__5CGameFPCce(_g_Game, "Attempt to get non-existent history item %i (last available one is %i)", item, count);
    }
    return 0;
}
}

// Retail has no separate copy of this function
#pragma interface "history_inlines"
inline CHistory::CHistory(int count, const char* name, short number) : CInventory(count) {
    id = number;
    ClearHistory();
    flags = new CInventory(count);
    flags->Clear(1, flags->NumberOfItems());
    defaults.resize(count + 1, 0);
    savedItems = 0;
    file = name;
}
#pragma interface

extern "C" {
// CHistories::AddByParsing: one history for each line of the file
int AddByParsing__10CHistoriesFR20CPlainTextFileParser(CHistories* self, CPlainTextFileParser* parser) {
    x_std::string line;
    x_std::strings names;
    int added = 0;
    short number = 0;
    while (parser->GetNextLine(line)) {
        CHistory* history = 0;
        const char* text = 0;
        if (*line.c_str())
            text = line.c_str();
        int unused;
        int count = ParseKeyValuePairs(text, &unused, &names);
        if (count) {
            ++number;
            history = new CHistory(count - 1, line.c_str(), number);
            history->names = names;
            history->InitializeItemFlags();
        }
        names.clear();
        if (history) {
            self->Insert(history);
            ++added;
        }
    }
    return added;
}

// CHistoryItem::CHistoryItem
CHistoryItem* __ct__12CHistoryItemFv(CHistoryItem* self) {
    self->item = self->history = 0;
    self->id = 0;
    return self;
}

// CHistoryItem::SetHistoryItem
void SetHistoryItem__12CHistoryItemFUi(CHistoryItem* self, unsigned int id) {
    short history = id >> 16;
    self->id = id;
    self->history = history;
    self->item = id;
}
}

CHistory::~CHistory() {
    delete flags;
    names.clear();
}

void CHistory::ClearHistory() { Clear(1, NumberOfItems()); }

const char* CHistory::ItemName(int item) const {
    if (item < names.size())
        return names[item]->data;
    return lbl_80259CF0;
}

void CHistory::SetItemSaveFlag(int item) {
    if (flags && item)
        flags->Item(item).Set(flags->Item(item).value | kSave);
}

extern "C" {
// CHistory::ItemSaveFlagSet
bool ItemSaveFlagSet__8CHistoryCFi(const CHistory* self, int item) { return self->IsItemSaved(item); }
}

void CHistory::SetItemPersistentFlag(int item) {
    if (flags && item)
        flags->Item(item).Set(flags->Item(item).value | kPersistent);
}

void CHistory::SetItemDefaultValue(int item, int value) {
    if (item)
        defaults[item] = value;
}

CHistories::CHistories(const char* file) {
    CPlainTextFileParser parser(file);
    AddByParsing__10CHistoriesFR20CPlainTextFileParser(this, &parser);
}

CHistories::~CHistories() { Clear(); }

void CHistories::Clear() {
    while (!histories.empty()) {
        delete *(histories.last - 1);
        histories.pop_back();
    }
    lastChanged = 0;
}

extern "C" {
// CHistories::Reset: gives every item its default value
void Reset__10CHistoriesFi(CHistories* self, int keepFlagged) {
    for (int i = 0; i < self->NumberOfHistories(); i++)
        Set__10CHistoriesFUiiii(self, self->histories[i]->id << 16, 0, 1, keepFlagged);
}

// CHistories::Find
CHistory* Find__10CHistoriesCFPCc(const CHistories* self, const char* name) { return self->Find(name); }

unsigned int FindHistoryItem__10CHistoriesCFPCcUs(const CHistories* self, const char* name, unsigned short item) {
    CHistory* history = self->Find(name);
    if (history)
        return (history->id << 16) | item;
    return 0;
}

// CHistories::ItemName
const char* ItemName__10CHistoriesFUi(const CHistories* self, unsigned int id) {
    unsigned short item = id;
    CHistory* history = self->History(id);
    if (history && item)
        return history->ItemName(item);
    return lbl_80259CF0;
}
}

void CHistories::StoreLastChangedHistoryDetails(unsigned int id) { lastChanged = id; }

extern "C" {
// CHistories::TotalSavedItems
int TotalSavedItems__10CHistoriesFv(const CHistories* self) {
    int total = 0;
    for (int i = 0; i < self->NumberOfHistories(); i++)
        total += self->histories[i]->savedItems;
    return total;
}
}

extern "C" {
// INFERRED: a debug string of a shared header. The code that used it is gone, but retail keeps one copy for each source file.
extern const char lbl_80259DD4[] = "Blocking on an async load for CRC=%x.\n";
}
