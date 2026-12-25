struct V3 {
    float x;
    float y;
    float z;
};

extern "C" {
extern char fPLAYER_POS_RELATIVE_TO_HAND_MIDPOINT_DEFAULT[12];
extern const float lbl_8027C330;
extern float fPLAYER_COLL_SPHERE_HEAD_RADIUS;
extern const float fPLAYER_MONKEYBAR_PROBE_LENGTH;
}

static inline void CALL_VIRTUAL(char* self, float value)
{
    char* a_ = *reinterpret_cast<char**>(self + 0xA4);
    char* b_ = *reinterpret_cast<char**>(a_ + 0xC);
    char* c_ = *reinterpret_cast<char**>(b_ + 8);
    char* table_ = *reinterpret_cast<char**>(c_ + 0x34);
    short offset_ = *reinterpret_cast<short*>(table_ + 0x10);
    void (*fn_)(char*, float) = *reinterpret_cast<void (**)(char*, float)>(table_ + 0x14);
    fn_(c_ + offset_, value);
}

// Virtual call through self->0xA4->0xC->8; caller supplies the 0xA4 read.
static inline void CALL_A(char* a_, float value)
{
    char* b_ = *reinterpret_cast<char**>(a_ + 0xC);
    char* c_ = *reinterpret_cast<char**>(b_ + 8);
    char* table_ = *reinterpret_cast<char**>(c_ + 0x34);
    short offset_ = *reinterpret_cast<short*>(table_ + 0x10);
    void (*fn_)(char*, float) = *reinterpret_cast<void (**)(char*, float)>(table_ + 0x14);
    fn_(c_ + offset_, value);
}

// 0x80189790
extern "C" void MonkeyBarForwardExit__13CPlayerObjectFR6CActor(char* self)
{
    char* base = self + 0xF68;
    int zero = 0;
    *reinterpret_cast<int*>(base + 0x54) = zero;
    *reinterpret_cast<V3*>(self + 0x37E0) = *reinterpret_cast<V3*>(fPLAYER_POS_RELATIVE_TO_HAND_MIDPOINT_DEFAULT);

    CALL_VIRTUAL(self, fPLAYER_COLL_SPHERE_HEAD_RADIUS);

    *reinterpret_cast<int*>(base + 0x2644) = 0x80000;
    V3 v;
    V3* pv = &v;
    pv->x = lbl_8027C330;
    pv->y = lbl_8027C330;
    pv->z = lbl_8027C330;
    int* d = reinterpret_cast<int*>(self + 0x35A0);
    d[0] = reinterpret_cast<int*>(&v)[0];
    d[1] = reinterpret_cast<int*>(&v)[1];
    d[2] = reinterpret_cast<int*>(&v)[2];

    float f = fPLAYER_MONKEYBAR_PROBE_LENGTH;
    *reinterpret_cast<float*>(self + 0x35B4) = f;
    char* a = *reinterpret_cast<char**>(self + 0xA4);
    *reinterpret_cast<int*>(self + 0xE20) = zero;
    *reinterpret_cast<float*>(self + 0x36C0) = f;
    float k = fPLAYER_COLL_SPHERE_HEAD_RADIUS;

    CALL_A(a, k);
}
