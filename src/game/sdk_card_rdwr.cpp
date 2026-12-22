// Vexx (GJXP51) - Dolphin memory card library: raw transfers
// Range: 0x800206AC - 0x8002092C
// Built with CodeWarrior GC/1.2.5n. Written from the retail disassembly.

#include "game/platform_card_types.hpp"

extern "C" {
// 0x800206AC: a part was read
static void fn_800206AC(s32 channel, s32 result) {
    CardControl* card;
    CardCallback callback;
    card = &lbl_80300F00[channel];
    if (result < 0)
        goto error;
    card->transferred += 512;
    card->address += 512;
    card->buffer = (u8*)card->buffer + 512;
    if (--card->repeat <= 0)
        goto error;
    result = fn_8001AE4C(channel, fn_800206AC);
    if (result < 0)
        goto error;
    return;
error:
    if (card->apiCallback == 0)
        fn_8001B308(card, result);
    callback = card->transferCallback;
    if (callback) {
        card->transferCallback = 0;
        callback(channel, result);
    }
}

// 0x80020788
s32 fn_80020788(s32 channel, u32 address, s32 length, void* target, CardCallback callback) {
    CardControl* card;
    card = &lbl_80300F00[channel];
    if (!card->attached)
        return CARD_NO_CARD;
    card->transferCallback = callback;
    card->repeat = (int)((u32)length / 512);
    card->address = address;
    card->buffer = target;
    return fn_8001AE4C(channel, fn_800206AC);
}

// 0x800207EC: a part was written
static void fn_800207EC(s32 channel, s32 result) {
    CardControl* card;
    CardCallback callback;
    card = &lbl_80300F00[channel];
    if (result < 0)
        goto error;
    card->transferred += 128;
    card->address += 128;
    card->buffer = (u8*)card->buffer + 128;
    if (--card->repeat <= 0)
        goto error;
    result = fn_8001AF80(channel, fn_800207EC);
    if (result < 0)
        goto error;
    return;
error:
    if (card->apiCallback == 0)
        fn_8001B308(card, result);
    callback = card->transferCallback;
    if (callback) {
        card->transferCallback = 0;
        callback(channel, result);
    }
}

// 0x800208C8
s32 fn_800208C8(s32 channel, u32 address, s32 length, void* source, CardCallback callback) {
    CardControl* card;
    card = &lbl_80300F00[channel];
    if (!card->attached)
        return CARD_NO_CARD;
    card->transferCallback = callback;
    card->repeat = (int)((u32)length / 128);
    card->address = address;
    card->buffer = source;
    return fn_8001AF80(channel, fn_800207EC);
}
}
