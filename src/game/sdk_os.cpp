// Vexx (GJXP51) - Dolphin SDK: operating system startup and exception vectors
// Range: 0x80030204 - 0x80030B14
// Built with CodeWarrior GC/1.2.5n. Written from the retail disassembly.

#include "game/platform_dolphin_sdk_types.hpp"

struct DebugInfo {
    u32 flag;                           // 0
};
struct BootInfo {
    u8 disc[32];                        // 0
    u32 magic;                          // 32
    u32 version;                        // 36
    u32 memorySize;                     // 40
    u32 consoleType;                    // 44
    void* arenaLow;                     // 48
    void* arenaHigh;                    // 52
};
struct DriveCommand {
    DriveCommand* next;                 // 0
    DriveCommand* previous;             // 4
    u32 command;                        // 8
    s32 state;                          // 12
    u32 unknown[8];                     // 16
};
struct DriveInformation {
    u16 revision;                       // 0
    u16 code;                           // 2
    u32 date;                           // 4
    u8 reserved[24];                    // 8
};
typedef void (*DriveCallback)(s32 result, DriveCommand* command);

enum {
    CONSOLE_RETAIL1 = 1,
    CONSOLE_DEVELOPMENT = 0x10000000,
    CONSOLE_MAC = 0x10000000,
    CONSOLE_PC = 0x10000001,
    CONSOLE_ARTHUR = 0x10000002,
    CONSOLE_MINNOW = 0x10000003,
    CONSOLE_HARDWARE1 = 0x10000004
};
enum { EXCEPTION_COUNT = 15 };
enum { NOP = 0x60000000 };

#define CACHED(address) ((void*)((u32)(address) + 0x80000000))

// Low memory left by the boot code
#define bootArenaHigh (*(u32*)CACHED(0x34))
#define bootDebugInfo (*(u32**)CACHED(0xF4))
#define bootDriveCode (*(u16*)CACHED(0x30E6))
#define bootDebugFlag (*(u8*)CACHED(0x30E8))
#define bootPadSpec (*(u8*)CACHED(0x30E9))

