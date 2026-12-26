// Heap growth for the C library (0x80004830 - 0x800048A0)
//
// SN Systems library code (libsn), not game code. It was built with small-data addressing, so this unit uses -G8.

typedef unsigned int u32;

extern "C" {

extern volatile int __OSCurrHeap; // __OSCurrHeap

void* OSAllocFromHeap(int heap, u32 size); // OSAllocFromHeap
char* OSGetArenaHi(void);               // OSGetArenaHi
char* OSGetArenaLo(void);               // OSGetArenaLo
void OSSetArenaLo(void* pNewLo);        // OSSetArenaLo

// 0x80004830: take memory from the OS arena, or from the current heap when the arena is too small
// Name from the official library, identified by use; not in the PS2 symbols.
void* sbrk(u32 size)
{
    void* pMem;
    char* pLo = OSGetArenaLo();
    char* pHi = OSGetArenaHi();

    pLo = (char*)(((u32)pLo + 31) & ~31);
    pHi = (char*)((u32)pHi & ~31);
    size = (size + 31) & ~31;

    if ((int)size > pHi - pLo)
    {
        pMem = OSAllocFromHeap(__OSCurrHeap, size);
    }
    else
    {
        OSSetArenaLo(pLo + size);
        pMem = pLo;
    }
    return pMem;
}

}
