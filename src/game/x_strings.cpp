// Vexx (GJXP51) - debugger link over the second serial (EXI) channel
// Range: 0x80016A84 - 0x80017560 (2780 bytes, 22 functions)
//
// CodeWarrior code, like the rest of the Dolphin SDK. The unit keeps its old
// name; it has nothing to do with the string class.

typedef unsigned char u8;
typedef unsigned long u32;
typedef int BOOL;
typedef void (*DebuggerCallback)(int);
typedef void (*InterruptHandler)(short, void*);

extern "C" {
extern volatile u32 PI_REGS[16] : 0xCC003000;
extern volatile u32 EXI_REGS[16] : 0xCC006800;
enum { EXI2_STATUS = 10, EXI2_CONTROL = 13, EXI2_DATA = 14 };

extern u8 lbl_8031FE48;                 // packet counter
extern DebuggerCallback lbl_80320280;   // called when a packet arrives
extern InterruptHandler lbl_80320284;   // called by the interrupt handler
extern u32 lbl_80320288;                // last mail received
extern int lbl_8032028C;                // bytes waiting
extern volatile u8* lbl_80320290;       // -> lbl_80320294
extern volatile u8 lbl_80320294;        // packet pending

BOOL fn_80032A14(void);                         // disable interrupts
BOOL fn_80032A3C(BOOL enabled);                 // restore interrupts
void* fn_80032A60(int interrupt, void* handler);  // set an interrupt handler
u32 fn_80032DDC(u32 mask);                      // mask interrupts
u32 fn_80032E64(u32 mask);                      // unmask interrupts

BOOL fn_80016F5C(u32* status);
BOOL fn_80017008(u32 address, u32* source, long length);
BOOL fn_800170E4(u32 address, u32* destination, long length);
BOOL fn_800171C0(u32* mail);
BOOL fn_8001726C(void* buffer, long length, u32 write);
void fn_80016EE0(int interrupt, void* context);
void fn_80016F20(short interrupt, void* context);

// Every step reports success, and the callers collect the failures.
static inline BOOL Select(u32 device) {
    u32 value = EXI_REGS[EXI2_STATUS];
    value &= 0x405;
    value |= 0x80 | (device << 4);
    EXI_REGS[EXI2_STATUS] = value;
    return 1;
}
static inline BOOL Deselect() {
    EXI_REGS[EXI2_STATUS] &= 0x405;
    return 1;
}
static inline BOOL Wait() {
    while (EXI_REGS[EXI2_CONTROL] & 1)
        ;
    return 1;
}

static inline BOOL ReadStatus(u32* status) {
    BOOL failed = 0;
    u32 command;
    Select(4);
    command = 0x40000000;
    failed |= !fn_8001726C(&command, 2, 1);
    failed |= !Wait();
    failed |= !fn_8001726C(status, 4, 0);
    failed |= !Wait();
    failed |= !Deselect();
    return !failed;
}

// The two parts of the command have their own stack words in retail.
static inline BOOL WriteMail(u32 mail) {
    BOOL failed = 0;
    u32 payload;
    u32 command;
    u32 header;
    payload = mail & 0x1FFFFFFF;
    header = 0xC0000000;
    Select(4);
    command = payload | header;
    failed |= !fn_8001726C(&command, 4, 1);
    failed |= !Wait();
    failed |= !Deselect();
    return !failed;
}

void fn_80016A84(void) {}
void fn_80016A88(void) {}

// 0x80016A8C: send a packet
int fn_80016A8C(u32* source, u32 length) {
    u32 busy;
    BOOL enabled = fn_80032A14();
    do {
        ReadStatus(&busy);
    } while (busy & 2);
    lbl_8031FE48++;
    u32 offset = (lbl_8031FE48 & 1) ? 0x1000 : 0;
    while (!fn_80017008(offset | 0x1C000, source, (length + 3) & ~3))
        ;
    do {
        ReadStatus(&busy);
    } while (busy & 2);
    u32 mail = (lbl_8031FE48 << 16) | 0x1F000000 | length;
    while (!WriteMail(mail))
        ;
    do {
        while (!ReadStatus(&busy))
            ;
    } while (busy & 2);
    fn_80032A3C(enabled);
    return 0;
}

// 0x80016CEC: receive the waiting packet
int fn_80016CEC(u32* destination, u32 length) {
    BOOL enabled = fn_80032A14();
    u32 offset = (lbl_80320288 & 0x10000) ? 0x1000 : 0;
    fn_800170E4(offset + 0x1E000, destination, (length + 3) & ~3);
    lbl_8032028C = 0;
    lbl_80320294 = 0;
    fn_80032A3C(enabled);
    return 0;
}

// 0x80016D78: size of the waiting packet
int fn_80016D78(void) {
    u32 status;
    lbl_80320294 = 0;
    if (lbl_8032028C == 0) {
        BOOL enabled = fn_80032A14();
        fn_80016F5C(&status);
        if (status & 1) {
            fn_800171C0(&status);
            status &= 0x1FFFFFFF;
            if ((status & 0x1F000000) == 0x1F000000) {
                lbl_80320288 = status;
                lbl_8032028C = status & 0x7FFF;
                lbl_80320294 = 1;
            }
        }
        fn_80032A3C(enabled);
    }
    return lbl_8032028C;
}

// 0x80016E14: install the interrupt handler
void fn_80016E14(void) {
    fn_80032DDC(0x18000);
    fn_80032DDC(0x40);
    lbl_80320284 = fn_80016F20;
    fn_80032A60(25, fn_80016EE0);
    fn_80032E64(0x40);
}

// 0x80016E68: open the link
void fn_80016E68(volatile u8** pending, DebuggerCallback callback) {
    BOOL enabled = fn_80032A14();
    lbl_80320290 = &lbl_80320294;
    *pending = lbl_80320290;
    lbl_80320280 = callback;
    fn_80032DDC(0x18000);
    EXI_REGS[EXI2_STATUS] = 0;
    fn_80032A3C(enabled);
}

// 0x80016EE0: interrupt handler
void fn_80016EE0(int interrupt, void* context) {
    PI_REGS[0] = 0x1000;
    if (lbl_80320284)
        lbl_80320284(interrupt, context);
}

void fn_80016F20(short interrupt, void* context) {
    lbl_80320294 = 1;
    if (lbl_80320280)
        lbl_80320280(0);
}

BOOL fn_80016F5C(u32* status) { return ReadStatus(status); }

// 0x80017008: write to the debugger's buffer
BOOL fn_80017008(u32 address, u32* source, long length) {
    BOOL failed = 0;
    u32 command;
    u32* words = source;
    Select(4);
    command = ((address << 8) & 0x01FFFC00) | 0xA0000000;
    failed |= !fn_8001726C(&command, 4, 1);
    failed |= !Wait();
    while (length != 0) {
        u32 value = *words++;
        failed |= !fn_8001726C(&value, 4, 1);
        failed |= !Wait();
        length -= 4;
        if (length < 0)
            length = 0;
    }
    failed |= !Deselect();
    return !failed;
}

// 0x800170E4: read from the debugger's buffer
BOOL fn_800170E4(u32 address, u32* destination, long length) {
    BOOL failed = 0;
    u32 command;
    u32* words = destination;
    Select(4);
    command = ((address << 8) & 0x01FFFC00) | 0x20000000;
    failed |= !fn_8001726C(&command, 4, 1);
    failed |= !Wait();
    while (length != 0) {
        u32 value;
        failed |= !fn_8001726C(&value, 4, 0);
        failed |= !Wait();
        *words++ = value;
        length -= 4;
        if (length < 0)
            length = 0;
    }
    failed |= !Deselect();
    return !failed;
}

// 0x800171C0: read the debugger's mail word
BOOL fn_800171C0(u32* mail) {
    BOOL failed = 0;
    u32 command;
    Select(4);
    command = 0x60000000;
    failed |= !fn_8001726C(&command, 2, 1);
    failed |= !Wait();
    failed |= !fn_8001726C(mail, 4, 0);
    failed |= !Wait();
    failed |= !Deselect();
    return !failed;
}

// 0x8001726C: transfer up to four bytes
BOOL fn_8001726C(void* buffer, long length, u32 write) {
    u32 value;
    int i;
    if (write) {
        value = 0;
        for (i = 0; i < length; i++)
            value |= static_cast<u8*>(buffer)[i] << ((3 - i) * 8);
        EXI_REGS[EXI2_DATA] = value;
    }
    EXI_REGS[EXI2_CONTROL] = 1 | (write << 2) | ((length - 1) << 4);
    Wait();
    if (!write) {
        value = EXI_REGS[EXI2_DATA];
        u8* bytes = static_cast<u8*>(buffer);
        for (i = 0; i < length; i++)
            *bytes++ = value >> ((3 - i) * 8);
    }
    return 1;
}

void fn_80017504(void) {}
void fn_80017508(void) {}
int fn_8001750C(void) { return 0; }
int fn_80017514(void) { return 0; }
int fn_8001751C(void) { return 0; }
void fn_80017524(void) {}
void fn_80017528(void) {}

void fn_80017620(void);
void fn_80019B5C(void);
void fn_800190E4(void);
void fn_80017A5C(void);
void fn_800185E4(void);
void fn_80018944(void);

void fn_8001752C(void) {
    fn_80017620();
    fn_80019B5C();
    fn_800190E4();
    fn_80017A5C();
    fn_800185E4();
    fn_80018944();
}
}
