// Vexx (GJXP51) - smooth interpolation between two numbers
// Range: 0x8011750C - 0x801175EC (224 bytes, 2 functions). Built with -mps-float.
//
// Owns .rodata 0x8026D7A4-0x8026D7B4, so the constants of the first function must stay literals. The next constants in retail
// belong to functions that the original linker removed. Names are descriptive.

extern "C" {
extern const float lbl_8026D7CC; // 0.0
float x_sqrt__Ff(float);
float x_cos__Ff(float);
}

struct Interpolation {
    float m_value;    // 0
    float m_from;     // 4
    float m_to;       // 8
    float m_duration; // 12
    float m_elapsed;  // 16
};

extern "C" {
// 0x8011750C: from 'from' to 'to' along a cosine, faster at the start
float FloatCosBlend__Fffff(float from, float to, float time, float duration) {
    if (duration != 0.0f) {
        if (time < 0.0f)
            time = -time;
        if (duration < 0.0f)
            duration = -duration;
        float part = time / duration;
        if (part < 1.0f) {
            part = x_sqrt__Ff(part);
            to -= from;
            to = to * ((x_cos__Ff(part * 3.14159265f + 3.14159265f) + 1.0f) * 0.5f) + from;
        }
    }
    return to;
}

int Setup__20CCosineInterpolationFfff(Interpolation* self, float from, float to, float duration) {
    if (duration < lbl_8026D7CC)
        return 0;
    self->m_value = self->m_from = from;
    self->m_duration = duration;
    self->m_elapsed = lbl_8026D7CC;
    self->m_to = to;
    if (duration == lbl_8026D7CC)
        self->m_value = to;
    return 1;
}
}
