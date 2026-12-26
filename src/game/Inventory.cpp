// Vexx (GJXP51) - CInventory: counted items
// INFERRED: the file name, from the class.
// Range: 0x80102474 - 0x80102664 (496 bytes, 5 functions)
//
// Items are numbered from 1.
#pragma interface
#include "game/actor_parts.hpp"

extern "C" int x_stricmp__FPCcT0(const char* a, const char* b);

struct Allocator {
    Allocator() {}
};

struct CItem {
    int m_count;
    int m_maximum;
    CItem(int count, int maximum) : m_count(count), m_maximum(maximum) {}
    void SetMaximum(int maximum) __asm__("fn_80223C08");
};

// x_std::vector of items
class ItemList {
public:
    ItemList(const Allocator& allocator = Allocator()) __asm__("__ct__Q25x_std62vector_14CInventoryItem_Q25x_std27allocator_14CInventoryItem__FRCQ25x_std27allocator_14CInventoryItem_");
    ~ItemList();
    void resize(unsigned int count, CItem value) __asm__("resize__Q25x_std62vector_14CInventoryItem_Q25x_std27allocator_14CInventoryItem__FUi14CInventoryItem");
    int size() const { return m_last - m_first; }
    CItem& operator[](int index) { return m_first[index]; }

private:
    Allocator m_allocator;
    CItem* m_first;
    CItem* m_last;
    CItem* m_capacity;
};

class CInventory {
public:
    CInventory(int count);
    virtual ~CInventory();
    virtual const char* ItemName(int item) const;
    virtual int ItemId(const char* name) const;
    void Clear(int first, int last);

private:
    ItemList m_items; // 0
    // 16: table of virtual functions
};

CInventory::CInventory(int count) {
    m_items.resize(count, CItem(0, 0x7fffffff));
    Clear(1, m_items.size());
}

CInventory::~CInventory() {}

void CInventory::Clear(int first, int last) {
    for (int i = first; i <= last; ++i) {
        CItem& item = m_items[i - 1];
        item.m_count = 0;
        item.SetMaximum(item.m_maximum);
    }
}

const char* CInventory::ItemName(int) const { return 0; }

// Returns 0 when there is no item with this name.
int CInventory::ItemId(const char* name) const {
    int id = 0;
    for (int i = 1; !id && i <= m_items.size(); ++i) {
        const char* itemName = ItemName(i);
        if (itemName && x_stricmp__FPCcT0(itemName, name) == 0)
            id = i;
    }
    return id;
}
