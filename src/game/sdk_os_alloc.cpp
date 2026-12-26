// Vexx (GJXP51) - Dolphin OS heap allocator
// Range: 0x8003120C - 0x8003151C (784 bytes, 6 functions)
// Built with CodeWarrior GC/1.2.5n. Written from the retail disassembly.

// Every block starts with a 32-byte header; blocks are 32-byte aligned.
enum { HEADER_SIZE = 32, ALIGNMENT = 32, MIN_BLOCK_SIZE = 64 };

struct Cell {
    Cell* prev;
    Cell* next;
    long size;
};

struct Heap {
    long size;  // negative when the slot is unused
    Cell* free;
    Cell* allocated;
};

extern "C" {
Heap* lbl_803204F8;          // heap table
int lbl_803204FC;            // number of slots in the table
void* lbl_80320500;          // arena start, after the table
void* lbl_80320504;          // arena end
int lbl_8031FF80 = -1;       // current heap

inline unsigned long alignUp(unsigned long value) { return (value + ALIGNMENT - 1) & ~(ALIGNMENT - 1); }
inline unsigned long alignDown(unsigned long value) { return value & ~(ALIGNMENT - 1); }

inline Cell* blockEnd(Cell* cell) { return (Cell*)((unsigned long)cell + cell->size); }

inline Cell* addFront(Cell* list, Cell* cell) {
    cell->next = list;
    cell->prev = 0;
    if (list)
        list->prev = cell;
    return cell;
}

inline Cell* extract(Cell* list, Cell* cell) {
    if (cell->next)
        cell->next->prev = cell->prev;
    if (cell->prev == 0)
        return cell->next;
    cell->prev->next = cell->next;
    return list;
}

// 0x8003120C: insert a cell in address order, joining it to its neighbours.
// Name from the official library, identified by use; not in the PS2 symbols.
Cell* DLInsert(Cell* list, Cell* cell) {
    Cell* prev;
    Cell* next;

    for (next = list, prev = 0; next; prev = next, next = next->next) {
        if (cell <= next)
            break;
    }
    cell->next = next;
    cell->prev = prev;
    if (next) {
        next->prev = cell;
        if (blockEnd(cell) == next) {
            cell->size += next->size;
            next = next->next;
            cell->next = next;
            if (next)
                next->prev = cell;
        }
    }
    if (prev) {
        prev->next = cell;
        if (blockEnd(prev) == cell) {
            prev->size += cell->size;
            prev->next = next;
            if (next)
                next->prev = prev;
        }
        return list;
    }
    return cell;
}

// 0x800312B8: allocate from a heap, splitting the block when enough is left.
// Name from the official library, identified by use; not in the PS2 symbols.
void* OSAllocFromHeap(int heapIndex, unsigned long size) {
    Heap* heap = &lbl_803204F8[heapIndex];
    long needed = alignUp(size + HEADER_SIZE);
    Cell* cell;

    for (cell = heap->free; cell; cell = cell->next) {
        if (needed <= cell->size)
            break;
    }
    if (cell == 0)
        return 0;

    long left = cell->size - needed;
    if ((unsigned long)left < MIN_BLOCK_SIZE) {
        heap->free = extract(heap->free, cell);
    } else {
        cell->size = needed;
        Cell* rest = (Cell*)((unsigned long)cell + needed);
        rest->size = left;
        rest->prev = cell->prev;
        rest->next = cell->next;
        if (rest->next)
            rest->next->prev = rest;
        if (rest->prev)
            rest->prev->next = rest;
        else
            heap->free = rest;
    }
    heap->allocated = addFront(heap->allocated, cell);
    return (void*)((unsigned long)cell + HEADER_SIZE);
}

// 0x800313B4: free a block.
// Name from the official library, identified by use; not in the PS2 symbols.
void OSFreeToHeap(int heapIndex, void* block) {
    Cell* cell = (Cell*)((unsigned long)block - HEADER_SIZE);
    Heap* heap = &lbl_803204F8[heapIndex];
    heap->allocated = extract(heap->allocated, cell);
    heap->free = DLInsert(heap->free, cell);
}

// 0x80031430: select the current heap and return the previous one.
// Name from the official library, identified by use; not in the PS2 symbols.
int OSSetCurrentHeap(int heapIndex) {
    int previous = lbl_8031FF80;
    lbl_8031FF80 = heapIndex;
    return previous;
}

// 0x80031440: put the heap table at the start of the arena and mark all slots unused.
// Name from the official library, identified by use; not in the PS2 symbols.
void* OSInitAlloc(void* arenaStart, void* arenaEnd, int maxHeaps) {
    unsigned long tableSize = maxHeaps * sizeof(Heap);
    lbl_803204F8 = (Heap*)arenaStart;
    lbl_803204FC = maxHeaps;
    for (int i = 0; i < lbl_803204FC; ++i) {
        Heap* heap = &lbl_803204F8[i];
        heap->size = -1;
        heap->free = heap->allocated = 0;
    }
    lbl_8031FF80 = -1;
    arenaStart = (void*)((unsigned long)lbl_803204F8 + tableSize);
    arenaStart = (void*)alignUp((unsigned long)arenaStart);
    lbl_80320500 = arenaStart;
    lbl_80320504 = (void*)alignDown((unsigned long)arenaEnd);
    return arenaStart;
}

// 0x800314B0: make a heap from a memory range; returns its index or -1.
// Name from the official library, identified by use; not in the PS2 symbols.
int OSCreateHeap(void* start, void* end) {
    Cell* cell = (Cell*)alignUp((unsigned long)start);
    end = (void*)alignDown((unsigned long)end);
    for (int i = 0; i < lbl_803204FC; ++i) {
        Heap* heap = &lbl_803204F8[i];
        if (heap->size < 0) {
            heap->size = (unsigned long)end - (unsigned long)cell;
            cell->prev = 0;
            cell->next = 0;
            cell->size = heap->size;
            heap->free = cell;
            heap->allocated = 0;
            return i;
        }
    }
    return -1;
}
}

