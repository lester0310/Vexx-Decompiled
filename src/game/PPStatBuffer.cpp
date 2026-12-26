// Vexx (GJXP51) - particle_stat_buffer
// INFERRED: the file name, from the class.
// Address: 0x8012BD28 - 0x8012BD70, 1 function.

struct StatBuffer {
    int field0;
    int field4;
    char data[128];
    int field88;
};

extern "C" {
extern void* x_memset__FPvii(void*, int, int);

// 0x8012BD28 (72 bytes): __ct__13CPPStatBufferFv — CPPStatBuffer ctor (suggested name):
// zero self[0] and self[0x88], then memset(self+8, 0, 128); returns self.
void* __ct__13CPPStatBufferFv(StatBuffer* self) {
    self->field0 = self->field88 = 0;
    x_memset__FPvii(self->data, 0, sizeof(self->data));
    return self;
}
}
