
extern "C" {
extern const float lbl_80281E58;

void* Player__6CLevelCFi(void* level, int index);
void fn_801B0EDC(void* self, float arg);

static inline bool HasPtr(const void* p) {
    return p != 0;
}

void fn_801B2FCC(char* self, float arg) {
    volatile char pad[4];
    char* player = (char*)Player__6CLevelCFi(*(void**)(self + 0x58), 0);
    float* p512 = *(float**)(player + 0x200);
    int dead = (p512 == 0 || p512[1] <= lbl_80281E58);
    if (dead != 0) {
        int* m = *(int**)(self + 0x144);
        int* m2 = m;
        bool missing = (m == 0);
        int cur = 0;
        if (!missing)
            cur = *m2;
        if (cur != 1) {
            int cur2 = 0;
            if (!missing)
                cur2 = *m2;
            if (cur2 != 25) {
                if (HasPtr(m)) {
                    m[9] = 0;
                }
                typedef void (*VFn)(void*, int);
                char* vt = *(char**)(self + 0x260);
                ((VFn)*(void**)(vt + 0x264))(self + *(short*)(vt + 0x260), 25);
            }
        }
    }
    fn_801B0EDC(self, arg);
}
}
