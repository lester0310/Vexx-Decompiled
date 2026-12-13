struct Item32 {
    int f00;
    float f04;
    float f08;
    float age;
    float f10;
    float f14;
    float f18;
    float f1C;
};

extern "C" {
extern const float lbl_80275300; // 2.0f
extern const float lbl_80275304; // 0.001f
extern const float lbl_80275308; // 0.0f
extern const float lbl_8027530C; // 1.0f

const float& max__H1Zf_5x_stdRCX01T1_RCX01(const float& a, const float& b);
void fn_8015BE34(void* self);

void fn_8015BC3C(char* self, float dt) {
    Item32* it = (Item32*)(self + 0xE4);
    Item32* end = (Item32*)(self + (*(int*)(self + 0x2C4) * sizeof(Item32) + 0xE4));
    struct { float a1, b1, a2, b2, pad[4]; } frame;

    while (it != end) {
        it->age += dt;
        if (it->age > lbl_80275300) {
            Item32* nextEnd = end - 1;
            for (Item32* p = it + 1; p != end; ++p) {
                p[-1] = *p;
            }
            *(int*)(self + 0x2C4) -= 1;
            end = nextEnd;
        } else {
            it->f04 -= dt * it->f1C;
            frame.a1 = it->f18 - it->f10 * dt;
            frame.b1 = lbl_80275304;
            it->f18 = max__H1Zf_5x_stdRCX01T1_RCX01(frame.a1, frame.b1);

            frame.a2 = it->f14 * dt + it->f08;
            frame.b2 = lbl_80275304;
            it->f08 = max__H1Zf_5x_stdRCX01T1_RCX01(frame.a2, frame.b2);
            it++;
        }
    }

    float f12 = *(float*)(self + 0x8C);
    int cap = (f12 <= lbl_80275300) ? 15 : 10;
    if (*(int*)(self + 0x2D0) != 0 && *(int*)(self + 0x2C4) < cap) {
        if (*(float*)(self + 0x2D4) <= lbl_80275308 || f12 <= lbl_8027530C) {
            fn_8015BE34(self);
        } else {
            *(float*)(self + 0x2D4) -= dt;
        }
    }
}
}
