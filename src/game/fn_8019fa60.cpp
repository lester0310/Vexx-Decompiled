extern "C" {
int fn_8019E9F4(void* self, void* a1, void* a2, void* a3, float dt);
void fn_8019DA14(void* self, void* a1, void* a2, void* a3, float dt);
void fn_801A02D0(void* self, void* a1, float val);

static inline bool HasPtr(const void* p) {
    return p != 0;
}

static inline bool HasFlag8(const char* p) {
    return (*(const unsigned int*)(p + 0x34) & 8) != 0;
}

int fn_8019FA60(char* self, char* a1, void* a2, char* a3, float dt) {
    int ret = 0;
    if (fn_8019E9F4(self, a1, a2, a3, dt) != 0)
        return ret;

    int state = 0;
    if (a3 != 0) {
        ret = (*(int*)(a3 + 0x7C0) == *(int*)(a1 + 0x28C));
    } else {
        ret = 1;
    }

    fn_8019DA14(self, a1, a2, a3, dt);

    if (a3 != 0) {
        state = *(int*)(a3 + 0x7BC);
        if (HasPtr(*(void**)(a1 + 0x288)) && a3 != *(char**)(self + 0x358)) {
            ret = 1;
        }
    }

    if (ret == 0 && a3 != 0 && HasFlag8(a3)) {
        switch (state) {
        case 3:
            fn_801A02D0(self, a1, *(float*)(self + 0x38C));
            break;
        case 4:
        case 7:
            fn_801A02D0(self, a1, *(float*)(self + 0x38C));
            break;
        case 8:
            fn_801A02D0(self, a1, *(float*)(self + 0x388));
            break;
        }
    }
    return ret;
}
}
