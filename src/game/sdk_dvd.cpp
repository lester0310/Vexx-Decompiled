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
extern ThreadQueue lbl_803203A8;
extern DvdCommand* lbl_803203B0;        // the running command
extern DvdDiskId* lbl_803203B8;         // the disc the game expects
extern DvdBootInfo* lbl_803203BC;
extern volatile int lbl_803203C0;       // pause was asked for
extern volatile int lbl_803203C4;       // paused
extern volatile int lbl_803203C8;       // the stream stops at its end
extern volatile int lbl_803203CC;       // a fatal error occurred
extern volatile u32 lbl_803203D0;       // code of the running command
extern volatile u32 lbl_803203D4;       // a cancel was asked for
extern DvdCommandCallback lbl_803203D8; // for the cancel
extern volatile u32 lbl_803203DC;       // where to resume after a cancel
extern volatile u32 lbl_803203E0;       // error at the time of the cancel
extern volatile u32 lbl_803203E4;       // last error
extern volatile s32 lbl_803203E8;       // retries
extern volatile int lbl_803203EC;       // a reset is needed
extern volatile int lbl_803203F8;       // started by the boot ROM
extern int lbl_803203FC;                // the library is set up
extern DvdState lbl_80320400;           // last state
int lbl_8031FE80 = 1;                   // invalidate the cache before a read

static u8 discBuffer[128] __attribute__((aligned(32))); // disc id, then boot block 2
#define BOOT_BLOCK ((DvdBootBlock*)discBuffer)
static DvdCommand dummyCommand;
static SystemAlarm resetAlarm;

static void fn_80021DF0(DvdCommand* command);
static void fn_80021E44(u32 interruptType);
static void fn_80021EC4(u32 interruptType);
static void fn_80021F6C();
static void fn_80022008();
static void fn_800220E4(u32 interruptType);
static void fn_80022378(u32 interruptType);
static void fn_800223E0(u32 interruptType);
static void fn_80022478();
static void fn_800224A0(u32 interruptType);
static void fn_800225F8();
static void fn_800226DC(DvdCommand* command);
static void fn_80022710(DvdCommand* command);
static void fn_80022748(u32 interruptType);
static void fn_8002285C(u32 interruptType);
static void fn_80022900(u32 interruptType);
static void fn_80022A40();
static void fn_80022B0C(DvdCommand* command);
static void fn_80022B3C(u32 interruptType);
static void fn_80022BAC();
static void fn_80022BD4(u32 interruptType);
static void fn_80022CB8();
static void fn_80022F00(DvdCommand* command);
static void fn_800231C0(u32 interruptType);
static void fn_80023F00(s32 result, DvdCommand* command);

// 0x80021CF4
void fn_80021CF4() {
    if (lbl_803203FC)
        return;
    fn_80030B60();
    lbl_803203FC = 1;
    fn_800215C8();
    fn_8002412C();
    fn_800246FC();
    lbl_803203BC = (DvdBootInfo*)0x80000000;
    lbl_803203B8 = &lbl_803203BC->id;
    fn_80032A60(21, fn_8002473C);
    fn_80032E64(0x400);
    fn_80034838(&lbl_803203A8);
    driveInterface[0] = 0x2A;
    driveInterface[1] = 0;
    if (lbl_803203BC->magic == 0xE5207C22) {
        fn_800325F4("app booted via JTAG\n");
        fn_800325F4("load fst\n");
        fn_80024594();
    } else if (lbl_803203BC->magic == 0x0D15EA5E) {
        fn_800325F4("app booted from bootrom\n");
    } else {
        lbl_803203F8 = 1;
        fn_800325F4("bootrom\n");
    }
}

// 0x80021DF0: reads the file table
static void fn_80021DF0(DvdCommand*) {
    lbl_80320400 = fn_80021DF0;
    fn_80024CB4(lbl_803203BC->tableAddress, ROUND_UP_32(BOOT_BLOCK->tableLength), BOOT_BLOCK->tablePosition, fn_80021E44);
}

// 0x80021E44
static void fn_80021E44(u32 interruptType) {
    DvdCommand* finished;
    if (interruptType == 16) {
        lbl_803203B0->state = -1;
        fn_80021F6C();
        return;
    }
    if (interruptType & 1) {
        lbl_803203E8 = 0;
        finished = lbl_803203B0;
        lbl_803203B0 = &dummyCommand;
        finished->state = END;
        if (finished->callback)
            finished->callback(0, finished);
        fn_80022CB8();
    } else {
        fn_80022008();
    }
}

