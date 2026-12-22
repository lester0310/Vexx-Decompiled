// Vexx (GJXP51) - sphere_zero
// Address: 0x8012ECDC - 0x8012ECF8, 1 function.

extern "C" {
// 0x8012ECDC (28 bytes): Zero__6sphereFv — zero four floats loaded once from
// the rodata label (retail store order descending); volatile pins the order.
extern float lbl_8027018C;

void Zero__6sphereFv(void* self) {
    float zero = lbl_8027018C;
    volatile float* s = (volatile float*)self;
    s[3] = zero;
    s[2] = zero;
    s[1] = zero;
    s[0] = zero;
}
}
