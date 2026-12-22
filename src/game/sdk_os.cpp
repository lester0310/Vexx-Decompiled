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

extern BootInfo* lbl_803204B8;
extern u32* lbl_803204BC;
extern u32 lbl_803204C0;
extern int lbl_803204C4;
extern int lbl_803204D0;
extern ExceptionHandler* lbl_803204D4;
extern void* lbl_803204D8;
extern void* lbl_803204DC;
extern int lbl_803204E0;
extern s64 lbl_803204E8;
extern int lbl_803203A4;
extern u32 lbl_803205A8;

void fn_8000369C();
void fn_8001A2D8();
void fn_8001A300();
int fn_800209AC(u8 exception);
void fn_80021CF4();
int fn_80023A14(DriveCommand* command, void* information, DriveCallback callback);
void fn_8002677C();
void fn_80030748();
void fn_800309C8();
void fn_800309EC();
void fn_80030A20();
void fn_80030ABC(u8 exception, Context* context);
void fn_80030B60();
void* fn_8003151C();
void* fn_80031524();
void fn_8003152C(void*);
void fn_80031534(void*);
void fn_8003153C();
void fn_800325AC();
void fn_80031D44();
void fn_80032A90();
void fn_80033280();
u32 fn_8003392C();
void fn_80033458();
void fn_8003395C(s16, Context*);
void fn_80033E80();
void fn_800346AC();
void fn_80034710();
s64 fn_8003552C();
void fn_80037D88();

extern u8 lbl_80030A78[];               // places inside the exception vector fn_80030A20
extern u8 lbl_80030A88[];
extern u8 lbl_80030AB8[];

static DriveInformation driveInformation;
static DriveCommand driveCommand;

#pragma peephole off
// 0x80030204
u32 fn_80030204() {
    if (lbl_803204B8 == 0 || lbl_803204B8->consoleType == 0)
        return CONSOLE_ARTHUR;
    return lbl_803204B8->consoleType;
}

// 0x8003022C: clear the arena, except the region that a restart asked to keep
void fn_8003022C() {
    if (fn_8003392C() != 0x80000000) {
        lbl_803204DC = 0;
        lbl_803204D8 = 0;
        fn_8003C3E8(fn_80031524(), 0, (u32)fn_8003151C() - (u32)fn_80031524());
        return;
    }
    lbl_803204DC = savedRegionStart;
    lbl_803204D8 = savedRegionEnd;
    if (lbl_803204DC == 0) {
        fn_8003C3E8(fn_80031524(), 0, (u32)fn_8003151C() - (u32)fn_80031524());
    } else if (fn_80031524() < lbl_803204DC) {
        if (fn_8003151C() <= lbl_803204DC) {
            fn_8003C3E8(fn_80031524(), 0, (u32)fn_8003151C() - (u32)fn_80031524());
        } else {
            fn_8003C3E8(fn_80031524(), 0, (u32)lbl_803204DC - (u32)fn_80031524());
            if (fn_8003151C() > lbl_803204D8)
                fn_8003C3E8(lbl_803204D8, 0, (u32)fn_8003151C() - (u32)lbl_803204D8);
        }
    }
}

