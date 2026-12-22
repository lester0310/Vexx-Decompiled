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
void fn_80023AE4();
s32 fn_80023B28();
int fn_80023BE4(DvdCommand* command, DvdCommandCallback callback);
int fn_80023870(DvdCommand* command, void* address, s32 length, s32 offset, DvdCommandCallback callback);
int fn_80023940(DvdCommand* command, DvdDiskId* id, DvdCommandCallback callback);
DvdDiskId* fn_80023F24();

// Waiting queue
void fn_8002412C();
int fn_80024164(s32 priority, DvdCommand* command);
DvdCommand* fn_800241CC();
int fn_8002426C();
int fn_800242C4(DvdCommand* command);

// Errors, file table loader and low level
void fn_80024440(u32 error);
void fn_80024594();
void fn_800246FC();
void fn_8002473C(s16 interrupt, Context* context);
int fn_80024CB4(void* address, u32 length, u32 offset, DvdCallback callback);
int fn_80024F4C(u32 offset, DvdCallback callback);
int fn_80024FE0(DvdCallback callback);
int fn_8002500C(DvdDiskId* id, DvdCallback callback);
int fn_800250B0(DvdCallback callback);
int fn_8002513C(DvdCallback callback);
int fn_800251C8(void* information, DvdCallback callback);
int fn_80025264(u32 subcommand, u32 length, u32 offset, DvdCallback callback);
int fn_800252FC(u32 subcommand, DvdCallback callback);
int fn_80025388(int enable, u32 size, DvdCallback callback);
void fn_80025424();
int fn_800254E0();
DvdCallback fn_800254F4();
void fn_8002550C(u32 type, u32 location);

// Other files
void fn_800215C8();
void fn_80030B60();
void fn_80030BAC(SystemAlarm* alarm);
void fn_80030E08(SystemAlarm* alarm, s64 delay, DvdAlarmHandler handler);
void fn_80030E70(SystemAlarm* alarm);
void* fn_8003151C();
void fn_8003152C(void* address);
SettingsEx* fn_80034010();
int fn_80034398(int commit);
void fn_80034838(ThreadQueue* queue);
void fn_8003531C(ThreadQueue* queue);
void fn_80035408(ThreadQueue* queue);
s64 fn_8003552C();
int fn_8003C1C8(const void*, const void*, u32);
}
