// Vexx (GJXP51) - aux_defragging_memory_manager
// Address: 0x8012CC34 - 0x8012D97C, 18 functions.

// Empty allocation tag. Retail emits it ahead of the heap report strings.

// No code of the game reads these
extern "C" {
extern const char lbl_8026FDB8[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_8026FDE4[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_8026FE00[] = "***** Heap report requested, but not supported with Main Heap Memory Manager. *****\n";
}
extern const char lbl_8026FE58[] = "";

#pragma implementation "gc_auxilliary_memory_manager.hpp"

extern "C" {
extern void* __nw__FUi(unsigned int);
extern void __builtin_delete(void*);
extern void* x_memcpy_pointer(void*, const void*, int);
extern int x_memcpy__FPvPCvi(void*, const void*, int);

static inline int list_iter_neq(void* a, void* b) {
    return a != b;
}
extern void __builtin_vec_delete(void*);
extern void __dt__Q25x_std32list_Ui_Q25x_std13allocator_Ui__Fv(void*, int);
extern void begin__Q25x_std54list_P10CAllocNode_Q25x_std24allocator_P10CAllocNode__Fv(void*, void*, ...);
extern void end__Q25x_std54list_P10CAllocNode_Q25x_std24allocator_P10CAllocNode__Fv(void*, void*, ...);
extern void x_clear__Q25x_std52stack_Ui_Q25x_std32list_Ui_Q25x_std13allocator_Ui___Fv(void*);
void __ct__Q25x_std52stack_Ui_Q25x_std32list_Ui_Q25x_std13allocator_Ui___FRCQ25x_std13allocator_Ui_(void*, void*);
struct DefragIter;
extern void ignore_arena_count__FRCUi(const unsigned int*);

struct DefragIter {
    void* node;
};

struct DefragBlockInfo {
    unsigned int size;
    void* ptr;
    void* fn;
    void* user1;
    void* user2;
    int inUse;
    DefragBlockInfo(unsigned int sz, void* p, void* f = 0, void* u1 = 0, void* u2 = 0, int iu = 0)
        : size(sz), ptr(p), fn(f), user1(u1), user2(u2), inUse(iu) {}
    DefragBlockInfo(void* p, void* f, void* u1, void* u2, int iu)
        : ptr(p), fn(f), user1(u1), user2(u2), inUse(iu) {}
    static inline void* operator new(unsigned int sz) {
        return __nw__FUi(sz);
    }
};
static inline DefragBlockInfo* block_at(void* it) { return *(DefragBlockInfo**)((char*)it + 8); }
extern DefragIter fn_8024ADC4_sret(void*, DefragIter, void*, ...) __asm__("insert__Q25x_std54list_P10CAllocNode_Q25x_std24allocator_P10CAllocNode__FQ35x_std54list_P10CAllocNode_Q25x_std24allocator_P10CAllocNode__8iteratorRCP10CAllocNode");
extern void UNREF_10CAllocNode___FRC10CAllocNode(void*);
extern void begin__Q25x_std54list_P10CAllocNode_Q25x_std24allocator_P10CAllocNode__CFv(void*, void*, ...);
extern void end__Q25x_std54list_P10CAllocNode_Q25x_std24allocator_P10CAllocNode__CFv(void*, void*, ...);
extern void x_printf__FPCce(const char*, ...);

struct DefragUsage {
    char pad[48];
    unsigned int total;
    void* callback;
    void* userData;
    unsigned int used;
};
// printf returns int. A void declaration changes the argument schedule.
extern int print_defrag_usage(const char*, ...) __asm__("x_printf__FPCce");
}

struct DefragAddress {
    unsigned int value;
    DefragAddress(unsigned int v) : value(v) {}
};

struct DefragBlock {
    unsigned int size;
    DefragAddress address;
    void (*move)(unsigned int, unsigned int, unsigned int);
    void* user1;
    void* user2;
    int inUse;
    DefragBlock(unsigned int s, unsigned int a) : size(s), address(a), move(0), user1(0), user2(0), inUse(0) {}
};

struct DefragNode {
    DefragNode* next;
    DefragNode* prev;
    DefragBlock* block;
};

struct DefragListIter {
    DefragNode* node;
    DefragBlock*& operator*() const {
        return node->block;
    }
    DefragListIter& operator++() {
        node = node->next;
        return *this;
    }
    DefragListIter& operator--() {
        node = node->prev;
        return *this;
    }
    bool operator==(const DefragListIter& o) const {
        return node == o.node;
    }
    bool operator!=(const DefragListIter& o) const {
        return node != o.node;
    }
};

struct DefragManager {
    int base[5];
    void* vtable;
    char list[12];
    char pad24[8];
    void* pool;
    unsigned int size;
    void* callback;
    void* userData;
    int field3C;
    int field40;
};

extern "C" {
    extern DefragListIter defrag_begin(void*, ...) __asm__("begin__Q25x_std54list_P10CAllocNode_Q25x_std24allocator_P10CAllocNode__Fv");
    extern DefragListIter defrag_end(void*, ...) __asm__("end__Q25x_std54list_P10CAllocNode_Q25x_std24allocator_P10CAllocNode__Fv");
    extern DefragListIter defrag_erase(void*, DefragListIter, ...) __asm__("CombineNodes__24CDefraggingMemoryManagerFQ35x_std54list_P10CAllocNode_Q25x_std24allocator_P10CAllocNode__8iteratorQ35x_std54list_P10CAllocNode_Q25x_std24allocator_P10CAllocNode__8iterator");
    extern void defrag_push(void*, DefragBlock* const&) __asm__("push_back__Q25x_std54list_P10CAllocNode_Q25x_std24allocator_P10CAllocNode__FRCP10CAllocNode");
    extern void defrag_check(void*) __asm__("UNREF_10CAllocNode___FRC10CAllocNode");
    extern DefragListIter defrag_merge_b(void*, DefragListIter, ...) __asm__("MakeBlockFree__27CAuxDefraggingMemoryManagerFQ35x_std54list_P10CAllocNode_Q25x_std24allocator_P10CAllocNode__8iterator");
    extern void* defrag_alloc_pool(int, int, const char*, int) __asm__("GCNAllocateSPUMemory__Fii");
}

// Grow `into` by the size of `from`, then delete `from`.
static inline void DefragAbsorb(void* list, DefragListIter into, DefragListIter from) {
    **into = DefragBlock((*into)->size + (*from)->size, (*into)->address.value);
    __builtin_delete(*from);
    defrag_erase(list, from);
}

extern "C" {
extern void __ct__Q25x_std52stack_Ui_Q25x_std32list_Ui_Q25x_std13allocator_Ui___FRCQ25x_std13allocator_Ui_(void*, void*);

}
struct AllocNodesAllocator {
    AllocNodesAllocator() {}
};
// x_std::list<CAllocNode*>. Its members are in engine_quaternion_spline_trees.cpp.
struct AllocNodes {
    int words[5];
    AllocNodes(const AllocNodesAllocator& allocator = AllocNodesAllocator());
    ~AllocNodes();
};
#include "game/gc_auxilliary_memory_manager.hpp"
#pragma interface "memory_manager_inlines"
inline CMemoryManager::CMemoryManager() {
    AllocNodesAllocator allocator;
    __ct__Q25x_std52stack_Ui_Q25x_std32list_Ui_Q25x_std13allocator_Ui___FRCQ25x_std13allocator_Ui_(this, &allocator);
    x_clear__Q25x_std52stack_Ui_Q25x_std32list_Ui_Q25x_std13allocator_Ui___Fv(this);
}
inline CMemoryManager::~CMemoryManager() {
    x_clear__Q25x_std52stack_Ui_Q25x_std32list_Ui_Q25x_std13allocator_Ui___Fv(this);
    __dt__Q25x_std32list_Ui_Q25x_std13allocator_Ui__Fv(this, 2);
}
// Name INFERRED (not recovered): describes what the code does.
inline CAuxilliaryMemoryManager::~CAuxilliaryMemoryManager() {}
#pragma interface

// 0x8012CC34 (244 bytes): __dt__27CAuxDefraggingMemoryManagerFv — identical to __dt__24CDefraggingMemoryManagerFv with
// vtable lbl_802B1688 and Report__27CAuxDefraggingMemoryManagerCFv.
// Name INFERRED (not recovered): describes what the code does.
CGCAuxilliaryMemoryManager::~CGCAuxilliaryMemoryManager() {
    CGCAuxilliaryMemoryManager::Report();
    void* it;
    void* end;
    begin__Q25x_std54list_P10CAllocNode_Q25x_std24allocator_P10CAllocNode__Fv(&it, &m_nodes);
    while (end__Q25x_std54list_P10CAllocNode_Q25x_std24allocator_P10CAllocNode__Fv(&end, &m_nodes), list_iter_neq(it, end)) {
        __builtin_delete(*(void**)((char*)it + 8));
        it = *(void**)it;
    }
    delete[] m_pool;
    m_freeSome = 0;
    m_argument = 0;
    m_pool = 0;
}

extern "C" {

// 0x8012CD28 (364 bytes): SplitNode__27CAuxDefraggingMemoryManagerFQ35x_std54list_P10CAllocNode_Q25x_std24allocator_P10CAllocNode__8iteratorUiPCci — identical to SplitNode__24CDefraggingMemoryManagerFQ35x_std54list_P10CAllocNode_Q25x_std24allocator_P10CAllocNode__8iteratorUiPCci.
// Name INFERRED (not recovered): describes what the code does.
void* SplitNode__27CAuxDefraggingMemoryManagerFQ35x_std54list_P10CAllocNode_Q25x_std24allocator_P10CAllocNode__8iteratorUiPCci(void* out, void* self, void** iterPtr, unsigned int size, void* user1, void* user2) {
    void* node = *iterPtr;
    DefragBlockInfo* blk = *(DefragBlockInfo**)((char*)node + 8);
    if (size == blk->size) {
        *blk = DefragBlockInfo(size, blk->ptr, (void*)x_memcpy__FPvPCvi, user1, user2, 1);
        *(void**)out = node;
    } else {
        void* nextNode = *(void**)node;
        DefragBlockInfo* newBlk = new DefragBlockInfo((char*)blk->ptr + (blk->size - size), (void*)x_memcpy__FPvPCvi, user1, user2, 1);
        DefragIter insertPos;
        insertPos.node = nextNode;
        DefragIter inserted = fn_8024ADC4_sret((char*)self + 24, insertPos, (newBlk->size = size, &newBlk));
        *blk = DefragBlockInfo(blk->size - size, blk->ptr, 0, 0, 0, 0);
        UNREF_10CAllocNode___FRC10CAllocNode(blk);
        *(void**)out = inserted.node;
    }
    return out;
}

// 0x8012CE94 (168 bytes): CheckHeap__27CAuxDefraggingMemoryManagerCFv — identical to CheckHeap__24CDefraggingMemoryManagerCFv.
// Name INFERRED (not recovered): describes what the code does.
void CheckHeap__27CAuxDefraggingMemoryManagerCFv(void* self) {
    char* list = (char*)self + 24;
    void* tmp;
    void* it;
    void* end;
    begin__Q25x_std54list_P10CAllocNode_Q25x_std24allocator_P10CAllocNode__CFv(&tmp, list);
    begin__Q25x_std54list_P10CAllocNode_Q25x_std24allocator_P10CAllocNode__CFv(&it, list);
    while (end__Q25x_std54list_P10CAllocNode_Q25x_std24allocator_P10CAllocNode__CFv(&end, (char*)self + 24), list_iter_neq(it, end)) {
        char* item = *(char**)((char*)it + 8);
        if (*(int*)(item + 20) == 0) {
            UNREF_10CAllocNode___FRC10CAllocNode(item);
        }
        it = *(void**)it;
    }
}

}

// 0x8012CF3C (372 bytes): Report__27CAuxDefraggingMemoryManagerCFv — identical to Report__24CDefraggingMemoryManagerCFv.
// Name INFERRED (not recovered): describes what the code does.
void CGCAuxilliaryMemoryManager::Report() const {
    CheckHeap__27CAuxDefraggingMemoryManagerCFv(const_cast<CGCAuxilliaryMemoryManager*>(this));
    x_printf__FPCce("-----HEAP DUMP BEGIN-----\n");
    DefragUsage* usage = (DefragUsage*)this;
    print_defrag_usage("Heap status: %d/%d or %5.3f full.\n", usage->total - usage->used, usage->total,
                       (1.0f - (float)(usage->total - usage->used) / (float)usage->total) * 100.0f);
    void* it;
    void* end;
    begin__Q25x_std54list_P10CAllocNode_Q25x_std24allocator_P10CAllocNode__CFv(&it, (char*)this + 24);
    while (end__Q25x_std54list_P10CAllocNode_Q25x_std24allocator_P10CAllocNode__CFv(&end, (char*)this + 24), list_iter_neq(it, end)) {
        x_printf__FPCce("[%4s]-Addr(%8X)-Size(%10d)-Fn(%8X)-Line(%4d)-File(%s)\n",
                        block_at(it)->inUse ? "USED" : "FREE", block_at(it)->ptr, block_at(it)->size,
                        block_at(it)->fn, block_at(it)->user2,
                        block_at(it)->user1 ? (const char*)block_at(it)->user1 : "(null)");
        it = *(void**)it;
    }
    x_printf__FPCce("------HEAP DUMP END------\n");
}

extern "C" {

// 0x8012D0B0 (500 bytes): MakeBlockFree__27CAuxDefraggingMemoryManagerFQ35x_std54list_P10CAllocNode_Q25x_std24allocator_P10CAllocNode__8iterator — identical to MakeBlockFree__24CDefraggingMemoryManagerFQ35x_std54list_P10CAllocNode_Q25x_std24allocator_P10CAllocNode__8iterator.
// Name INFERRED (not recovered): describes what the code does.
DefragListIter MakeBlockFree__27CAuxDefraggingMemoryManagerFQ35x_std54list_P10CAllocNode_Q25x_std24allocator_P10CAllocNode__8iterator(DefragManager* self, DefragListIter cur) {
    defrag_check(*cur);
    if (cur != defrag_begin(self->list)) {
        DefragListIter prev = cur;
        --prev;
        if ((*prev)->inUse == 0) {
            DefragAbsorb(self->list, prev, cur);

            cur = prev;
            defrag_check(*cur);
        }
    }
    DefragListIter next = cur;
    ++next;
    if (next != defrag_end(self->list) && (*next)->inUse == 0) {
        DefragAbsorb(self->list, cur, next);

        defrag_check(*cur);
    }
    return cur;
}

}

// 0x8012D2A4 (148 bytes): __ct__27CAuxDefraggingMemoryManagerFiPFR14CMemoryManagerPvUi_vPvi — ctor initializing base/list members
// and aligning arg2 up to 32 bytes.
// Name INFERRED (not recovered): describes what the code does.
CGCAuxilliaryMemoryManager::CGCAuxilliaryMemoryManager(int size, FreeSome freeSome, void* argument, int canMove) {
    m_size = (size + 31) & ~31;
    m_freeSome = freeSome;
    m_argument = argument;
    m_pool = 0;
    m_used = 0;
    m_canMove = canMove;
}


// 0x8012D338 (192 bytes): AllocatePool__27CAuxDefraggingMemoryManagerFv — allocate aligned pool via GCNAllocateSPUMemory__Fii,
// create 24-byte free-block descriptor, push to list at +24, and call MakeBlockFree__27CAuxDefraggingMemoryManagerFQ35x_std54list_P10CAllocNode_Q25x_std24allocator_P10CAllocNode__8iterator.
// Name INFERRED (not recovered): describes what the code does.
void CGCAuxilliaryMemoryManager::AllocatePool() {
    void* pool = defrag_alloc_pool((m_size + 31) & ~31, 0, lbl_8026FE58, 0);
    m_pool = (char*)pool;
    defrag_push(&m_nodes, new DefragBlock((m_size + 31) & ~31, (unsigned int)pool));
    defrag_merge_b((DefragManager*)this, defrag_begin(&m_nodes));
}

extern "C" {
extern void fn_8012D754_var(void*, void*, int, ...) __asm__("FindBestFit__27CAuxDefraggingMemoryManagerFUi");
extern void fn_8012CD28_val(void*, void*, DefragIter, int, const char*, int, ...) __asm__("SplitNode__27CAuxDefraggingMemoryManagerFQ35x_std54list_P10CAllocNode_Q25x_std24allocator_P10CAllocNode__8iteratorUiPCci");
extern void* fn_8012D838_val(void*, DefragIter) __asm__("ConvertToHandle__27CAuxDefraggingMemoryManagerFQ35x_std54list_P10CAllocNode_Q25x_std24allocator_P10CAllocNode__8iterator");

}

// 0x8012D3F8 (260 bytes): AllocateMemory__27CAuxDefraggingMemoryManagerFUiPCci — allocate aligned size from free list,
// looping with callback at self+52 until a fit is found, then split and return.
// Name INFERRED (not recovered): describes what the code does.
unsigned int CGCAuxilliaryMemoryManager::AllocateMemory(unsigned int size, const char* a3, int a4) {
    void* self = this;
    int aligned = (size + 31) & ~31;
    DefragIter it;
    DefragIter found;
    DefragIter end;
    unsigned int used;
    DefragIter split;
    end__Q25x_std54list_P10CAllocNode_Q25x_std24allocator_P10CAllocNode__Fv(&it, (char*)self + 24);
    while (1) {
        fn_8012D754_var(&found, self, aligned);
        it = found;
        end__Q25x_std54list_P10CAllocNode_Q25x_std24allocator_P10CAllocNode__Fv(&end, (char*)self + 24);
        if (it.node == end.node) {
            used = *(unsigned int*)((char*)self + 60);
            ignore_arena_count__FRCUi(&used);
            typedef void (*DefragCb)(void*, void*, int);
            DefragCb cb = *(DefragCb*)((char*)self + 52);
            cb(self, *(void**)((char*)self + 56), aligned);
            continue;
        }
        break;
    }
    fn_8012CD28_val(&split, self, it, aligned, a3, a4);
    *(int*)((char*)self + 60) += aligned;
    return (unsigned int)fn_8012D838_val(self, split);
}

extern "C" {
extern void* ConvertToHandle__27CAuxDefraggingMemoryManagerFQ35x_std54list_P10CAllocNode_Q25x_std24allocator_P10CAllocNode__8iterator(void*, void*);

}

// 0x8012D4FC (212 bytes): TryAllocate__27CAuxDefraggingMemoryManagerFUiPCci — allocate aligned size from free list:
// find fit via FindBestFit__27CAuxDefraggingMemoryManagerFUi, split via SplitNode__27CAuxDefraggingMemoryManagerFQ35x_std54list_P10CAllocNode_Q25x_std24allocator_P10CAllocNode__8iteratorUiPCci, add to used bytes at +60,
// return block pointer via ConvertToHandle__27CAuxDefraggingMemoryManagerFQ35x_std54list_P10CAllocNode_Q25x_std24allocator_P10CAllocNode__8iterator (or 0 if not found).
// Name INFERRED (not recovered): describes what the code does.
unsigned int CGCAuxilliaryMemoryManager::TryAllocate(unsigned int size, const char* a3, int a4) {
    void* self = this;
    int aligned = (size + 31) & ~31;
    char* list = (char*)self + 24;
    DefragIter it;
    DefragIter found;
    DefragIter end;
    DefragIter split;
    end__Q25x_std54list_P10CAllocNode_Q25x_std24allocator_P10CAllocNode__Fv(&it, list);
    fn_8012D754_var(&found, self, aligned);
    it = found;
    end__Q25x_std54list_P10CAllocNode_Q25x_std24allocator_P10CAllocNode__Fv(&end, list);
    if (it.node == end.node) {
        return 0;
    }
    fn_8012CD28_val(&split, self, it, aligned, a3, a4);
    *(int*)((char*)self + 60) += aligned;
    return (unsigned int)fn_8012D838_val(self, split);
}

extern "C" {
extern void* ConvertToNode__27CAuxDefraggingMemoryManagerCFUi(void*, void*);
extern DefragIter fn_8012D6A0_sret(void*, void*, ...) __asm__("ConvertToIterator__27CAuxDefraggingMemoryManagerFUi");
extern DefragIter fn_8012D0B0_sret(void*, DefragIter, ...) __asm__("MakeBlockFree__27CAuxDefraggingMemoryManagerFQ35x_std54list_P10CAllocNode_Q25x_std24allocator_P10CAllocNode__8iterator");

}

// 0x8012D5D0 (192 bytes): FreeMemory__27CAuxDefraggingMemoryManagerFUi — identical to FreeMemory__24CDefraggingMemoryManagerFUi.
// Name INFERRED (not recovered): describes what the code does.
void CGCAuxilliaryMemoryManager::FreeMemory(unsigned int key) {
    DefragBlockInfo* blk = (DefragBlockInfo*)ConvertToNode__27CAuxDefraggingMemoryManagerCFUi(this, (void*)key);
    *(unsigned int*)((char*)this + 60) -= blk->size;
    *blk = DefragBlockInfo(blk->size, blk->ptr, 0, 0, 0, 0);
    fn_8012D0B0_sret(this, fn_8012D6A0_sret(this, (void*)key));
}

extern "C" {

// 0x8012D690 (8 bytes): ConvertToNode__27CAuxDefraggingMemoryManagerCFUi — mr r3, r4: returns the second argument
// Name INFERRED (not recovered): describes what the code does.
void* ConvertToNode__27CAuxDefraggingMemoryManagerCFUi(void* first, void* second) {
    return second;
}

}

// 0x8012D698 (8 bytes): LookUp__27CAuxDefraggingMemoryManagerCFUi — lwz r3, 0x4(r4): reads offset 4 of the second argument
// Name INFERRED (not recovered): describes what the code does.
void* CGCAuxilliaryMemoryManager::LookUp(unsigned int key) const {
    return *(void**)(key + 4);
}

extern "C" {

// 0x8012D6A0 (180 bytes): ConvertToIterator__27CAuxDefraggingMemoryManagerFUi — identical to ConvertToIterator__24CDefraggingMemoryManagerFUi.
// Name INFERRED (not recovered): describes what the code does.
void* ConvertToIterator__27CAuxDefraggingMemoryManagerFUi(void* out, void* self, void* key) {
    void* it;
    void* end;
    void* end2;
    begin__Q25x_std54list_P10CAllocNode_Q25x_std24allocator_P10CAllocNode__Fv(&it, (char*)self + 24);
    while (end__Q25x_std54list_P10CAllocNode_Q25x_std24allocator_P10CAllocNode__Fv(&end, (char*)self + 24), list_iter_neq(it, end)) {
        if (*(void**)((char*)it + 8) == key) {
            *(void**)out = it;
            goto done;
        }
        it = *(void**)it;
    }
    end__Q25x_std54list_P10CAllocNode_Q25x_std24allocator_P10CAllocNode__Fv(&end2, (char*)self + 24);
    *(void**)out = end2;
done:
    return out;
}

// 0x8012D754 (228 bytes): FindBestFit__27CAuxDefraggingMemoryManagerFUi — identical to CDefraggingMemoryManager::FindBestFit.
// Name INFERRED (not recovered): describes what the code does.
void* FindBestFit__27CAuxDefraggingMemoryManagerFUi(void* out, void* self, unsigned int reqSize) {
    char* list = (char*)self + 24;
    void* best;
    void* it;
    void* end;
    end__Q25x_std54list_P10CAllocNode_Q25x_std24allocator_P10CAllocNode__Fv(&best, list);
    unsigned int bestSize = 1000000000u;
    begin__Q25x_std54list_P10CAllocNode_Q25x_std24allocator_P10CAllocNode__Fv(&it, list);
    while (end__Q25x_std54list_P10CAllocNode_Q25x_std24allocator_P10CAllocNode__Fv(&end, (char*)self + 24), list_iter_neq(it, end)) {
        char* blk = *(char**)((char*)it + 8);
        if (*(int*)(blk + 20) == 0) {
            UNREF_10CAllocNode___FRC10CAllocNode(blk);
            unsigned int sz = **(unsigned int**)((char*)it + 8);
            if (sz >= reqSize && bestSize > sz) {
                best = it;
                bestSize = sz;
            }
        }
        it = *(void**)it;
    }
    *(void**)out = best;
    return out;
}

// 0x8012D838 (12 bytes): ConvertToHandle__27CAuxDefraggingMemoryManagerFQ35x_std54list_P10CAllocNode_Q25x_std24allocator_P10CAllocNode__8iterator — lwz r9, 0(r4); lwz r3, 0x8(r9)
// Name INFERRED (not recovered): describes what the code does.
void* ConvertToHandle__27CAuxDefraggingMemoryManagerFQ35x_std54list_P10CAllocNode_Q25x_std24allocator_P10CAllocNode__8iterator(void* first, void* second) {
    void* node = *(void**)second;
    return *(void**)((char*)node + 8);
}

}

// 0x8012D844 (8 bytes): Defragment__27CAuxDefraggingMemoryManagerFv — li r3, 0: returns null/zero
// Name INFERRED (not recovered): describes what the code does.
int CGCAuxilliaryMemoryManager::Defragment() {
    return 0;
}

extern "C" {
extern void SMEM_StackPushMarker__Fv();
extern void* SMEM_StackAlloc__Fi(int);
extern void SMEM_StackPopToMarker__Fv();
extern void GCNCopyToSPUMemory__FPvPvUii(const void*, void*, int, int);

}

// 0x8012D84C (156 bytes): CopyIn__27CAuxDefraggingMemoryManagerFPvPCvi — aligned write helper: if src or size
// is not 32-byte aligned, copy into aligned SMEM buffer and write via
// GCNCopyToSPUMemory__FPvPvUii; else write directly.
// Name INFERRED (not recovered): describes what the code does.
void CGCAuxilliaryMemoryManager::CopyIn(void* dst, const void* src, int size) {
    if (((unsigned int)src & 31) != 0 || (size & 31) != 0) {
        SMEM_StackPushMarker__Fv();
        unsigned int raw = (unsigned int)SMEM_StackAlloc__Fi((size + 63) & ~31);
        void* aligned = (void*)((raw + 31) & ~31);
        x_memcpy_pointer(aligned, src, size);
        GCNCopyToSPUMemory__FPvPvUii(aligned, dst, (size + 31) & ~31, 0);
        SMEM_StackPopToMarker__Fv();
    } else {
        GCNCopyToSPUMemory__FPvPvUii(src, dst, size, 0);
    }
}

extern "C" {
extern void GCNCopyFromSPUMemory__FPvPvUi(void*, const void*, int);

}

// 0x8012D8E8 (148 bytes): CopyOut__27CAuxDefraggingMemoryManagerFPvPCvi — if dst or size is not 32-byte aligned,
// read into aligned SMEM temp buffer and memcpy; else read directly.
// Name INFERRED (not recovered): describes what the code does.
void CGCAuxilliaryMemoryManager::CopyOut(void* dst, const void* src, int size) {
    if (((unsigned int)dst & 31) != 0 || (size & 31) != 0) {
        SMEM_StackPushMarker__Fv();
        int allocSize = (size + 63) & ~31;
        void* aligned = (void*)(((unsigned int)SMEM_StackAlloc__Fi(allocSize) + 31) & ~31);
        GCNCopyFromSPUMemory__FPvPvUi(aligned, src, (size + 31) & ~31);
        x_memcpy_pointer(dst, aligned, size);
        SMEM_StackPopToMarker__Fv();
    } else {
        GCNCopyFromSPUMemory__FPvPvUi(dst, src, size);
    }
}


// No code of the game reads these
extern "C" {
extern const char lbl_8026FF18[] = "C:/Projects/NewTech/Shared/Support/ResourceSystem/GCAuxilliaryMemoryManager.cpp";
extern const char lbl_8026FF68[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_8026FF94[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_8026FFB0[] = "Time test 1 : %e to traverse %d bytes\n";
extern const double lbl_8026FFD8 = 4503601774854144.0;  // of the conversion from int to float
}
