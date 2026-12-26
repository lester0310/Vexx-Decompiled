// Vexx (GJXP51) - separate copies of inline functions that were first used by the skeletal meshes: the bit reader of skeleton_stream.cpp
// Range: 0x80245BF4 - 0x80245CBC (1 functions)

#include "game/shared_inlines.hpp"

extern "C" {
// 0x80245BF4 (200 bytes)
// Reads the next `bits` bits of a stream, lowest bit first.
// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
short ReadS16__12CBitInStreamFi(BitReader* self, int bits) {
    int value;
    switch (static_cast<unsigned int>(bits + self->bit) >> 3) {
    case 0:
        value = self->data[0];
        break;
    case 1:
        value = self->data[0] | self->data[1] << 8;
        break;
    case 2:
        value = self->data[0] | self->data[1] << 8 | self->data[2] << 16;
        break;
    default:
        value = 0;
        break;
    }
    int result = value >> self->bit & ~(-1 << bits);
    int end = bits + self->bit;
    self->data += end >> 3;
    self->left -= bits;
    self->bit = end & 7;
    return result;
}
}
