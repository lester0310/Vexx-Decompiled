// Vexx (GJXP51) - Dolphin memory card library: serial number
// Range: 0x8001F388 - 0x8001F44C
// Built with CodeWarrior GC/1.2.5n. Written from the retail disassembly.

#include "game/platform_card_types.hpp"

extern "C" {
// 0x8001F388: folds the identity of a card into 64 bits
// Name from the official library, identified by use; not in the PS2 symbols.
s32 CARDGetSerialNo(s32 channel, unsigned long long* serial) {
    CardControl* card;
    CardId* id;
    int i;
    unsigned long long code;
    s32 result;
    if (channel < 0 || channel >= 2)
        return CARD_FATAL;
    result = __CARDGetControlBlock(channel, &card);
    if (result < 0)
        return result;
    id = (CardId*)card->workArea;
    code = 0;
    for (i = 0; i < 32; i += 8)
        code ^= *(unsigned long long*)&id->serial[i];
    *serial = code;
    return __CARDPutControlBlock(card, CARD_READY);
}
}
