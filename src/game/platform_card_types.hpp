// Vexx (GJXP51) - types and functions shared by the Dolphin memory card files
#pragma once

typedef signed long s32;
typedef unsigned long u32;
typedef short s16;
typedef unsigned short u16;
typedef unsigned char u8;
typedef long long s64;

struct Context;
struct Thread;
struct ThreadQueue {
    Thread* head;
    Thread* tail;
};
struct Alarm;
typedef void (*AlarmHandler)(Alarm* alarm, Context* context);
struct Alarm {
    AlarmHandler handler;
    u32 tag;
    s64 fire;
    Alarm* previous;
    Alarm* next;
    s64 period;
    s64 start;
};
struct ResetFunction {
    int (*function)(int final);
    u32 priority;
    ResetFunction* next;
    ResetFunction* previous;
};

typedef void (*CardCallback)(s32 channel, s32 result);
typedef void (*ExiCallback)(s32 channel, Context* context);

enum {
    CARD_UNLOCKED = 1,
    CARD_READY = 0,
    CARD_BUSY = -1,
    CARD_WRONG_DEVICE = -2,
    CARD_NO_CARD = -3,
    CARD_NO_FILE = -4,
    CARD_IO_ERROR = -5,
    CARD_BROKEN = -6,
    CARD_EXISTS = -7,
    CARD_NO_ENTRY = -8,
    CARD_NO_SPACE = -9,
    CARD_NO_PERMISSION = -10,
    CARD_LIMIT = -11,
    CARD_NAME_TOO_LONG = -12,
    CARD_WRONG_ENCODING = -13,
    CARD_CANCELED = -14,
    CARD_FATAL = -128
};

// First sector of a card.
struct CardId {
    u8 serial[32];                      // scrambled flash id, time, clock bias, language, video status
    u16 deviceId;
    u16 size;
    u16 encoding;
    u8 padding[470];
    u16 checkSum;                       // 508
    u16 checkSumInverse;
};
struct CardEntry {
    u8 gameName[4];
    u8 company[2];
    u8 padding0;
    u8 bannerFormat;
    u8 fileName[32];
    u32 time;
    u32 iconAddress;
    u16 iconFormat;
    u16 iconSpeed;
    u8 permission;
    u8 copyTimes;
    u16 startBlock;
    u16 length;
    u8 padding1[2];
    u32 commentAddress;
};
struct CardDirCheck {
    u8 padding[58];
    s16 checkCode;
    u16 checkSum;
    u16 checkSumInverse;
};

// Battery backed settings that hold the identity of the last cards.
struct SettingsEx {
    u8 flashId[2][12];
    u32 wirelessKeyboard;
    u16 wirelessPad[4];
    u8 language;
    u8 padding;
    u8 flashIdCheckSum[2];              // 38
};

struct CardDiskId {
    u8 gameName[4];
    u8 company[2];
    u8 discNumber;
    u8 version;
    u8 streaming;
    u8 streamBufferSize;
    u8 padding[22];
};
struct CardFile {
    s32 channel;                        // 0
    s32 number;                         // 4
    s32 offset;                         // 8
    s32 length;                         // 12
    u16 block;                          // 16
};
struct CardStatus {
    char fileName[32];                  // 0
    u32 length;                         // 32
    u32 time;                           // 36
    u8 gameName[4];                     // 40
    u8 company[2];                      // 44
    u8 bannerFormat;                    // 46
    u32 iconAddress;                    // 48
    u16 iconFormat;                     // 52
    u16 iconSpeed;                      // 54
    u32 commentAddress;                 // 56
    u32 offsetBanner;                   // 60
    u32 offsetBannerPalette;            // 64
    u32 offsetIcon[8];                  // 68
    u32 offsetIconPalette;              // 100
    u32 offsetData;                     // 104
};
struct Settings {
    u16 checkSum;
    u16 checkSumInverse;
    u32 ead0;
    u32 ead1;
    u32 counterBias;                    // 12
    signed char displayOffset;
    u8 bootMode;
    u8 language;                        // 18
    u8 flags;
};

