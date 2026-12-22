// Vexx (GJXP51) - engine_static_init_80124038
// Address: 0x80124038 - 0x801240EC, 2 functions.

extern "C" {
extern void* fn_8012ECAC(void*);
extern char lbl_8030AABC[];
extern char lbl_8030AAD0[];
extern char lbl_8030AAE4[];
extern char lbl_8030AAF8[];
extern char lbl_8030AB0C[];
extern char lbl_8030AB20[];
extern char lbl_8030AB34[];

// 0x80124038 (136 bytes): fn_80124038 — reset seven 20-byte fog buffers
// (each zeroed by fn_8012ECAC, five ints), gated on a2 == 0xFFFF and
// a1 != 0. The 0xFFFF constant materializes as li+ori (unsigned 16-bit
// lever); the two nested guards both branch to the shared exit, matching
// retail's cmpw/bne + cmpwi/beq shape. The seven buffer addresses are
// each a lis/addi pair feeding r3.
void fn_80124038(int a1, int a2) {
    if (a2 == 0xFFFF) {
        if (a1 != 0) {
            fn_8012ECAC(lbl_8030AABC);
            fn_8012ECAC(lbl_8030AAD0);
            fn_8012ECAC(lbl_8030AAE4);
            fn_8012ECAC(lbl_8030AAF8);
            fn_8012ECAC(lbl_8030AB0C);
            fn_8012ECAC(lbl_8030AB20);
            fn_8012ECAC(lbl_8030AB34);
        }
    }
}

// 0x801240C0 (44 bytes): fn_801240C0 — wrapper: fn_80124038(1, 0xFFFF).
void fn_801240C0() {
    fn_80124038(1, 0xFFFF);
}
}
