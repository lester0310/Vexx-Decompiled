// Vexx (GJXP51) - Span Area 1: fn_8015be34
// Address: 0x8015BE34 - 0x8015C108 (size 0x2D4)
// Symbol: fn_8015BE34 (fn_8015BE34)

extern "C" {
    int fn_8015C440(void*, void*, float*);
    float x_frand__Fff(float, float);
    void x_sincos__FfRfRf(float, float*, float*);
    const float& max__H1Zf_5x_stdRCX01T1_RCX01(const float&, const float&);
}

extern "C" void fn_8015BE34(char* self) {
    float outVal = 0.0f;
    if (*(int*)(self + 728) == 0) {
        return;
    }

    if (fn_8015C440(self, self + 140, &outVal) == 0) {
        return;
    }

    int idx = *(int*)(self + 708);
    *(int*)(self + 708) = idx + 1;
    char* p = (self + 144) + (idx << 5);

    float f1 = x_frand__Fff(0.2f, 0.4f);
    f1 = (f1 + f1) * ((2.0f - *(float*)(self + 136)) * 0.5f);
    *(float*)(p + 12) = f1;

    if (*(float*)(self + 140) < 0.5f) {
        *(float*)(p + 12) += f1;
    }

    if (*(float*)(self + 140) > 2.0f) {
        *(int*)(p + 0) = *(int*)(self + 712);
        *(int*)(p + 4) = *(int*)(self + 716);
    } else {
        float angle = x_frand__Fff(4.71239f, 6.28319f);
        float speed = x_frand__Fff(0.05f, 0.07f);
        float s, c;
        x_sincos__FfRfRf(angle, &s, &c);
        *(float*)(self + 712) = speed * c;
        *(float*)(p + 4) = speed * s;
    }

    *(float*)(p + 4) += x_frand__Fff(-0.015f, 0.015f);
    *(float*)(p + 0) += x_frand__Fff(-0.015f, 0.015f);

    if (*(float*)(self + 140) <= 2.0f) {
        *(float*)(p + 8) = x_frand__Fff(0.8f, 1.1f);
    } else {
        float r = x_frand__Fff(0.1f, 0.4f);
        *(float*)(p + 8) = (1.0f - *(float*)(self + 136)) * 0.5f + r;
    }

    float f0 = (2.0f - *(float*)(p + 12)) * 1.5f;
    *(float*)(p + 24) = 0.9f;
    *(float*)(p + 16) = 0.9f / f0;
    *(float*)(p + 20) = x_frand__Fff(0.2f, 0.5f);
    *(float*)(p + 28) = x_frand__Fff(0.05f, 0.16f) * (2.0f - *(float*)(self + 136));

    float f12 = 60.0f / outVal;
    if (*(float*)(self + 140) <= 2.0f) {
        *(float*)(self + 724) = 0.001f;
    } else {
        float f = (1.0f / f12) * (*(float*)(self + 136) + 0.2f);
        float minVal = 0.01f;
        *(float*)(self + 724) = max__H1Zf_5x_stdRCX01T1_RCX01(f, minVal);
    }
}
