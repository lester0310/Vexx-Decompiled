// Vexx (GJXP51) - Dolphin SDK: DVD drive registers
// Range: 0x800246FC - 0x80025550
// Built with CodeWarrior GC/1.2.5n. Written from the retail disassembly.

#include "game/platform_dvd_types.hpp"

struct LowCommand {
    s32 command;                        // 0
    void* address;                      // 4
    u32 length;                         // 8
    u32 offset;                         // 12
    DvdCallback callback;               // 16
};
struct ReadRequest {
    void* address;
    u32 length;
    u32 offset;
};
extern "C" {
extern volatile int lbl_80320418;       // stop at the next interrupt
extern u32 lbl_8032041C;                // length of the last read
extern DvdCallback lbl_80320420;
extern DvdCallback lbl_80320424;        // for the cover after a reset
extern volatile s64 lbl_80320428;       // end of the last reset
extern volatile u32 lbl_80320430;       // a reset occurred
extern volatile int lbl_80320434;       // waiting for the cover to close
extern int lbl_80320438;                // breaking a command
extern volatile u32 lbl_8032043C;       // read workaround
extern u32 lbl_80320440;                // seek position of the workaround
extern volatile s64 lbl_80320448;       // end of the last read
extern volatile s64 lbl_80320450;       // start of the last read
extern volatile int lbl_80320458;       // the last command was a read
extern volatile u32 lbl_8032045C;       // next command in the list
int lbl_8031FED0 = 1;                   // no read was done yet

static LowCommand commandList[3];
static SystemAlarm delayAlarm;
static SystemAlarm timeoutAlarm;
static SystemAlarm breakAlarm;
static ReadRequest previousRead;
static ReadRequest currentRead;

static void Read_80024B24(void* address, u32 length, u32 offset, DvdCallback callback);

// 0x800246FC
// Name from the official library, identified by use; not in the PS2 symbols.
void __DVDInitWA() {
    lbl_8032045C = 0;
    commandList[0].command = -1;
    __DVDLowSetWAType(0, 0);
    OSInitAlarm();
}

static inline int runNextCommand() {
    s32 number;
    number = (s32)lbl_8032045C;
    if (commandList[number].command == 1) {
        ++lbl_8032045C;
        Read_80024B24(commandList[number].address, commandList[number].length, commandList[number].offset, commandList[number].callback);
        return 1;
    } else if (commandList[number].command == 2) {
        ++lbl_8032045C;
        DVDLowSeek(commandList[number].offset, commandList[number].callback);
        return 1;
    }
    return 0;
}

// 0x8002473C
// Name from the official library, identified by use; not in the PS2 symbols.
void __DVDInterruptHandler(s16, Context* context) {
    DvdCallback callback;
    Context exceptionContext;
    u32 cause = 0;
    u32 value;
    u32 interrupts;
    u32 mask;
    OSCancelAlarm(&timeoutAlarm);
    if (lbl_80320458) {
        lbl_80320448 = __OSGetSystemTime();
        lbl_8031FED0 = 0;
        previousRead.address = currentRead.address;
        previousRead.length = currentRead.length;
        previousRead.offset = currentRead.offset;
        if (lbl_80320418 == 1)
            cause |= 8;
    }
    lbl_80320458 = 0;
    lbl_80320418 = 0;
    value = driveInterface[0];
    mask = value & 0x2A;
    interrupts = (value & 0x54) & (mask << 1);
    if (interrupts & 0x40)
        cause |= 8;
    if (interrupts & 0x10)
        cause |= 1;
    if (interrupts & 4)
        cause |= 2;
    if (cause)
        lbl_80320430 = 0;
    driveInterface[0] = interrupts | mask;
    if (lbl_80320430 && (__OSGetSystemTime() - lbl_80320428) < MILLISECONDS(200)) {
        value = driveInterface[1];
        mask = value & 2;
        interrupts = (value & 4) & (mask << 1);
        if (interrupts & 4) {
            if (lbl_80320424)
                lbl_80320424(4);
            lbl_80320424 = 0;
        }
        driveInterface[1] = driveInterface[1];
    } else if (lbl_80320434) {
        value = driveInterface[1];
        mask = value & 2;
        interrupts = (value & 4) & (mask << 1);
        if (interrupts & 4)
            cause |= 4;
        driveInterface[1] = interrupts | mask;
        lbl_80320434 = 0;
    } else {
        driveInterface[1] = 0;
    }
    if ((cause & 8) && !lbl_80320438)
        cause &= ~8;
    if (cause & 1) {
        if (runNextCommand())
            return;
    } else {
        commandList[0].command = -1;
        lbl_8032045C = 0;
    }
    OSClearContext(&exceptionContext);
    OSSetCurrentContext(&exceptionContext);
    if (cause) {
        callback = lbl_80320420;
        lbl_80320420 = 0;
        if (callback)
            callback(cause);
        lbl_80320438 = 0;
    }
    OSClearContext(&exceptionContext);
    OSSetCurrentContext(context);
}

// 0x80024A30
// Name from the official library, identified by use; not in the PS2 symbols.
static void AlarmHandler_80024A30(SystemAlarm*, Context*) { runNextCommand(); }

// 0x80024AB4: a command takes too long
// Name from the official library, identified by use; not in the PS2 symbols.
static void AlarmHandlerForTimeout(SystemAlarm*, Context* context) {
    Context exceptionContext;
    DvdCallback callback;
    __OSMaskInterrupts(0x400);
    OSClearContext(&exceptionContext);
    OSSetCurrentContext(&exceptionContext);
    callback = lbl_80320420;
    lbl_80320420 = 0;
    if (callback)
        callback(16);
    OSClearContext(&exceptionContext);
    OSSetCurrentContext(context);
}

static inline void startTimeout(s64 delay) {
    OSCreateAlarm(&timeoutAlarm);
    OSSetAlarm(&timeoutAlarm, delay, AlarmHandlerForTimeout);
}

// 0x80024B24
// Name from the official library, identified by use; not in the PS2 symbols.
static void Read_80024B24(void* address, u32 length, u32 offset, DvdCallback callback) {
    lbl_80320418 = 0;
    lbl_80320458 = 1;
    lbl_80320420 = callback;
    lbl_80320450 = __OSGetSystemTime();
    driveInterface[2] = 0xA8000000;
    driveInterface[3] = offset / 4;
    driveInterface[4] = length;
    driveInterface[5] = (u32)address;
    driveInterface[6] = length;
    lbl_8032041C = length;
    driveInterface[7] = 3;
    if (length > 0xA00000)
        startTimeout(SECONDS(20));
    else
        startTimeout(SECONDS(10));
}

static inline int isInCache(ReadRequest* current, ReadRequest* previous) {
    u32 lastBlock;
    u32 firstBlock;
    u32 cacheBlocks;
    lastBlock = (previous->offset + previous->length - 1) >> 15;
    firstBlock = current->offset >> 15;
    cacheBlocks = (DVDGetCurrentDiskID()->streaming ? 1 : 0) ? 5 : 15;
    if (firstBlock > lastBlock - 2 || firstBlock < lastBlock + cacheBlocks + 3)
        return 1;
    return 0;
}

// 0x80024C34: seeks before a read
// Name from the official library, identified by use; not in the PS2 symbols.
static void SeekTwiceBeforeRead(void* address, u32 length, u32 offset, DvdCallback callback) {
    u32 position;
    if ((offset & ~0x7FFF) == 0)
        position = 0;
    else
        position = (offset & ~0x7FFF) + lbl_80320440;
    commandList[0].command = 2;
    commandList[0].offset = position;
    commandList[0].callback = callback;
    commandList[1].command = 1;
    commandList[1].address = address;
    commandList[1].length = length;
    commandList[1].offset = offset;
    commandList[1].callback = callback;
    commandList[2].command = -1;
    lbl_8032045C = 0;
    DVDLowSeek(position, callback);
}

static inline void readNow(void* address, u32 length, u32 offset, DvdCallback callback) {
    commandList[0].command = -1;
    lbl_8032045C = 0;
    Read_80024B24(address, length, offset, callback);
}

static inline void readLater(void* address, u32 length, u32 offset, DvdCallback callback, s64 delay) {
    commandList[0].command = 1;
    commandList[0].address = address;
    commandList[0].length = length;
    commandList[0].offset = offset;
    commandList[0].callback = callback;
    commandList[1].command = -1;
    lbl_8032045C = 0;
    OSCreateAlarm(&delayAlarm);
    OSSetAlarm(&delayAlarm, delay, AlarmHandler_80024A30);
}

// 0x80024CB4
// Name from the official library, identified by use; not in the PS2 symbols.
int DVDLowRead(void* address, u32 length, u32 offset, DvdCallback callback) {
    s64 elapsed;
    u32 previousBlock;
    driveInterface[6] = length;
    currentRead.address = address;
    currentRead.length = length;
    currentRead.offset = offset;
    if (lbl_8032043C == 0) {
        readNow(address, length, offset, callback);
    } else if (lbl_8032043C == 1) {
        if (lbl_8031FED0) {
            SeekTwiceBeforeRead(address, length, offset, callback);
        } else if (!isInCache(&currentRead, &previousRead)) {
            readNow(address, length, offset, callback);
        } else {
            previousBlock = (previousRead.offset + previousRead.length - 1) >> 15;
            if (previousBlock == currentRead.offset >> 15 || previousBlock + 1 == currentRead.offset >> 15) {
                elapsed = __OSGetSystemTime() - lbl_80320448;
                if (MILLISECONDS(5) < elapsed)
                    readNow(address, length, offset, callback);
                else
                    readLater(address, length, offset, callback, MILLISECONDS(5) - elapsed + MICROSECONDS(500));
            } else {
                SeekTwiceBeforeRead(address, length, offset, callback);
            }
        }
    }
    return 1;
}

// 0x80024F4C: seek
// Name from the official library, identified by use; not in the PS2 symbols.
int DVDLowSeek(u32 offset, DvdCallback callback) {
    lbl_80320420 = callback;
    lbl_80320418 = 0;
    driveInterface[2] = 0xAB000000;
    driveInterface[3] = offset / 4;
    driveInterface[7] = 1;
    startTimeout(SECONDS(10));
    return 1;
}

// 0x80024FE0: wait for the cover to close
// Name from the official library, identified by use; not in the PS2 symbols.
int DVDLowWaitCoverClose(DvdCallback callback) {
    lbl_80320420 = callback;
    lbl_80320434 = 1;
    lbl_80320418 = 0;
    driveInterface[1] = 2;
    return 1;
}

// 0x8002500C: read the disc id
// Name from the official library, identified by use; not in the PS2 symbols.
int DVDLowReadDiskID(DvdDiskId* id, DvdCallback callback) {
    lbl_80320420 = callback;
    lbl_80320418 = 0;
    driveInterface[2] = 0xA8000040;
    driveInterface[3] = 0;
    driveInterface[4] = 32;
    driveInterface[5] = (u32)id;
    driveInterface[6] = 32;
    driveInterface[7] = 3;
    startTimeout(SECONDS(10));
    return 1;
}

// 0x800250B0: stop the motor
// Name from the official library, identified by use; not in the PS2 symbols.
int DVDLowStopMotor(DvdCallback callback) {
    lbl_80320420 = callback;
    lbl_80320418 = 0;
    driveInterface[2] = 0xE3000000;
    driveInterface[7] = 1;
    startTimeout(SECONDS(10));
    return 1;
}

// 0x8002513C: ask for the error
// Name from the official library, identified by use; not in the PS2 symbols.
int DVDLowRequestError(DvdCallback callback) {
    lbl_80320420 = callback;
    lbl_80320418 = 0;
    driveInterface[2] = 0xE0000000;
    driveInterface[7] = 1;
    startTimeout(SECONDS(10));
    return 1;
}

// 0x800251C8: ask what drive it is
// Name from the official library, identified by use; not in the PS2 symbols.
int DVDLowInquiry(void* information, DvdCallback callback) {
    lbl_80320420 = callback;
    lbl_80320418 = 0;
    driveInterface[2] = 0x12000000;
    driveInterface[4] = 32;
    driveInterface[5] = (u32)information;
    driveInterface[6] = 32;
    driveInterface[7] = 3;
    startTimeout(SECONDS(10));
    return 1;
}

// 0x80025264: control the audio stream
// Name from the official library, identified by use; not in the PS2 symbols.
int DVDLowAudioStream(u32 subcommand, u32 length, u32 offset, DvdCallback callback) {
    lbl_80320420 = callback;
    lbl_80320418 = 0;
    driveInterface[2] = 0xE1000000 | subcommand;
    driveInterface[3] = offset >> 2;
    driveInterface[4] = length;
    driveInterface[7] = 1;
    startTimeout(SECONDS(10));
    return 1;
}

// 0x800252FC: ask for the state of the audio stream
// Name from the official library, identified by use; not in the PS2 symbols.
int DVDLowRequestAudioStatus(u32 subcommand, DvdCallback callback) {
    lbl_80320420 = callback;
    lbl_80320418 = 0;
    driveInterface[2] = 0xE2000000 | subcommand;
    driveInterface[7] = 1;
    startTimeout(SECONDS(10));
    return 1;
}

// 0x80025388: set up the audio buffer
// Name from the official library, identified by use; not in the PS2 symbols.
int DVDLowAudioBufferConfig(int enable, u32 size, DvdCallback callback) {
    lbl_80320420 = callback;
    lbl_80320418 = 0;
    driveInterface[2] = 0xE4000000 | (enable ? 0x10000 : 0) | size;
    driveInterface[7] = 1;
    startTimeout(SECONDS(10));
    return 1;
}

// 0x80025424: resets the drive
// Name from the official library, identified by use; not in the PS2 symbols.
void DVDLowReset() {
    u32 value;
    s64 start;
    driveInterface[1] = 2;
    value = processorInterface[9];
    processorInterface[9] = (value & ~4) | 1;
    start = __OSGetSystemTime();
    while ((__OSGetSystemTime() - start) < MICROSECONDS(12))
        ;
    processorInterface[9] = value | 4 | 1;
    lbl_80320430 = 1;
    lbl_80320428 = __OSGetSystemTime();
}

// 0x800254E0
// Name from the official library, identified by use; not in the PS2 symbols.
int DVDLowBreak() {
    lbl_80320418 = 1;
    lbl_80320438 = 1;
    return 1;
}

// 0x800254F4
// Name from the official library, identified by use; not in the PS2 symbols.
DvdCallback DVDLowClearCallback() {
    DvdCallback previous;
    driveInterface[1] = 0;
    previous = lbl_80320420;
    lbl_80320420 = 0;
    return previous;
}

// 0x8002550C
// Name from the official library, identified by use; not in the PS2 symbols.
void __DVDLowSetWAType(u32 type, u32 location) {
    int enabled;
    enabled = OSDisableInterrupts();
    lbl_8032043C = type;
    lbl_80320440 = location;
    OSRestoreInterrupts(enabled);
}
}
