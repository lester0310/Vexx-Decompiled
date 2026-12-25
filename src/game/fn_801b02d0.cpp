extern "C" {
extern const float lbl_802815E8;
extern const float lbl_802815EC;
void* Player__6CLevelCFi(void* level, int index);

static inline float GetModeTime(const char* self) {
    const char* mode = *(const char* const*)(self + 0x144);
    if (mode != 0)
        return *(const float*)(mode + 0x10);
    return lbl_802815E8;
}

void AdvanceIdleMode__Q26Bosses6CMummyFf(char* self) {
    void* player = Player__6CLevelCFi(*(void**)(self + 0x58), 0);
    float* p512 = *(float**)((char*)player + 0x200);
    int cond = (p512 == 0 || p512[1] <= lbl_802815E8);
    if (cond == 0 && *(int*)(self + 0x580) != 0) {
        if (GetModeTime(self) > lbl_802815EC) {
            typedef void (*Fn)(void*, int);
            char* vt = *(char**)(self + 0x260);
            ((Fn)*(void**)(vt + 0x264))(self + *(short*)(vt + 0x260), 13);
        }
    }
}
}
