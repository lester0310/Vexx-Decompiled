// Vexx (GJXP51) - Electricute: distances
// Range: 0x801C204C - 0x801C20CC (128 bytes, 1 function)
// Built with -mps-float. Owns .rodata 0x80282F40-0x80282F50, so the constants must stay literals.
#include "game/enemies_electricute.hpp"

extern "C" {
// 0x801C204C (128 bytes)
void fn_801C204C(int construct, int priority) {
    if (priority == 0xFFFF && construct != 0) {
        lbl_8031EB84 = 0;
        const_cast<float&>(lbl_8031EB88) = Square(5.0f);
        const_cast<float&>(lbl_8031EB8C) = Square(9.0f);
        const_cast<float&>(lbl_8031EB90) = lbl_8031EB8C;
        const_cast<float&>(lbl_8031EB94) = Square(7.0f);
        const_cast<float&>(lbl_8031EB98) = Square(1.5f);
    }
}
}