// Texts of a function that the original linker removed. Nothing reads them, and a port can drop them.
extern "C" {
char lbl_802A2358[] = "OSCheckHeap: Failed HeapArray in %d";
char lbl_802A237C[] = "OSCheckHeap: Failed 0 <= heap && heap < NumHeaps in %d";
char lbl_802A23B4[] = "OSCheckHeap: Failed 0 <= hd->size in %d";
char lbl_802A23DC[] = "OSCheckHeap: Failed hd->allocated == NULL || hd->allocated->prev == NULL in %d";
char lbl_802A242C[] = "OSCheckHeap: Failed InRange(cell, ArenaStart, ArenaEnd) in %d";
char lbl_802A246C[] = "OSCheckHeap: Failed OFFSET(cell, ALIGNMENT) == 0 in %d";
char lbl_802A24A4[] = "OSCheckHeap: Failed cell->next == NULL || cell->next->prev == cell in %d";
char lbl_802A24F0[] = "OSCheckHeap: Failed MINOBJSIZE <= cell->size in %d";
char lbl_802A2524[] = "OSCheckHeap: Failed OFFSET(cell->size, ALIGNMENT) == 0 in %d";
char lbl_802A2564[] = "OSCheckHeap: Failed 0 < total && total <= hd->size in %d";
char lbl_802A25A0[] = "OSCheckHeap: Failed hd->free == NULL || hd->free->prev == NULL in %d";
char lbl_802A25E8[] = "OSCheckHeap: Failed cell->next == NULL || (char*) cell + cell->size < (char*) cell->next in %d";
char lbl_802A2648[] = "OSCheckHeap: Failed total == hd->size in %d";
char lbl_802A2674[] = "\nOSDumpHeap(%d):\n";
char lbl_802A2688[] = "--------Inactive\n";
char lbl_802A269C[] = "addr\tsize\t\tend\tprev\tnext\n";
char lbl_802A26B8[] = "--------Allocated\n";
char lbl_802A26CC[] = "%x\t%d\t%x\t%x\t%x\n";
char lbl_802A26DC[] = "--------Free\n";
}
