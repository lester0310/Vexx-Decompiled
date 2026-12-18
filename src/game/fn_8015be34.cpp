struct Pair { int x, y; };

extern "C" {
    int fn_8015C440(void*, void*, float*);
    float x_frand__Fff(float, float);
    void x_sincos__FfRfRf(float, float*, float*);
    const float& max__H1Zf_5x_stdRCX01T1_RCX01(const float&, const float&);
}

extern "C" void fn_8015BE34(char* self) {
    struct Frame { float outVal, s, c, f, minVal; int rest[4]; } frame;
    frame.outVal = 0.0f;
    int active = 1;
    if (!*(int*)(self + 728)) active = 0;
    if (!active) {
        return;
    }

    if (fn_8015C440(self, self + 140, &frame.outVal) == 0) {
        return;
    }

    int idx = *(int*)(self + 708);
    int scaled = idx * 32;
    int next = idx + 1;
    *(int*)(self + 708) = next;
    int offset = 228 + scaled;

    float size = x_frand__Fff(0.2f, 0.4f);
    // Form the record pointer after the random draw.
    do {} while (0);
    char* p = self + offset;
    size = (size + size) * (2.0f - *(float*)(self + 136));
    *(float*)(p + 12) = size;

    if (*(float*)(self + 140) < 0.5f) {
        *(float*)(p + 12) += size;
    }

    if (*(float*)(self + 140) >= 2.0f) {
        *(Pair*)p = *(Pair*)(self + 712);
    } else {
        float angle = x_frand__Fff(4.71238899f, 6.28318531f);
        float speed = x_frand__Fff(0.05f, 0.07f);

        x_sincos__FfRfRf(angle, &frame.s, &frame.c);
        float vx = speed * frame.c;
        float vy = speed * frame.s;
        *(float*)(p + 0) = vx;
        *(float*)(p + 4) = vy;
    }

    *(float*)(p + 4) += x_frand__Fff(-0.015f, 0.015f);
    *(float*)(p + 0) += x_frand__Fff(-0.015f, 0.015f);

    if (*(float*)(self + 140) <= 2.0f) {
        *(float*)(p + 8) = x_frand__Fff(0.8f, 1.1f);
    } else {
        float r = x_frand__Fff(0.1f, 0.4f);
        *(float*)(p + 8) = (1.0f - *(float*)(self + 136)) * 0.5f + r;
    }

    float base = 0.9f;
    float denominator = (2.0f - *(float*)(p + 12)) * 1.5f;
    *(float*)(p + 24) = base;
    *(float*)(p + 16) = base / denominator;
    *(float*)(p + 20) = x_frand__Fff(0.2f, 0.5f);
    *(float*)(p + 28) = x_frand__Fff(0.05f, 0.16f) * (2.0f - *(float*)(self + 136));

    float rate = 60.0f / frame.outVal;
    if (*(float*)(self + 140) <= 2.0f) {
        *(float*)(self + 724) = 0.001f;
    } else {
        frame.f = (1.0f / rate) * (*(float*)(self + 136) + 0.2f);
        frame.minVal = 0.01f;

        *(float*)(self + 724) = max__H1Zf_5x_stdRCX01T1_RCX01(frame.f, frame.minVal);
    }
}
