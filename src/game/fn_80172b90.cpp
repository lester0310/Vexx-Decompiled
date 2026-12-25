// 0x80172B90: player object region-exit handling
extern "C" {
extern const float lbl_8027A3D8;

static inline void CallVirtual260(void* self, int arg) {
    char* vtable = *reinterpret_cast<char**>(static_cast<char*>(self) + 0x260);
    short offset = *reinterpret_cast<short*>(vtable + 0x260);
    typedef void (*Func)(void*, int);
    Func func = *reinterpret_cast<Func*>(vtable + 0x264);
    func(static_cast<char*>(self) + offset, arg);
}

void ShockedAdvance__13CPlayerObjectFR6CActorf(void* self) {
    char* p = static_cast<char*>(self);
    char* physics = *reinterpret_cast<char**>(p + 0x144);
    float limit;
    if (physics != 0) {
        limit = *reinterpret_cast<float*>(physics + 0x10);
    } else {
        limit = lbl_8027A3D8;
    }

    if (limit > *reinterpret_cast<float*>(p + 0x508)) {
        char* sub = *reinterpret_cast<char**>(p + 0x200);
        int flag = 0;
        if (sub == 0 || *reinterpret_cast<float*>(sub + 4) <= lbl_8027A3D8) {
            flag = 1;
        }

        if (flag != 0) {
            char* physics1 = *reinterpret_cast<char**>(p + 0x144);
            int has1 = physics1 != 0;
            if (has1 != 0) {
                *reinterpret_cast<int*>(physics1 + 0x24) = 0;
            }
            int newArg = 108;
            if (*reinterpret_cast<int*>(p + 0x84C) == 0) {
                newArg = 124;
            }
            CallVirtual260(self, newArg);
            char* physics2 = *reinterpret_cast<char**>(p + 0x144);
            int has2 = physics2 != 0;
            if (has2 != 0) {
                *reinterpret_cast<int*>(physics2 + 0x24) = 0;
            }
        } else {
            CallVirtual260(self, 1);
        }
    }
}
}
