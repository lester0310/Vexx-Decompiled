// Vexx (GJXP51) - types and functions shared by the Dolphin DVD drive files
#pragma once

#include "game/platform_dolphin_sdk_types.hpp"

struct DvdDiskId {
    char gameName[4];
    char company[2];
    u8 diskNumber;
    u8 version;
    u8 streaming;
    u8 streamBufferSize;
    u8 unused[22];
};
struct DvdBootBlock {
    u32 executablePosition;             // 0
    u32 tablePosition;                  // 4
    u32 tableLength;                    // 8
    u32 tableMaximumLength;             // 12
    void* tableAddress;                 // 16
    u32 userPosition;                   // 20
    u32 userLength;                     // 24
    u32 unused;                         // 28
};
struct DvdBootInfo {
    DvdDiskId id;                       // 0
    u32 magic;                          // 32
    u32 version;                        // 36
    u32 memorySize;                     // 40
    u32 consoleType;                    // 44
    void* arenaLow;                     // 48
    void* arenaHigh;                    // 52
    void* tableAddress;                 // 56
    u32 tableMaximumLength;             // 60
};
struct DvdCommand;
typedef void (*DvdCommandCallback)(s32 result, DvdCommand* command);
struct DvdCommand {
    DvdCommand* next;                   // 0
    DvdCommand* previous;               // 4
    u32 command;                        // 8
    s32 state;                          // 12
    u32 offset;                         // 16
    u32 length;                         // 20
    void* address;                      // 24
    u32 partLength;                     // 28
    u32 transferred;                    // 32
    DvdDiskId* id;                      // 36
    DvdCommandCallback callback;        // 40
    void* userData;                     // 44
};
struct SystemAlarm {
    void (*handler)(SystemAlarm* alarm, Context* context);
    u32 tag;
    s64 fire;
    SystemAlarm* previous;
    SystemAlarm* next;
    s64 period;
    s64 start;
};
struct SettingsEx {
    u8 unknown0[36];
    u8 dvdError;                        // 36
};
typedef void (*DvdAlarmHandler)(SystemAlarm* alarm, Context* context);
typedef void (*DvdCallback)(u32 interruptType);

#define ROUND_UP_32(value) (((u32)(value) + 31) & ~31)
#define TIMER_CLOCK (busClock / 4)
#define MILLISECONDS(count) ((count) * (TIMER_CLOCK / 1000))
#define MICROSECONDS(count) (((count) * (TIMER_CLOCK / 125000)) / 8)
#define SECONDS(count) ((count)*TIMER_CLOCK)

extern "C" {
extern u32 busClock : 0x800000F8;
extern volatile u32 driveInterface[10] : 0xCC006000;

// Drive
void DVDReset();
s32 DVDGetDriveStatus();
int DVDCancelAsync(DvdCommand* command, DvdCommandCallback callback);
int DVDReadAbsAsyncForBS(DvdCommand* command, void* address, s32 length, s32 offset, DvdCommandCallback callback);
int DVDReadDiskID(DvdCommand* command, DvdDiskId* id, DvdCommandCallback callback);
DvdDiskId* DVDGetCurrentDiskID();

// Waiting queue
void __DVDClearWaitingQueue();
int __DVDPushWaitingQueue(s32 priority, DvdCommand* command);
DvdCommand* __DVDPopWaitingQueue();
int __DVDCheckWaitingQueue();
int __DVDDequeueWaitingQueue(DvdCommand* command);

// Errors, file table loader and low level
void __DVDStoreErrorCode(u32 error);
void __fstLoad();
void __DVDInitWA();
void __DVDInterruptHandler(s16 interrupt, Context* context);
int DVDLowRead(void* address, u32 length, u32 offset, DvdCallback callback);
int DVDLowSeek(u32 offset, DvdCallback callback);
int DVDLowWaitCoverClose(DvdCallback callback);
int DVDLowReadDiskID(DvdDiskId* id, DvdCallback callback);
int DVDLowStopMotor(DvdCallback callback);
int DVDLowRequestError(DvdCallback callback);
int DVDLowInquiry(void* information, DvdCallback callback);
int DVDLowAudioStream(u32 subcommand, u32 length, u32 offset, DvdCallback callback);
int DVDLowRequestAudioStatus(u32 subcommand, DvdCallback callback);
int DVDLowAudioBufferConfig(int enable, u32 size, DvdCallback callback);
void DVDLowReset();
int DVDLowBreak();
DvdCallback DVDLowClearCallback();
void __DVDLowSetWAType(u32 type, u32 location);

// Other files
void __DVDFSInit();
void OSInitAlarm();
void OSCreateAlarm(SystemAlarm* alarm);
void OSSetAlarm(SystemAlarm* alarm, s64 delay, DvdAlarmHandler handler);
void OSCancelAlarm(SystemAlarm* alarm);
void* OSGetArenaHi();
void OSSetArenaHi(void* address);
SettingsEx* __OSLockSramEx();
int __OSUnlockSramEx(int commit);
void OSInitThreadQueue(ThreadQueue* queue);
void OSSleepThread(ThreadQueue* queue);
void OSWakeupThread(ThreadQueue* queue);
s64 __OSGetSystemTime();
int memcmp(const void*, const void*, u32);
}
