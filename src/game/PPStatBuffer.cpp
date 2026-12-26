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

// No code of the game reads these
extern "C" {
extern const char lbl_8026FB28[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_8026FB54[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_8026FB70[] = "Bad profiling stat saved";
extern const char lbl_8026FB8C[] = "Asking for wrong profile stat.";
extern const char lbl_8026FBAC[] = "Timer%d = %2.4f\n";
extern const char lbl_8026FBC0[] = "Timer%d = %6d\n";
extern const char lbl_8026FBD0[] = "Attempt to index past particle profile buffers.";
extern const double lbl_8026FC00 = 0.0625;
extern const double lbl_8026FC08 = 0.0;  // INFERRED: retail has 8 bytes of 0 here
}
