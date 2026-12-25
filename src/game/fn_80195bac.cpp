extern "C" {
void CalculateAirborneMovement__13CPlayerObjectFfi(void* self, int);
void fn_801979FC(void* self);

void CancelJumpAdvance__13CPlayerObjectFR6CActorf(void* self) {
    if ((*(unsigned int*)((char*)self + 0xa6c) & 1) != 0) {
        CalculateAirborneMovement__13CPlayerObjectFfi(self, 0);
    }
    if (*(int*)((char*)self + 0xa34) != 0) {
        if (*(int*)((char*)self + 0x84c) != 0) {
            void* vtbl = *(void**)((char*)self + 0x260);
            typedef void (*VFunc)(void*, int);
            short off = *(short*)((char*)vtbl + 0x260);
            VFunc fn = *(VFunc*)((char*)vtbl + 0x264);
            fn((char*)self + off, 1);
        } else if (*(int*)((char*)self + 0x8ac) == 1) {
            fn_801979FC(self);
        } else {
            void* vtbl = *(void**)((char*)self + 0x260);
            typedef void (*VFunc)(void*, int);
            short off = *(short*)((char*)vtbl + 0x260);
            VFunc fn = *(VFunc*)((char*)vtbl + 0x264);
            fn((char*)self + off, 0x1e);
        }
    }
}
}
