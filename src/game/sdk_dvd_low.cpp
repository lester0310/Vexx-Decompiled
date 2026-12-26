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
volatile int StopAtNextInt;       // stop at the next interrupt
u32 LastLength;                // length of the last read
DvdCallback Callback;
DvdCallback ResetCoverCallback;        // for the cover after a reset
volatile s64 LastResetEnd;       // end of the last reset
volatile u32 ResetOccurred;       // a reset occurred
volatile int WaitingCoverClose;       // waiting for the cover to close
int Breaking;                // breaking a command
volatile u32 WorkAroundType;       // read workaround
u32 WorkAroundSeekLocation;                // seek position of the workaround
volatile s64 LastReadFinished;       // end of the last read
volatile s64 LastReadIssued;       // start of the last read
volatile int LastCommandWasRead;       // the last command was a read
volatile u32 NextCommandNumber;       // next command in the list
int FirstRead = 1;                   // no read was done yet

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
    NextCommandNumber = 0;
    commandList[0].command = -1;
    __DVDLowSetWAType(0, 0);
    OSInitAlarm();
}

static inline int runNextCommand() {
    s32 number;
    number = (s32)NextCommandNumber;
    if (commandList[number].command == 1) {
        ++NextCommandNumber;
        Read_80024B24(commandList[number].address, commandList[number].length, commandList[number].offset, commandList[number].callback);
        return 1;
    } else if (commandList[number].command == 2) {
        ++NextCommandNumber;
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
    if (LastCommandWasRead) {
        LastReadFinished = __OSGetSystemTime();
        FirstRead = 0;
        previousRead.address = currentRead.address;
        previousRead.length = currentRead.length;
        previousRead.offset = currentRead.offset;
        if (StopAtNextInt == 1)
            cause |= 8;
    }
    LastCommandWasRead = 0;
    StopAtNextInt = 0;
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
        ResetOccurred = 0;
    driveInterface[0] = interrupts | mask;
    if (ResetOccurred && (__OSGetSystemTime() - LastResetEnd) < MILLISECONDS(200)) {
        value = driveInterface[1];
        mask = value & 2;
        interrupts = (value & 4) & (mask << 1);
        if (interrupts & 4) {
            if (ResetCoverCallback)
                ResetCoverCallback(4);
            ResetCoverCallback = 0;
        }
        driveInterface[1] = driveInterface[1];
    } else if (WaitingCoverClose) {
        value = driveInterface[1];
        mask = value & 2;
        interrupts = (value & 4) & (mask << 1);
        if (interrupts & 4)
            cause |= 4;
        driveInterface[1] = interrupts | mask;
        WaitingCoverClose = 0;
    } else {
        driveInterface[1] = 0;
    }
    if ((cause & 8) && !Breaking)
        cause &= ~8;
    if (cause & 1) {
        if (runNextCommand())
            return;
    } else {
        commandList[0].command = -1;
        NextCommandNumber = 0;
    }
    OSClearContext(&exceptionContext);
    OSSetCurrentContext(&exceptionContext);
    if (cause) {
        callback = Callback;
        Callback = 0;
        if (callback)
            callback(cause);
        Breaking = 0;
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
    callback = Callback;
    Callback = 0;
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
    StopAtNextInt = 0;
    LastCommandWasRead = 1;
    Callback = callback;
    LastReadIssued = __OSGetSystemTime();
    driveInterface[2] = 0xA8000000;
    driveInterface[3] = offset / 4;
    driveInterface[4] = length;
    driveInterface[5] = (u32)address;
    driveInterface[6] = length;
    LastLength = length;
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
        position = (offset & ~0x7FFF) + WorkAroundSeekLocation;
    commandList[0].command = 2;
    commandList[0].offset = position;
    commandList[0].callback = callback;
    commandList[1].command = 1;
    commandList[1].address = address;
    commandList[1].length = length;
    commandList[1].offset = offset;
    commandList[1].callback = callback;
    commandList[2].command = -1;
    NextCommandNumber = 0;
    DVDLowSeek(position, callback);
}

static inline void readNow(void* address, u32 length, u32 offset, DvdCallback callback) {
    commandList[0].command = -1;
    NextCommandNumber = 0;
    Read_80024B24(address, length, offset, callback);
}

static inline void readLater(void* address, u32 length, u32 offset, DvdCallback callback, s64 delay) {
    commandList[0].command = 1;
    commandList[0].address = address;
    commandList[0].length = length;
    commandList[0].offset = offset;
    commandList[0].callback = callback;
    commandList[1].command = -1;
    NextCommandNumber = 0;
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
    if (WorkAroundType == 0) {
        readNow(address, length, offset, callback);
    } else if (WorkAroundType == 1) {
        if (FirstRead) {
            SeekTwiceBeforeRead(address, length, offset, callback);
        } else if (!isInCache(&currentRead, &previousRead)) {
            readNow(address, length, offset, callback);
        } else {
            previousBlock = (previousRead.offset + previousRead.length - 1) >> 15;
            if (previousBlock == currentRead.offset >> 15 || previousBlock + 1 == currentRead.offset >> 15) {
                elapsed = __OSGetSystemTime() - LastReadFinished;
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
    Callback = callback;
    StopAtNextInt = 0;
    driveInterface[2] = 0xAB000000;
    driveInterface[3] = offset / 4;
    driveInterface[7] = 1;
    startTimeout(SECONDS(10));
    return 1;
}

// 0x80024FE0: wait for the cover to close
// Name from the official library, identified by use; not in the PS2 symbols.
int DVDLowWaitCoverClose(DvdCallback callback) {
    Callback = callback;
    WaitingCoverClose = 1;
    StopAtNextInt = 0;
    driveInterface[1] = 2;
    return 1;
}

// 0x8002500C: read the disc id
// Name from the official library, identified by use; not in the PS2 symbols.
int DVDLowReadDiskID(DvdDiskId* id, DvdCallback callback) {
    Callback = callback;
    StopAtNextInt = 0;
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
    Callback = callback;
    StopAtNextInt = 0;
    driveInterface[2] = 0xE3000000;
    driveInterface[7] = 1;
    startTimeout(SECONDS(10));
    return 1;
}

// 0x8002513C: ask for the error
// Name from the official library, identified by use; not in the PS2 symbols.
int DVDLowRequestError(DvdCallback callback) {
    Callback = callback;
    StopAtNextInt = 0;
    driveInterface[2] = 0xE0000000;
    driveInterface[7] = 1;
    startTimeout(SECONDS(10));
    return 1;
}

// 0x800251C8: ask what drive it is
// Name from the official library, identified by use; not in the PS2 symbols.
int DVDLowInquiry(void* information, DvdCallback callback) {
    Callback = callback;
    StopAtNextInt = 0;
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
    Callback = callback;
    StopAtNextInt = 0;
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
    Callback = callback;
    StopAtNextInt = 0;
    driveInterface[2] = 0xE2000000 | subcommand;
    driveInterface[7] = 1;
    startTimeout(SECONDS(10));
    return 1;
}

// 0x80025388: set up the audio buffer
// Name from the official library, identified by use; not in the PS2 symbols.
int DVDLowAudioBufferConfig(int enable, u32 size, DvdCallback callback) {
    Callback = callback;
    StopAtNextInt = 0;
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
    ResetOccurred = 1;
    LastResetEnd = __OSGetSystemTime();
}

// 0x800254E0
// Name from the official library, identified by use; not in the PS2 symbols.
int DVDLowBreak() {
    StopAtNextInt = 1;
    Breaking = 1;
    return 1;
}

// 0x800254F4
// Name from the official library, identified by use; not in the PS2 symbols.
DvdCallback DVDLowClearCallback() {
    DvdCallback previous;
    driveInterface[1] = 0;
    previous = Callback;
    Callback = 0;
    return previous;
}

// 0x8002550C
// Name from the official library, identified by use; not in the PS2 symbols.
void __DVDLowSetWAType(u32 type, u32 location) {
    int enabled;
    enabled = OSDisableInterrupts();
    WorkAroundType = type;
    WorkAroundSeekLocation = location;
    OSRestoreInterrupts(enabled);
}
}
