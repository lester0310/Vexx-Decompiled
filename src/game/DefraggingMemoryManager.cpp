// Vexx (GJXP51) - defragging_memory_manager
// INFERRED: the file name, from the class.
// Address: 0x8012BDEC - 0x8012CC34, 14 functions.

// Strings of the inline functions in x_debug.hpp, not used in this build
extern "C" {
extern const char lbl_8026FCB0[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_8026FCDC[] = "OS HALTED in DebugHalt()\n";
}

extern "C" {
extern void* __nw__FUi(unsigned int);
extern void __builtin_delete(void*);
extern void UNREF__FRCi(const int*);
extern int x_memcpy__FPvPCvi(void*, const void*, int);

static inline int list_iter_neq(void* a, void* b) {
    return a != b;
}
extern char __vt__24CDefraggingMemoryManager[];
extern void Report__24CDefraggingMemoryManagerCFv(void*);
extern void __builtin_vec_delete(void*);
extern void __dt__Q25x_std54list_P10CAllocNode_Q25x_std24allocator_P10CAllocNode__Fv(void*, int);
extern void __dt__Q25x_std32list_Ui_Q25x_std13allocator_Ui__Fv(void*, int);
extern void begin__Q25x_std54list_P10CAllocNode_Q25x_std24allocator_P10CAllocNode__Fv(void*, void*, ...);
extern void fn_8024ADB8(void*, void*, ...);
extern void fn_8023B660(void*);
extern int __vt__14CMemoryManager[];

// 0x8012BDEC (244 bytes): __dt__24CDefraggingMemoryManagerFv — CDefraggingMemoryManager dtor.
void __dt__24CDefraggingMemoryManagerFv(void* self, int flags) {
    *(void**)((char*)self + 20) = __vt__24CDefraggingMemoryManager;
    Report__24CDefraggingMemoryManagerCFv(self);
    void* it;
    void* end;
    begin__Q25x_std54list_P10CAllocNode_Q25x_std24allocator_P10CAllocNode__Fv(&it, (char*)self + 24);
    while (fn_8024ADB8(&end, (char*)self + 24), list_iter_neq(it, end)) {
        __builtin_delete(*(void**)((char*)it + 8));
        it = *(void**)it;
    }
    if (*(void**)((char*)self + 44) != 0) {
        __builtin_vec_delete(*(void**)((char*)self + 44));
    }
    *(int*)((char*)self + 52) = 0;
    *(int*)((char*)self + 56) = 0;
    *(void**)((char*)self + 44) = 0;
    __dt__Q25x_std54list_P10CAllocNode_Q25x_std24allocator_P10CAllocNode__Fv((char*)self + 24, 2);
    *(void**)((char*)self + 20) = __vt__14CMemoryManager;
    fn_8023B660(self);
    __dt__Q25x_std32list_Ui_Q25x_std13allocator_Ui__Fv(self, 2);
    if (flags & 1) {
        __builtin_delete(self);
    }
}
struct DefragIter;
extern void safe_find_best_fit_var(void*, void*, unsigned int, ...) __asm__("safe_find_best_fit");
extern void fn_8012C0B4_val(void*, void*, DefragIter, unsigned int, void*, void*, ...) __asm__("SplitNode__24CDefraggingMemoryManagerFQ35x_std54list_P10CAllocNode_Q25x_std24allocator_P10CAllocNode__8iteratorUiPCci");
extern void* fn_8012CC28_val(void*, DefragIter) __asm__("fn_8012CC28");
extern void ignore_arena_count__FRCUi(const unsigned int*);

// 0x8012BEE0 (468 bytes): AllocateMemory__24CDefraggingMemoryManagerFUiPCci — CDefraggingMemoryManager::Allocate:
// free/defrag until FindBestFit succeeds, split block via SplitNode__24CDefraggingMemoryManagerFQ35x_std54list_P10CAllocNode_Q25x_std24allocator_P10CAllocNode__8iteratorUiPCci, add to +60.
void* AllocateMemory__24CDefraggingMemoryManagerFUiPCci(void* self, unsigned int size, void* a3, void* a4) {
    char* s = (char*)self;
    void* it;
    unsigned int used1;
    void* found1;
    void* end1;
    int defragRes;
    void* found2;
    void* end2;
    unsigned int used2;
    void* split;
    typedef void (*DefragCb)(void*, void*, unsigned int);
    fn_8024ADB8(&it, s + 24);
    if (*(int*)(s + 0x40) != 0) {
        for (;;) {
            unsigned int total = *(unsigned int*)(s + 0x30);
            unsigned int used = *(unsigned int*)(s + 0x3c);
            if (total - used >= size) {
                break;
            }
            used1 = used;
            (*(DefragCb*)(s + 0x34))(self, *(void**)(s + 0x38),
                                     size - (*(unsigned int*)(s + 0x30) - *(unsigned int*)(s + 0x3c)));
            ignore_arena_count__FRCUi(&used1);
        }
        for (;;) {
            safe_find_best_fit_var(&found1, self, size);
            it = found1;
            fn_8024ADB8(&end1, s + 24);
            if (it == end1) {
                char* vt = *(char**)(s + 0x14);
                defragRes = ((int (*)(void*))(*(void**)(vt + 0x24)))(s + *(short*)(vt + 0x20));
                UNREF__FRCi(&defragRes);
                continue;
            }
            break;
        }
    } else {
        for (;;) {
            safe_find_best_fit_var(&found2, self, size);
            it = found2;
            fn_8024ADB8(&end2, s + 24);
            if (it == end2) {
                used2 = *(unsigned int*)(s + 0x3c);
                ignore_arena_count__FRCUi(&used2);
                DefragCb cb = *(DefragCb*)(s + 0x34);
                cb(self, *(void**)(s + 0x38), size);
                continue;
            }
            break;
        }
    }
    struct DefragIterLocal {
        void* node;
    };
    DefragIterLocal itCopy;
    itCopy.node = it;
    ((void (*)(void*, void*, DefragIterLocal, unsigned int, void*, void*, ...))fn_8012C0B4_val)(
        &split, self, itCopy, size, a3, a4);
    *(unsigned int*)(s + 0x3c) += size;
    DefragIterLocal spCopy;
    spCopy.node = split;
    return ((void* (*)(void*, DefragIterLocal))fn_8012CC28_val)(self, spCopy);
}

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

// 0x8012C0B4 (364 bytes): SplitNode__24CDefraggingMemoryManagerFQ35x_std54list_P10CAllocNode_Q25x_std24allocator_P10CAllocNode__8iteratorUiPCci — allocate/split free block in defragging
// memory manager list at self+24.
void* SplitNode__24CDefraggingMemoryManagerFQ35x_std54list_P10CAllocNode_Q25x_std24allocator_P10CAllocNode__8iteratorUiPCci(void* out, void* self, void** iterPtr, unsigned int size, void* user1, void* user2) {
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
extern void begin__Q25x_std54list_P10CAllocNode_Q25x_std24allocator_P10CAllocNode__CFv(void*, void*, ...);
extern void fn_8024AEFC(void*, void*, ...);

// 0x8012C220 (168 bytes): CheckHeap__24CDefraggingMemoryManagerCFv — iterate list at self+24; for each
// item whose +20 word is 0, call UNREF_10CAllocNode___FRC10CAllocNode(item).
void CheckHeap__24CDefraggingMemoryManagerCFv(void* self) {
    char* list = (char*)self + 24;
    void* tmp;
    void* it;
    void* end;
    begin__Q25x_std54list_P10CAllocNode_Q25x_std24allocator_P10CAllocNode__CFv(&tmp, list);
    begin__Q25x_std54list_P10CAllocNode_Q25x_std24allocator_P10CAllocNode__CFv(&it, list);
    while (fn_8024AEFC(&end, (char*)self + 24), list_iter_neq(it, end)) {
        char* item = *(char**)((char*)it + 8);
        if (*(int*)(item + 20) == 0) {
            UNREF_10CAllocNode___FRC10CAllocNode(item);
        }
        it = *(void**)it;
    }
}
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

// 0x8012C2C8 (372 bytes): Report__24CDefraggingMemoryManagerCFv — dump defragging memory manager stats
// and block list via x_printf.
void Report__24CDefraggingMemoryManagerCFv(void* self) {
    CheckHeap__24CDefraggingMemoryManagerCFv(self);
    x_printf__FPCce("-----HEAP DUMP BEGIN-----\n");
    DefragUsage* usage = (DefragUsage*)self;
    print_defrag_usage("Heap status: %d/%d or %5.3f full.\n", usage->total - usage->used, usage->total,
                       (1.0f - (float)(usage->total - usage->used) / (float)usage->total) * 100.0f);
    void* it;
    void* end;
    begin__Q25x_std54list_P10CAllocNode_Q25x_std24allocator_P10CAllocNode__CFv(&it, (char*)self + 24);
    while (fn_8024AEFC(&end, (char*)self + 24), list_iter_neq(it, end)) {
        x_printf__FPCce("[%4s]-Addr(%8X)-Size(%10d)-Fn(%8X)-Line(%4d)-File(%s)\n",
                        block_at(it)->inUse ? "USED" : "FREE", block_at(it)->ptr, block_at(it)->size,
                        block_at(it)->fn, block_at(it)->user2,
                        block_at(it)->user1 ? (const char*)block_at(it)->user1 : "(null)");
        it = *(void**)it;
    }
    x_printf__FPCce("------HEAP DUMP END------\n");
}
}

// Shared classes for the defragmenting memory managers (0x8012C43C-0x8012D338).
struct DefragTag {};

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

// Same layout with a plain address: its constructor stores through `this`.
struct DefragPlainBlock {
    unsigned int size;
    unsigned int address;
    void (*move)(unsigned int, unsigned int, unsigned int);
    void* user1;
    void* user2;
    int inUse;
    DefragPlainBlock(unsigned int s, unsigned int a) : size(s), address(a), move(0), user1(0), user2(0), inUse(0) {}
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
    extern DefragListIter defrag_end(void*, ...) __asm__("fn_8024ADB8");
    extern DefragListIter defrag_erase(void*, DefragListIter, ...) __asm__("CombineNodes__24CDefraggingMemoryManagerFQ35x_std54list_P10CAllocNode_Q25x_std24allocator_P10CAllocNode__8iteratorQ35x_std54list_P10CAllocNode_Q25x_std24allocator_P10CAllocNode__8iterator");
    extern void defrag_push(void*, DefragBlock* const&) __asm__("push_back__Q25x_std54list_P10CAllocNode_Q25x_std24allocator_P10CAllocNode__FRCP10CAllocNode");
    extern void defrag_check(void*) __asm__("UNREF_10CAllocNode___FRC10CAllocNode");
    extern DefragListIter defrag_merge_a(void*, DefragListIter, ...) __asm__("MakeBlockFree__24CDefraggingMemoryManagerFQ35x_std54list_P10CAllocNode_Q25x_std24allocator_P10CAllocNode__8iterator");
    extern void defrag_list_ctor(void*, DefragTag*) __asm__("__ct__Q25x_std54list_P10CAllocNode_Q25x_std24allocator_P10CAllocNode__FRCQ25x_std24allocator_P10CAllocNode_");
    extern void defrag_base_ctor(void*, DefragTag*) __asm__("__ct__Q25x_std52stack_Ui_Q25x_std32list_Ui_Q25x_std13allocator_Ui___FRCQ25x_std13allocator_Ui_");
}

static inline void DefragInitBase(void* base) {
    DefragTag tag;
    defrag_base_ctor(base, &tag);
}

static inline void DefragInitList(void* list) {
    DefragTag tag;
    defrag_list_ctor(list, &tag);
}

// Grow `into` by the size of `from`, then delete `from`.
static inline void DefragAbsorb(void* list, DefragListIter into, DefragListIter from) {
    **into = DefragBlock((*into)->size + (*from)->size, (*into)->address.value);
    __builtin_delete(*from);
    defrag_erase(list, from);
}

extern "C" {
// 0x8012C43C (660 bytes): Defragment__24CDefraggingMemoryManagerFv — compact/defragment two free blocks.
int Defragment__24CDefraggingMemoryManagerFv(void* object) {
    DefragManager* self = (DefragManager*)object;
    DefragListIter first = defrag_end(self->list);
    DefragListIter second = defrag_end(self->list);
    DefragListIter cur = defrag_end(self->list);
    while (cur != defrag_begin(self->list)) {
        --cur;
        if ((*cur)->inUse == 0) {
            first = cur;
            break;
        }
    }
    DefragListIter scan = first;
    while (scan != defrag_begin(self->list)) {
        --scan;
        if ((*scan)->inUse == 0) {
            second = scan;
            break;
        }
    }
    if (first == defrag_begin(self->list) || first == defrag_end(self->list) || second == defrag_end(self->list)) return 0;
    unsigned int offset = (*first)->size;
    *(DefragPlainBlock*)*second = DefragPlainBlock(offset + (*second)->size, (*second)->address.value);
    DefragListIter walk = first;
    --walk;
    while (!(walk == second)) {
        unsigned int to = (*walk)->address.value + offset;
        (*walk)->move(to, (*walk)->address.value, (*walk)->size);
        (*walk)->address.value = to;
        --walk;
    }
    __builtin_delete(*first);
    defrag_erase(self->list, first);
    defrag_merge_a(self, second);
    return 1;
}

// 0x8012C6D0 (500 bytes): MakeBlockFree__24CDefraggingMemoryManagerFQ35x_std54list_P10CAllocNode_Q25x_std24allocator_P10CAllocNode__8iterator — coalesce free block at *iterPtr with
// adjacent free prev/next blocks in list at self+24.
DefragListIter MakeBlockFree__24CDefraggingMemoryManagerFQ35x_std54list_P10CAllocNode_Q25x_std24allocator_P10CAllocNode__8iterator(DefragManager* self, DefragListIter cur) {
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
extern void* __nwa_1arg(unsigned int) __asm__("__nwa__FUi");
extern DefragIter fn_8012C6D0_sret(void*, DefragIter, ...) __asm__("MakeBlockFree__24CDefraggingMemoryManagerFQ35x_std54list_P10CAllocNode_Q25x_std24allocator_P10CAllocNode__8iterator");

// 0x8012C8C4 (252 bytes): __ct__24CDefraggingMemoryManagerFUiPFR14CMemoryManagerPvUi_vPvb
void* __ct__24CDefraggingMemoryManagerFUiPFR14CMemoryManagerPvUi_vPvb(DefragManager* self, unsigned int size, void* callback, void* userData, int flag) {
    self->vtable = __vt__14CMemoryManager;
    DefragInitBase(self);
    fn_8023B660(self);
    self->vtable = __vt__24CDefraggingMemoryManager;
    DefragInitList(self->list);
    self->pool = __nwa_1arg(size);
    self->size = size;
    self->callback = callback;
    self->userData = userData;
    self->field40 = flag;
    self->field3C = 0;
    defrag_push(self->list, new DefragBlock(self->size, (unsigned int)self->pool));
    defrag_merge_a(self, defrag_begin(self->list));
    return self;
}
extern void* ConvertToNode__24CDefraggingMemoryManagerCFUi(void*, void*);
extern DefragIter fn_8012CA90_sret(void*, void*, ...) __asm__("ConvertToIterator__24CDefraggingMemoryManagerFUi");

// 0x8012C9C0 (192 bytes): FreeMemory__24CDefraggingMemoryManagerFUi — free a block in defragging memory
// manager, subtract its size from self+60, zero its fields, and coalesce.
void FreeMemory__24CDefraggingMemoryManagerFUi(void* self, void* handle) {
    DefragBlockInfo* blk = (DefragBlockInfo*)ConvertToNode__24CDefraggingMemoryManagerCFUi(self, handle);
    *(unsigned int*)((char*)self + 60) -= blk->size;
    *blk = DefragBlockInfo(blk->size, blk->ptr, 0, 0, 0, 0);
    fn_8012C6D0_sret(self, fn_8012CA90_sret(self, handle));
}

// 0x8012CA80 (8 bytes): ConvertToNode__24CDefraggingMemoryManagerCFUi — mr r3, r4: returns the second argument
void* ConvertToNode__24CDefraggingMemoryManagerCFUi(void* first, void* second) {
    return second;
}

// 0x8012CA88 (8 bytes): LookUp__24CDefraggingMemoryManagerCFUi — lwz r3, 0x4(r4): reads offset 4 of the second argument
int LookUp__24CDefraggingMemoryManagerCFUi(void* first, void* second) {
    return *(int*)((char*)second + 4);
}

// 0x8012CA90 (180 bytes): ConvertToIterator__24CDefraggingMemoryManagerFUi — find node in list at arg2+24 whose +8
// word equals key; store found iterator (or end) into *out and return out.
void* ConvertToIterator__24CDefraggingMemoryManagerFUi(void* out, void* self, void* key) {
    void* it;
    void* end;
    void* end2;
    begin__Q25x_std54list_P10CAllocNode_Q25x_std24allocator_P10CAllocNode__Fv(&it, (char*)self + 24);
    while (fn_8024ADB8(&end, (char*)self + 24), list_iter_neq(it, end)) {
        if (*(void**)((char*)it + 8) == key) {
            *(void**)out = it;
            goto done;
        }
        it = *(void**)it;
    }
    fn_8024ADB8(&end2, (char*)self + 24);
    *(void**)out = end2;
done:
    return out;
}

// 0x8012CB44 (228 bytes): CDefraggingMemoryManager::FindBestFit — scan free
// list at self+24 for smallest free block with size >= reqSize. Retail :: name
// via safe-name wrapper + sym_fixups rename.
void* safe_find_best_fit(void* out, void* self, unsigned int reqSize) {
    char* list = (char*)self + 24;
    void* best;
    void* it;
    void* end;
    fn_8024ADB8(&best, list);
    unsigned int bestSize = 1000000000u;
    begin__Q25x_std54list_P10CAllocNode_Q25x_std24allocator_P10CAllocNode__Fv(&it, list);
    while (fn_8024ADB8(&end, (char*)self + 24), list_iter_neq(it, end)) {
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

// 0x8012CC28 (12 bytes): fn_8012CC28 — lwz r9, 0(r4); lwz r3, 0x8(r9)
void* fn_8012CC28(void* first, void* second) {
    void* node = *(void**)second;
    return *(void**)((char*)node + 8);
}
}