// 0x80021EC4: the running command failed
static void fn_80021EC4(u32 interruptType) {
    DvdCommand* finished;
    if (interruptType == 16) {
        lbl_803203B0->state = -1;
        fn_80021F6C();
        return;
    }
    lbl_803203CC = 1;
    finished = lbl_803203B0;
    lbl_803203B0 = &dummyCommand;
    if (finished->callback)
        finished->callback(-1, finished);
    if (lbl_803203D4) {
        lbl_803203D4 = 0;
        if (lbl_803203D8)
            lbl_803203D8(0, finished);
    }
    fn_80022CB8();
}

// 0x80021F6C: the drive does not answer
static void fn_80021F6C() {
    fn_80024440(0x1234568);
    fn_80023AE4();
    fn_80021EC4(0);
}

// 0x80022008
static void fn_80022008() { fn_8002513C(fn_800220E4); }

// 0x80022030: 0 expected, 1 fatal, 2 retry later, 3 retry now
static u32 fn_80022030(u32 error) {
    if (error == 0x20400) {
        lbl_803203E4 = error;
        return 1;
    }
    error &= 0x00FFFFFF;
    if (error == 0x62800 || error == 0x23A00 || error == 0xB5A01)
        return 0;
    ++lbl_803203E8;
    if (lbl_803203E8 == 2) {
        if (error == lbl_803203E4) {
            lbl_803203E4 = error;
            return 1;
        } else {
            lbl_803203E4 = error;
            return 2;
        }
    } else {
        lbl_803203E4 = error;
        if (error == 0x31100 || lbl_803203B0->command == READ_ID)
            return 2;
        else
            return 3;
    }
}

static inline int checkCancel(u32 resume) {
    DvdCommand* finished;
    if (lbl_803203D4) {
        lbl_803203DC = resume;
        lbl_803203D4 = 0;
        finished = lbl_803203B0;
        lbl_803203B0 = &dummyCommand;
        finished->state = CANCELED;
        if (finished->callback)
            finished->callback(-3, finished);
        if (lbl_803203D8)
            lbl_803203D8(0, finished);
        fn_80022CB8();
        return 1;
    } else {
        return 0;
    }
}

// 0x800220E4: the drive gave its error
static void fn_800220E4(u32 interruptType) {
    u32 error;
    u32 status;
    u32 category;
    u32 resume;
    if (interruptType == 16) {
        lbl_803203B0->state = -1;
        fn_80021F6C();
        return;
    }
    if (interruptType & 2) {
        lbl_803203B0->state = -1;
        fn_80024440(0x1234567);
        fn_800250B0(fn_80021EC4);
        return;
    }
    error = driveInterface[8];
    status = error & 0xFF000000;
    category = fn_80022030(error);
    if (category == 1) {
        lbl_803203B0->state = -1;
        fn_80024440(error);
        fn_800250B0(fn_80021EC4);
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
        fn_80024440(error);
        fn_80022478();
        return;
    }
    if (category == 3) {
        if ((error & 0x00FFFFFF) == 0x31100)
            fn_80024F4C(lbl_803203B0->offset, fn_80022378);
        else
            lbl_80320400(lbl_803203B0);
        return;
    }
    if (status == 0x01000000) {
        lbl_803203B0->state = COVER_OPEN;
        fn_80022BAC();
        return;
    } else if (status == 0x02000000) {
        lbl_803203B0->state = COVER_CLOSED;
        fn_80022A40();
        return;
    } else if (status == 0x03000000) {
        lbl_803203B0->state = NO_DISK;
        fn_80022BAC();
        return;
    } else {
        lbl_803203B0->state = -1;
        fn_80024440(0x1234567);
        fn_800250B0(fn_80021EC4);
        return;
    }
}

// 0x80022378
static void fn_80022378(u32 interruptType) {
    if (interruptType == 16) {
        lbl_803203B0->state = -1;
        fn_80021F6C();
        return;
    }
    if (interruptType & 1) {
        fn_80022478();
        return;
    }
    fn_8002513C(fn_800223E0);
}

