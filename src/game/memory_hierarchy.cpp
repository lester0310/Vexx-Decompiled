// Vexx (GJXP51) - memory_hierarchy
// Range: 0x800AADB0 - 0x800ABACC. Original file: Shared/Support/ResourceSystem/MemoryHierarchy.cpp
// A memory manager that keeps blocks in main memory and moves the oldest ones to a slower one.
#pragma implementation "memory_manager.hpp"
#pragma implementation "memory_hierarchy.hpp"
#include "game/x_vector.hpp"
#include "game/memory_manager.hpp"

struct MemoryBlock;
struct AgePair {
    unsigned int age;
    MemoryBlock* block;
};

// Description of a block, copied into the list entry.
struct MemoryBlockInfo {
    unsigned char fill;
    int inMain;                     // 4
    unsigned int handle;                   // 8
    int size;                       // 12
    int heapIndex;                  // 16
    const char* name;               // 20
    int line;                       // 24
    MemoryBlockInfo(int inMain_, unsigned int handle_, int size_, int heapIndex_, const char* name_, int line_)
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
    MemoryBlockList();
};

struct AgeHeap;
extern "C" {
void __builtin_delete(void*);
void* x_fn_malloc_top__FiPCci(unsigned int size, const char* file, int line);
void push_back__Q25x_std46vector_7AgePair_Q25x_std19allocator_7AgePair__FRC7AgePair(AgeHeap* self, const AgePair& value);
void pop_back__Q25x_std46vector_7AgePair_Q25x_std19allocator_7AgePair__Fv(AgeHeap* self);
void* __ct__Q25x_std46vector_7AgePair_Q25x_std19allocator_7AgePair__FRCQ25x_std19allocator_7AgePair_(AgeHeap* self, const x_std::allocator& alloc);
void reserve__Q25x_std46vector_7AgePair_Q25x_std19allocator_7AgePair__FUi(AgeHeap* self, unsigned int count);
void __dt__Q25x_std46vector_7AgePair_Q25x_std19allocator_7AgePair__Fv(AgeHeap* self, int flags);
void push_front__15MemoryBlockListFP11MemoryBlock(MemoryBlockList* self, MemoryBlock* block);
void erase__15MemoryBlockListFP11MemoryBlock(MemoryBlockList* self, MemoryBlock* block);
void __ct__Q25x_std52stack_Ui_Q25x_std32list_Ui_Q25x_std13allocator_Ui___FRCQ25x_std13allocator_Ui_(void* self, const x_std::allocator& alloc);
void x_clear__Q25x_std52stack_Ui_Q25x_std32list_Ui_Q25x_std13allocator_Ui___Fv(void* self);
void __dt__Q25x_std32list_Ui_Q25x_std13allocator_Ui__Fv(void* self, int flags);
int x_printf__FPCce(const char*, ...);
extern const char text_802664A4[] __asm__("lbl_802664A4");
extern const char emptyText802664EC[] __asm__("lbl_802664EC");
extern const char text_802664F0[] __asm__("lbl_802664F0");

void AgeHeap_MoveDown__FPvi(AgeHeap* self, int index);
void AgeHeap_Add__FPvPCv(AgeHeap* self, const AgePair& value);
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
        __ct__Q25x_std46vector_7AgePair_Q25x_std19allocator_7AgePair__FRCQ25x_std19allocator_7AgePair_(this, x_std::allocator());
        reserve__Q25x_std46vector_7AgePair_Q25x_std19allocator_7AgePair__FUi(this, count);
    }
    ~AgeHeap() { __dt__Q25x_std46vector_7AgePair_Q25x_std19allocator_7AgePair__Fv(this, 2); }
    void remove(int index) {
        at(index) = back();
        at(index).block->heapIndex = index;
        pop_back__Q25x_std46vector_7AgePair_Q25x_std19allocator_7AgePair__Fv(this);
        AgeHeap_MoveDown__FPvi(this, index);
    }
};

