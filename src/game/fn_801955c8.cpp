extern "C" {
extern const float lbl_8027CDA4;

void fn_8017A820(void*, int);
float fn_801994E8(void*);

static inline float GetModeField(const char* self) {
    const char* mode = *(const char* const*)(self + 0x144);
    if (mode != 0)
        return *(const float*)(mode + 0x10);
    return lbl_8027CDA4;
}

void fn_801955C8(char* self) {
    if (*(int*)(self + 0x84C) == 0) {
        fn_8017A820(self, 1);
        return;
    }

    float val = fn_801994E8(self);
    float zero = lbl_8027CDA4;
    int cond = (val <= zero);
    if (cond || GetModeField(self) > *(float*)(self + 0x44C)) {
        typedef void (*Fn)(void*, int);
        char* vt = *(char**)(self + 0x260);
        ((Fn)*(void**)(vt + 0x264))(self + *(short*)(vt + 0x260), 1);
    }
}
}