struct DspTask {
    volatile u32 state;                 // 0
    volatile u32 priority;              // 4
    volatile u32 flags;                 // 8
    u16* programAddress;                // 12
    u32 programLength;                  // 16
    u32 programTarget;                  // 20
    u16* dataAddress;                   // 24
    u32 dataLength;                     // 28
    u32 dataTarget;                     // 32
    u16 initVector;                     // 36
    u16 resumeVector;                   // 38
    void (*onInit)(void* task);         // 40
    void (*onResume)(void* task);       // 44
    void (*onDone)(void* task);         // 48
    void (*onRequest)(void* task);      // 52
    DspTask* next;                      // 56
    DspTask* previous;                  // 60
    s64 contextTime;                    // 64
    s64 taskTime;                       // 72
};

struct CardControl {
    int attached;                       // 0
    s32 result;                         // 4
    u16 size;                           // 8
    u16 pageSize;                       // 10
    s32 sectorSize;                     // 12
    u16 blockCount;                     // 16
    u16 vendorId;                       // 18
    s32 latency;                        // 20
    u8 id[12];                          // 24
    int mountStep;                      // 36
    int formatStep;                     // 40
    u32 scramble;                       // 44
    DspTask task;                       // 48
    void* workArea;                     // 128
    CardEntry* currentDir;              // 132
    u16* currentFat;                    // 136
    ThreadQueue threadQueue;            // 140
    u8 command[9];                      // 148
    s32 commandLength;                  // 160
    u32 mode;                           // 164
    int retry;                          // 168
    int repeat;                         // 172
    u32 address;                        // 176
    void* buffer;                       // 180
    s32 transferred;                    // 184
    u16 freeNumber;                     // 188
    u16 startBlock;                     // 190
    CardFile* fileInfo;                   // 192
    CardCallback extCallback;           // 196
    CardCallback txCallback;            // 200
    CardCallback exiCallback;           // 204
    CardCallback apiCallback;           // 208
    CardCallback transferCallback;      // 212
    CardCallback eraseCallback;         // 216
    CardCallback unlockCallback;        // 220
    Alarm alarm;                        // 224
    u32 cardId;                         // 264
    const CardDiskId* diskId;               // 268
};

