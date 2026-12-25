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

BOOL OSDisableInterrupts(void);                         // disable interrupts
BOOL OSRestoreInterrupts(BOOL enabled);                 // restore interrupts
void* __OSSetInterruptHandler(int interrupt, void* handler);  // set an interrupt handler
u32 __OSMaskInterrupts(u32 mask);                      // mask interrupts
u32 __OSUnmaskInterrupts(u32 mask);                      // unmask interrupts

BOOL DBGReadStatus(u32* status);
BOOL DBGWrite(u32 address, u32* source, long length);
BOOL DBGRead(u32 address, u32* destination, long length);
BOOL DBGReadMailbox(u32* mail);
BOOL DBGEXIImm(void* buffer, long length, u32 write);
void DBGHandler(int interrupt, void* context);
void MWCallback(short interrupt, void* context);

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
    failed |= !DBGEXIImm(&command, 2, 1);
    failed |= !Wait();
    failed |= !DBGEXIImm(status, 4, 0);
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
    failed |= !DBGEXIImm(&command, 4, 1);
    failed |= !Wait();
    failed |= !Deselect();
    return !failed;
}

// Name from the official library, identified by use; not in the PS2 symbols.
void DBClose(void) {}
// Name from the official library, identified by use; not in the PS2 symbols.
void DBOpen(void) {}

// 0x80016A8C: send a packet
// Name from the official library, identified by use; not in the PS2 symbols.
int DBWrite(u32* source, u32 length) {
    u32 busy;
    BOOL enabled = OSDisableInterrupts();
    do {
        ReadStatus(&busy);
    } while (busy & 2);
    lbl_8031FE48++;
    u32 offset = (lbl_8031FE48 & 1) ? 0x1000 : 0;
    while (!DBGWrite(offset | 0x1C000, source, (length + 3) & ~3))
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
    OSRestoreInterrupts(enabled);
    return 0;
}

// 0x80016CEC: receive the waiting packet
// Name from the official library, identified by use; not in the PS2 symbols.
int DBRead(u32* destination, u32 length) {
    BOOL enabled = OSDisableInterrupts();
    u32 offset = (lbl_80320288 & 0x10000) ? 0x1000 : 0;
    DBGRead(offset + 0x1E000, destination, (length + 3) & ~3);
    lbl_8032028C = 0;
    lbl_80320294 = 0;
    OSRestoreInterrupts(enabled);
    return 0;
}

// 0x80016D78: size of the waiting packet
// Name from the official library, identified by use; not in the PS2 symbols.
int DBQueryData(void) {
    u32 status;
    lbl_80320294 = 0;
    if (lbl_8032028C == 0) {
        BOOL enabled = OSDisableInterrupts();
        DBGReadStatus(&status);
        if (status & 1) {
            DBGReadMailbox(&status);
            status &= 0x1FFFFFFF;
            if ((status & 0x1F000000) == 0x1F000000) {
                lbl_80320288 = status;
                lbl_8032028C = status & 0x7FFF;
                lbl_80320294 = 1;
            }
        }
        OSRestoreInterrupts(enabled);
    }
    return lbl_8032028C;
}

// 0x80016E14: install the interrupt handler
// Name from the official library, identified by use; not in the PS2 symbols.
void DBInitInterrupts(void) {
    __OSMaskInterrupts(0x18000);
    __OSMaskInterrupts(0x40);
    lbl_80320284 = MWCallback;
    __OSSetInterruptHandler(25, DBGHandler);
    __OSUnmaskInterrupts(0x40);
}

// 0x80016E68: open the link
// Name from the official library, identified by use; not in the PS2 symbols.
void DBInitComm(volatile u8** pending, DebuggerCallback callback) {
    BOOL enabled = OSDisableInterrupts();
    lbl_80320290 = &lbl_80320294;
    *pending = lbl_80320290;
    lbl_80320280 = callback;
    __OSMaskInterrupts(0x18000);
    EXI_REGS[EXI2_STATUS] = 0;
    OSRestoreInterrupts(enabled);
}

