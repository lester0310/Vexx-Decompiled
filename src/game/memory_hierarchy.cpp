// Vexx (GJXP51) - memory_hierarchy
// Range: 0x800AADB0 - 0x800ABACC. Original file: Shared/Support/ResourceSystem/MemoryHierarchy.cpp
// A memory manager that keeps blocks in main memory and moves the oldest ones to a slower one.
#include "game/x_vector.hpp"

struct MemoryBlock;
struct AgePair {
    unsigned int age;
    MemoryBlock* block;
};

// Description of a block, copied into the list entry.
struct MemoryBlockInfo {
    unsigned char fill;
    int inMain;                     // 4
    void* handle;                   // 8
    int size;                       // 12
    int heapIndex;                  // 16
    const char* name;               // 20
    int line;                       // 24
    MemoryBlockInfo(int inMain_, void* handle_, int size_, int heapIndex_, const char* name_, int line_)
        : fill(170), inMain(inMain_), handle(handle_), size(size_), heapIndex(heapIndex_), name(name_), line(line_) {}
};
struct MemoryBlock : MemoryBlockInfo {
    MemoryBlock* previous;          // 28
    MemoryBlock* next;              // 32
    MemoryBlock(const MemoryBlockInfo& info) : MemoryBlockInfo(info), previous(0), next(0) {}
};
struct MemoryBlockList {
    int count;
    MemoryBlock* head;
    MemoryBlock* tail;
};

class CMemoryManager {
public:
    int words[5];
    virtual ~CMemoryManager();      // 20: table of virtual functions
    virtual void* AllocateMemory(unsigned int size, const char* file, int line);
    virtual void FreeMemory(void* handle);
    virtual int CheckHeap();
    virtual void* LookUp(void* handle);
    virtual void Report();
    virtual void* TryAllocate(unsigned int size, const char* file, int line);
    virtual void CopyIn(void* to, void* from, int size);
    virtual void CopyOut(void* to, void* from, int size);
};

struct AgeHeap;
extern "C" {
void __builtin_delete(void*);
void* x_fn_malloc_top__FiPCci(unsigned int size, const char* file, int line);
void fn_8023B72C(AgeHeap* self, const AgePair& value);
void fn_8023B71C(AgeHeap* self);
void* fn_8023B6F4(AgeHeap* self, const x_std::allocator& alloc);
void fn_8023B050(AgeHeap* self, unsigned int count);
void fn_8023AFB4(AgeHeap* self, int flags);
void fn_8023B7A4(MemoryBlockList* self);
void fn_8023B7BC(MemoryBlockList* self, MemoryBlock* block);
void fn_8023B7F0(MemoryBlockList* self, MemoryBlock* block);
void __ct__Q25x_std52stack_Ui_Q25x_std32list_Ui_Q25x_std13allocator_Ui___FRCQ25x_std13allocator_Ui_(void* self, const x_std::allocator& alloc);
void fn_8023B660(void* self);
void __dt__Q25x_std32list_Ui_Q25x_std13allocator_Ui__Fv(void* self, int flags);
int x_printf__FPCce(const char*, ...);
extern const char text_802664A4[] __asm__("lbl_802664A4");
extern const char emptyText802664EC[] __asm__("lbl_802664EC");
extern const char text_802664F0[] __asm__("lbl_802664F0");
extern char __vt__14CMemoryManager[];         // virtual table of CMemoryManager
extern char lbl_802AA758[];         // virtual table of this class

void fn_800AADB0(AgeHeap* self, int index);
void fn_800AAEB4(AgeHeap* self, const AgePair& value);
}

// Binary heap of blocks, oldest first.
struct AgeHeap {
    x_std::allocator alloc;
    AgePair* first;                 // 4
    AgePair* last;                  // 8
    AgePair* capacity;              // 12
    unsigned int size() const { return static_cast<unsigned int>(last - first); }
    AgePair& at(int index) { return first[index]; }
    AgePair& operator[](unsigned int index) { return first[index]; }
    AgePair& back() { return first[size() - 1]; }
    AgeHeap(unsigned int count) {
        fn_8023B6F4(this, x_std::allocator());
        fn_8023B050(this, count);
    }
    ~AgeHeap() { fn_8023AFB4(this, 2); }
    void remove(int index) {
        at(index) = back();
        at(index).block->heapIndex = index;
        fn_8023B71C(this);
        fn_800AADB0(this, index);
    }
};

