// Vexx (GJXP51) - aux_memory_test
// Address: 0x8012D97C - 0x8012D9A4, 1 function.

extern "C" {
// 0x8012D97C (40 bytes): fn_8012D97C
void* fn_8012D97C(void* self, void* buf, int bits) {
    int* p = (int*)self;
    p[0] = 0;
    p[1] = bits;
    p[2] = (bits + 7) >> 3;
    ((void**)self)[3] = buf;
    ((void**)self)[4] = buf;
    return self;
}
}