// 0x80016EE0: interrupt handler
// Name from the official library, identified by use; not in the PS2 symbols.
void DBGHandler(int interrupt, void* context) {
    PI_REGS[0] = 0x1000;
    if (lbl_80320284)
        lbl_80320284(interrupt, context);
}

// Name from the official library, identified by use; not in the PS2 symbols.
void MWCallback(short interrupt, void* context) {
    lbl_80320294 = 1;
    if (lbl_80320280)
        lbl_80320280(0);
}

// Name from the official library, identified by use; not in the PS2 symbols.
BOOL DBGReadStatus(u32* status) { return ReadStatus(status); }

// 0x80017008: write to the debugger's buffer
// Name from the official library, identified by use; not in the PS2 symbols.
BOOL DBGWrite(u32 address, u32* source, long length) {
    BOOL failed = 0;
    u32 command;
    u32* words = source;
    Select(4);
    command = ((address << 8) & 0x01FFFC00) | 0xA0000000;
    failed |= !DBGEXIImm(&command, 4, 1);
    failed |= !Wait();
    while (length != 0) {
        u32 value = *words++;
        failed |= !DBGEXIImm(&value, 4, 1);
        failed |= !Wait();
        length -= 4;
        if (length < 0)
            length = 0;
    }
    failed |= !Deselect();
    return !failed;
}

// 0x800170E4: read from the debugger's buffer
// Name from the official library, identified by use; not in the PS2 symbols.
BOOL DBGRead(u32 address, u32* destination, long length) {
    BOOL failed = 0;
    u32 command;
    u32* words = destination;
    Select(4);
    command = ((address << 8) & 0x01FFFC00) | 0x20000000;
    failed |= !DBGEXIImm(&command, 4, 1);
    failed |= !Wait();
    while (length != 0) {
        u32 value;
        failed |= !DBGEXIImm(&value, 4, 0);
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
// Name from the official library, identified by use; not in the PS2 symbols.
BOOL DBGReadMailbox(u32* mail) {
    BOOL failed = 0;
    u32 command;
    Select(4);
    command = 0x60000000;
    failed |= !DBGEXIImm(&command, 2, 1);
    failed |= !Wait();
    failed |= !DBGEXIImm(mail, 4, 0);
    failed |= !Wait();
    failed |= !Deselect();
    return !failed;
}

// 0x8001726C: transfer up to four bytes
// Name from the official library, identified by use; not in the PS2 symbols.
BOOL DBGEXIImm(void* buffer, long length, u32 write) {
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

// Name from the official library, identified by use; not in the PS2 symbols.
void EXI2_Init(void) {}
// Name from the official library, identified by use; not in the PS2 symbols.
void EXI2_EnableInterrupts(void) {}
// Name from the official library, identified by use; not in the PS2 symbols.
int EXI2_Poll(void) { return 0; }
// Name from the official library, identified by use; not in the PS2 symbols.
int EXI2_ReadN(void) { return 0; }
// Name from the official library, identified by use; not in the PS2 symbols.
int EXI2_WriteN(void) { return 0; }
// Name from the official library, identified by use; not in the PS2 symbols.
void EXI2_Reserve(void) {}
// Name from the official library, identified by use; not in the PS2 symbols.
void EXI2_Unreserve(void) {}

void __AXAllocInit(void);
void __AXVPBInit(void);
void __AXSPBInit(void);
void __AXAuxInit(void);
void __AXClInit(void);
void __AXOutInit(void);

// Name from the official library, identified by use; not in the PS2 symbols.
void AXInit(void) {
    __AXAllocInit();
    __AXVPBInit();
    __AXSPBInit();
    __AXAuxInit();
    __AXClInit();
    __AXOutInit();
}
}