#include "game/memory_hierarchy.hpp"
#pragma interface "memory_manager_inlines"
inline CMemoryManager::CMemoryManager() {
    __ct__Q25x_std52stack_Ui_Q25x_std32list_Ui_Q25x_std13allocator_Ui___FRCQ25x_std13allocator_Ui_(this, x_std::allocator());
    x_clear__Q25x_std52stack_Ui_Q25x_std32list_Ui_Q25x_std13allocator_Ui___Fv(this);
}
inline CMemoryManager::~CMemoryManager() {
    x_clear__Q25x_std52stack_Ui_Q25x_std32list_Ui_Q25x_std13allocator_Ui___Fv(this);
    __dt__Q25x_std32list_Ui_Q25x_std13allocator_Ui__Fv(this, 2);
}
#pragma interface

extern "C" {
void MoveToAuxMemory__16CMemoryHierarchyFPvPv(CMemoryHierarchy* self, MemoryBlock* block, unsigned int handle);
int MoveOldBlocksExcept__16CMemoryHierarchyFPvi(CMemoryHierarchy* self, MemoryBlock* keep, int force);
void MoveToMainMemory__16CMemoryHierarchyFPv(CMemoryHierarchy* self, MemoryBlock* block);
MemoryBlock* HandleToBlock__16CMemoryHierarchyFUi(const CMemoryHierarchy* self, unsigned int key);
unsigned int BlockToHandle__16CMemoryHierarchyFPv(const CMemoryHierarchy* self, MemoryBlock* block);
void FreeInMainMemory__16CMemoryHierarchyFPv(CMemoryHierarchy* self, MemoryBlock* block);
void FreeInAuxMemory__16CMemoryHierarchyFPv(CMemoryHierarchy* self, MemoryBlock* block);

// 0x800AADB0 (260 bytes): move an entry down to its place
// Name INFERRED (not recovered): describes what the code does.
void AgeHeap_MoveDown__FPvi(AgeHeap* self, int index) {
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
        AgeHeap_MoveDown__FPvi(self, oldest);
    }
}

// 0x800AAEB4 (204 bytes): add an entry
// Name INFERRED (not recovered): describes what the code does.
void AgeHeap_Add__FPvPCv(AgeHeap* self, const AgePair& value) {
    unsigned int index = self->size();
    push_back__Q25x_std46vector_7AgePair_Q25x_std19allocator_7AgePair__FRC7AgePair(self, value);
    while (index != 0 && (*self)[index / 2].age > value.age) {
        unsigned int parent = index / 2;
        (*self)[index] = (*self)[parent];
        (*self)[index].block->heapIndex = index;
        index = parent;
    }
    (*self)[index] = value;
    (*self)[index].block->heapIndex = index;
}

}

// 0x800AAF80 (268 bytes): FreeMemory
// Name INFERRED (not recovered): describes what the code does.
void CMemoryHierarchy::FreeMemory(unsigned int key) {
    MemoryBlock* block = HandleToBlock__16CMemoryHierarchyFUi(this, key);
    if (block->inMain) {
        heap->remove(block->heapIndex);
        main->FreeMemory(block->handle);
        mainUsed -= block->size;
    } else {
        aux->FreeMemory(block->handle);
        auxUsed -= block->size;
    }
    erase__15MemoryBlockListFP11MemoryBlock(&blocks, block);
    delete block;
}