struct CMemoryHierarchy {
    int words[5];
    void* table;                    // 20
    unsigned int age;               // 24
    int locked;                     // 28
    CMemoryManager* main;           // 32
    CMemoryManager* aux;            // 36
    MemoryBlockList blocks;         // 40
    AgeHeap* heap;                  // 52
    int mainUsed;                   // 56
    int auxUsed;                    // 60
    int auxLimit;                   // 64
};

extern "C" {
void fn_800AAF80(CMemoryHierarchy* self, void* handle);
void fn_800AB08C(CMemoryHierarchy* self, MemoryBlock* block, void* handle);
int fn_800AB820(CMemoryHierarchy* self, MemoryBlock* keep, int force);
void fn_800AB940(CMemoryHierarchy* self, MemoryBlock* block);
MemoryBlock* fn_800ABA44(CMemoryHierarchy* self, void* handle);
void* fn_800ABA4C(CMemoryHierarchy* self, MemoryBlock* block);
void fn_800ABA54(CMemoryHierarchy* self, MemoryBlock* block);
void fn_800ABA90(CMemoryHierarchy* self, MemoryBlock* block);

// 0x800AADB0 (260 bytes): move an entry down to its place
void fn_800AADB0(AgeHeap* self, int index) {
    int left = index << 1;
    int right = left + 1;
    int oldest = index;
    int count = self->size();
    if (left < count && self->at(left).age < self->at(oldest).age)
        oldest = left;
    if (right < count && self->at(right).age < self->at(oldest).age)
        oldest = right;
    if (oldest != index) {
        AgePair held = self->at(index);
        self->at(index) = self->at(oldest);
        self->at(oldest) = held;
        self->at(index).block->heapIndex = index;
        self->at(oldest).block->heapIndex = oldest;
        fn_800AADB0(self, oldest);
    }
}

// 0x800AAEB4 (204 bytes): add an entry
void fn_800AAEB4(AgeHeap* self, const AgePair& value) {
    unsigned int index = self->size();
    fn_8023B72C(self, value);
    while (index != 0 && (*self)[index / 2].age > value.age) {
        unsigned int parent = index / 2;
        (*self)[index] = (*self)[parent];
        (*self)[index].block->heapIndex = index;
        index = parent;
    }
    (*self)[index] = value;
    (*self)[index].block->heapIndex = index;
}

// 0x800AAF80 (268 bytes): FreeMemory
void fn_800AAF80(CMemoryHierarchy* self, void* handle) {
    MemoryBlock* block = fn_800ABA44(self, handle);
    if (block->inMain) {
        self->heap->remove(block->heapIndex);
        self->main->FreeMemory(block->handle);
        self->mainUsed -= block->size;
    } else {
        self->aux->FreeMemory(block->handle);
        self->auxUsed -= block->size;
    }
    fn_8023B7F0(&self->blocks, block);
    delete block;
}

// 0x800AB08C (312 bytes): move a block to the slower memory
void fn_800AB08C(CMemoryHierarchy* self, MemoryBlock* block, void* handle) {
    void* from = self->main->LookUp(block->handle);
    void* to = self->aux->LookUp(handle);
    self->aux->CopyIn(to, from, block->size);
    fn_800ABA54(self, block);
    block->inMain = 0;
    block->handle = handle;
    self->heap->remove(block->heapIndex);
    block->heapIndex = 0xFFFFFF;
    self->mainUsed -= block->size;
    self->auxUsed += block->size;
}

extern "C" {
extern const char lbl_80266404[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_80266430[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_8026644C[] = "***** Heap report requested, but not supported with Main Heap Memory Manager. *****\n";
extern const char lbl_802664A4[] = "C:/Projects/NewTech/Shared/Support/ResourceSystem/MemoryHierarchy.cpp";
extern const char lbl_802664EC[] = "";
extern const char lbl_802664F0[] = "BEGIN MEMORY HIERARCHY DUMP \n";
}

// 0x800AB1C4 (512 bytes): Report
void fn_800AB1C4(CMemoryHierarchy* self) {
    x_printf__FPCce(text_802664F0);
    MemoryBlock* block;
    for (block = self->blocks.head; block; block = block->next) {
        if (block->inMain) {
            unsigned char* data = static_cast<unsigned char*>(self->main->LookUp(block->handle));
            x_printf__FPCce("MemMgr(%d)-Key(%8X)-KeyOther(%8x)-Addr(%8X)-Size(%10d)-Line(%4d)-File(%s)-Byte0(%02X)\n", block->inMain ? 1 : 2, block, block->handle, data, block->size, block->line,
                            block->name ? block->name : "(null)", *data);
        }
    }
    for (block = self->blocks.head; block; block = block->next) {
        if (!block->inMain) {
            unsigned char* data = static_cast<unsigned char*>(self->aux->LookUp(block->handle));
            x_printf__FPCce("MemMgr(%d)-Key(%8X)-KeyOther(%8x)-Addr(%8X)-Size(%10d)-Line(%4d)-File(%s)-Byte0(%02X)\n", block->inMain ? 1 : 2, block, block->handle, data, block->size, block->line,
                            block->name ? block->name : "(null)", *data);
        }
    }
    for (unsigned int i = 0; i < self->heap->size(); ++i)
        x_printf__FPCce("%3d: %6d , %8X\n", i, (*self->heap)[i].age, (*self->heap)[i].block);
    x_printf__FPCce("END MEMORY HIERARCHY DUMP\n");
    self->aux->Report();
}

// 0x800AB3C4 (8 bytes)
int fn_800AB3C4(CMemoryHierarchy* self) { return self->mainUsed; }

// 0x800AB3CC (8 bytes)
int fn_800AB3CC(CMemoryHierarchy* self) { return self->auxUsed; }

// 0x800AB3D4 (176 bytes): constructor
CMemoryHierarchy* fn_800AB3D4(CMemoryHierarchy* self, CMemoryManager* main, CMemoryManager* aux, int auxLimit) {
    self->table = __vt__14CMemoryManager;
    __ct__Q25x_std52stack_Ui_Q25x_std32list_Ui_Q25x_std13allocator_Ui___FRCQ25x_std13allocator_Ui_(self, x_std::allocator());
    fn_8023B660(self);
    self->table = lbl_802AA758;
    self->age = 0;
    self->locked = 0;
    self->main = main;
    self->aux = aux;
    fn_8023B7A4(&self->blocks);
    self->heap = 0;
    self->mainUsed = 0;
    self->auxUsed = 0;
    self->auxLimit = auxLimit;
    self->heap = new AgeHeap(512);
    return self;
}

// 0x800AB484 (184 bytes): destructor
void fn_800AB484(CMemoryHierarchy* self, int flags) {
    self->table = lbl_802AA758;
    for (MemoryBlock* block = self->blocks.head; block; block = block->next)
        fn_800AAF80(self, fn_800ABA4C(self, block));
    delete self->heap;
    self->table = __vt__14CMemoryManager;
    fn_8023B660(self);
    __dt__Q25x_std32list_Ui_Q25x_std13allocator_Ui__Fv(self, 2);
    if (flags & 1)
        __builtin_delete(self);
}

// 0x800AB53C (180 bytes): move blocks out until the slower memory is full
int fn_800AB53C(CMemoryHierarchy* self) {
    int moved = 0;
    int done;
    do {
        done = 1;
        if (self->heap->size() != 0 && self->auxUsed < self->auxLimit) {
            MemoryBlock* block = self->heap->first->block;
            void* handle = self->aux->TryAllocate(block->size, text_802664A4, 270);
            if (handle) {
                done = 0;
                fn_800AB08C(self, block, handle);
                moved = 1;
            }
        }
    } while (!done);
    return moved;
}

// 0x800AB5F0 (256 bytes): AllocateMemory
void* fn_800AB5F0(CMemoryHierarchy* self, unsigned int size, const char* name, int line) {
    void* handle = x_fn_malloc_top__FiPCci(size, emptyText802664EC, 0);
    self->mainUsed += size;
    int index = self->heap->size();
    MemoryBlock* block = new MemoryBlock(MemoryBlockInfo(1, handle, size, index, name, line));
    fn_8023B7BC(&self->blocks, block);
    AgePair entry;
    entry.age = self->age;
    entry.block = block;
    fn_800AAEB4(self->heap, entry);
    return fn_800ABA4C(self, block);
}

// 0x800AB6F0 (128 bytes): CheckHeap
int fn_800AB6F0(CMemoryHierarchy* self) {
    int main = self->main->CheckHeap();
    int aux = self->aux->CheckHeap();
    return main || aux;
}

// 0x800AB770 (136 bytes): LookUp
void* fn_800AB770(CMemoryHierarchy* self, void* handle) {
    MemoryBlock* block = fn_800ABA44(self, handle);
    if (!block->inMain)
        fn_800AB940(self, block);
    int index = block->heapIndex;
    self->heap->at(index).age = self->age;
    fn_800AADB0(self->heap, index);
    return self->main->LookUp(block->handle);
}

// 0x800AB7F8 (40 bytes)
int fn_800AB7F8(CMemoryHierarchy* self, int force) { return fn_800AB820(self, 0, force); }

// 0x800AB820 (288 bytes): move old blocks out, at most 64 KB at a time
int fn_800AB820(CMemoryHierarchy* self, MemoryBlock* keep, int force) {
    unsigned int total = 0;
    int count = 0;
    int done;
    do {
        done = 1;
        if (!self->locked && self->mainUsed > 0 && self->auxUsed < self->auxLimit) {
            AgePair* oldest = self->heap->first;
            MemoryBlock* block = oldest->block;
            if ((count == 0 || total + block->size <= 0xFFFF) && block != keep && (force || oldest->age + 1 < self->age)) {
                void* handle = self->aux->TryAllocate(block->size, text_802664A4, 467);
                if (handle) {
                    ++count;
                    fn_800AB08C(self, block, handle);
                    done = 0;
                    total += block->size;
                }
            }
        }
    } while (!done);
    return total;
}

// 0x800AB940 (260 bytes): bring a block back to main memory
void fn_800AB940(CMemoryHierarchy* self, MemoryBlock* block) {
    void* handle = x_fn_malloc_top__FiPCci(block->size, emptyText802664EC, 0);
    void* to = self->main->LookUp(handle);
    void* from = self->aux->LookUp(block->handle);
    self->aux->CopyOut(to, from, block->size);
    fn_800ABA90(self, block);
    block->inMain = 1;
    block->handle = handle;
    AgePair entry;
    entry.age = self->age;
    entry.block = block;
    fn_800AAEB4(self->heap, entry);
    self->mainUsed += block->size;
    self->auxUsed -= block->size;
}

// 0x800ABA44 (8 bytes): handle to block
MemoryBlock* fn_800ABA44(CMemoryHierarchy*, void* handle) { return static_cast<MemoryBlock*>(handle); }

// 0x800ABA4C (8 bytes): block to handle
void* fn_800ABA4C(CMemoryHierarchy*, MemoryBlock* block) { return block; }

// 0x800ABA54 (60 bytes)
void fn_800ABA54(CMemoryHierarchy* self, MemoryBlock* block) { self->main->FreeMemory(block->handle); }

// 0x800ABA90 (60 bytes)
void fn_800ABA90(CMemoryHierarchy* self, MemoryBlock* block) { self->aux->FreeMemory(block->handle); }
}

// No code of the game reads these
extern "C" {
extern const char lbl_8026659C[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_802665C8[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_802665E4[] = "Filename not saved in release builds.";
extern const char lbl_8026660C[] = "***** Heap report requested, but not supported with Main Heap Memory Manager. *****\n";
}
