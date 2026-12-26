// Vexx (GJXP51) - erase of one 40-byte vector item
// Range: 0x80250488 - 0x802505B0
#include "game/x_vector.hpp"

struct Item40 { int words[10]; };

extern "C" {
// 0x80250488
Item40* erase__Q25x_std80vector_23CPlayerAttackDamageInfo_Q25x_std36allocator_23CPlayerAttackDamageInfo__FP23CPlayerAttackDamageInfo(x_std::vector<Item40>* self, Item40* position) { return self->erase(position); }
}
