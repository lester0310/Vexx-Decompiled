// Vexx (GJXP51) - Dolphin SDK: DVD drive commands
// Range: 0x80021CF4 - 0x8002412C
// Built with CodeWarrior GC/1.2.5n. Written from the retail disassembly.

#include "game/platform_dvd_types.hpp"

// States of a command
enum { FATAL = -1, END = 0, BUSY = 1, WAITING = 2, COVER_CLOSED = 3, NO_DISK = 4, COVER_OPEN = 5, WRONG_DISK = 6,
       MOTOR_STOPPED = 7, PAUSING = 8, IGNORED = 9, CANCELED = 10, RETRY = 11 };
// Commands
enum { READ = 1, SEEK = 2, CHANGE_DISK = 3, BOOT_READ = 4, READ_ID = 5, START_STREAM = 6, CANCEL_STREAM = 7,
       STOP_STREAM_AT_END = 8, GET_STREAM_ERROR = 9, GET_PLAY_ADDRESS = 10, GET_START_ADDRESS = 11, GET_STREAM_LENGTH = 12,
       SET_AUDIO_BUFFER = 13, INQUIRY = 14, BOOT_CHANGE_DISK = 15 };

extern "C" {
typedef void (*DvdState)(DvdCommand* command);
ThreadQueue __DVDThreadQueue;
DvdCommand* executing;        // the running command
int lbl_803203B4; // INFERRED: nothing reads it; retail leaves room for it here
DvdDiskId* IDShouldBe;         // the disc the game expects
DvdBootInfo* bootInfo;
volatile int PauseFlag;       // pause was asked for
volatile int PausingFlag;       // paused
volatile int AutoFinishing;       // the stream stops at its end
volatile int FatalErrorFlag;       // a fatal error occurred
volatile u32 CurrCommand;       // code of the running command
volatile u32 Canceling;       // a cancel was asked for
DvdCommandCallback CancelCallback; // for the cancel
volatile u32 ResumeFromHere;       // where to resume after a cancel
volatile u32 CancelLastError;       // error at the time of the cancel
volatile u32 LastError;       // last error
volatile s32 NumInternalRetry;       // retries
volatile int ResetRequired;       // a reset is needed
int lbl_803203F0; // INFERRED: nothing reads it; retail leaves room for it here
int lbl_803203F4; // INFERRED: nothing reads it; retail leaves room for it here
volatile int FirstTimeInBootrom;       // started by the boot ROM
int DVDInitialized;                // the library is set up
DvdState lbl_80320400;           // last state
int autoInvalidation = 1;                   // invalidate the cache before a read

static u8 discBuffer[128] __attribute__((aligned(32))); // disc id, then boot block 2
#define BOOT_BLOCK ((DvdBootBlock*)discBuffer)
static DvdCommand dummyCommand;
static SystemAlarm resetAlarm;

static void stateReadingFST(DvdCommand* command);
static void cbForStateReadingFST(u32 interruptType);
static void cbForStateError(u32 interruptType);
static void stateTimeout();
static void stateGettingError();
static void cbForStateGettingError(u32 interruptType);
static void cbForUnrecoveredError(u32 interruptType);
static void cbForUnrecoveredErrorRetry(u32 interruptType);
static void stateGoToRetry();
static void cbForStateGoToRetry(u32 interruptType);
static void stateCheckID();
static void stateCheckID3(DvdCommand* command);
static void stateCheckID2(DvdCommand* command);
static void cbForStateCheckID1(u32 interruptType);
static void cbForStateCheckID2(u32 interruptType);
static void cbForStateCheckID3(u32 interruptType);
static void stateCoverClosed();
static void stateCoverClosed_CMD(DvdCommand* command);
static void cbForStateCoverClosed(u32 interruptType);
static void stateMotorStopped();
static void cbForStateMotorStopped(u32 interruptType);
static void stateReady();
static void stateBusy(DvdCommand* command);
static void cbForStateBusy(u32 interruptType);
static void cbForCancelSync(s32 result, DvdCommand* command);

// 0x80021CF4
// Name from the official library, identified by use; not in the PS2 symbols.
void DVDInit() {
    if (DVDInitialized)
        return;
    OSInitAlarm();
    DVDInitialized = 1;
    __DVDFSInit();
    __DVDClearWaitingQueue();
    __DVDInitWA();
    bootInfo = (DvdBootInfo*)0x80000000;
    IDShouldBe = &bootInfo->id;
    __OSSetInterruptHandler(21, __DVDInterruptHandler);
    __OSUnmaskInterrupts(0x400);
    OSInitThreadQueue(&__DVDThreadQueue);
    driveInterface[0] = 0x2A;
    driveInterface[1] = 0;
    if (bootInfo->magic == 0xE5207C22) {
        OSReport("app booted via JTAG\n");
        OSReport("load fst\n");
        __fstLoad();
    } else if (bootInfo->magic == 0x0D15EA5E) {
        OSReport("app booted from bootrom\n");
    } else {
        FirstTimeInBootrom = 1;
        OSReport("bootrom\n");
    }
}

// 0x80021DF0: reads the file table
// Name from the official library, identified by use; not in the PS2 symbols.
static void stateReadingFST(DvdCommand*) {
    lbl_80320400 = stateReadingFST;
    DVDLowRead(bootInfo->tableAddress, ROUND_UP_32(BOOT_BLOCK->tableLength), BOOT_BLOCK->tablePosition, cbForStateReadingFST);
}

// 0x80021E44
// Name from the official library, identified by use; not in the PS2 symbols.
static void cbForStateReadingFST(u32 interruptType) {
    DvdCommand* finished;
    if (interruptType == 16) {
        executing->state = -1;
        stateTimeout();
        return;
    }
    if (interruptType & 1) {
        NumInternalRetry = 0;
        finished = executing;
        executing = &dummyCommand;
        finished->state = END;
        if (finished->callback)
            finished->callback(0, finished);
        stateReady();
    } else {
        stateGettingError();
    }
}

// 0x80021EC4: the running command failed
// Name from the official library, identified by use; not in the PS2 symbols.
static void cbForStateError(u32 interruptType) {
    DvdCommand* finished;
    if (interruptType == 16) {
        executing->state = -1;
        stateTimeout();
        return;
    }
    FatalErrorFlag = 1;
    finished = executing;
    executing = &dummyCommand;
    if (finished->callback)
        finished->callback(-1, finished);
    if (Canceling) {
        Canceling = 0;
        if (CancelCallback)
            CancelCallback(0, finished);
    }
    stateReady();
}

// 0x80021F6C: the drive does not answer
// Name from the official library, identified by use; not in the PS2 symbols.
static void stateTimeout() {
    __DVDStoreErrorCode(0x1234568);
    DVDReset();
    cbForStateError(0);
}

// 0x80022008
// Name from the official library, identified by use; not in the PS2 symbols.
static void stateGettingError() { DVDLowRequestError(cbForStateGettingError); }

// 0x80022030: 0 expected, 1 fatal, 2 retry later, 3 retry now
// Name from the official library, identified by use; not in the PS2 symbols.
static u32 CategorizeError(u32 error) {
    if (error == 0x20400) {
        LastError = error;
        return 1;
    }
    error &= 0x00FFFFFF;
    if (error == 0x62800 || error == 0x23A00 || error == 0xB5A01)
        return 0;
    ++NumInternalRetry;
    if (NumInternalRetry == 2) {
        if (error == LastError) {
            LastError = error;
            return 1;
        } else {
            LastError = error;
            return 2;
        }
    } else {
        LastError = error;
        if (error == 0x31100 || executing->command == READ_ID)
            return 2;
        else
            return 3;
    }
}

static inline int checkCancel(u32 resume) {
    DvdCommand* finished;
    if (Canceling) {
        ResumeFromHere = resume;
        Canceling = 0;
        finished = executing;
        executing = &dummyCommand;
        finished->state = CANCELED;
        if (finished->callback)
            finished->callback(-3, finished);
        if (CancelCallback)
            CancelCallback(0, finished);
        stateReady();
        return 1;
    } else {
        return 0;
    }
}

// 0x800220E4: the drive gave its error
// Name from the official library, identified by use; not in the PS2 symbols.
static void cbForStateGettingError(u32 interruptType) {
    u32 error;
    u32 status;
    u32 category;
    u32 resume;
    if (interruptType == 16) {
        executing->state = -1;
        stateTimeout();
        return;
    }
    if (interruptType & 2) {
        executing->state = -1;
        __DVDStoreErrorCode(0x1234567);
        DVDLowStopMotor(cbForStateError);
        return;
    }
    error = driveInterface[8];
    status = error & 0xFF000000;
    category = CategorizeError(error);
    if (category == 1) {
        executing->state = -1;
        __DVDStoreErrorCode(error);
        DVDLowStopMotor(cbForStateError);
        return;
    }
    if (category == 2 || category == 3) {
        resume = 0;
    } else {
        if (status == 0x01000000)
            resume = 4;
        else if (status == 0x02000000)
            resume = 6;
        else if (status == 0x03000000)
            resume = 3;
        else
            resume = 5;
    }
    if (checkCancel(resume))
        return;
    if (category == 2) {
        __DVDStoreErrorCode(error);
        stateGoToRetry();
        return;
    }
    if (category == 3) {
        if ((error & 0x00FFFFFF) == 0x31100)
            DVDLowSeek(executing->offset, cbForUnrecoveredError);
        else
            lbl_80320400(executing);
        return;
    }
    if (status == 0x01000000) {
        executing->state = COVER_OPEN;
        stateMotorStopped();
        return;
    } else if (status == 0x02000000) {
        executing->state = COVER_CLOSED;
        stateCoverClosed();
        return;
    } else if (status == 0x03000000) {
        executing->state = NO_DISK;
        stateMotorStopped();
        return;
    } else {
        executing->state = -1;
        __DVDStoreErrorCode(0x1234567);
        DVDLowStopMotor(cbForStateError);
        return;
    }
}

// 0x80022378
// Name from the official library, identified by use; not in the PS2 symbols.
static void cbForUnrecoveredError(u32 interruptType) {
    if (interruptType == 16) {
        executing->state = -1;
        stateTimeout();
        return;
    }
    if (interruptType & 1) {
        stateGoToRetry();
        return;
    }
    DVDLowRequestError(cbForUnrecoveredErrorRetry);
}

// 0x800223E0
// Name from the official library, identified by use; not in the PS2 symbols.
static void cbForUnrecoveredErrorRetry(u32 interruptType) {
    if (interruptType == 16) {
        executing->state = -1;
        stateTimeout();
        return;
    }
    executing->state = -1;
    if (interruptType & 2) {
        __DVDStoreErrorCode(0x1234567);
        DVDLowStopMotor(cbForStateError);
        return;
    }
    __DVDStoreErrorCode(driveInterface[8]);
    DVDLowStopMotor(cbForStateError);
}

// 0x80022478
// Name from the official library, identified by use; not in the PS2 symbols.
static void stateGoToRetry() { DVDLowStopMotor(cbForStateGoToRetry); }

// 0x800224A0
// Name from the official library, identified by use; not in the PS2 symbols.
static void cbForStateGoToRetry(u32 interruptType) {
    if (interruptType == 16) {
        executing->state = -1;
        stateTimeout();
        return;
    }
    if (interruptType & 2) {
        executing->state = -1;
        __DVDStoreErrorCode(0x1234567);
        DVDLowStopMotor(cbForStateError);
        return;
    }
    NumInternalRetry = 0;
    if (CurrCommand == BOOT_READ || CurrCommand == READ_ID || CurrCommand == SET_AUDIO_BUFFER || CurrCommand == BOOT_CHANGE_DISK)
        ResetRequired = 1;
    if (!checkCancel(2)) {
        executing->state = RETRY;
        stateMotorStopped();
    }
}

// 0x800225F8: compares the disc with the one the game wants
// Name from the official library, identified by use; not in the PS2 symbols.
static void stateCheckID() {
    switch (CurrCommand) {
    case CHANGE_DISK:
        if (memcmp(discBuffer, executing->id, 28)) {
            DVDLowStopMotor(cbForStateCheckID1);
        } else {
            memcpy(IDShouldBe, discBuffer, sizeof(DvdDiskId));
            executing->state = BUSY;
            DCInvalidateRange(discBuffer, 32);
            lbl_80320400 = stateCheckID2;
            stateCheckID2(executing);
        }
        break;
    default:
        if (memcmp(discBuffer, IDShouldBe, sizeof(DvdDiskId))) {
            DVDLowStopMotor(cbForStateCheckID1);
        } else {
            lbl_80320400 = stateCheckID3;
            stateCheckID3(executing);
        }
        break;
    }
}

// 0x800226DC
// Name from the official library, identified by use; not in the PS2 symbols.
static void stateCheckID3(DvdCommand*) { DVDLowAudioBufferConfig(IDShouldBe->streaming, 10, cbForStateCheckID3); }

// 0x80022710: reads boot block 2
// Name from the official library, identified by use; not in the PS2 symbols.
static void stateCheckID2(DvdCommand*) { DVDLowRead(discBuffer, 32, 0x420, cbForStateCheckID2); }

// 0x80022748
// Name from the official library, identified by use; not in the PS2 symbols.
static void cbForStateCheckID1(u32 interruptType) {
    if (interruptType == 16) {
        executing->state = -1;
        stateTimeout();
        return;
    }
    if (interruptType & 2) {
        executing->state = -1;
        __DVDStoreErrorCode(0x1234567);
        DVDLowStopMotor(cbForStateError);
        return;
    }
    NumInternalRetry = 0;
    if (!checkCancel(1)) {
        executing->state = WRONG_DISK;
        stateMotorStopped();
    }
}

// 0x8002285C
// Name from the official library, identified by use; not in the PS2 symbols.
static void cbForStateCheckID2(u32 interruptType) {
    if (interruptType == 16) {
        executing->state = -1;
        stateTimeout();
        return;
    }
    if (interruptType & 1) {
        NumInternalRetry = 0;
        stateReadingFST(executing);
    } else {
        stateGettingError();
    }
}

// 0x80022900
// Name from the official library, identified by use; not in the PS2 symbols.
static void cbForStateCheckID3(u32 interruptType) {
    if (interruptType == 16) {
        executing->state = -1;
        stateTimeout();
        return;
    }
    if (interruptType & 1) {
        NumInternalRetry = 0;
        if (!checkCancel(0)) {
            executing->state = BUSY;
            stateBusy(executing);
        }
    } else {
        stateGettingError();
    }
}

// 0x800229FC: the drive had time to start after a reset
// Name from the official library, identified by use; not in the PS2 symbols.
static void AlarmHandler_800229FC(SystemAlarm*, Context*) {
    DVDReset();
    DCInvalidateRange(discBuffer, 32);
    lbl_80320400 = stateCoverClosed_CMD;
    stateCoverClosed_CMD(executing);
}

// 0x80022A40: the cover closed
// Name from the official library, identified by use; not in the PS2 symbols.
static void stateCoverClosed() {
    DvdCommand* finished;
    switch (CurrCommand) {
    case READ_ID:
    case BOOT_READ:
    case SET_AUDIO_BUFFER:
    case BOOT_CHANGE_DISK:
        __DVDClearWaitingQueue();
        finished = executing;
        executing = &dummyCommand;
        if (finished->callback)
            finished->callback(-4, finished);
        stateReady();
        break;
    default:
        DVDReset();
        OSCreateAlarm(&resetAlarm);
        OSSetAlarm(&resetAlarm, MILLISECONDS(1150), AlarmHandler_800229FC);
        break;
    }
}

// 0x80022B0C
// Name from the official library, identified by use; not in the PS2 symbols.
static void stateCoverClosed_CMD(DvdCommand*) { DVDLowReadDiskID((DvdDiskId*)discBuffer, cbForStateCoverClosed); }

// 0x80022B3C
// Name from the official library, identified by use; not in the PS2 symbols.
static void cbForStateCoverClosed(u32 interruptType) {
    if (interruptType == 16) {
        executing->state = -1;
        stateTimeout();
        return;
    }
    if (interruptType & 1) {
        NumInternalRetry = 0;
        stateCheckID();
    } else {
        stateGettingError();
    }
}

// 0x80022BAC
// Name from the official library, identified by use; not in the PS2 symbols.
static void stateMotorStopped() { DVDLowWaitCoverClose(cbForStateMotorStopped); }

// 0x80022BD4
// Name from the official library, identified by use; not in the PS2 symbols.
static void cbForStateMotorStopped(u32) {
    driveInterface[1] = 0;
    executing->state = COVER_CLOSED;
    stateCoverClosed();
}

// 0x80022CB8: starts the next command
// Name from the official library, identified by use; not in the PS2 symbols.
static void stateReady() {
    DvdCommand* finished;
    if (!__DVDCheckWaitingQueue()) {
        executing = 0;
        return;
    }
    if (PauseFlag) {
        PausingFlag = 1;
        executing = 0;
        return;
    }
    executing = __DVDPopWaitingQueue();
    if (FatalErrorFlag) {
        executing->state = FATAL;
        finished = executing;
        executing = &dummyCommand;
        if (finished->callback)
            finished->callback(-1, finished);
        stateReady();
        return;
    }
    CurrCommand = executing->command;
    if (ResumeFromHere) {
        switch (ResumeFromHere) {
        case 1:
            executing->state = WRONG_DISK;
            stateMotorStopped();
            break;
        case 2:
            executing->state = RETRY;
            stateMotorStopped();
            break;
        case 3:
            executing->state = NO_DISK;
            stateMotorStopped();
            break;
        case 7:
            executing->state = MOTOR_STOPPED;
            stateMotorStopped();
            break;
        case 4:
            executing->state = COVER_OPEN;
            stateMotorStopped();
            break;
        case 6:
            executing->state = COVER_CLOSED;
            stateCoverClosed();
            break;
        case 5:
            executing->state = -1;
            __DVDStoreErrorCode(CancelLastError);
            DVDLowStopMotor(cbForStateError);
            break;
        }
        ResumeFromHere = 0;
    } else {
        executing->state = BUSY;
        stateBusy(executing);
    }
}

#define CLEAR_COVER_INTERRUPT() (driveInterface[1] = driveInterface[1])

// 0x80022F00: sends a command to the drive
// Name from the official library, identified by use; not in the PS2 symbols.
static void stateBusy(DvdCommand* command) {
    lbl_80320400 = stateBusy;
    switch (command->command) {
    case READ_ID:
        CLEAR_COVER_INTERRUPT();
        command->partLength = sizeof(DvdDiskId);
        DVDLowReadDiskID((DvdDiskId*)command->address, cbForStateBusy);
        break;
    case READ:
    case BOOT_READ:
        CLEAR_COVER_INTERRUPT();
        command->partLength = (command->length - command->transferred > 0x80000) ? 0x80000 : command->length - command->transferred;
        DVDLowRead((u8*)command->address + command->transferred, command->partLength, command->offset + command->transferred,
                    cbForStateBusy);
        break;
    case SEEK:
        CLEAR_COVER_INTERRUPT();
        DVDLowSeek(command->offset, cbForStateBusy);
        break;
    case CHANGE_DISK:
        DVDLowStopMotor(cbForStateBusy);
        break;
    case BOOT_CHANGE_DISK:
        DVDLowStopMotor(cbForStateBusy);
        break;
    case START_STREAM:
        CLEAR_COVER_INTERRUPT();
        if (AutoFinishing) {
            executing->partLength = 0;
            DVDLowRequestAudioStatus(0, cbForStateBusy);
        } else {
            executing->partLength = 1;
            DVDLowAudioStream(0, command->length, command->offset, cbForStateBusy);
        }
        break;
    case CANCEL_STREAM:
        CLEAR_COVER_INTERRUPT();
        DVDLowAudioStream(0x10000, 0, 0, cbForStateBusy);
        break;
    case STOP_STREAM_AT_END:
        CLEAR_COVER_INTERRUPT();
        AutoFinishing = 1;
        DVDLowAudioStream(0, 0, 0, cbForStateBusy);
        break;
    case GET_STREAM_ERROR:
        CLEAR_COVER_INTERRUPT();
        DVDLowRequestAudioStatus(0, cbForStateBusy);
        break;
    case GET_PLAY_ADDRESS:
        CLEAR_COVER_INTERRUPT();
        DVDLowRequestAudioStatus(0x10000, cbForStateBusy);
        break;
    case GET_START_ADDRESS:
        CLEAR_COVER_INTERRUPT();
        DVDLowRequestAudioStatus(0x20000, cbForStateBusy);
        break;
    case GET_STREAM_LENGTH:
        CLEAR_COVER_INTERRUPT();
        DVDLowRequestAudioStatus(0x30000, cbForStateBusy);
        break;
    case SET_AUDIO_BUFFER:
        CLEAR_COVER_INTERRUPT();
        DVDLowAudioBufferConfig((int)command->offset, command->length, cbForStateBusy);
        break;
    case INQUIRY:
        CLEAR_COVER_INTERRUPT();
        command->partLength = 32;
        DVDLowInquiry(command->address, cbForStateBusy);
        break;
    }
}

// 0x800231C0: the drive ended a command
#define IS_TRANSFER() (CurrCommand == READ || CurrCommand == BOOT_READ || CurrCommand == READ_ID || CurrCommand == INQUIRY)
// Name from the official library, identified by use; not in the PS2 symbols.
static void cbForStateBusy(u32 interruptType) {
    DvdCommand* finished;
    s32 result;
    if (interruptType == 16) {
        executing->state = -1;
        stateTimeout();
        return;
    }
    if (CurrCommand == CHANGE_DISK || CurrCommand == BOOT_CHANGE_DISK) {
        if (interruptType & 2) {
            executing->state = -1;
            __DVDStoreErrorCode(0x1234567);
            DVDLowStopMotor(cbForStateError);
            return;
        }
        NumInternalRetry = 0;
        if (CurrCommand == BOOT_CHANGE_DISK)
            ResetRequired = 1;
        if (checkCancel(7))
            return;
        executing->state = MOTOR_STOPPED;
        stateMotorStopped();
        return;
    }
    if (IS_TRANSFER())
        executing->transferred += executing->partLength - driveInterface[6];
    if (interruptType & 8) {
        Canceling = 0;
        finished = executing;
        executing = &dummyCommand;
        finished->state = CANCELED;
        if (finished->callback)
            finished->callback(-3, finished);
        if (CancelCallback)
            CancelCallback(0, finished);
        stateReady();
        return;
    }
    if (interruptType & 1) {
        NumInternalRetry = 0;
        if (checkCancel(0))
            return;
        if (IS_TRANSFER()) {
            if (executing->transferred != executing->length) {
                stateBusy(executing);
                return;
            }
            finished = executing;
            executing = &dummyCommand;
            finished->state = END;
            if (finished->callback)
                finished->callback((s32)finished->transferred, finished);
            stateReady();
        } else if (CurrCommand == GET_STREAM_ERROR || CurrCommand == GET_PLAY_ADDRESS || CurrCommand == GET_START_ADDRESS || CurrCommand == GET_STREAM_LENGTH) {
            if (CurrCommand == GET_START_ADDRESS || CurrCommand == GET_PLAY_ADDRESS)
                result = (s32)(driveInterface[8] << 2);
            else
                result = (s32)driveInterface[8];
            finished = executing;
            executing = &dummyCommand;
            finished->state = END;
            if (finished->callback)
                finished->callback(result, finished);
            stateReady();
        } else if (CurrCommand == START_STREAM) {
            if (executing->partLength == 0) {
                if (driveInterface[8] & 1) {
                    finished = executing;
                    executing = &dummyCommand;
                    finished->state = IGNORED;
                    if (finished->callback)
                        finished->callback(-2, finished);
                    stateReady();
                } else {
                    AutoFinishing = 0;
                    executing->partLength = 1;
                    DVDLowAudioStream(0, executing->length, executing->offset, cbForStateBusy);
                }
            } else {
                finished = executing;
                executing = &dummyCommand;
                finished->state = END;
                if (finished->callback)
                    finished->callback(0, finished);
                stateReady();
            }
        } else {
            finished = executing;
            executing = &dummyCommand;
            finished->state = END;
            if (finished->callback)
                finished->callback(0, finished);
            stateReady();
        }
    } else {
        if (CurrCommand == INQUIRY) {
            executing->state = -1;
            __DVDStoreErrorCode(0x1234567);
            DVDLowStopMotor(cbForStateError);
            return;
        }
        if (IS_TRANSFER() && executing->transferred == executing->length) {
            if (checkCancel(0))
                return;
            finished = executing;
            executing = &dummyCommand;
            finished->state = END;
            if (finished->callback)
                finished->callback((s32)finished->transferred, finished);
            stateReady();
            return;
        }
        stateGettingError();
    }
}

static inline int issueCommand(s32 priority, DvdCommand* command) {
    int enabled;
    int result;
    if (autoInvalidation
        && (command->command == READ || command->command == BOOT_READ || command->command == READ_ID || command->command == INQUIRY))
        DCInvalidateRange(command->address, command->length);
    enabled = OSDisableInterrupts();
    command->state = WAITING;
    result = __DVDPushWaitingQueue(priority, command);
    if (executing == 0 && PauseFlag == 0)
        stateReady();
    OSRestoreInterrupts(enabled);
    return result;
}

// 0x80023794
// Name from the official library, identified by use; not in the PS2 symbols.
int DVDReadAbsAsyncPrio(DvdCommand* command, void* address, s32 length, s32 offset, DvdCommandCallback callback, s32 priority) {
    int idle;
    command->command = READ;
    command->address = address;
    command->length = (u32)length;
    command->offset = (u32)offset;
    command->transferred = 0;
    command->callback = callback;
    idle = issueCommand(priority, command);
    return idle;
}

// 0x80023870
// Name from the official library, identified by use; not in the PS2 symbols.
int DVDReadAbsAsyncForBS(DvdCommand* command, void* address, s32 length, s32 offset, DvdCommandCallback callback) {
    int idle;
    command->command = BOOT_READ;
    command->address = address;
    command->length = (u32)length;
    command->offset = (u32)offset;
    command->transferred = 0;
    command->callback = callback;
    idle = issueCommand(2, command);
    return idle;
}

// 0x80023940
// Name from the official library, identified by use; not in the PS2 symbols.
int DVDReadDiskID(DvdCommand* command, DvdDiskId* id, DvdCommandCallback callback) {
    int idle;
    command->command = READ_ID;
    command->address = id;
    command->length = sizeof(DvdDiskId);
    command->offset = 0;
    command->transferred = 0;
    command->callback = callback;
    idle = issueCommand(2, command);
    return idle;
}

// 0x80023A14
// Name from the official library, identified by use; not in the PS2 symbols.
int DVDInquiryAsync(DvdCommand* command, void* information, DvdCommandCallback callback) {
    int idle;
    command->command = INQUIRY;
    command->address = information;
    command->length = 32;
    command->transferred = 0;
    command->callback = callback;
    idle = issueCommand(2, command);
    return idle;
}

// 0x80023AE4
// Name from the official library, identified by use; not in the PS2 symbols.
void DVDReset() {
    DVDLowReset();
    driveInterface[0] = 0x2A;
    CLEAR_COVER_INTERRUPT();
    ResetRequired = 0;
    ResumeFromHere = 0;
}

static inline s32 commandStatus(DvdCommand* command) {
    int enabled;
    s32 result;
    enabled = OSDisableInterrupts();
    if (command->state == COVER_CLOSED)
        result = BUSY;
    else
        result = command->state;
    OSRestoreInterrupts(enabled);
    return result;
}

// 0x80023B28
// Name from the official library, identified by use; not in the PS2 symbols.
s32 DVDGetDriveStatus() {
    int enabled;
    s32 result;
    enabled = OSDisableInterrupts();
    if (FatalErrorFlag) {
        result = FATAL;
    } else if (PausingFlag) {
        result = PAUSING;
    } else {
        if (executing == 0)
            result = END;
        else if (executing == &dummyCommand)
            result = END;
        else
            result = commandStatus(executing);
    }
    OSRestoreInterrupts(enabled);
    return result;
}

// 0x80023BD4
// Name from the official library, identified by use; not in the PS2 symbols.
int DVDSetAutoInvalidation(int enable) {
    int previous;
    previous = autoInvalidation;
    autoInvalidation = enable;
    return previous;
}

// 0x80023BE4
// Name from the official library, identified by use; not in the PS2 symbols.
int DVDCancelAsync(DvdCommand* command, DvdCommandCallback callback) {
    int enabled;
    DvdCallback previous;
    enabled = OSDisableInterrupts();
    switch (command->state) {
    case FATAL:
    case END:
    case CANCELED:
        if (callback)
            callback(0, command);
        break;
    case BUSY:
        if (Canceling) {
            OSRestoreInterrupts(enabled);
            return 0;
        }
        Canceling = 1;
        CancelCallback = callback;
        if (command->command == BOOT_READ || command->command == READ)
            DVDLowBreak();
        break;
    case WAITING:
        __DVDDequeueWaitingQueue(command);
        command->state = CANCELED;
        if (command->callback)
            command->callback(-3, command);
        if (callback)
            callback(0, command);
        break;
    case COVER_CLOSED:
        switch (command->command) {
        case READ_ID:
        case BOOT_READ:
        case SET_AUDIO_BUFFER:
        case BOOT_CHANGE_DISK:
            if (callback)
                callback(0, command);
            break;
        default:
            if (Canceling) {
                OSRestoreInterrupts(enabled);
                return 0;
            }
            Canceling = 1;
            CancelCallback = callback;
            break;
        }
        break;
    case NO_DISK:
    case COVER_OPEN:
    case WRONG_DISK:
    case MOTOR_STOPPED:
    case RETRY:
        previous = DVDLowClearCallback();
        if (previous != cbForStateMotorStopped) {
            OSRestoreInterrupts(enabled);
            return 0;
        }
        if (command->state == NO_DISK)
            ResumeFromHere = 3;
        if (command->state == COVER_OPEN)
            ResumeFromHere = 4;
        if (command->state == WRONG_DISK)
            ResumeFromHere = 1;
        if (command->state == RETRY)
            ResumeFromHere = 2;
        if (command->state == MOTOR_STOPPED)
            ResumeFromHere = 7;
        command->state = CANCELED;
        if (command->callback)
            command->callback(-3, command);
        if (callback)
            callback(0, command);
        stateReady();
        break;
    }
    OSRestoreInterrupts(enabled);
    return 1;
}

// 0x80023E54: cancels a command and waits
// Name from the official library, identified by use; not in the PS2 symbols.
s32 DVDCancel(DvdCommand* command) {
    volatile DvdCommand* waiting; // the interrupt handler changes it during the wait
    s32 state;
    u32 code;
    int enabled;
    if (DVDCancelAsync(command, cbForCancelSync) == 0)
        return -1;
    waiting = command;
    enabled = OSDisableInterrupts();
    for (;;) {
        state = waiting->state;
        if (state == END || state == FATAL || state == CANCELED)
            break;
        if (state == COVER_CLOSED) {
            code = waiting->command;
            if (code == BOOT_READ || code == READ_ID || code == SET_AUDIO_BUFFER || code == BOOT_CHANGE_DISK)
                break;
        }
        OSSleepThread(&__DVDThreadQueue);
    }
    OSRestoreInterrupts(enabled);
    return 0;
}

// 0x80023F00
// Name from the official library, identified by use; not in the PS2 symbols.
static void cbForCancelSync(s32, DvdCommand*) { OSWakeupThread(&__DVDThreadQueue); }

// 0x80023F24
// Name from the official library, identified by use; not in the PS2 symbols.
DvdDiskId* DVDGetCurrentDiskID() { return (DvdDiskId*)0x80000000; }

// 0x80023F2C: tells if the right disc is in the drive
// Name from the official library, identified by use; not in the PS2 symbols.
int DVDCheckDisk() {
    int enabled;
    int present;
    s32 state;
    u32 cover;
    enabled = OSDisableInterrupts();
    if (FatalErrorFlag) {
        state = FATAL;
    } else if (PausingFlag) {
        state = PAUSING;
    } else {
        if (executing == 0)
            state = END;
        else if (executing == &dummyCommand)
            state = END;
        else
            state = executing->state;
    }
    switch (state) {
    case BUSY:
    case IGNORED:
    case CANCELED:
    case WAITING:
        present = 1;
        break;
    case FATAL:
    case RETRY:
    case MOTOR_STOPPED:
    case COVER_OPEN:
    case NO_DISK:
    case COVER_CLOSED:
    case WRONG_DISK:
        present = 0;
        break;
    case END:
    case PAUSING:
        cover = driveInterface[1];
        if (((cover >> 2) & 1) || (cover & 1))
            present = 0;
        else
            present = 1;
        break;
    }
    OSRestoreInterrupts(enabled);
    return present;
}

static inline void pauseDrive() {
    int enabled;
    enabled = OSDisableInterrupts();
    PauseFlag = 1;
    if (executing == 0)
        PausingFlag = 1;
    OSRestoreInterrupts(enabled);
}

static inline void resumeDrive() {
    int enabled;
    enabled = OSDisableInterrupts();
    PauseFlag = 0;
    if (PausingFlag) {
        PausingFlag = 0;
        stateReady();
    }
    OSRestoreInterrupts(enabled);
}

static inline int cancelAll(DvdCommandCallback callback) {
    int enabled;
    DvdCommand* command;
    int result;
    enabled = OSDisableInterrupts();
    pauseDrive();
    while ((command = __DVDPopWaitingQueue()) != 0)
        DVDCancelAsync(command, 0);
    if (executing) {
        result = DVDCancelAsync(executing, callback);
    } else {
        result = 1;
        if (callback)
            callback(0, 0);
    }
    resumeDrive();
    OSRestoreInterrupts(enabled);
    return result;
}

// 0x80024010: gets ready for a console reset
// Name from the official library, identified by use; not in the PS2 symbols.
void __DVDPrepareResetAsync(DvdCommandCallback callback) {
    int enabled;
    enabled = OSDisableInterrupts();
    __DVDClearWaitingQueue();
    if (Canceling) {
        CancelCallback = callback;
    } else {
        if (executing)
            executing->callback = 0;
        cancelAll(callback);
    }
    OSRestoreInterrupts(enabled);
}
}
