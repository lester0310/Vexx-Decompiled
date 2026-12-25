extern "C" {
extern const float lbl_80281A08;
extern const float lbl_80281A0C;
extern const float lbl_80281A10;
extern const float lbl_80281A14;
extern const float lbl_80281A18;
extern const float lbl_80281A1C;

void* Player__6CLevelCFi(void* level, int index);
void SetTargets__10CGeneralAiFP6CActor(void* self, void* player);
int x_rand2__Fii(int lo, int hi);
void* __cl__Ct8safe_ptr1Z6CActor(void* sp);
float SignedDistanceToBoundary__7CRegionCFRC7vector3(void* actor, const void* pos);
float ComputeAngleBetween__13CAngleBetweenCFv(void* sub);
int DoBellyBounce__Q26Bosses5CSumoFv(void* self);

static inline bool IsExpired(const float* timer) {
    return timer[3] > timer[2];
}

void AdvanceApproachMode__Q26Bosses5CSumoFf(char* self) {
    SetTargets__10CGeneralAiFP6CActor(self, Player__6CLevelCFi(*(void**)(self + 0x58), 0));

    typedef void (*VFn)(void*, int);
    if (*(float*)(self + 0x620) > lbl_80281A08 ||
        (*(int*)(self + 0x5C0) > 0 && x_rand2__Fii(0, 99) <= *(int*)(self + 0x5C0))) {
        const float* pLim = &lbl_80281A0C;
        void* actor = __cl__Ct8safe_ptr1Z6CActor(self + 0x580);
        float dist = SignedDistanceToBoundary__7CRegionCFRC7vector3(actor, self + 0x48);
        if (dist > *pLim) {
            char* sub = self + 0x5E4;
            float val = *(float*)(sub + 0xC);
            val = (val < lbl_80281A10) ? ComputeAngleBetween__13CAngleBetweenCFv(sub) : val;
            if (val > lbl_80281A14 && val < lbl_80281A18) {
                *(int*)(self + 0x638) = 1;
                char* vt = *(char**)(self + 0x260);
                ((VFn)*(void**)(vt + 0x264))(self + *(short*)(vt + 0x260), 13);
                return;
            }
        }
    }

    if (DoBellyBounce__Q26Bosses5CSumoFv(self) != 0)
        return;

    if (IsExpired((const float*)(self + 0x604))) {
        char* vt = *(char**)(self + 0x260);
        ((VFn)*(void**)(vt + 0x264))(self + *(short*)(vt + 0x260), 22);
    } else if (IsExpired((const float*)(self + 0x5F4))) {
        char* vt = *(char**)(self + 0x260);
        ((VFn)*(void**)(vt + 0x264))(self + *(short*)(vt + 0x260), 13);
    } else if (IsExpired((const float*)(self + 0x614))) {
        char* sub = self + 0x5E4;
        float val = *(float*)(sub + 0xC);
        val = (val < lbl_80281A10) ? ComputeAngleBetween__13CAngleBetweenCFv(sub) : val;
        if (val < lbl_80281A1C) {
            char* vt = *(char**)(self + 0x260);
            ((VFn)*(void**)(vt + 0x264))(self + *(short*)(vt + 0x260), 20);
        }
    }
}
}