// 0x800223E0
static void fn_800223E0(u32 interruptType) {
    if (interruptType == 16) {
        lbl_803203B0->state = -1;
        fn_80021F6C();
        return;
    }
    lbl_803203B0->state = -1;
    if (interruptType & 2) {
        fn_80024440(0x1234567);
        fn_800250B0(fn_80021EC4);
        return;
    }
    fn_80024440(driveInterface[8]);
    fn_800250B0(fn_80021EC4);
}

// 0x80022478
static void fn_80022478() { fn_800250B0(fn_800224A0); }

// 0x800224A0
static void fn_800224A0(u32 interruptType) {
    if (interruptType == 16) {
        lbl_803203B0->state = -1;
        fn_80021F6C();
        return;
    }
    if (interruptType & 2) {
        lbl_803203B0->state = -1;
        fn_80024440(0x1234567);
        fn_800250B0(fn_80021EC4);
        return;
    }
    lbl_803203E8 = 0;
    if (lbl_803203D0 == BOOT_READ || lbl_803203D0 == READ_ID || lbl_803203D0 == SET_AUDIO_BUFFER || lbl_803203D0 == BOOT_CHANGE_DISK)
        lbl_803203EC = 1;
    if (!checkCancel(2)) {
        lbl_803203B0->state = RETRY;
        fn_80022BAC();
    }
}

// 0x800225F8: compares the disc with the one the game wants
static void fn_800225F8() {
    switch (lbl_803203D0) {
    case CHANGE_DISK:
        if (fn_8003C1C8(discBuffer, lbl_803203B0->id, 28)) {
            fn_800250B0(fn_80022748);
        } else {
            fn_8003C258(lbl_803203B8, discBuffer, sizeof(DvdDiskId));
            lbl_803203B0->state = BUSY;
            fn_800317E4(discBuffer, 32);
            lbl_80320400 = fn_80022710;
            fn_80022710(lbl_803203B0);
        }
        break;
    default:
        if (fn_8003C1C8(discBuffer, lbl_803203B8, sizeof(DvdDiskId))) {
            fn_800250B0(fn_80022748);
        } else {
            lbl_80320400 = fn_800226DC;
            fn_800226DC(lbl_803203B0);
        }
        break;
    }
}

// 0x800226DC
static void fn_800226DC(DvdCommand*) { fn_80025388(lbl_803203B8->streaming, 10, fn_80022900); }

// 0x80022710: reads boot block 2
static void fn_80022710(DvdCommand*) { fn_80024CB4(discBuffer, 32, 0x420, fn_8002285C); }

// 0x80022748
static void fn_80022748(u32 interruptType) {
    if (interruptType == 16) {
        lbl_803203B0->state = -1;
        fn_80021F6C();
        return;
    }
    if (interruptType & 2) {
        lbl_803203B0->state = -1;
        fn_80024440(0x1234567);
        fn_800250B0(fn_80021EC4);
        return;
    }
    lbl_803203E8 = 0;
    if (!checkCancel(1)) {
        lbl_803203B0->state = WRONG_DISK;
        fn_80022BAC();
    }
}

// 0x8002285C
static void fn_8002285C(u32 interruptType) {
    if (interruptType == 16) {
        lbl_803203B0->state = -1;
        fn_80021F6C();
        return;
    }
    if (interruptType & 1) {
        lbl_803203E8 = 0;
        fn_80021DF0(lbl_803203B0);
    } else {
        fn_80022008();
    }
}

// 0x80022900
static void fn_80022900(u32 interruptType) {
    if (interruptType == 16) {
        lbl_803203B0->state = -1;
        fn_80021F6C();
        return;
    }
    if (interruptType & 1) {
        lbl_803203E8 = 0;
        if (!checkCancel(0)) {
            lbl_803203B0->state = BUSY;
            fn_80022F00(lbl_803203B0);
        }
    } else {
        fn_80022008();
    }
}

// 0x800229FC: the drive had time to start after a reset
static void fn_800229FC(SystemAlarm*, Context*) {
    fn_80023AE4();
    fn_800317E4(discBuffer, 32);
    lbl_80320400 = fn_80022B0C;
    fn_80022B0C(lbl_803203B0);
}

