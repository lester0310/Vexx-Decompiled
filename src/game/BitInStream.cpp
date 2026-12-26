// Vexx (GJXP51) - aux_memory_test
// INFERRED: the file name, from the class.
// Address: 0x8012D97C - 0x8012D9A4, 1 function.

extern "C" {
// 0x8012D97C (40 bytes): __ct__12CBitInStreamFPCUci
void* __ct__12CBitInStreamFPCUci(void* self, void* buf, int bits) {
    int* p = (int*)self;
    p[0] = 0;
    p[1] = bits;
    p[2] = (bits + 7) >> 3;
    ((void**)self)[3] = buf;
    ((void**)self)[4] = buf;
    return self;
}
}
