// Vexx (GJXP51) - particle_stat_buffer
// Address: 0x8012BD28 - 0x8012BD70, 1 function.

extern "C" {
extern void x_memset__FPvii(void*, int, int);

// 0x8012BD28 (72 bytes): fn_8012BD28 — CPPStatBuffer ctor (suggested name):
// zero self[0] and self[0x88], then memset(self+8, 0, 128); returns self.
// The memset destination is computed after the first store so the scheduler
// interleaves it like retail (store 0, addi, store 0x88, li, li, bl).
void* fn_8012BD28(void* self) {
    volatile int* p = (volatile int*)self;
    p[0] = 0;
    char* buf = (char*)self + 8;
    p[34] = 0;
    x_memset__FPvii(buf, 0, 128);
    return self;
}
}
