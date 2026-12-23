// Vexx (GJXP51) - Steps from one value to another: a vector blend, a cosine interpolation and a linear map
// Range: 0x801171C0 - 0x80117414 (596 bytes, 3 functions)
//
// Owns .rodata 0x8026D768-0x8026D788, so the constants must stay literals.
#include "game/actor_motion_math.hpp"

inline int Largest(int a, int b) { return a < b ? b : a; }
inline float Smallest(float a, float b) { return a <= b ? a : b; }

// Goes a part of the way from one vector to another, as often as there are steps.
vector3 BlendVectors(float part, const vector3& from, const vector3& to, int steps) {
    if (part == 0.0f)
        return from;
    if (part == 1.0f)
        return to;
    steps = Largest(1, steps);
    vector3 result = to;
    result -= from;
    float done = 0.0f;
    float rest = 1.0f;
    for (; steps > 0; steps--) {
        float step = part * rest;
        done += step;
        rest -= step;
    }
    result *= done;
    result += from;
    return result;
}

// Goes from one value to another along a cosine curve.
class CCosineInterpolation {
public:
    float Update(float dt);

    float m_value;    // 0
    float m_from;     // 4
    float m_to;       // 8
    float m_duration; // 12
    float m_time;     // 16
};

// Part of the way (0 to 1) for a part of the time (0 to 1)
inline float CosineEase(float part, float to) {
    float cosine = x_cos__Ff(3.1415927f + part * 3.1415927f);
    if (cosine <= -0.999f)
        return 0.0f;
    if (cosine >= 0.999f)
        return to;
    return (cosine + to) * 0.5f;
}

float CCosineInterpolation::Update(float dt) {
    static const float kFrom = 0.0f;
    static const float kTo = 1.0f;
    if (m_time >= m_duration)
        return m_to;
    m_time += dt;
    m_time = Smallest(m_time, m_duration);
    float part = Smallest(m_time / m_duration, kTo);
    m_value = CosineEase(part, kTo) * (m_to - m_from) + m_from;
    return m_value;
}

// The line through two points
float MapLinear(float x0, float y0, float x1, float y1, float x) {
    return (x - x0) * ((y1 - y0) / (x1 - x0)) + y0;
}