extern "C" {
// Region that a restart asked to keep
extern void* savedRegionEnd : 0x812FDFEC;
extern void* savedRegionStart : 0x812FDFF0;
extern char _stack_addr[];
extern char __ArenaLo[];
extern char __ArenaHi[];

BootInfo* lbl_803204B8;
u32* BI2DebugFlag;
u32 BI2DebugFlagHolder;
int __OSIsGcam;
int lbl_803204C8; // INFERRED: nothing reads it; retail leaves room for it here
int lbl_803204CC; // INFERRED: nothing reads it; retail leaves room for it here
int AreWeInitialized;
ExceptionHandler* OSExceptionTable;
void* lbl_803204D8;
void* lbl_803204DC;
int __OSInIPL;
s64 __OSStartTime;
extern int __DVDLongFileNameFlag;
extern u32 __PADSpec;

void EnableMetroTRKInterrupts();
void PPCDisableSpeculation();
void PPCSetFpNonIEEEMode();
int __DBIsExceptionMarked(u8 exception);
void DVDInit();
int DVDInquiryAsync(DriveCommand* command, void* information, DriveCallback callback);
void EXIInit();
void OSExceptionInit();
void __OSDBIntegrator();
void __OSDBJump();
void OSExceptionVector();
void OSDefaultExceptionHandler(u8 exception, Context* context);
void OSInitAlarm();
void* OSGetArenaHi();
void* OSGetArenaLo();
void OSSetArenaHi(void*);
void OSSetArenaLo(void*);
void __OSInitAudioSystem();
void __OSContextInit();
void __OSCacheInit();
void __OSInterruptInit();
void __OSModuleInit();
u32 OSGetResetCode();
void __OSInitMemoryProtection();
void __OSResetSWInterruptHandler(s16, Context*);
void __OSInitSram();
void __OSInitSystemCall();
void __OSThreadInit();
s64 __OSGetSystemTime();
void SIInit();

void lbl_80030A78();                    // places inside the exception vector OSExceptionVector
void lbl_80030A88();
void lbl_80030AB8();

static DriveInformation driveInformation;
static DriveCommand driveCommand;

#pragma peephole off
// 0x80030204
// Name from the official library, identified by use; not in the PS2 symbols.
u32 OSGetConsoleType() {
    if (lbl_803204B8 == 0 || lbl_803204B8->consoleType == 0)
        return CONSOLE_ARTHUR;
    return lbl_803204B8->consoleType;
}

// 0x8003022C: clear the arena, except the region that a restart asked to keep
// Name from the official library, identified by use; not in the PS2 symbols.
void ClearArena() {
    if (OSGetResetCode() != 0x80000000) {
        lbl_803204DC = 0;
        lbl_803204D8 = 0;
        memset(OSGetArenaLo(), 0, (u32)OSGetArenaHi() - (u32)OSGetArenaLo());
        return;
    }
    lbl_803204DC = savedRegionStart;
    lbl_803204D8 = savedRegionEnd;
    if (lbl_803204DC == 0) {
        memset(OSGetArenaLo(), 0, (u32)OSGetArenaHi() - (u32)OSGetArenaLo());
    } else if (OSGetArenaLo() < lbl_803204DC) {
        if (OSGetArenaHi() <= lbl_803204DC) {
            memset(OSGetArenaLo(), 0, (u32)OSGetArenaHi() - (u32)OSGetArenaLo());
        } else {
            memset(OSGetArenaLo(), 0, (u32)lbl_803204DC - (u32)OSGetArenaLo());
            if (OSGetArenaHi() > lbl_803204D8)
                memset(lbl_803204D8, 0, (u32)OSGetArenaHi() - (u32)lbl_803204D8);
        }
    }
}

// 0x80030354: the drive has identified itself
// Name from the official library, identified by use; not in the PS2 symbols.
void InquiryCallback(s32, DriveCommand* command) {
    switch (command->state) {
    case 0:
        bootDriveCode = driveInformation.code | 0x8000;
        break;
    default:
        bootDriveCode = 1;
        break;
    }
}

// 0x80030390: start the operating system
// Name from the official library, identified by use; not in the PS2 symbols.
void OSInit() {
    u32* debug;
    u32 type;
    if (AreWeInitialized)
        return;
    AreWeInitialized = 1;
    __OSStartTime = __OSGetSystemTime();
    OSDisableInterrupts();
    PPCDisableSpeculation();
    PPCSetFpNonIEEEMode();
    BI2DebugFlag = 0;
    lbl_803204B8 = (BootInfo*)0x80000000;
    __DVDLongFileNameFlag = 0;
    debug = bootDebugInfo;
    if (debug) {
        BI2DebugFlag = debug + 3;
        __PADSpec = debug[9];
        bootDebugFlag = (u8)*BI2DebugFlag;
        bootPadSpec = (u8)__PADSpec;
    } else if (bootArenaHigh) {
        BI2DebugFlagHolder = bootDebugFlag;
        BI2DebugFlag = &BI2DebugFlagHolder;
        __PADSpec = bootPadSpec;
    }
    __DVDLongFileNameFlag = 1;
    OSSetArenaLo(lbl_803204B8->arenaLow == 0 ? __ArenaLo : lbl_803204B8->arenaLow);
    if (lbl_803204B8->arenaLow == 0 && BI2DebugFlag && *BI2DebugFlag < 2)
        OSSetArenaLo((void*)(((u32)_stack_addr + 31) & ~31));
    OSSetArenaHi(lbl_803204B8->arenaHigh == 0 ? __ArenaHi : lbl_803204B8->arenaHigh);
    OSExceptionInit();
    __OSInitSystemCall();
    OSInitAlarm();
    __OSModuleInit();
    __OSInterruptInit();
    __OSSetInterruptHandler(22, __OSResetSWInterruptHandler);
    __OSContextInit();
    __OSCacheInit();
    EXIInit();
    SIInit();
    __OSInitSram();
    __OSThreadInit();
    __OSInitAudioSystem();
    PPCMthid2(PPCMfhid2() & 0xBFFFFFFF);
    if ((lbl_803204B8->consoleType & CONSOLE_DEVELOPMENT) != 0)
        lbl_803204B8->consoleType = CONSOLE_HARDWARE1;
    else
        lbl_803204B8->consoleType = CONSOLE_RETAIL1;
    lbl_803204B8->consoleType += (processorInterface[11] & 0xF0000000) >> 28;
    if (!__OSInIPL)
        __OSInitMemoryProtection();
    OSReport("\nDolphin OS $Revision: 54 $.\n");
    OSReport("Kernel built : %s %s\n", "Jun  5 2002", "02:09:12");
    OSReport("Console Type : ");
    type = OSGetConsoleType();
    if ((type & CONSOLE_DEVELOPMENT) == 0) {
        OSReport("Retail %d\n", type);
    } else {
        switch (type) {
        case CONSOLE_MAC:
            OSReport("Mac Emulator\n");
            break;
        case CONSOLE_PC:
            OSReport("PC Emulator\n");
            break;
        case CONSOLE_ARTHUR:
            OSReport("EPPC Arthur\n");
            break;
        case CONSOLE_MINNOW:
            OSReport("EPPC Minnow\n");
            break;
        default:
            OSReport("Development HW%d\n", type - CONSOLE_MINNOW);
            break;
        }
    }
    OSReport("Memory %d MB\n", lbl_803204B8->memorySize >> 20);
    OSReport("Arena : 0x%x - 0x%x\n", OSGetArenaLo(), OSGetArenaHi());
    if (BI2DebugFlag && *BI2DebugFlag >= 2)
        EnableMetroTRKInterrupts();
    ClearArena();
    OSEnableInterrupts();
    if (!__OSInIPL) {
        DVDInit();
        if (__OSIsGcam) {
            bootDriveCode = 0x9000;
        } else {
            DCInvalidateRange(&driveInformation, 32);
            DVDInquiryAsync(&driveCommand, &driveInformation, InquiryCallback);
        }
    }
}

static u32 exceptionVectors[EXCEPTION_COUNT] = {0x100, 0x200, 0x300, 0x400, 0x500, 0x600, 0x700, 0x800, 0x900, 0xC00, 0xD00, 0xF00, 0x1300, 0x1400, 0x1700};

// 0x80030748: install the exception vectors
// Name from the official library, identified by use; not in the PS2 symbols.
void OSExceptionInit() {
    u8 exception;
    u32* number;
    u32 instruction;
    u8* start;
    u32 size;
    void* destination;
    number = (u32*)(void*)lbl_80030A88;
    instruction = *number;
    start = (u8*)OSExceptionVector;
    size = (u8*)lbl_80030AB8 - (u8*)OSExceptionVector;
    destination = CACHED(0x60);
    if (*(u32*)destination == 0) {
        DBPrintf("Installing OSDBIntegrator\n");
        memcpy(destination, (void*)__OSDBIntegrator, (u8*)__OSDBJump - (u8*)__OSDBIntegrator);
        DCFlushRangeNoSync(destination, (u8*)__OSDBJump - (u8*)__OSDBIntegrator);
        __sync();
        ICInvalidateRange(destination, (u8*)__OSDBJump - (u8*)__OSDBIntegrator);
    }
    for (exception = 0; exception < EXCEPTION_COUNT; exception++) {
        if (BI2DebugFlag && *BI2DebugFlag >= 2 && __DBIsExceptionMarked(exception)) {
            DBPrintf(">>> OSINIT: exception %d commandeered by TRK\n", exception);
            continue;
        }
        *number = instruction | exception;
        if (__DBIsExceptionMarked(exception)) {
            DBPrintf(">>> OSINIT: exception %d vectored to debugger\n", exception);
            memcpy((void*)lbl_80030A78, (void*)__OSDBJump, (u8*)__OSSetExceptionHandler - (u8*)__OSDBJump);
        } else {
            u32* word = (u32*)(void*)lbl_80030A78;
            u32 offset;
            for (offset = 0; offset < (u8*)__OSSetExceptionHandler - (u8*)__OSDBJump; offset += 4)
                *word++ = NOP;
        }
        destination = CACHED(exceptionVectors[exception]);
        memcpy(destination, start, size);
        DCFlushRangeNoSync(destination, size);
        __sync();
        ICInvalidateRange(destination, size);
    }
    OSExceptionTable = (ExceptionHandler*)CACHED(0x3000);
    for (exception = 0; exception < EXCEPTION_COUNT; exception++)
        __OSSetExceptionHandler(exception, OSDefaultExceptionHandler);
    *number = instruction;
    DBPrintf("Exceptions initialized...\n");
}

// ASM EXCEPTION (docs/asm-exceptions.md): debugger entry in low memory
// Name from the official library, identified by use; not in the PS2 symbols.
asm void __OSDBIntegrator() {
    nofralloc
    li r5, 0x40
    mflr r3
    stw r3, 0xc(r5)
    lwz r3, 0x8(r5)
    oris r3, r3, 0x8000
    mtlr r3
    li r3, 0x30
    mtmsr r3
    blr
}

// ASM EXCEPTION (docs/asm-exceptions.md): jump that is copied into the exception vectors
// Name from the official library, identified by use; not in the PS2 symbols.
asm void __OSDBJump() {
    nofralloc
    bla 0x60
}

// 0x800309F0
// Name from the official library, identified by use; not in the PS2 symbols.
ExceptionHandler __OSSetExceptionHandler(u8 exception, ExceptionHandler handler) {
    ExceptionHandler previous;
    previous = OSExceptionTable[exception];
    OSExceptionTable[exception] = handler;
    return previous;
}

// 0x80030A0C
// Name from the official library, identified by use; not in the PS2 symbols.
ExceptionHandler __OSGetExceptionHandler(u8 exception) { return OSExceptionTable[exception]; }

// ASM EXCEPTION (docs/asm-exceptions.md): exception vector that is copied to low memory
// Name from the official library, identified by use; not in the PS2 symbols.
asm void OSExceptionVector() {
    nofralloc
    mtsprg 0, r4
    lwz r4, 0xc0(r0)
    stw r3, 0xc(r4)
    mfsprg r3, 0
    stw r3, 0x10(r4)
    stw r5, 0x14(r4)
    lhz r3, 0x1a2(r4)
    ori r3, r3, 0x2
    sth r3, 0x1a2(r4)
    mfcr r3
    stw r3, 0x80(r4)
    mflr r3
    stw r3, 0x84(r4)
    mfctr r3
    stw r3, 0x88(r4)
    mfxer r3
    stw r3, 0x8c(r4)
    mfsrr0 r3
    stw r3, 0x198(r4)
    mfsrr1 r3
    stw r3, 0x19c(r4)
    mr r5, r3
    entry lbl_80030A78
    nop
    mfmsr r3
    ori r3, r3, 0x30
    mtsrr1 r3
    entry lbl_80030A88
    li r3, 0x0
    lwz r4, 0xd4(r0)
    rlwinm. r5, r5, 0, 30, 30
    bne at_80030AA8
    lis r5, OSDefaultExceptionHandler@ha
    addi r5, r5, OSDefaultExceptionHandler@l
    mtsrr0 r5
    rfi
at_80030AA8:
    clrlslwi r5, r3, 24, 2
    lwz r5, 0x3000(r5)
    mtsrr0 r5
    rfi
    entry lbl_80030AB8
    nop
}

// ASM EXCEPTION (docs/asm-exceptions.md): default exception entry, saves all registers and GQRs
// Name from the official library, identified by use; not in the PS2 symbols.
asm void OSDefaultExceptionHandler(u8 exception, Context* context) {
    nofralloc
    stw r0, 0x0(r4)
    stw r1, 0x4(r4)
    stw r2, 0x8(r4)
    stmw r6, 0x18(r4)
    mfspr r0, GQR1
    stw r0, 0x1a8(r4)
    mfspr r0, GQR2
    stw r0, 0x1ac(r4)
    mfspr r0, GQR3
    stw r0, 0x1b0(r4)
    mfspr r0, GQR4
    stw r0, 0x1b4(r4)
    mfspr r0, GQR5
    stw r0, 0x1b8(r4)
    mfspr r0, GQR6
    stw r0, 0x1bc(r4)
    mfspr r0, GQR7
    stw r0, 0x1c0(r4)
    mfdsisr r5
    mfdar r6
    stwu r1, -0x8(r1)
    b __OSUnhandledException
}
}
