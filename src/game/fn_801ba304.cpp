extern "C" {
extern int lbl_8031EB14;
extern float lbl_8031EB10;
extern const float lbl_802829E8;
extern const float lbl_802829EC;
extern const float lbl_802829F0;

void* Player__6CLevelCFi(void* level, int index);
float ComputeAngleBetween__13CAngleBetweenCFv(void*);

void DetectPlayerAttack__Q26Bosses12CMonsterYabuFv(char* self) {
    if (lbl_8031EB14 == 0) {
        float* pDst = &lbl_8031EB10;
        float r = lbl_802829E8;
        lbl_8031EB14 = 1;
        *pDst = r * r;
    }

    char* player = (char*)Player__6CLevelCFi(*(void**)(self + 0x58), 0);
    int state = *(int*)(player + 0x7BC);
    if (state == 0)
        return;

    int* pMode = *(int**)(self + 0x144);
    int mode = 0;
    if (pMode != 0)
        mode = *pMode;
    if (mode != 4)
        return;

    if (state != 4 && state != 7)
        return;

    float dx = *(float*)(self + 0x48) - *(float*)(player + 0x48);
    float dz = *(float*)(self + 0x50) - *(float*)(player + 0x50);
    if (dx * dx + dz * dz <= lbl_8031EB10) {
        char* sub = self + 0x680;
        float val = *(float*)(sub + 0xC);
        val = (val < lbl_802829EC) ? ComputeAngleBetween__13CAngleBetweenCFv(sub) : val;
        if (val < lbl_802829F0) {
            typedef void (*VFn)(void*, int);
            char* vt = *(char**)(self + 0x260);
            ((VFn)*(void**)(vt + 0x264))(self + *(short*)(vt + 0x260), 7);
        }
    }
}
}
