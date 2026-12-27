// Vexx (GJXP51) - Dolphin SDK: graphics performance counters
// Range: 0x8002F458 - 0x8002FE4C
// Built with CodeWarrior GC/1.2.5n. Written from the retail disassembly.

#include "game/platform_gx_types.hpp"

extern "C" {
// 0x8002F458: chooses what the two counters measure
// Name from the official library, identified by use; not in the PS2 symbols.
void GXSetGPMetric(int source0, int source1) {
    switch (gx->perfSource0) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 34:
        SEND_TRANSFORM_REGISTER(0x1006, 0);
        break;
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
    case 16:
    case 17:
    case 18:
    case 19:
    case 20:
    case 21:
    case 22:
    case 23:
    case 24:
    case 25:
    case 26:
        SEND_PIXEL_REGISTER(0x23000000);
        break;
    case 27:
    case 28:
    case 29:
    case 30:
    case 31:
    case 32:
    case 33:
        SEND_PIXEL_REGISTER(0x24000000);
        break;
    case 35:
        break;
    }
    switch (gx->perfSource1) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 21:
        SEND_PIXEL_REGISTER(0x67000000);
        break;
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
    case 16:
        SET_FIELD(gx->perfSelect, 4, 4, 0);
        gxPipe.b = 8;
        gxPipe.b = 0x20;
        gxPipe.w = gx->perfSelect;
        break;
    case 17:
    case 18:
    case 19:
    case 20:
        __cpReg[3] = 0;
        break;
    case 22:
        break;
    }
    gx->perfSource0 = source0;
    switch (gx->perfSource0) {
    case 0:
        SEND_TRANSFORM_REGISTER(0x1006, 0x273);
        break;
    case 1:
        SEND_TRANSFORM_REGISTER(0x1006, 0x14A);
        break;
    case 2:
        SEND_TRANSFORM_REGISTER(0x1006, 0x16B);
        break;
    case 3:
        SEND_TRANSFORM_REGISTER(0x1006, 0x84);
        break;
    case 4:
        SEND_TRANSFORM_REGISTER(0x1006, 0xC6);
        break;
    case 5:
        SEND_TRANSFORM_REGISTER(0x1006, 0x210);
        break;
    case 6:
        SEND_TRANSFORM_REGISTER(0x1006, 0x252);
        break;
    case 7:
        SEND_TRANSFORM_REGISTER(0x1006, 0x231);
        break;
    case 8:
        SEND_TRANSFORM_REGISTER(0x1006, 0x1AD);
        break;
    case 9:
        SEND_TRANSFORM_REGISTER(0x1006, 0x1CE);
        break;
    case 34:
        SEND_TRANSFORM_REGISTER(0x1006, 0x21);
        break;
    case 10:
        SEND_TRANSFORM_REGISTER(0x1006, 0x153);
        break;
    case 11:
        SEND_PIXEL_REGISTER(0x2300AE7F);
        break;
    case 12:
        SEND_PIXEL_REGISTER(0x23008E7F);
        break;
    case 13:
        SEND_PIXEL_REGISTER(0x23009E7F);
        break;
    case 14:
        SEND_PIXEL_REGISTER(0x23001E7F);
        break;
    case 15:
        SEND_PIXEL_REGISTER(0x2300AC3F);
        break;
    case 16:
        SEND_PIXEL_REGISTER(0x2300AC7F);
        break;
    case 17:
        SEND_PIXEL_REGISTER(0x2300ACBF);
        break;
    case 18:
        SEND_PIXEL_REGISTER(0x2300ACFF);
        break;
    case 19:
        SEND_PIXEL_REGISTER(0x2300AD3F);
        break;
    case 20:
        SEND_PIXEL_REGISTER(0x2300AD7F);
        break;
    case 21:
        SEND_PIXEL_REGISTER(0x2300ADBF);
        break;
    case 22:
        SEND_PIXEL_REGISTER(0x2300ADFF);
        break;
    case 23:
        SEND_PIXEL_REGISTER(0x2300AE3F);
        break;
    case 24:
        SEND_PIXEL_REGISTER(0x2300A27F);
        break;
    case 25:
        SEND_PIXEL_REGISTER(0x2300A67F);
        break;
    case 26:
        SEND_PIXEL_REGISTER(0x2300AA7F);
        break;
    case 27:
        SEND_PIXEL_REGISTER(0x2402C0C6);
        break;
    case 28:
        SEND_PIXEL_REGISTER(0x2402C16B);
        break;
    case 29:
        SEND_PIXEL_REGISTER(0x2402C0E7);
        break;
    case 30:
        SEND_PIXEL_REGISTER(0x2402C108);
        break;
    case 31:
        SEND_PIXEL_REGISTER(0x2402C129);
        break;
    case 32:
        SEND_PIXEL_REGISTER(0x2402C14A);
        break;
    case 33:
        SEND_PIXEL_REGISTER(0x2402C1AD);
        break;
    case 35:
        break;
    }
    gx->perfSource1 = source1;
    switch (gx->perfSource1) {
    case 0:
        SEND_PIXEL_REGISTER(0x67000042);
        break;
    case 1:
        SEND_PIXEL_REGISTER(0x67000084);
        break;
    case 2:
        SEND_PIXEL_REGISTER(0x67000063);
        break;
    case 3:
        SEND_PIXEL_REGISTER(0x67000129);
        break;
    case 8:
        SEND_PIXEL_REGISTER(0x67000252);
        break;
    case 21:
        SEND_PIXEL_REGISTER(0x67000021);
        break;
    case 4:
        SEND_PIXEL_REGISTER(0x6700014B);
        break;
    case 5:
        SEND_PIXEL_REGISTER(0x6700018D);
        break;
    case 6:
        SEND_PIXEL_REGISTER(0x670001CF);
        break;
    case 7:
        SEND_PIXEL_REGISTER(0x67000211);
        break;
    case 9:
        SET_FIELD(gx->perfSelect, 4, 4, 2);
        gxPipe.b = 8;
        gxPipe.b = 0x20;
        gxPipe.w = gx->perfSelect;
        break;
    case 10:
        SET_FIELD(gx->perfSelect, 4, 4, 3);
        gxPipe.b = 8;
        gxPipe.b = 0x20;
        gxPipe.w = gx->perfSelect;
        break;
    case 11:
        SET_FIELD(gx->perfSelect, 4, 4, 4);
        gxPipe.b = 8;
        gxPipe.b = 0x20;
        gxPipe.w = gx->perfSelect;
        break;
    case 12:
        SET_FIELD(gx->perfSelect, 4, 4, 5);
        gxPipe.b = 8;
        gxPipe.b = 0x20;
        gxPipe.w = gx->perfSelect;
        break;
    case 13:
        SET_FIELD(gx->perfSelect, 4, 4, 6);
        gxPipe.b = 8;
        gxPipe.b = 0x20;
        gxPipe.w = gx->perfSelect;
        break;
    case 14:
        SET_FIELD(gx->perfSelect, 4, 4, 7);
        gxPipe.b = 8;
        gxPipe.b = 0x20;
        gxPipe.w = gx->perfSelect;
        break;
    case 15:
        SET_FIELD(gx->perfSelect, 4, 4, 9);
        gxPipe.b = 8;
        gxPipe.b = 0x20;
        gxPipe.w = gx->perfSelect;
        break;
    case 16:
        SET_FIELD(gx->perfSelect, 4, 4, 8);
        gxPipe.b = 8;
        gxPipe.b = 0x20;
        gxPipe.w = gx->perfSelect;
        break;
    case 17:
        __cpReg[3] = 2;
        break;
    case 18:
        __cpReg[3] = 3;
        break;
    case 19:
        __cpReg[3] = 4;
        break;
    case 20:
        __cpReg[3] = 5;
        break;
    case 22:
        break;
    }
    gx->bpSent = 0;
}

