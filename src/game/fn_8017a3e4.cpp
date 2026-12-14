// Vexx (GJXP51) - Span Area 1: fn_8017a3e4
// Address: 0x8017A3E4 - 0x8017A524 (size 0x140)
// Symbol: fn_8017A3E4 (fn_8017A3E4)

extern "C" {
extern const float lbl_8027A644;

static inline void CallUpdate(char* self, char* table, int mode) {
    short offset = *(short*)(table + 0x260);
    void (*method)(void*, int) = *(void (**)(void*, int))(table + 0x264);
    method(self + offset, mode);
}

int fn_8017A3E4(char* self) {
    if (*(int*)(self + 0x854) != 0) {
        return 0;
    }

    unsigned int flags = *(unsigned int*)(self + 0xA70);
    int mode;
    char* table;
    if (flags & 2) {
        mode = 28;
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
        table = *(char**)(self + 0x260);
        // Modes 10, 31 and 29 share this call. The fallback shares only the return.
    dispatch:
        CallUpdate(self, table, mode);
    updated:
        return 1;
    }

    if (flags & 1) {
        int carrying = 1;
        if (*(int*)(self + 0xD30) == 0)
            carrying = 0;
        do {} while (0); // Keep the carrying flag separate from its branch.
        if (carrying) {
            table = *(char**)(self + 0x260);
            mode = 10;
            goto dispatch;
        }
        if (*(int*)(self + 0x3844) != 0) {
            table = *(char**)(self + 0x260);
            mode = 31;
            goto dispatch;
        }
        if (*(float*)(self + 0x844) < *(float*)(self + 0x2D4) &&
            *(int*)(self + 0x8AC) != 2) {
            table = *(char**)(self + 0x260);
            mode = 29;
            goto dispatch;
        }
        CallUpdate(self, *(char**)(self + 0x260), 28);
        goto updated;
    }

    return 0;
}
}