// 0x80030354: the drive has identified itself
void fn_80030354(s32, DriveCommand* command) {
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
void fn_80030390() {
    u32* debug;
    u32 type;
    if (lbl_803204D0)
        return;
    lbl_803204D0 = 1;
    lbl_803204E8 = fn_8003552C();
    fn_80032A14();
    fn_8001A2D8();
    fn_8001A300();
    lbl_803204BC = 0;
    lbl_803204B8 = (BootInfo*)0x80000000;
    lbl_803203A4 = 0;
    debug = bootDebugInfo;
    if (debug) {
        lbl_803204BC = debug + 3;
        lbl_803205A8 = debug[9];
        bootDebugFlag = (u8)*lbl_803204BC;
        bootPadSpec = (u8)lbl_803205A8;
    } else if (bootArenaHigh) {
        lbl_803204C0 = bootDebugFlag;
        lbl_803204BC = &lbl_803204C0;
        lbl_803205A8 = bootPadSpec;
    }
    lbl_803203A4 = 1;
    fn_80031534(lbl_803204B8->arenaLow == 0 ? __ArenaLo : lbl_803204B8->arenaLow);
    if (lbl_803204B8->arenaLow == 0 && lbl_803204BC && *lbl_803204BC < 2)
        fn_80031534((void*)(((u32)_stack_addr + 31) & ~31));
    fn_8003152C(lbl_803204B8->arenaHigh == 0 ? __ArenaHi : lbl_803204B8->arenaHigh);
    fn_80030748();
    fn_800346AC();
    fn_80030B60();
    fn_80033280();
    fn_80032A90();
    fn_80032A60(22, fn_8003395C);
    fn_800325AC();
    fn_80031D44();
    fn_8002677C();
    fn_80037D88();
    fn_80033E80();
    fn_80034710();
    fn_8003153C();
    PPCMthid2(Clear__17CRealTimeProfilerFv() & 0xBFFFFFFF);
    if ((lbl_803204B8->consoleType & CONSOLE_DEVELOPMENT) != 0)
        lbl_803204B8->consoleType = CONSOLE_HARDWARE1;
    else
        lbl_803204B8->consoleType = CONSOLE_RETAIL1;
    lbl_803204B8->consoleType += (processorInterface[11] & 0xF0000000) >> 28;
    if (!lbl_803204E0)
        fn_80033458();
    fn_800325F4("\nDolphin OS $Revision: 54 $.\n");
    fn_800325F4("Kernel built : %s %s\n", "Jun  5 2002", "02:09:12");
    fn_800325F4("Console Type : ");
    type = fn_80030204();
    if ((type & CONSOLE_DEVELOPMENT) == 0) {
        fn_800325F4("Retail %d\n", type);
    } else {
        switch (type) {
        case CONSOLE_MAC:
            fn_800325F4("Mac Emulator\n");
            break;
        case CONSOLE_PC:
            fn_800325F4("PC Emulator\n");
            break;
        case CONSOLE_ARTHUR:
            fn_800325F4("EPPC Arthur\n");
            break;
        case CONSOLE_MINNOW:
            fn_800325F4("EPPC Minnow\n");
            break;
        default:
            fn_800325F4("Development HW%d\n", type - CONSOLE_MINNOW);
            break;
        }
    }
    fn_800325F4("Memory %d MB\n", lbl_803204B8->memorySize >> 20);
    fn_800325F4("Arena : 0x%x - 0x%x\n", fn_80031524(), fn_8003151C());
    if (lbl_803204BC && *lbl_803204BC >= 2)
        fn_8000369C();
    fn_8003022C();
    fn_80032A28();
    if (!lbl_803204E0) {
        fn_80021CF4();
        if (lbl_803204C4) {
            bootDriveCode = 0x9000;
        } else {
            fn_800317E4(&driveInformation, 32);
            fn_80023A14(&driveCommand, &driveInformation, fn_80030354);
        }
    }
}

static u32 exceptionVectors[EXCEPTION_COUNT] = {0x100, 0x200, 0x300, 0x400, 0x500, 0x600, 0x700, 0x800, 0x900, 0xC00, 0xD00, 0xF00, 0x1300, 0x1400, 0x1700};

// 0x80030748: install the exception vectors
void fn_80030748() {
    u8 exception;
    u32* number;
    u32 instruction;
    u8* start;
    u32 size;
    void* destination;
    number = (u32*)lbl_80030A88;
    instruction = *number;
    start = (u8*)fn_80030A20;
    size = lbl_80030AB8 - (u8*)fn_80030A20;
    destination = CACHED(0x60);
    if (*(u32*)destination == 0) {
        fn_800209C8("Installing OSDBIntegrator\n");
        fn_8003C258(destination, (void*)fn_800309C8, (u8*)fn_800309EC - (u8*)fn_800309C8);
        fn_8003187C(destination, (u8*)fn_800309EC - (u8*)fn_800309C8);
        __sync();
        fn_800318DC(destination, (u8*)fn_800309EC - (u8*)fn_800309C8);
    }
    for (exception = 0; exception < EXCEPTION_COUNT; exception++) {
        if (lbl_803204BC && *lbl_803204BC >= 2 && fn_800209AC(exception)) {
            fn_800209C8(">>> OSINIT: exception %d commandeered by TRK\n", exception);
            continue;
        }
        *number = instruction | exception;
        if (fn_800209AC(exception)) {
            fn_800209C8(">>> OSINIT: exception %d vectored to debugger\n", exception);
            fn_8003C258(lbl_80030A78, (void*)fn_800309EC, (u8*)fn_800309F0 - (u8*)fn_800309EC);
        } else {
            u32* word = (u32*)lbl_80030A78;
            u32 offset;
            for (offset = 0; offset < (u8*)fn_800309F0 - (u8*)fn_800309EC; offset += 4)
                *word++ = NOP;
        }
        destination = CACHED(exceptionVectors[exception]);
        fn_8003C258(destination, start, size);
        fn_8003187C(destination, size);
        __sync();
        fn_800318DC(destination, size);
    }
    lbl_803204D4 = (ExceptionHandler*)CACHED(0x3000);
    for (exception = 0; exception < EXCEPTION_COUNT; exception++)
        fn_800309F0(exception, fn_80030ABC);
    *number = instruction;
    fn_800209C8("Exceptions initialized...\n");
}

// 0x800309F0
ExceptionHandler fn_800309F0(u8 exception, ExceptionHandler handler) {
    ExceptionHandler previous;
    previous = lbl_803204D4[exception];
    lbl_803204D4[exception] = handler;
    return previous;
}

// 0x80030A0C
ExceptionHandler fn_80030A0C(u8 exception) { return lbl_803204D4[exception]; }
}
