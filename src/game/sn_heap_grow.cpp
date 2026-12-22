// Heap growth for the C library (0x80004830 - 0x800048A0)
//
// SN Systems library code (libsn), not game code. It was built with small-data addressing, so this unit uses -G8.

typedef unsigned int u32;

extern "C" {

extern volatile int lbl_8031FF80; // __OSCurrHeap

void* fn_800312B8(int heap, u32 size); // OSAllocFromHeap
char* fn_8003151C(void);               // OSGetArenaHi
char* fn_80031524(void);               // OSGetArenaLo
void fn_80031534(void* pNewLo);        // OSSetArenaLo

// 0x80004830: take memory from the OS arena, or from the current heap when the arena is too small
void* fn_80004830(u32 size)
{
    void* pMem;
    char* pLo = fn_80031524();
    char* pHi = fn_8003151C();

    pLo = (char*)(((u32)pLo + 31) & ~31);
    pHi = (char*)((u32)pHi & ~31);
    size = (size + 31) & ~31;

    if ((int)size > pHi - pLo)
    {
        pMem = fn_800312B8(lbl_8031FF80, size);
    }
    else
    {
        fn_80031534(pLo + size);
        pMem = pLo;
    }
    return pMem;
}

}
