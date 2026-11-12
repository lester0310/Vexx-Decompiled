// NONMATCHING: 248/252 instructions (+16 bytes)
// BLOCKER: codegen
// NOTES: ## fn_80189790

struct V3 {
    float x;
    float y;
    float z;
};

extern "C" {
extern char lbl_8031E410[12];
extern const float lbl_8027C330;
extern float lbl_802A7A28;
extern const float lbl_802A7AB0;
}

#define CALL_VIRTUAL(self, value) \
    do { \
        char* a_ = *reinterpret_cast<char**>((self) + 0xA4); \
        char* b_ = *reinterpret_cast<char**>(a_ + 0xC); \
        char* c_ = *reinterpret_cast<char**>(b_ + 8); \
        char* table_ = *reinterpret_cast<char**>(c_ + 0x34); \
        short offset_ = *reinterpret_cast<short*>(table_ + 0x10); \
        void (*fn_)(char*, float) = *reinterpret_cast<void (**)(char*, float)>(table_ + 0x14); \
        fn_(c_ + offset_, value); \
    } while (0)

// 0x80189790
extern "C" void fn_80189790(char* self)
{
    char* base = self + 0xF68;
    int zero = 0;
    *reinterpret_cast<int*>(base + 0x54) = zero;
    *reinterpret_cast<V3*>(self + 0x37E0) = *reinterpret_cast<V3*>(lbl_8031E410);

    CALL_VIRTUAL(self, lbl_802A7A28);

    *reinterpret_cast<int*>(self + 0x35AC) = 0x80000;
    V3 v;
    v.x = lbl_8027C330;
    v.y = lbl_8027C330;
    v.z = lbl_8027C330;
    *reinterpret_cast<V3*>(self + 0x35A0) = v;

    float f = lbl_802A7AB0;
    *reinterpret_cast<float*>(self + 0x36C0) = f;
    *reinterpret_cast<int*>(self + 0xE20) = zero;
    *reinterpret_cast<float*>(self + 0x35B4) = f;

    CALL_VIRTUAL(self, lbl_802A7A28);
}
