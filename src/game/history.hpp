#ifndef GAME_HISTORY_HPP
#define GAME_HISTORY_HPP
// CHistory: the numbered values that the game remembers, with a name, a default value and flags for each. History.cpp writes the class table.
// history_types.hpp includes this after CInventory and ItemDefaults.
#pragma interface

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
    bool IsItemSaved(int item) const;
    bool IsItemPersistent(int item) const;
    int ItemDefaultValue(int item) const;
};

// Retail has no separate copies of these functions
#pragma interface "history_inlines"
inline bool CHistory::IsItemSaved(int item) const {
    if (flags && item) {
        bool saved = false;
        if (flags->Item(item).value & kSave)
            saved = true;
        return saved;
    }
    return false;
}
inline bool CHistory::IsItemPersistent(int item) const {
    if (flags && item)
        return (flags->Item(item).value & kPersistent) != 0;
    return false;
}
inline int CHistory::ItemDefaultValue(int item) const {
    if (item)
        return defaults[item];
    return 0;
}
#pragma interface

#endif