// 0x8002FCF0
// Name from the official library, identified by use; not in the PS2 symbols.
void GXReadGPMetric(u32* value0, u32* value1) {
    u32 counter0;
    u32 counter1;
    u32 counter2;
    u32 counter3;
    u32 low1;
    u32 high1;
    u32 low0;
    u32 high0;
    high0 = __cpReg[33];
    low0 = __cpReg[32];
    counter0 = (high0 << 16) | low0;
    high1 = __cpReg[35];
    low1 = __cpReg[34];
    counter1 = (high1 << 16) | low1;
    counter2 = ((u32)__cpReg[37] << 16) | __cpReg[36];
    counter3 = ((u32)__cpReg[39] << 16) | __cpReg[38];
    switch (gx->perfSource0) {
    case 10:
        *value0 = counter1 * 1000 / counter0;
        break;
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
    case 16:
    case 17:
    case 18:
    case 19:
    case 20:
    case 21:
    case 22:
    case 23:
    case 24:
    case 25:
    case 26:
    case 27:
    case 28:
    case 29:
    case 30:
    case 31:
    case 32:
    case 33:
    case 34:
        *value0 = counter0;
        break;
    case 35:
        *value0 = 0;
        break;
    default:
        *value0 = 0;
        break;
    }
    switch (gx->perfSource1) {
    case 0:
        *value1 = counter3 * 4;
        break;
    case 4:
        *value1 = counter2 + counter3 * 2;
        break;
    case 5:
        *value1 = counter2 * 3 + counter3 * 4;
        break;
    case 6:
        *value1 = counter2 * 5 + counter3 * 6;
        break;
    case 7:
        *value1 = counter2 * 7 + counter3 * 8;
        break;
    case 1:
    case 2:
    case 3:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
    case 16:
    case 21:
        *value1 = counter3;
        break;
    case 17:
    case 18:
    case 19:
    case 20:
        *value1 = counter2;
        break;
    case 22:
        *value1 = 0;
        break;
    default:
        *value1 = 0;
        break;
    }
}

// 0x8002FE3C: clears the counters
// Name from the official library, identified by use; not in the PS2 symbols.
void GXClearGPMetric() { __cpReg[2] = 4; }
}

// INFERRED: nothing reads these. The original linker removed the functions that used them, but not the data.
float lbl_802A1FA0[4] = {0.0f, 1.0f, 0.5f, 3.0f};
