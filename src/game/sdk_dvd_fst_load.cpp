// Vexx (GJXP51) - Dolphin SDK: DVD file table loader
// Range: 0x800244BC - 0x800246FC
// Built with CodeWarrior GC/1.2.5n. Written from the retail disassembly.

#include "game/platform_dvd_types.hpp"

extern "C" {
extern u32 lbl_80320408;                // step
extern DvdBootBlock* lbl_8032040C;
extern DvdDiskId* lbl_80320410;
u8 lbl_80302238[64];                    // holds an aligned boot block
DvdCommand lbl_80302278;

// 0x800244BC
// Name from the official library, identified by use; not in the PS2 symbols.
static void cb_800244BC(s32 result, DvdCommand* command) {
    if (result > 0) {
        switch (lbl_80320408) {
        case 0:
            lbl_80320408 = 1;
            DVDReadAbsAsyncForBS(command, lbl_8032040C, 32, 0x420, cb_800244BC);
            break;
        case 1:
            lbl_80320408 = 2;
            DVDReadAbsAsyncForBS(command, lbl_8032040C->tableAddress, (s32)ROUND_UP_32(lbl_8032040C->tableLength),
                        (s32)lbl_8032040C->tablePosition, cb_800244BC);
            break;
        }
    } else {
        if (result == -1)
            return;
        if (result == -4) {
            lbl_80320408 = 0;
            DVDReset();
            DVDReadDiskID(command, lbl_80320410, cb_800244BC);
        }
    }
}

// 0x80024594: loads the file table when a debugger started the game
// Name from the official library, identified by use; not in the PS2 symbols.
void __fstLoad() {
    DvdBootInfo* bootInfo;
    DvdDiskId* id;
    u8 idBuffer[63];
    void* arenaHigh;
    arenaHigh = OSGetArenaHi();
    lbl_80320410 = (DvdDiskId*)ROUND_UP_32(idBuffer);
    lbl_8032040C = (DvdBootBlock*)ROUND_UP_32(lbl_80302238);
    DVDReset();
    DVDReadDiskID(&lbl_80302278, lbl_80320410, cb_800244BC);
    while (DVDGetDriveStatus() != 0)
        ;
    bootInfo = (DvdBootInfo*)0x80000000;
    id = &bootInfo->id;
    bootInfo->tableAddress = lbl_8032040C->tableAddress;
    bootInfo->tableMaximumLength = lbl_8032040C->tableMaximumLength;
    memcpy(id, lbl_80320410, 32);
    OSReport("\n");
    OSReport("  Game Name ... %c%c%c%c\n", id->gameName[0], id->gameName[1], id->gameName[2], id->gameName[3]);
    OSReport("  Company ..... %c%c\n", id->company[0], id->company[1]);
    OSReport("  Disk # ...... %d\n", id->diskNumber);
    OSReport("  Game ver .... %d\n", id->version);
    OSReport("  Streaming ... %s\n", (bootInfo->id.streaming == 0) ? "OFF" : "ON");
    OSReport("\n");
    OSSetArenaHi(lbl_8032040C->tableAddress);
}
}
