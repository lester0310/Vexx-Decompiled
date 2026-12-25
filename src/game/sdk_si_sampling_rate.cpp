// Vexx (GJXP51) - Dolphin serial interface sampling rate
// Range: 0x80038B74 - 0x80038C7C
// Built with CodeWarrior GC/1.2.5n. Written from the retail disassembly.

struct PollingRate {
    unsigned short lines;
    unsigned char count;
};

extern "C" {
int OSDisableInterrupts();
int OSRestoreInterrupts(int);
unsigned VIGetTvFormat();
void OSReport(const char*, ...);
void SISetXY(unsigned, unsigned);
void SISetSamplingRate(unsigned rate);

unsigned lbl_803205C0;  // requested rate

// Lines between polls, and polls per frame, for each rate.
PollingRate lbl_802A4388[12] = {
    {246, 2}, {15, 18}, {30, 9}, {44, 6}, {52, 5}, {65, 4}, {87, 3}, {87, 3}, {87, 3}, {131, 2}, {131, 2}, {131, 2},
};
PollingRate palRates[12] = {
    {296, 2}, {15, 21}, {29, 11}, {45, 7}, {52, 6}, {63, 5}, {78, 4}, {104, 3}, {104, 3}, {104, 3}, {104, 3}, {156, 2},
};

// Name from the official library, identified by use; not in the PS2 symbols.
void SISetSamplingRate(unsigned rate) {
    PollingRate* table;
    if (rate > 11)
        rate = 11;
    int enabled = OSDisableInterrupts();
    lbl_803205C0 = rate;
    switch (VIGetTvFormat()) {
    case 0:
    case 2:
    case 5:
        table = lbl_802A4388;
        break;
    case 1:
        table = palRates;
        break;
    default:
        OSReport("SISetSamplingRate: unknown TV format. Use default.");
        rate = 0;
        table = lbl_802A4388;
        break;
    }
    SISetXY((((volatile unsigned short*)0xCC002000)[54] & 1 ? 2 : 1) * table[rate].lines, table[rate].count);
    OSRestoreInterrupts(enabled);
}

// Name from the official library, identified by use; not in the PS2 symbols.
void SIRefreshSamplingRate() { SISetSamplingRate(lbl_803205C0); }
}