extern "C" {

// 0x800AB08C (312 bytes): move a block to the slower memory
// Name INFERRED (not recovered): describes what the code does.
void MoveToAuxMemory__16CMemoryHierarchyFPvPv(CMemoryHierarchy* self, MemoryBlock* block, unsigned int handle) {
    void* from = self->main->LookUp(block->handle);
    void* to = self->aux->LookUp(handle);
    self->aux->CopyIn(to, from, block->size);
    FreeInMainMemory__16CMemoryHierarchyFPv(self, block);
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

}

// 0x800AB1C4 (512 bytes): Report
// Name INFERRED (not recovered): describes what the code does.
void CMemoryHierarchy::Report() const {
    x_printf__FPCce(text_802664F0);
    MemoryBlock* block;
    for (block = blocks.head; block; block = block->next) {
        if (block->inMain) {
            unsigned char* data = static_cast<unsigned char*>(main->LookUp(block->handle));
            x_printf__FPCce("MemMgr(%d)-Key(%8X)-KeyOther(%8x)-Addr(%8X)-Size(%10d)-Line(%4d)-File(%s)-Byte0(%02X)\n", block->inMain ? 1 : 2, block, block->handle, data, block->size, block->line,
                            block->name ? block->name : "(null)", *data);
        }
    }
    for (block = blocks.head; block; block = block->next) {
        if (!block->inMain) {
            unsigned char* data = static_cast<unsigned char*>(aux->LookUp(block->handle));
            x_printf__FPCce("MemMgr(%d)-Key(%8X)-KeyOther(%8x)-Addr(%8X)-Size(%10d)-Line(%4d)-File(%s)-Byte0(%02X)\n", block->inMain ? 1 : 2, block, block->handle, data, block->size, block->line,
                            block->name ? block->name : "(null)", *data);
        }
    }
    for (unsigned int i = 0; i < heap->size(); ++i)
        x_printf__FPCce("%3d: %6d , %8X\n", i, (*heap)[i].age, (*heap)[i].block);
    x_printf__FPCce("END MEMORY HIERARCHY DUMP\n");
    aux->Report();
}

extern "C" {

}

// 0x800AB3C4 (8 bytes)
// Name INFERRED (not recovered): describes what the code does.
int CMemoryHierarchy::MainUsed() const { return mainUsed; }

extern "C" {

}

// 0x800AB3CC (8 bytes)
// Name INFERRED (not recovered): describes what the code does.
int CMemoryHierarchy::AuxUsed() const { return auxUsed; }

extern "C" {

}

// 0x800AB3D4 (176 bytes)
// Name INFERRED (not recovered): describes what the code does.
CMemoryHierarchy::CMemoryHierarchy(CMemoryManager* newMain, CAuxilliaryMemoryManager* newAux, int newLimit)
    : age(0), locked(0), main(newMain), aux(newAux), heap(0), mainUsed(0), auxUsed(0), auxLimit(newLimit) {
    heap = new AgeHeap(512);
}

// 0x800AB484 (184 bytes)
// Name INFERRED (not recovered): describes what the code does.
CMemoryHierarchy::~CMemoryHierarchy() {
    for (MemoryBlock* block = blocks.head; block; block = block->next)
        CMemoryHierarchy::FreeMemory(BlockToHandle__16CMemoryHierarchyFPv(this, block));
    delete heap;
}

extern "C" {
}

// 0x800AB53C (180 bytes): move blocks out until the slower memory is full
// Name INFERRED (not recovered): describes what the code does.
int CMemoryHierarchy::MoveAllOut() {
    int moved = 0;
    int done;
    do {
        done = 1;
        if (heap->size() != 0 && auxUsed < auxLimit) {
            MemoryBlock* block = heap->first->block;
            unsigned int handle = aux->TryAllocate(block->size, text_802664A4, 270);
            if (handle) {
                done = 0;
                MoveToAuxMemory__16CMemoryHierarchyFPvPv(this, block, handle);
                moved = 1;
            }
        }
    } while (!done);
    return moved;
}

extern "C" {

}

// 0x800AB5F0 (256 bytes): AllocateMemory
// Name INFERRED (not recovered): describes what the code does.
unsigned int CMemoryHierarchy::AllocateMemory(unsigned int size, const char* name, int line) {
    unsigned int handle = (unsigned int)x_fn_malloc_top__FiPCci(size, emptyText802664EC, 0);
    mainUsed += size;
    int index = heap->size();
    MemoryBlock* block = new MemoryBlock(MemoryBlockInfo(1, handle, size, index, name, line));
    push_front__15MemoryBlockListFP11MemoryBlock(&blocks, block);
    AgePair entry;
    entry.age = age;
    entry.block = block;
    AgeHeap_Add__FPvPCv(heap, entry);
    return BlockToHandle__16CMemoryHierarchyFPv(this, block);
}

extern "C" {

}

// 0x800AB6F0 (128 bytes): CheckHeap
// Name INFERRED (not recovered): describes what the code does.
int CMemoryHierarchy::Defragment() {
    int isMainDone = main->Defragment();
    int isAuxDone = aux->Defragment();
    return isMainDone || isAuxDone;
}

extern "C" {

}

// 0x800AB770 (136 bytes): LookUp
// Name INFERRED (not recovered): describes what the code does.
void* CMemoryHierarchy::LookUp(unsigned int key) const {
    MemoryBlock* block = HandleToBlock__16CMemoryHierarchyFUi(this, key);
    if (!block->inMain)
        MoveToMainMemory__16CMemoryHierarchyFPv(const_cast<CMemoryHierarchy*>(this), block);
    int index = block->heapIndex;
    heap->at(index).age = age;
    AgeHeap_MoveDown__FPvi(heap, index);
    return main->LookUp(block->handle);
}

extern "C" {

// 0x800AB7F8 (40 bytes)
// Name INFERRED (not recovered): describes what the code does.
int MoveOldBlocks__16CMemoryHierarchyFi(CMemoryHierarchy* self, int force) { return MoveOldBlocksExcept__16CMemoryHierarchyFPvi(self, 0, force); }

// 0x800AB820 (288 bytes): move old blocks out, at most 64 KB at a time
// Name INFERRED (not recovered): describes what the code does.
int MoveOldBlocksExcept__16CMemoryHierarchyFPvi(CMemoryHierarchy* self, MemoryBlock* keep, int force) {
    unsigned int total = 0;
    int count = 0;
    int done;
    do {
        done = 1;
        if (!self->locked && self->mainUsed > 0 && self->auxUsed < self->auxLimit) {
            AgePair* oldest = self->heap->first;
            MemoryBlock* block = oldest->block;
            if ((count == 0 || total + block->size <= 0xFFFF) && block != keep && (force || oldest->age + 1 < self->age)) {
                unsigned int handle = self->aux->TryAllocate(block->size, text_802664A4, 467);
                if (handle) {
                    ++count;
                    MoveToAuxMemory__16CMemoryHierarchyFPvPv(self, block, handle);
                    done = 0;
                    total += block->size;
                }
            }
        }
    } while (!done);
    return total;
}

// 0x800AB940 (260 bytes): bring a block back to main memory
// Name INFERRED (not recovered): describes what the code does.
void MoveToMainMemory__16CMemoryHierarchyFPv(CMemoryHierarchy* self, MemoryBlock* block) {
    unsigned int handle = (unsigned int)x_fn_malloc_top__FiPCci(block->size, emptyText802664EC, 0);
    void* to = self->main->LookUp(handle);
    void* from = self->aux->LookUp(block->handle);
    self->aux->CopyOut(to, from, block->size);
    FreeInAuxMemory__16CMemoryHierarchyFPv(self, block);
    block->inMain = 1;
    block->handle = handle;
    AgePair entry;
    entry.age = self->age;
    entry.block = block;
    AgeHeap_Add__FPvPCv(self->heap, entry);
    self->mainUsed += block->size;
    self->auxUsed -= block->size;
}

// 0x800ABA44 (8 bytes): handle to block
// Name INFERRED (not recovered): describes what the code does.
MemoryBlock* HandleToBlock__16CMemoryHierarchyFUi(const CMemoryHierarchy*, unsigned int key) { return reinterpret_cast<MemoryBlock*>(key); }

// 0x800ABA4C (8 bytes): block to handle
// Name INFERRED (not recovered): describes what the code does.
unsigned int BlockToHandle__16CMemoryHierarchyFPv(const CMemoryHierarchy*, MemoryBlock* block) { return reinterpret_cast<unsigned int>(block); }

// 0x800ABA54 (60 bytes)
// Name INFERRED (not recovered): describes what the code does.
void FreeInMainMemory__16CMemoryHierarchyFPv(CMemoryHierarchy* self, MemoryBlock* block) { self->main->FreeMemory(block->handle); }

// 0x800ABA90 (60 bytes)
// Name INFERRED (not recovered): describes what the code does.
void FreeInAuxMemory__16CMemoryHierarchyFPv(CMemoryHierarchy* self, MemoryBlock* block) { self->aux->FreeMemory(block->handle); }
}

// No code of the game reads these
extern "C" {
extern const char lbl_8026659C[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_802665C8[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_802665E4[] = "Filename not saved in release builds.";
extern const char lbl_8026660C[] = "***** Heap report requested, but not supported with Main Heap Memory Manager. *****\n";
}
