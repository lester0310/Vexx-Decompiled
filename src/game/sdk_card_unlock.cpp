// Vexx (GJXP51) - Dolphin memory card library: unlocking a card with the DSP
// Range: 0x8001F44C - 0x800206AC
// Built with CodeWarrior GC/1.2.5n. Written from the retail disassembly.

#include "game/platform_card_types.hpp"

extern "C" {
// DSP program that answers the card's challenge.
u16 lbl_802A0620[176] __attribute__((aligned(32))) = {
    0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
    0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0021, 0x02FF, 0x0021,
    0x1306, 0x1203, 0x1204, 0x1305, 0x0092, 0x00FF, 0x0088, 0xFFFF,
    0x0089, 0xFFFF, 0x008A, 0xFFFF, 0x008B, 0xFFFF, 0x8F00, 0x02BF,
    0x0088, 0x16FC, 0xDCD1, 0x16FD, 0x0000, 0x16FB, 0x0001, 0x02BF,
    0x008E, 0x25FF, 0x0380, 0xFF00, 0x0294, 0x0027, 0x02BF, 0x008E,
    0x1FDF, 0x24FF, 0x0240, 0x0FFF, 0x0098, 0x0400, 0x009A, 0x0010,
    0x0099, 0x0000, 0x8E00, 0x02BF, 0x0094, 0x02BF, 0x8644, 0x02BF,
    0x0088, 0x16FC, 0xDCD1, 0x16FD, 0x0003, 0x16FB, 0x0001, 0x8F00,
    0x02BF, 0x008E, 0x0380, 0xCDD1, 0x0294, 0x0048, 0x27FF, 0x0380,
    0x0001, 0x0295, 0x005A, 0x0380, 0x0002, 0x0295, 0x8000, 0x029F,
    0x0048, 0x0021, 0x8E00, 0x02BF, 0x008E, 0x25FF, 0x02BF, 0x008E,
    0x25FF, 0x02BF, 0x008E, 0x25FF, 0x02BF, 0x008E, 0x00C5, 0xFFFF,
    0x0340, 0x0FFF, 0x1C9F, 0x02BF, 0x008E, 0x00C7, 0xFFFF, 0x02BF,
    0x008E, 0x00C6, 0xFFFF, 0x02BF, 0x008E, 0x00C0, 0xFFFF, 0x02BF,
    0x008E, 0x20FF, 0x0340, 0x0FFF, 0x1F5F, 0x02BF, 0x008E, 0x21FF,
    0x02BF, 0x008E, 0x23FF, 0x1205, 0x1206, 0x029F, 0x80B5, 0x0021,
    0x27FC, 0x03C0, 0x8000, 0x029D, 0x0088, 0x02DF, 0x27FE, 0x03C0,
    0x8000, 0x029C, 0x008E, 0x02DF, 0x2ECE, 0x2CCF, 0x00F8, 0xFFCD,
    0x00F9, 0xFFC9, 0x00FA, 0xFFCB, 0x26C9, 0x02C0, 0x0004, 0x029D,
    0x009C, 0x02DF, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
    0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
};

struct DecodeParameters {
    u8* input;
    u32 inputLength;
    u32 aramAddress;
    u8* output;
};

u32 lbl_8031FE68 = 1;

static inline int nextRandom() {
    lbl_8031FE68 = lbl_8031FE68 * 1103515245 + 12345;
    return (int)((unsigned int)(lbl_8031FE68 / 65536) % 32768);
}

static inline void seedRandom(unsigned int seed) { lbl_8031FE68 = seed; }

static inline u32 shiftRight(u32 data, u32 count) {
    u32 bit;
    u32 work;
    u32 i;
    work = data;
    for (i = 0; i < count; i++) {
        bit = ~(work ^ (work >> 7) ^ (work >> 15) ^ (work >> 23));
        work = (work >> 1) | ((bit << 30) & 0x40000000);
    }
    return work;
}

static inline u32 shiftLeft(u32 data, u32 count) {
    u32 bit;
    u32 work;
    u32 i;
    work = data;
    for (i = 0; i < count; i++) {
        bit = ~(work ^ (work << 7) ^ (work << 15) ^ (work << 23));
        work = (work << 1) | ((bit >> 30) & 0x00000002);
    }
    return work;
}

// 0x8001F44C: reverses the bits of a word
// Name from the official library, identified by use; not in the PS2 symbols.
u32 bitrev(u32 data) {
    u32 result;
    u32 i;
    u32 k = 0;
    u32 j = 1;
    result = 0;
    for (i = 0; i < 32; i++) {
        if (i > 15) {
            if (i == 31) {
                result |= (data & (1 << 31)) >> 31;
            } else {
                result |= (data & (1 << i)) >> j;
                j += 2;
            }
        } else {
            result |= (data & (1 << i)) << (31 - i - k);
            k++;
        }
    }
    return result;
}

// 0x8001F5B8: reads from a locked card
// Name from the official library, identified by use; not in the PS2 symbols.
s32 ReadArrayUnlock(s32 channel, u32 data, void* buffer, s32 length, int mode) {
    CardControl* card;
    int error;
    u8 command[5];
    card = &lbl_80300F00[channel];
    if (!EXISelect(channel, 0, 4))
        return CARD_NO_CARD;
    data &= 0xFFFFF000;
    memset(command, 0, 5);
    command[0] = 0x52;
    if (mode == 0) {
        command[1] = (u8)((data >> 29) & 0x3);
        command[2] = (u8)((data >> 21) & 0xFF);
        command[3] = (u8)((data >> 19) & 0x3);
        command[4] = (u8)((data >> 12) & 0x7F);
    } else {
        command[1] = (u8)((data >> 24) & 0xFF);
        command[2] = (u8)((data >> 16) & 0xFF);
    }
    error = 0;
    error |= !EXIImmEx(channel, command, 5, 1);
    error |= !EXIImmEx(channel, (u8*)card->workArea + sizeof(CardId), card->latency, 1);
    error |= !EXIImmEx(channel, buffer, length, 0);
    error |= !EXIDeselect(channel);
    return error ? CARD_NO_CARD : CARD_READY;
}

// 0x8001F6FC: a random length of at least four bytes
// Name from the official library, identified by use; not in the PS2 symbols.
s32 DummyLen() {
    u32 tick;
    u32 shift = 1;
    s32 length;
    u32 count = 0;
    tick = OSGetTick();
    seedRandom(tick);
    length = nextRandom();
    length &= 0x1F;
    length += 1;
    while (length < 4 && count < 10) {
        tick = OSGetTick();
        length = (s32)(tick << shift);
        shift++;
        if (shift > 16)
            shift = 1;
        seedRandom((u32)length);
        length = nextRandom();
        length &= 0x1F;
        length += 1;
        count++;
    }
    if (length < 4)
        length = 4;
    return length;
}

static void InitCallback(void* task);
static void DoneCallback(void* task);

static inline u32 firstAddress() {
    u32 tick;
    u32 address;
    tick = OSGetTick();
    seedRandom(tick);
    address = 0x7FEC8000;
    address |= nextRandom();
    address &= 0xFFFFF000;
    return address;
}

// 0x8001F7C0: unlocks a card and reads its identity
// Name from the official library, identified by use; not in the PS2 symbols.
s32 __CARDUnlock(s32 channel, u8* id) {
    u32 first;
    u32 physicalProgram; // the DSP reads memory by physical address
    u32 work;
    u32 bit;
    u8* input;
    u32 challenge1;
    u32 data;
    u8 buffer[64];
    s32 length;
    u8* output;
    u32 id2;
    u32 id0;
    u32* words;
    u32 id1;
    CardControl* card;
    s32 dummy;
    DspTask* task;
    u32 count;
    u32 challenge0;
    u32 address;
    DecodeParameters* parameters;
    card = &lbl_80300F00[channel];
    task = &card->task;
    parameters = (DecodeParameters*)card->workArea;
    input = (u8*)&parameters[1]; // the question and answer follow the parameters
    input = (u8*)(((u32)input + 31) & ~31);
    output = input + 32;

    address = firstAddress();
    dummy = DummyLen();
    length = dummy;
    if (ReadArrayUnlock(channel, address, buffer, length, 0) < 0)
        return CARD_NO_CARD;
    count = (u32)(dummy * 8 + 1);
    work = shiftRight(address, count);
    bit = ~(work ^ (work >> 7) ^ (work >> 15) ^ (work >> 23));
    first = (bit << 31) & 0x80000000;
    card->scramble = work | first;
    card->scramble = bitrev(card->scramble);
    dummy = DummyLen();
    length = 20 + dummy;
    data = 0;
    if (ReadArrayUnlock(channel, data, buffer, length, 1) < 0)
        return CARD_NO_CARD;
    words = (u32*)buffer;
    id0 = *words++;
    id1 = *words++;
    id2 = *words++;
    challenge0 = *words++;
    challenge1 = *words++;
    id0 = id0 ^ card->scramble;
    count = 32;
    work = shiftLeft(card->scramble, count);
    bit = ~(work ^ (work << 7) ^ (work << 15) ^ (work << 23));
    card->scramble = work | ((bit >> 31) & 0x00000001);
    id1 = id1 ^ card->scramble;
    count = 32;
    work = shiftLeft(card->scramble, count);
    bit = ~(work ^ (work << 7) ^ (work << 15) ^ (work << 23));
    card->scramble = work | ((bit >> 31) & 0x00000001);
    id2 = id2 ^ card->scramble;
    count = 32;
    work = shiftLeft(card->scramble, count);
    bit = ~(work ^ (work << 7) ^ (work << 15) ^ (work << 23));
    card->scramble = work | ((bit >> 31) & 0x00000001);
    challenge0 = challenge0 ^ card->scramble;
    count = 32;
    work = shiftLeft(card->scramble, count);
    bit = ~(work ^ (work << 7) ^ (work << 15) ^ (work << 23));
    card->scramble = work | ((bit >> 31) & 0x00000001);
    challenge1 = challenge1 ^ card->scramble;
    count = (u32)(dummy * 8);
    work = shiftLeft(card->scramble, count);
    bit = ~(work ^ (work << 7) ^ (work << 15) ^ (work << 23));
    card->scramble = work | ((bit >> 31) & 0x00000001);
    count = 32 + 1;
    work = shiftLeft(card->scramble, count);
    bit = ~(work ^ (work << 7) ^ (work << 15) ^ (work << 23));
    card->scramble = work | ((bit >> 31) & 0x00000001);

    *(u32*)&input[0] = challenge0;
    *(u32*)&input[4] = challenge1;
    parameters->input = input;
    parameters->inputLength = 8;
    parameters->output = output;
    parameters->aramAddress = 0;
    DCFlushRange(input, 8);
    DCInvalidateRange(output, 4);
    DCFlushRange(parameters, sizeof(DecodeParameters));
    task->priority = 255;
    physicalProgram = (u32)lbl_802A0620 - 0x80000000;
    task->programAddress = (u16*)physicalProgram;
    task->programLength = 0x160;
    task->programTarget = 0;
    task->initVector = 0x10;
    task->onInit = InitCallback;
    task->onResume = 0;
    task->onDone = DoneCallback;
    task->onRequest = 0;
    DSPAddTask(task);
    *(u32*)&id[0] = id0;
    *(u32*)&id[4] = id1;
    *(u32*)&id[8] = id2;
    return CARD_READY;
}

// 0x80020318: the DSP program started; send it the parameters
// Name from the official library, identified by use; not in the PS2 symbols.
static void InitCallback(void* data) {
    s32 channel;
    CardControl* card;
    DspTask* task;
    DecodeParameters* parameters;
    task = (DspTask*)data;
    for (channel = 0; channel < 2; ++channel) {
        card = &lbl_80300F00[channel];
        if ((DspTask*)&card->task == task)
            break;
    }
    parameters = (DecodeParameters*)card->workArea;
    DSPSendMailToDSP(0xFF000000);
    while (DSPCheckMailToDSP())
        ;
    DSPSendMailToDSP((u32)parameters);
    while (DSPCheckMailToDSP())
        ;
}

// 0x80020388: the DSP program ended; send the answer to the card
// Name from the official library, identified by use; not in the PS2 symbols.
static void DoneCallback(void* data) {
    u8 buffer[64];
    u8 status;
    u8* output;
    s32 dummy;
    u32 answer;
    u32 lower;
    u32 address;
    u8* input;
    CardControl* card;
    DspTask* task;
    u32 count;
    DecodeParameters* parameters;
    u32 work;
    u32 bit;
    s32 result;
    s32 channel;
    s32 length;
    task = (DspTask*)data;
    for (channel = 0; channel < 2; ++channel) {
        card = &lbl_80300F00[channel];
        if ((DspTask*)&card->task == task)
            break;
    }
    parameters = (DecodeParameters*)card->workArea;
    input = (u8*)&parameters[1]; // the question and answer follow the parameters
    input = (u8*)(((u32)input + 31) & ~31);
    output = input + 32;
    answer = *(u32*)output;
    dummy = DummyLen();
    length = dummy;
    address = (answer ^ card->scramble) & 0xFFFF0000;
    if (ReadArrayUnlock(channel, address, buffer, length, 1) < 0) {
        EXIUnlock(channel);
        __CARDMountCallback(channel, CARD_NO_CARD);
        return;
    }
    count = (u32)((4 + dummy + card->latency) * 8 + 1);
    work = shiftLeft(card->scramble, count);
    bit = ~(work ^ (work << 7) ^ (work << 15) ^ (work << 23));
    card->scramble = work | ((bit >> 31) & 0x00000001);
    dummy = DummyLen();
    length = dummy;
    lower = answer << 16;
    address = (lower ^ card->scramble) & 0xFFFF0000;
    if (ReadArrayUnlock(channel, address, buffer, length, 1) < 0) {
        EXIUnlock(channel);
        __CARDMountCallback(channel, CARD_NO_CARD);
        return;
    }
    result = __CARDReadStatus(channel, &status);
    if (!EXIProbe(channel)) {
        EXIUnlock(channel);
        __CARDMountCallback(channel, CARD_NO_CARD);
        return;
    }
    if (result == CARD_READY && !(status & 0x40)) {
        EXIUnlock(channel);
        result = CARD_IO_ERROR;
    }
    __CARDMountCallback(channel, result);
}
}
