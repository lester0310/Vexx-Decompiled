extern "C" {
extern int lbl_8031EB1C;
extern float lbl_8031EB18;
extern float lbl_8031EB64;
extern const float lbl_802829F4;
extern const float lbl_802829F8;
extern const float lbl_802829FC;

void* Player__6CLevelCFi(void* level, int index);
void fn_801D3518(void* sub, void* player);
float ComputeAngleBetween__13CAngleBetweenCFv(void* sub);
void AttemptAttack__Q26Bosses12CMonsterYabuFv(void* self);

void AdvanceApproachMode__Q26Bosses12CMonsterYabuFf(char* self) {
    if (lbl_8031EB1C == 0) {
        float* pDst = &lbl_8031EB18;
        float r = lbl_802829F4;
        lbl_8031EB1C = 1;
        *pDst = r * r;
    }

    char* target = self + 0x53C;
    char* player = (char*)Player__6CLevelCFi(*(void**)(self + 0x58), 0);
    float dx = *(float*)(self + 0x48) - *(float*)(player + 0x48);
    float dz = *(float*)(self + 0x50) - *(float*)(player + 0x50);
    float distSq = dx * dx + dz * dz;

    fn_801D3518(target, Player__6CLevelCFi(*(void**)(self + 0x58), 0));

    float* sub640 = (float*)(self + 0x640);
    if (sub640[3] > sub640[2] || distSq < lbl_8031EB18) {
        if (distSq < lbl_8031EB64) {
            char* sub = self + 0x680;
            float val = *(float*)(sub + 0xC);
            val = (val < lbl_802829F8) ? ComputeAngleBetween__13CAngleBetweenCFv(sub) : val;
            if (val < lbl_802829FC) {
                typedef void (*VFn)(void*, int);
                char* vt = *(char**)(self + 0x260);
                ((VFn)*(void**)(vt + 0x264))(self + *(short*)(vt + 0x260), 7);
            }
        }
    } else {
        AttemptAttack__Q26Bosses12CMonsterYabuFv(self);
    }
}
}