extern "C" {
extern u8 gameChoice : 0x800030E3;
extern u32 busClock : 0x800000F8;
extern CardControl lbl_80300F00[2];
extern CardDiskId lbl_80301120;          // used when the game has no disc
extern volatile u16 videoInterface[64] : 0xCC002000;

// Operating system
void fn_80030B60();
void fn_80030BAC(Alarm*);
void fn_80030E08(Alarm*, s64, AlarmHandler);
void fn_80030E70(Alarm*);
void fn_80031814(void*, u32);
void fn_80031848(void*, u32);
u32 fn_80035524();
void fn_800317E4(void*, u32);
int fn_80032A14();
int fn_80032A3C(int);
void fn_80033578(ResetFunction*);
void fn_80034838(ThreadQueue*);
void fn_8003531C(ThreadQueue*);
void fn_80035408(ThreadQueue*);
void* fn_8003C3E8(void*, int, u32);
Settings* fn_80033FB4();
int fn_80034374(int commit);
SettingsEx* fn_80034010();
s64 x_GetTimerTicks__Fv();
int fn_8003C1C8(const void*, const void*, u32);
u32 fn_8003C47C(const char*);
char* fn_8003C4E8(char*, const char*, u32);
int fn_80034398(int commit);
void* fn_8003C258(void*, const void*, u32);
u16 fn_800329BC();
void fn_80020A64();
u32 fn_80020A18();
void fn_80020A50(u32 mail);
DspTask* fn_80020BBC(DspTask* task);

// Expansion interface
int fn_80025644(s32 channel, void* buffer, s32 length, u32 type, ExiCallback callback);
int fn_800258A0(s32 channel, void* buffer, s32 length, u32 type);
int fn_80025940(s32 channel, void* buffer, s32 length, u32 type, ExiCallback callback);
int fn_80025A2C(s32 channel);
ExiCallback fn_80025CAC(s32 channel, ExiCallback callback);
int fn_80025E9C(s32 channel);
s32 fn_80025F1C(s32 channel);
int fn_80025FD0(s32 channel, ExiCallback callback);
int fn_800260DC(s32 channel);
u32 fn_80026A60(s32 channel);
int fn_80026AA0(s32 channel, u32 device, u32* id);
int fn_80026198(s32 channel, u32 device, u32 frequency);
int fn_800262C4(s32 channel);
int fn_80026890(s32 channel, u32 device, ExiCallback callback);
int fn_80026984(s32 channel);

// Memory card
s32 fn_8001B09C(s32 channel, u32 address, CardCallback callback);
void fn_8001B218(const CardDiskId* id);
s32 fn_8001B250(s32 channel, CardControl** control);
s32 fn_8001B308(CardControl* card, s32 result);
u16* fn_8001B5D4(CardControl* card);
s32 fn_8001B92C(s32 channel, u16* fat, CardCallback callback);
CardEntry* fn_8001B9D8(CardControl* card);
void fn_8001BC3C(u16* data, int length, u16* checkSum, u16* checkSumInverse);
s32 fn_8001BDEC(CardControl* card);
s32 fn_8001BB78(s32 channel, CardCallback callback);
s32 fn_8001C534(CardControl* card);
void fn_8001A308(s32 channel, s32 result);
void fn_8001A340(s32 channel, Context* context);
void fn_8001A418(s32 channel, Context* context);
void fn_8001A5D8(s32 channel, Context* context);
s32 fn_8001A65C(s32 channel, int enable);
s32 fn_8001A71C(s32 channel, u8* status);
s32 fn_8001A80C(s32 channel);
s32 fn_8001D514(s32 channel);
void fn_8001A30C(s32 channel, s32 result);
s32 fn_8001B4EC(s32 channel);
s32 fn_8001B778(s32 channel, u32 blocks, CardCallback callback);
s32 fn_8001B890(s32 channel, u16 block, CardCallback callback);
int fn_8001DDA4(CardEntry* entry, const char* name);
s32 fn_8001DE0C(CardControl* card, CardEntry* entry);
s32 fn_8001DEA4(CardEntry* entry);
s32 fn_8001DED4(CardControl* card, const char* name, s32* number);
int fn_8001E1F0(CardControl* card, s32 number);
s32 fn_8001E590(CardFile* file, s32 length, s32 offset, CardControl** control);
s32 fn_8001F7C0(s32 channel, u8* id);
s32 fn_80020788(s32 channel, u32 address, s32 length, void* target, CardCallback callback);
void fn_8001D1D0(s32 channel, s32 result);
s32 fn_8001AE4C(s32 channel, CardCallback callback);
s32 fn_8001AF80(s32 channel, CardCallback callback);
s32 fn_800208C8(s32 channel, u32 address, s32 length, void* source, CardCallback callback);
}

#define IS_VALID_BLOCK(card, block) ((block) >= 5 && (block) < (card)->blockCount)
#define TRUNCATE(value, size) ((u32)(value) & ~((size)-1))
#define REMAINDER(value, size) ((u32)(value) & ((size)-1))
#define TICKS_TO_SECONDS(ticks) ((ticks) / (busClock / 4))
#define SET_ICON_SPEED(entry, index, speed) \
    ((entry)->iconSpeed = (u16)(((entry)->iconSpeed & ~(3 << (2 * (index)))) | ((speed) << (2 * (index)))))
