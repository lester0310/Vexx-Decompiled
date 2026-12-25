// Vexx (GJXP51) - Dolphin OS audio system start and stop
// Range: 0x8003153C - 0x800317D0 (660 bytes, 2 functions)
// Built with CodeWarrior GC/1.2.5n. Written from the retail disassembly.
extern "C" {
// DSP program that clears its instruction memory at boot.
unsigned short lbl_802A26F0[64] = {
    0x029F, 0x0010, 0x029F, 0x0033, 0x029F, 0x0034, 0x029F, 0x0035,
    0x029F, 0x0036, 0x029F, 0x0037, 0x029F, 0x0038, 0x029F, 0x0039,
    0x1206, 0x1203, 0x1204, 0x1205, 0x0080, 0x8000, 0x0088, 0xFFFF,
    0x0084, 0x1000, 0x0064, 0x001D, 0x0218, 0x0000, 0x8100, 0x1C1E,
    0x0044, 0x1B1E, 0x0084, 0x0800, 0x0064, 0x0027, 0x191E, 0x0000,
    0x00DE, 0xFFFC, 0x02A0, 0x8000, 0x029C, 0x0028, 0x16FC, 0x0054,
    0x16FD, 0x4348, 0x0021, 0x02FF, 0x02FF, 0x02FF, 0x02FF, 0x02FF,
    0x02FF, 0x02FF, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
};

void* memcpy(void* to, const void* from, unsigned long size);  // memcpy
void DCFlushRange(void* address, unsigned long size);                // flush data cache
void* OSGetArenaHi();                                                // arena high address
unsigned long OSGetTick();                                        // time base, low word

extern volatile unsigned short DSP_REGS[32] : 0xCC005000;
#define DSP_MAIL_TO DSP_REGS[0]
#define DSP_MAIL_FROM_HIGH DSP_REGS[2]
#define DSP_MAIL_FROM_LOW DSP_REGS[3]
#define DSP_CONTROL DSP_REGS[5]
#define ARAM_SIZE DSP_REGS[9]
#define ARAM_DMA_MAIN (*(volatile unsigned long*)&DSP_REGS[16])
#define ARAM_DMA_ARAM (*(volatile unsigned long*)&DSP_REGS[18])
#define ARAM_DMA_SIZE (*(volatile unsigned long*)&DSP_REGS[20])
#define AUDIO_DMA_CONTROL DSP_REGS[27]
#define DSP_READY 0x80544348  // sent by lbl_802A26F0: 0x0054 (the hardware sets the top bit), 0x4348
#define BOOT_AREA ((void*)0x81000000)

enum {
    DSP_RESET = 0x001,
    DSP_HALT = 0x004,
    ARAM_INTERRUPT = 0x020,
    DSP_DMA_BUSY = 0x200,
    DSP_INIT_BUSY = 0x400,
    DSP_INIT_CODE = 0x800
};

// 0x8003153C: load the boot program into the DSP and wait for its reply.
// Name from the official library, identified by use; not in the PS2 symbols.
void __OSInitAudioSystem() {
    unsigned short control;
    unsigned short high;
    unsigned long mail;
    unsigned long start;

    // The boot area is borrowed for the program and restored below.
    memcpy((char*)OSGetArenaHi() - 128, BOOT_AREA, 128);
    memcpy(BOOT_AREA, lbl_802A26F0, 128);
    DCFlushRange(BOOT_AREA, 128);

    ARAM_SIZE = 67;
    DSP_CONTROL = 0x8AC;
    DSP_CONTROL |= DSP_RESET;
    while (DSP_CONTROL & DSP_RESET)
        ;
    DSP_MAIL_TO = 0;
    while (((DSP_MAIL_FROM_HIGH << 16) | DSP_MAIL_FROM_LOW) & 0x80000000)
        ;

    ARAM_DMA_MAIN = 0x1000000;
    ARAM_DMA_ARAM = 0;
    ARAM_DMA_SIZE = 32;
    control = DSP_CONTROL;
    while (!(control & ARAM_INTERRUPT))
        control = DSP_CONTROL;
    DSP_CONTROL = control;

    start = OSGetTick();
    while ((long)(OSGetTick() - start) < 2194)
        ;

    ARAM_DMA_MAIN = 0x1000000;
    ARAM_DMA_ARAM = 0;
    ARAM_DMA_SIZE = 32;
    control = DSP_CONTROL;
    while (!(control & ARAM_INTERRUPT))
        control = DSP_CONTROL;
    DSP_CONTROL = control;

    DSP_CONTROL &= ~DSP_INIT_CODE;
    while (DSP_CONTROL & DSP_INIT_BUSY)
        ;
    DSP_CONTROL &= ~DSP_HALT;
    high = DSP_MAIL_FROM_HIGH;
    while (!(high & 0x8000))
        high = DSP_MAIL_FROM_HIGH;
    // The boot program answers DSP_READY. Retail reads the reply but ignores the result of the check, which was
    // probably an assertion in debug builds.
    mail = high << 16;
    (mail | DSP_MAIL_FROM_LOW) != DSP_READY;
    DSP_CONTROL |= DSP_HALT;
    DSP_CONTROL = 0x8AC;
    DSP_CONTROL |= DSP_RESET;
    while (DSP_CONTROL & DSP_RESET)
        ;
    memcpy(BOOT_AREA, (char*)OSGetArenaHi() - 128, 128);
}

// 0x800316F8: halt the DSP and leave it in reset.
// Name from the official library, identified by use; not in the PS2 symbols.
void __OSStopAudioSystem() {
    unsigned short control;
    unsigned long start;

    DSP_CONTROL = (unsigned short)(DSP_INIT_CODE | DSP_HALT);
    AUDIO_DMA_CONTROL = AUDIO_DMA_CONTROL & ~0x8000;
    control = DSP_CONTROL;
    while (control & DSP_INIT_BUSY)
        control = DSP_CONTROL;
    control = DSP_CONTROL;
    while (control & DSP_DMA_BUSY)
        control = DSP_CONTROL;
    DSP_CONTROL = 0x8AC;
    DSP_MAIL_TO = 0;
    while (((DSP_MAIL_FROM_HIGH << 16) | DSP_MAIL_FROM_LOW) & 0x80000000)
        ;
    start = OSGetTick();
    while ((long)(OSGetTick() - start) < 44)
        ;
    DSP_CONTROL |= DSP_RESET;
    control = DSP_CONTROL;
    while (control & DSP_RESET)
        control = DSP_CONTROL;
}
}