// 0x80022A40: the cover closed
static void fn_80022A40() {
    DvdCommand* finished;
    switch (lbl_803203D0) {
    case READ_ID:
    case BOOT_READ:
    case SET_AUDIO_BUFFER:
    case BOOT_CHANGE_DISK:
        fn_8002412C();
        finished = lbl_803203B0;
        lbl_803203B0 = &dummyCommand;
        if (finished->callback)
            finished->callback(-4, finished);
        fn_80022CB8();
        break;
    default:
        fn_80023AE4();
        fn_80030BAC(&resetAlarm);
        fn_80030E08(&resetAlarm, MILLISECONDS(1150), fn_800229FC);
        break;
    }
}

// 0x80022B0C
static void fn_80022B0C(DvdCommand*) { fn_8002500C((DvdDiskId*)discBuffer, fn_80022B3C); }

// 0x80022B3C
static void fn_80022B3C(u32 interruptType) {
    if (interruptType == 16) {
        lbl_803203B0->state = -1;
        fn_80021F6C();
        return;
    }
    if (interruptType & 1) {
        lbl_803203E8 = 0;
        fn_800225F8();
    } else {
        fn_80022008();
    }
}

// 0x80022BAC
static void fn_80022BAC() { fn_80024FE0(fn_80022BD4); }

// 0x80022BD4
static void fn_80022BD4(u32) {
    driveInterface[1] = 0;
    lbl_803203B0->state = COVER_CLOSED;
    fn_80022A40();
}

// 0x80022CB8: starts the next command
static void fn_80022CB8() {
    DvdCommand* finished;
    if (!fn_8002426C()) {
        lbl_803203B0 = 0;
        return;
    }
    if (lbl_803203C0) {
        lbl_803203C4 = 1;
        lbl_803203B0 = 0;
        return;
    }
    lbl_803203B0 = fn_800241CC();
    if (lbl_803203CC) {
        lbl_803203B0->state = FATAL;
        finished = lbl_803203B0;
        lbl_803203B0 = &dummyCommand;
        if (finished->callback)
            finished->callback(-1, finished);
        fn_80022CB8();
        return;
    }
    lbl_803203D0 = lbl_803203B0->command;
    if (lbl_803203DC) {
        switch (lbl_803203DC) {
        case 1:
            lbl_803203B0->state = WRONG_DISK;
            fn_80022BAC();
            break;
        case 2:
            lbl_803203B0->state = RETRY;
            fn_80022BAC();
            break;
        case 3:
            lbl_803203B0->state = NO_DISK;
            fn_80022BAC();
            break;
        case 7:
            lbl_803203B0->state = MOTOR_STOPPED;
            fn_80022BAC();
            break;
        case 4:
            lbl_803203B0->state = COVER_OPEN;
            fn_80022BAC();
            break;
        case 6:
            lbl_803203B0->state = COVER_CLOSED;
            fn_80022A40();
            break;
        case 5:
            lbl_803203B0->state = -1;
            fn_80024440(lbl_803203E0);
            fn_800250B0(fn_80021EC4);
            break;
        }
        lbl_803203DC = 0;
    } else {
        lbl_803203B0->state = BUSY;
        fn_80022F00(lbl_803203B0);
    }
}

#define CLEAR_COVER_INTERRUPT() (driveInterface[1] = driveInterface[1])

