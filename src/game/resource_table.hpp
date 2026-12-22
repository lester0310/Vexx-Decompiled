#ifndef GAME_RESOURCE_TABLE_HPP
#define GAME_RESOURCE_TABLE_HPP

// Resource tables and the counted handles into them.
#include "game/x_vector.hpp"
#include "game/x_list.hpp"

extern "C" {
void ignore_arena_count__FRCUi(const unsigned int&);
void UNREF__FRCUi(const void*);
}

enum {
    kResourceFailed = 0xFFFD,
    kResourceNone = 0xFFFE,
    kResourceUnloaded = 0xFFFF
};

struct ResourceEntry {
    int references;
    unsigned int state;             // 4: a pointer, or 0xFFFD to 0xFFFF
    int word8;
    unsigned int hash;              // 12: crc32 of the name
    int loaded;                     // 16
    bool IsPending() const { return !(state - kResourceFailed > 2); }
    bool Is(unsigned int value) const { return state == value; }
};

struct ResourceRequest {
    unsigned int index;
    void (*callback)(void*);
    void* data;
};

struct ResourceTable {
    x_std::vector<ResourceEntry> entries;
    int words16[9];
    x_std::list<ResourceRequest> requests;  // 52

    virtual void Slot1();                   // 72: table of virtual functions
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Unload(unsigned int index);
    virtual void Load(unsigned int index, const char* source);

    void Check(unsigned int index) const {
        ignore_arena_count__FRCUi(index);
        UNREF__FRCUi(this);
    }
    ResourceEntry& Entry(unsigned int index) {
        Check(index);
        return entries.first[index];
    }
    void AddReference(unsigned int index) { ++Entry(index).references; }
    void Release(unsigned int index) {
        if (--Entry(index).references == 0)
            Unload(index);
    }
};

// Counted index of a table entry. Retail holds one copy of these two calls per resource type.
typedef void (*ResourceCount)(ResourceTable*, unsigned int);
template <ResourceCount add, ResourceCount release> struct ResourceHandle {
    unsigned int index;
    ResourceTable* table;
    ResourceHandle(unsigned int index_, ResourceTable* table_) : index(index_), table(table_) { table->AddReference(index); }
    ResourceHandle(const ResourceHandle& other) : index(other.index), table(other.table) { add(table, index); }
    ~ResourceHandle() { release(table, index); }
};

#endif
