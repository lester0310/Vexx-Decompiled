extern "C" {
extern int lbl_8031EAE0;
extern float lbl_8031EADC;
extern const float lbl_802819EC;
extern const float lbl_802819F0;
extern const float lbl_802819F4;
extern const float lbl_802819F8;

float ComputeAngleBetween__13CAngleBetweenCFv(void* sub);
void* Player__6CLevelCFi(void* level, int index);
int IsCloseToEdgeAndFacingAwayFromCenter__Q26Bosses5CSumoCFf(void* self, float arg);

static inline int ReadMode(const int* m, int isNull) {
    int v = 0;
    if (!isNull)
        v = *m;
    return v;
}

static inline int HasPtr(const void* p) {
    int v = 1;
    if (p == 0)
        v = 0;
    return v;
}

int DoBellyBounce__Q26Bosses5CSumoFv(char* self) {
    int* pMode = *(int**)(self + 0x144);
    int isNull = (pMode == 0);
    if (ReadMode(pMode, isNull) != 24 &&
        *(void**)(self + 0x640) != 0 &&
        ReadMode(pMode, isNull) != 22) {
        typedef int (*VFn1)(void*);
        char* vtbl = *(char**)(self + 0x260);
        if (((VFn1)*(void**)(vtbl + 0x6DC))(self + *(short*)(vtbl + 0x6D8)) == 0) {
            char* sub = self + 0x5E4;
            float dist = *(float*)(sub + 12);
            dist = (dist < lbl_802819EC) ? ComputeAngleBetween__13CAngleBetweenCFv(sub) : dist;
            if (dist < lbl_802819F0) {
                if (lbl_8031EAE0 == 0) {
                    float limit = lbl_802819F4;
                    lbl_8031EAE0 = 1;
                    lbl_8031EADC = limit * limit;
                }
                char* player = (char*)Player__6CLevelCFi(*(void**)(self + 0x58), 0);
                float dx = *(float*)(self + 72) - *(float*)(player + 72);
                float dz = *(float*)(self + 80) - *(float*)(player + 80);
                if (dx * dx + dz * dz < lbl_8031EADC) {
                    int res = IsCloseToEdgeAndFacingAwayFromCenter__Q26Bosses5CSumoCFf(self, lbl_802819F8);
                    if (res == 0) {
                        pMode = *(int**)(self + 0x144);
                        if (HasPtr(pMode)) {
                            pMode[9] = res;
                        }
                        typedef int (*VFn2)(void*, int);
                        vtbl = *(char**)(self + 0x260);
                        return ((VFn2)*(void**)(vtbl + 0x264))(self + *(short*)(vtbl + 0x260), 24);
                    }
                }
            }
        }
    }
    return 0;
}
}