// 0x80022F00: sends a command to the drive
static void fn_80022F00(DvdCommand* command) {
    lbl_80320400 = fn_80022F00;
    switch (command->command) {
    case READ_ID:
        CLEAR_COVER_INTERRUPT();
        command->partLength = sizeof(DvdDiskId);
        fn_8002500C((DvdDiskId*)command->address, fn_800231C0);
        break;
    case READ:
    case BOOT_READ:
        CLEAR_COVER_INTERRUPT();
        command->partLength = (command->length - command->transferred > 0x80000) ? 0x80000 : command->length - command->transferred;
        fn_80024CB4((u8*)command->address + command->transferred, command->partLength, command->offset + command->transferred,
                    fn_800231C0);
        break;
    case SEEK:
        CLEAR_COVER_INTERRUPT();
        fn_80024F4C(command->offset, fn_800231C0);
        break;
    case CHANGE_DISK:
        fn_800250B0(fn_800231C0);
        break;
    case BOOT_CHANGE_DISK:
        fn_800250B0(fn_800231C0);
        break;
    case START_STREAM:
        CLEAR_COVER_INTERRUPT();
        if (lbl_803203C8) {
            lbl_803203B0->partLength = 0;
            fn_800252FC(0, fn_800231C0);
        } else {
            lbl_803203B0->partLength = 1;
            fn_80025264(0, command->length, command->offset, fn_800231C0);
        }
        break;
    case CANCEL_STREAM:
        CLEAR_COVER_INTERRUPT();
        fn_80025264(0x10000, 0, 0, fn_800231C0);
        break;
    case STOP_STREAM_AT_END:
        CLEAR_COVER_INTERRUPT();
        lbl_803203C8 = 1;
        fn_80025264(0, 0, 0, fn_800231C0);
        break;
    case GET_STREAM_ERROR:
        CLEAR_COVER_INTERRUPT();
        fn_800252FC(0, fn_800231C0);
        break;
    case GET_PLAY_ADDRESS:
        CLEAR_COVER_INTERRUPT();
        fn_800252FC(0x10000, fn_800231C0);
        break;
    case GET_START_ADDRESS:
        CLEAR_COVER_INTERRUPT();
        fn_800252FC(0x20000, fn_800231C0);
        break;
    case GET_STREAM_LENGTH:
        CLEAR_COVER_INTERRUPT();
        fn_800252FC(0x30000, fn_800231C0);
        break;
    case SET_AUDIO_BUFFER:
        CLEAR_COVER_INTERRUPT();
        fn_80025388((int)command->offset, command->length, fn_800231C0);
        break;
    case INQUIRY:
        CLEAR_COVER_INTERRUPT();
        command->partLength = 32;
        fn_800251C8(command->address, fn_800231C0);
        break;
    }
}

// 0x800231C0: the drive ended a command
#define IS_TRANSFER() (lbl_803203D0 == READ || lbl_803203D0 == BOOT_READ || lbl_803203D0 == READ_ID || lbl_803203D0 == INQUIRY)
static void fn_800231C0(u32 interruptType) {
    DvdCommand* finished;
    s32 result;
    if (interruptType == 16) {
        lbl_803203B0->state = -1;
        fn_80021F6C();
        return;
    }
    if (lbl_803203D0 == CHANGE_DISK || lbl_803203D0 == BOOT_CHANGE_DISK) {
        if (interruptType & 2) {
            lbl_803203B0->state = -1;
            fn_80024440(0x1234567);
            fn_800250B0(fn_80021EC4);
            return;
        }
        lbl_803203E8 = 0;
        if (lbl_803203D0 == BOOT_CHANGE_DISK)
            lbl_803203EC = 1;
        if (checkCancel(7))
            return;
        lbl_803203B0->state = MOTOR_STOPPED;
        fn_80022BAC();
        return;
    }
    if (IS_TRANSFER())
        lbl_803203B0->transferred += lbl_803203B0->partLength - driveInterface[6];
    if (interruptType & 8) {
        lbl_803203D4 = 0;
        finished = lbl_803203B0;
        lbl_803203B0 = &dummyCommand;
        finished->state = CANCELED;
        if (finished->callback)
            finished->callback(-3, finished);
        if (lbl_803203D8)
            lbl_803203D8(0, finished);
        fn_80022CB8();
        return;
    }
    if (interruptType & 1) {
        lbl_803203E8 = 0;
        if (checkCancel(0))
            return;
        if (IS_TRANSFER()) {
            if (lbl_803203B0->transferred != lbl_803203B0->length) {
                fn_80022F00(lbl_803203B0);
                return;
            }
            finished = lbl_803203B0;
            lbl_803203B0 = &dummyCommand;
            finished->state = END;
            if (finished->callback)
                finished->callback((s32)finished->transferred, finished);
            fn_80022CB8();
        } else if (lbl_803203D0 == GET_STREAM_ERROR || lbl_803203D0 == GET_PLAY_ADDRESS || lbl_803203D0 == GET_START_ADDRESS || lbl_803203D0 == GET_STREAM_LENGTH) {
            if (lbl_803203D0 == GET_START_ADDRESS || lbl_803203D0 == GET_PLAY_ADDRESS)
                result = (s32)(driveInterface[8] << 2);
            else
                result = (s32)driveInterface[8];
            finished = lbl_803203B0;
            lbl_803203B0 = &dummyCommand;
            finished->state = END;
            if (finished->callback)
                finished->callback(result, finished);
            fn_80022CB8();
        } else if (lbl_803203D0 == START_STREAM) {
            if (lbl_803203B0->partLength == 0) {
                if (driveInterface[8] & 1) {
                    finished = lbl_803203B0;
                    lbl_803203B0 = &dummyCommand;
                    finished->state = IGNORED;
                    if (finished->callback)
                        finished->callback(-2, finished);
                    fn_80022CB8();
                } else {
                    lbl_803203C8 = 0;
                    lbl_803203B0->partLength = 1;
                    fn_80025264(0, lbl_803203B0->length, lbl_803203B0->offset, fn_800231C0);
                }
            } else {
                finished = lbl_803203B0;
                lbl_803203B0 = &dummyCommand;
                finished->state = END;
                if (finished->callback)
                    finished->callback(0, finished);
                fn_80022CB8();
            }
        } else {
            finished = lbl_803203B0;
            lbl_803203B0 = &dummyCommand;
            finished->state = END;
            if (finished->callback)
                finished->callback(0, finished);
            fn_80022CB8();
        }
    } else {
        if (lbl_803203D0 == INQUIRY) {
            lbl_803203B0->state = -1;
            fn_80024440(0x1234567);
            fn_800250B0(fn_80021EC4);
            return;
        }
        if (IS_TRANSFER() && lbl_803203B0->transferred == lbl_803203B0->length) {
            if (checkCancel(0))
                return;
            finished = lbl_803203B0;
            lbl_803203B0 = &dummyCommand;
            finished->state = END;
            if (finished->callback)
                finished->callback((s32)finished->transferred, finished);
            fn_80022CB8();
            return;
        }
        fn_80022008();
    }
}

