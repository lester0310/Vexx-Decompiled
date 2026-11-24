extern "C" {
extern int lbl_8031EAE0;
extern float lbl_8031EADC;
extern const float lbl_802819EC;
extern const float lbl_802819F0;
extern const float lbl_802819F4;
extern const float lbl_802819F8;

float fn_801D3288(void* sub);
void* Player__6CLevelCFi(void* level, int index);
int fn_801B1A48(void* self, float arg);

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

int fn_801B18CC(char* self) {
    int* pMode = *(int**)(self + 0x144);
    int isNull = (pMode == 0);

    if (ReadMode(pMode, isNull) == 24)
        return 0;

    if (*(void**)(self + 0x640) == 0)
        return 0;

    if (ReadMode(pMode, isNull) == 22)
        return 0;

    typedef int (*VFn1)(void*);
    char* vtbl = *(char**)(self + 0x260);
    short offset1 = *(short*)(vtbl + 0x6D8);
    VFn1 fn1 = *(VFn1*)(vtbl + 0x6DC);
    if (fn1(self + offset1) != 0)
        return 0;

    char* sub = self + 0x5E4;
    float dist;
    if (*(float*)(sub + 12) < lbl_802819EC) {
        dist = fn_801D3288(sub);
    } else {
        dist = *(float*)(sub + 12);
    }

    if (dist >= lbl_802819F0)
        return 0;

    if (lbl_8031EAE0 == 0) {
        lbl_8031EAE0 = 1;
        float limit = lbl_802819F4;
        lbl_8031EADC = limit * limit;
    }

    void* level = *(void**)(self + 0x58);
    char* player = (char*)Player__6CLevelCFi(level, 0);

    float pz = *(float*)(player + 80);
    float sz = *(float*)(self + 80);
    float dz = sz - pz;
    float dz2 = dz * dz;

    float sx = *(float*)(self + 72);
    float px = *(float*)(player + 72);
    float dx = sx - px;
    float d2 = dx * dx + dz2;

    if (d2 >= lbl_8031EADC)
        return 0;

    if (fn_801B1A48(self, lbl_802819F8) != 0)
        return 0;

    pMode = *(int**)(self + 0x144);
    if (HasPtr(pMode)) {
        pMode[9] = 0;
    }

    typedef void (*VFn2)(void*, int);
    vtbl = *(char**)(self + 0x260);
    short offset2 = *(short*)(vtbl + 0x260);
    VFn2 fn2 = *(VFn2*)(vtbl + 0x264);
    fn2(self + offset2, 24);
    return 1;
}
}
