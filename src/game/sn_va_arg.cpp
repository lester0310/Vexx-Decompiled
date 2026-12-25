// CodeWarrior variable arguments (0x80004904 - 0x800049F8)
//
// Part of SN Systems' library (libsn), not game code. CodeWarrior-built code (the Dolphin SDK) calls __va_arg to read
// variable arguments. The original was compiled with CodeWarrior, so this unit is too.

typedef unsigned int u32;
typedef unsigned char u8;

extern "C" {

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

// 0x80004904: __va_arg, the address of the next argument
// Name from the official library, identified by use; not in the PS2 symbols.
void* __va_arg(SVaList* pList, u8 type)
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
