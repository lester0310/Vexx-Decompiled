#ifndef GAME_HISTORY_TYPES_HPP
#define GAME_HISTORY_TYPES_HPP

// The virtual tables are linked from the retail data section, not emitted by the units that include this file.
#pragma interface

#include "game/level_front_types.hpp"

struct CHistoryValue;
extern "C" bool fn_80223C08(CHistoryValue* value, int limit);   // clamps the value to its limit

struct CHistoryValue {
    int value;
    int limit;
    void Set(int newValue) {
        value = newValue;
        fn_80223C08(this, limit);
    }
};

// Numbered values. Items count from 1.
class CInventory {
public:
    x_std::vector<CHistoryValue> values;
    CInventory(int count);
    virtual ~CInventory();          // 16: table of virtual functions
    virtual const char* ItemName(int item) const;
    virtual int ItemId(const char* name) const;
    void Clear(int first, int last);
    int NumberOfItems() const { return values.last - values.first; }
    CHistoryValue& Item(int item) { return values[item - 1]; }
};

// The default value of each item.
struct ItemDefaults {
    x_std::allocator alloc;
    int* first;
    int* last;
    int* capacity;
    ItemDefaults(const x_std::allocator& source = x_std::allocator());
    ~ItemDefaults();
    void resize(unsigned int count, int value);
    int& operator[](int index) const { return first[index]; }
};

class CHistory : public CInventory {
public:
    short id;                       // 20
    x_std::string file;             // 24
    x_std::strings names;           // 28
    CInventory* flags;              // 44: a second set of values that holds the flags of each item
    ItemDefaults defaults;          // 48
    int savedItems;                 // 64

    enum { kSave = 1, kPersistent = 2 };
    CHistory(int count, const char* file, short id);
    virtual ~CHistory();
    virtual const char* ItemName(int item) const;
    void ClearHistory();
    void InitializeItemFlags();
    void SetItemSaveFlag(int item);
    void SetItemPersistentFlag(int item);
    void SetItemDefaultValue(int item, int value);
    bool IsItemSaved(int item) const {
        if (flags && item) {
            bool saved = false;
            if (flags->Item(item).value & kSave)
                saved = true;
            return saved;
        }
        return false;
    }
    bool IsItemPersistent(int item) const {
        if (flags && item)
            return (flags->Item(item).value & kPersistent) != 0;
        return false;
    }
    int ItemDefaultValue(int item) const {
        if (item)
            return defaults[item];
        return 0;
    }
};

struct CHistoryItem {
    unsigned int id;                // history in the high half, item in the low half
    short history;                  // 4
    unsigned short item;            // 6
};

struct HistoryVector {
    x_std::allocator alloc;
    CHistory** first;
    CHistory** last;
    CHistory** capacity;
    HistoryVector(const x_std::allocator& source = x_std::allocator());
    ~HistoryVector();
    void push_back(CHistory* const& history);
    void pop_back();
    bool empty() const { return last <= first; }
    CHistory*& operator[](int index) const { return first[index]; }
};

extern "C" const char* x_strstr__FPCcT0(const char* text, const char* pattern);

class CHistories {
public:
    HistoryVector histories;
    unsigned int lastChanged;       // 16
    int NumberOfHistories() const { return histories.last - histories.first; }
    CHistory* History(unsigned int id) const {
        short index = id >> 16;
        if (index)
            return histories[index - 1];
        return 0;
    }
    CHistory* Find(const char* name) const {
        CHistory* found = 0;
        for (int i = 0; !found && i < NumberOfHistories(); i++) {
            CHistory* history = histories[i];
            if (x_strstr__FPCcT0(history->file.data, name))
                found = history;
        }
        return found;
    }
    CHistories(const char* file);
    ~CHistories();
    void Clear();
    void Insert(CHistory* history) { histories.push_back(history); }
    void StoreLastChangedHistoryDetails(unsigned int id);
};

// The parts of the text file parser that the histories use.
class CTextFileParser {
public:
    virtual void slot01(); virtual void slot02(); virtual void slot03(); virtual void slot04(); virtual void slot05();
    virtual void slot06(); virtual void slot07(); virtual void slot08(); virtual void slot09();
    virtual const char* Value();                // 10: the text after the key, empty when it has none
    virtual int KeyIs(const char* key);         // 11
    virtual void slot12(); virtual void slot13(); virtual void slot14(); virtual void slot15();
    virtual void slot16(); virtual void slot17(); virtual void slot18(); virtual void slot19();
    virtual int GetNextInt(int* value);         // 20
    virtual void slot21(); virtual void slot22(); virtual void slot23(); virtual void slot24(); virtual void slot25();
    virtual void slot26(); virtual void slot27(); virtual void slot28(); virtual void slot29(); virtual void slot30();
    virtual void slot31(); virtual void slot32(); virtual void slot33(); virtual void slot34(); virtual void slot35();
    virtual void slot36(); virtual void slot37(); virtual void slot38(); virtual void slot39();
    virtual int GetNextLine(x_std::string& line);   // 40
};
class CPlainTextFileParser : public CTextFileParser {
public:
    char unknown4[5308];
    CPlainTextFileParser(const char* name);
    ~CPlainTextFileParser();
};

class CGame {
public:
    char unknown0[176];
    CHistories* histories;          // 176
    char unknown180[80];
    virtual ~CGame();               // 260: table of virtual functions
    virtual void slot02(); virtual void slot03(); virtual void slot04(); virtual void slot05(); virtual void slot06();
    virtual void slot07(); virtual void slot08(); virtual void slot09(); virtual void slot10(); virtual void slot11();
    virtual void slot12(); virtual void slot13(); virtual void slot14(); virtual void slot15(); virtual void slot16();
    virtual void slot17(); virtual void slot18(); virtual void slot19(); virtual void slot20(); virtual void slot21();
    virtual void slot22(); virtual void slot23(); virtual void slot24(); virtual void slot25(); virtual void slot26();
    virtual void slot27(); virtual void slot28(); virtual void slot29(); virtual void slot30(); virtual void slot31();
    virtual void slot32(); virtual void slot33(); virtual void slot34(); virtual void slot35(); virtual void slot36();
    virtual void slot37(); virtual void slot38(); virtual void slot39(); virtual void slot40(); virtual void slot41();
    virtual void slot42(); virtual void slot43(); virtual void slot44(); virtual void slot45(); virtual void slot46();
    virtual void slot47(); virtual void slot48(); virtual void slot49();
    virtual void HandleHistoryChange();         // 50: the name is a guess
};
extern "C" {
extern CGame* _g_Game;
void LogWarning__5CGameFPCce(CGame*, const char* format, ...);
}

#endif