static inline int issueCommand(s32 priority, DvdCommand* command) {
    int enabled;
    int result;
    if (lbl_8031FE80
        && (command->command == READ || command->command == BOOT_READ || command->command == READ_ID || command->command == INQUIRY))
        fn_800317E4(command->address, command->length);
    enabled = fn_80032A14();
    command->state = WAITING;
    result = fn_80024164(priority, command);
    if (lbl_803203B0 == 0 && lbl_803203C0 == 0)
        fn_80022CB8();
    fn_80032A3C(enabled);
    return result;
}

// 0x80023794
int fn_80023794(DvdCommand* command, void* address, s32 length, s32 offset, DvdCommandCallback callback, s32 priority) {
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
int fn_80023870(DvdCommand* command, void* address, s32 length, s32 offset, DvdCommandCallback callback) {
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
int fn_80023940(DvdCommand* command, DvdDiskId* id, DvdCommandCallback callback) {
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
int fn_80023A14(DvdCommand* command, void* information, DvdCommandCallback callback) {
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
void fn_80023AE4() {
    fn_80025424();
    driveInterface[0] = 0x2A;
    CLEAR_COVER_INTERRUPT();
    lbl_803203EC = 0;
    lbl_803203DC = 0;
}

static inline s32 commandStatus(DvdCommand* command) {
    int enabled;
    s32 result;
    enabled = fn_80032A14();
    if (command->state == COVER_CLOSED)
        result = BUSY;
    else
        result = command->state;
    fn_80032A3C(enabled);
    return result;
}

// 0x80023B28
s32 fn_80023B28() {
    int enabled;
    s32 result;
    enabled = fn_80032A14();
    if (lbl_803203CC) {
        result = FATAL;
    } else if (lbl_803203C4) {
        result = PAUSING;
    } else {
        if (lbl_803203B0 == 0)
            result = END;
        else if (lbl_803203B0 == &dummyCommand)
            result = END;
        else
            result = commandStatus(lbl_803203B0);
    }
    fn_80032A3C(enabled);
    return result;
}

// 0x80023BD4
int fn_80023BD4(int enable) {
    int previous;
    previous = lbl_8031FE80;
    lbl_8031FE80 = enable;
    return previous;
}

// 0x80023BE4
int fn_80023BE4(DvdCommand* command, DvdCommandCallback callback) {
    int enabled;
    DvdCallback previous;
    enabled = fn_80032A14();
    switch (command->state) {
    case FATAL:
    case END:
    case CANCELED:
        if (callback)
            callback(0, command);
        break;
    case BUSY:
        if (lbl_803203D4) {
            fn_80032A3C(enabled);
            return 0;
        }
        lbl_803203D4 = 1;
        lbl_803203D8 = callback;
        if (command->command == BOOT_READ || command->command == READ)
            fn_800254E0();
        break;
    case WAITING:
        fn_800242C4(command);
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
            if (lbl_803203D4) {
                fn_80032A3C(enabled);
                return 0;
            }
            lbl_803203D4 = 1;
            lbl_803203D8 = callback;
            break;
        }
        break;
    case NO_DISK:
    case COVER_OPEN:
    case WRONG_DISK:
    case MOTOR_STOPPED:
    case RETRY:
        previous = fn_800254F4();
        if (previous != fn_80022BD4) {
            fn_80032A3C(enabled);
            return 0;
        }
        if (command->state == NO_DISK)
            lbl_803203DC = 3;
        if (command->state == COVER_OPEN)
            lbl_803203DC = 4;
        if (command->state == WRONG_DISK)
            lbl_803203DC = 1;
        if (command->state == RETRY)
            lbl_803203DC = 2;
        if (command->state == MOTOR_STOPPED)
            lbl_803203DC = 7;
        command->state = CANCELED;
        if (command->callback)
            command->callback(-3, command);
        if (callback)
            callback(0, command);
        fn_80022CB8();
        break;
    }
    fn_80032A3C(enabled);
    return 1;
}

// 0x80023E54: cancels a command and waits
s32 fn_80023E54(DvdCommand* command) {
    volatile DvdCommand* waiting; // the interrupt handler changes it during the wait
    s32 state;
    u32 code;
    int enabled;
    if (fn_80023BE4(command, fn_80023F00) == 0)
        return -1;
    waiting = command;
    enabled = fn_80032A14();
    for (;;) {
        state = waiting->state;
        if (state == END || state == FATAL || state == CANCELED)
            break;
        if (state == COVER_CLOSED) {
            code = waiting->command;
            if (code == BOOT_READ || code == READ_ID || code == SET_AUDIO_BUFFER || code == BOOT_CHANGE_DISK)
                break;
        }
        fn_8003531C(&lbl_803203A8);
    }
    fn_80032A3C(enabled);
    return 0;
}

// 0x80023F00
static void fn_80023F00(s32, DvdCommand*) { fn_80035408(&lbl_803203A8); }

// 0x80023F24
DvdDiskId* fn_80023F24() { return (DvdDiskId*)0x80000000; }

// 0x80023F2C: tells if the right disc is in the drive
int fn_80023F2C() {
    int enabled;
    int present;
    s32 state;
    u32 cover;
    enabled = fn_80032A14();
    if (lbl_803203CC) {
        state = FATAL;
    } else if (lbl_803203C4) {
        state = PAUSING;
    } else {
        if (lbl_803203B0 == 0)
            state = END;
        else if (lbl_803203B0 == &dummyCommand)
            state = END;
        else
            state = lbl_803203B0->state;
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
    fn_80032A3C(enabled);
    return present;
}

static inline void pauseDrive() {
    int enabled;
    enabled = fn_80032A14();
    lbl_803203C0 = 1;
    if (lbl_803203B0 == 0)
        lbl_803203C4 = 1;
    fn_80032A3C(enabled);
}

static inline void resumeDrive() {
    int enabled;
    enabled = fn_80032A14();
    lbl_803203C0 = 0;
    if (lbl_803203C4) {
        lbl_803203C4 = 0;
        fn_80022CB8();
    }
    fn_80032A3C(enabled);
}

static inline int cancelAll(DvdCommandCallback callback) {
    int enabled;
    DvdCommand* command;
    int result;
    enabled = fn_80032A14();
    pauseDrive();
    while ((command = fn_800241CC()) != 0)
        fn_80023BE4(command, 0);
    if (lbl_803203B0) {
        result = fn_80023BE4(lbl_803203B0, callback);
    } else {
        result = 1;
        if (callback)
            callback(0, 0);
    }
    resumeDrive();
    fn_80032A3C(enabled);
    return result;
}

// 0x80024010: gets ready for a console reset
void fn_80024010(DvdCommandCallback callback) {
    int enabled;
    enabled = fn_80032A14();
    fn_8002412C();
    if (lbl_803203D4) {
        lbl_803203D8 = callback;
    } else {
        if (lbl_803203B0)
            lbl_803203B0->callback = 0;
        cancelAll(callback);
    }
    fn_80032A3C(enabled);
}
}
