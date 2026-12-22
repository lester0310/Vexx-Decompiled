// Vexx (GJXP51) - Dolphin memory card library: deleting files
// Range: 0x8001ECF4 - 0x8001EEA8
// Built with CodeWarrior GC/1.2.5n. Written from the retail disassembly.

#include "game/platform_card_types.hpp"

extern "C" {
// 0x8001ECF4: the directory is written; free the blocks
static void fn_8001ECF4(s32 channel, s32 result) {
    CardControl* card;
    CardCallback callback;
    card = &lbl_80300F00[channel];
    callback = card->apiCallback;
    card->apiCallback = 0;
    if (result < 0)
        goto error;
    result = fn_8001B890(channel, card->startBlock, callback);
    if (result < 0)
        goto error;
    return;
error:
    fn_8001B308(card, result);
    if (callback)
        callback(channel, result);
}

// 0x8001ED98
s32 fn_8001ED98(s32 channel, const char* name, CardCallback callback) {
    CardControl* card;
    s32 number;
    s32 result;
    CardEntry* dir;
    CardEntry* entry;
    result = fn_8001B250(channel, &card);
    if (result < 0)
        return result;
    result = fn_8001DED4(card, name, &number);
    if (result < 0)
        return fn_8001B308(card, result);
    if (fn_8001E1F0(card, number))
        return fn_8001B308(card, CARD_BUSY);
    dir = fn_8001B9D8(card);
    entry = &dir[number];
    card->startBlock = entry->startBlock;
    fn_8003C3E8(entry, 0xFF, sizeof(CardEntry));
    card->apiCallback = callback ? callback : fn_8001A308;
    result = fn_8001BB78(channel, fn_8001ECF4);
    if (result < 0)
        fn_8001B308(card, result);
    return result;
}
}
