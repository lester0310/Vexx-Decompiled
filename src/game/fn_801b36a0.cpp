extern "C" {
extern const float lbl_80281E98;
extern const float lbl_80281E9C;
float ComputeAngleBetween__13CAngleBetweenCFv(void*);
void DoBellyBounce__Q26Bosses5CSumoFv(void*);

void EnterModeAfterCollisionWithPlayer__Q26Bosses5CSumoFR6CActor(char* self) {
    int* pMode = *(int**)(self + 0x144);
    int mode = 0;
    if (pMode != 0)
        mode = *pMode;

    if (mode == 24) {
        char* sub = self + 0x5E4;
        float val = *(float*)(sub + 0xC);
        val = (val < lbl_80281E98) ? ComputeAngleBetween__13CAngleBetweenCFv(sub) : val;
        if (val < lbl_80281E9C)
            *(int*)(self + 0x634) = 1;
    } else {
        DoBellyBounce__Q26Bosses5CSumoFv(self);
    }
}
}
