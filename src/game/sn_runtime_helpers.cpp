// SN runtime helpers (0x80004830 - 0x800049F8)
//
// Library code from SN Systems (libsn), not game code. The original has three parts, built in three ways:
//   0x80004830  C, SN compiler, with small-data addressing (not -G0): heap growth for the C library.
//   0x800048A0  Assembly: runtime functions that CodeWarrior-built code (the Dolphin SDK) calls by CodeWarrior's names.
//               The 64-bit ones are single jumps into libgcc.
//   0x80004904  C, CodeWarrior: __va_arg for CodeWarrior's variable argument lists.

typedef unsigned int u32;
typedef unsigned char u8;
typedef long long s64;
typedef unsigned long long u64;

extern "C" {

extern volatile int lbl_8031FF80; // __OSCurrHeap

void* fn_800312B8(int heap, u32 size); // OSAllocFromHeap
char* fn_8003151C(void);               // OSGetArenaHi
char* fn_80031524(void);               // OSGetArenaLo
void fn_80031534(void* pNewLo);        // OSSetArenaLo

// CodeWarrior's PowerPC EABI argument list
struct SVaList
{
    char gpr;            // next general register, 0-8
    char fpr;            // next float register, 0-8
    char reserved[2];
    char* pOverflow;     // arguments on the stack
    char* pSaveArea;     // saved registers: 8 words, then 8 doubles
};

enum EVaArgType
{
    VA_ARG_ON_STACK = 0, // passed by address
    VA_ARG_WORD = 1,
    VA_ARG_DOUBLE_WORD = 2,
    VA_ARG_REAL = 3,
    VA_ARG_VECTOR = 4
};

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

// 0x800048A0: __cvt_fp2unsigned
u32 fn_800048A0(double value)
{
    return (u32)value;
}

// 0x800048E8: __shr2u
u64 fn_800048E8(u64 value, int shift)
{
    return value >> shift;
}

// 0x800048EC: __div2i
s64 thunk_FUN_8003e414(s64 a, s64 b)
{
    return a / b;
}

// 0x800048F0: __shl2i
s64 thunk_FUN_8003e394(s64 value, int shift)
{
    return value << shift;
}

// 0x800048F4: __mod2i
s64 fn_800048F4(s64 a, s64 b)
{
    return a % b;
}

// 0x800048F8: __shr2i
s64 thunk_FUN_8003e3d4(s64 value, int shift)
{
    return value >> shift;
}

// 0x800048FC: __div2u
u64 fn_800048FC(u64 a, u64 b)
{
    return a / b;
}

// 0x80004900: __mod2u
u64 fn_80004900(u64 a, u64 b)
{
    return a % b;
}

// 0x80004904: __va_arg, the address of the next argument
void* fn_80004904(SVaList* pList, u8 type)
{
    char* pReg = &pList->gpr;
    int reg = pList->gpr;
    int maxReg = 8;
    int size = 4;
    int regCount = 1;
    int skip = 0;
    int saveOffset = 0;
    int regSize = 4;
    char* pArg;

    if (type == VA_ARG_VECTOR)
    {
        pArg = (char*)(((u32)pList->pOverflow + 15) & ~15);
        pList->pOverflow = pArg + 16;
        return pArg;
    }
    if (type == VA_ARG_REAL)
    {
        pReg = &pList->fpr;
        reg = pList->fpr;
        size = 8;
        saveOffset = 32;
        regSize = 8;
    }
    if (type == VA_ARG_DOUBLE_WORD)
    {
        size = 8;
        maxReg = 7;
        if (reg & 1)
        {
            skip = 1; // 64-bit values start at an even register
        }
        regCount = 2;
    }

    if (reg < maxReg)
    {
        reg += skip;
        pArg = pList->pSaveArea + saveOffset + reg * regSize;
        *pReg = reg + regCount;
    }
    else
    {
        *pReg = 8;
        pArg = (char*)(((size - 1) + (u32)pList->pOverflow) & ~(size - 1));
        pList->pOverflow = pArg + size;
    }

    if (type == VA_ARG_ON_STACK)
    {
        pArg = *(char**)pArg;
    }
    return pArg;
}

}
