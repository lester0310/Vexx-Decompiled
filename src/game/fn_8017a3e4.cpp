// NONMATCHING: 71/80 instructions (+36 bytes)
// BLOCKER: register-matrix
// NOTES: block placement; branch targets shift from 0x18

// Vexx (GJXP51) - Span Area 1: fn_8017a3e4
// Address: 0x8017A3E4 - 0x8017A524 (size 0x140)
// Symbol: fn_8017A3E4 (fn_8017A3E4)

extern "C" {
extern const float lbl_8027A644;

static inline __attribute__((always_inline)) void CallUpdate(char* self, int mode) {
    char* table = *(char**)(self + 0x260);
    short offset = *(short*)(table + 0x260);
    void (*method)(void*, int) = *(void (**)(void*, int))(table + 0x264);
    method(self + offset, mode);
}

int fn_8017A3E4(char* self) {
    if (*(int*)(self + 0x854) != 0) {
        return 0;
    }

    unsigned int flags = *(unsigned int*)(self + 0xA70);
    if (flags & 2) {
        int mode = 28;
        if (*(int*)(self + 0x8AC) != 2) {
            mode = 85;
            int same = 0;
            if (*(float*)(self + 0x5A4) == lbl_8027A644) {
                same = *(float*)(self + 0x5A8) == lbl_8027A644;
            }
            if (same == 0 && *(int*)(self + 0xB0C) == 0) {
                mode = 37;
            }
        }
        CallUpdate(self, mode);
        return 1;
    }

    if (flags & 1) {
        if (*(int*)(self + 0xD30) != 0) {
            CallUpdate(self, 10);
            return 1;
        }
        if (*(int*)(self + 0x3844) != 0) {
            CallUpdate(self, 31);
            return 1;
        }
        if (*(float*)(self + 0x844) < *(float*)(self + 0x2D4) &&
            *(int*)(self + 0x8AC) != 2) {
            CallUpdate(self, 29);
            return 1;
        }
        CallUpdate(self, 28);
        return 1;
    }

    return 0;
}
}
