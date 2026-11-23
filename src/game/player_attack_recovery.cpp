struct Slot16 {
    int active;
    float x, y, z;
};

extern "C" {
extern const float lbl_8027BEE8;
extern const float lbl_8027BEEC;

void fn_80180E90(char* self) {
    int* pMode = *(int**)(self + 0x144);
    int isNull = (pMode == 0);
    int m1 = 0;
    if (!isNull)
        m1 = *pMode;
    if (m1 != 64) {
        int m2 = 0;
        if (!isNull)
            m2 = *pMode;
        if (m2 != 63)
            return;
    }

    if (*(float*)(self + 0xC9C) <= lbl_8027BEE8)
        return;

    Slot16* slot = 0;
    Slot16* arr = (Slot16*)(self + 0xC4C);
    for (int i = 0; i < 5; i++) {
        if (arr[i].active == 0) {
            slot = &arr[i];
            break;
        }
    }

    if (slot != 0) {
        float z = lbl_8027BEEC;
        slot->active = 1;
        slot->z = z;
        slot->y = z;
        slot->x = z;
        *(float*)(self + 0xC9C) = z;

        typedef void (*VFn)(void*, int);
        char* vt = *(char**)(self + 0x260);
        ((VFn)*(void**)(vt + 0x264))(self + *(short*)(vt + 0x260), 64);
    }
}
}
