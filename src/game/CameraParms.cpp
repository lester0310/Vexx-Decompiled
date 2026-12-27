// Vexx (GJXP51) - steps from one value to another, for the cameras: vectors, numbers, angles and cosine curves
// Range: 0x801171C0 - 0x801175EC (1068 bytes, 7 functions). Built with -mps-float. The file name is from the PS2 build.
//
// Owns .rodata 0x8026D768-0x8026D7D0, so all constants must stay literals.
#include "game/actor_motion_math.hpp"
#include "game/cosine_interpolation.hpp"

// INFERRED: nothing reads these. They are the constants of the parameters of the follow camera once more (follow_camera_parameters.cpp), perhaps of a separate copy
// of their constructor that the original linker removed.
extern const float lbl_8026D6F4[11] = {3.2f, 4.0f, 6.0f, 0.5f, 0.003f, 0.0f, 2.0f, 0.05f, -2.0f, -3.0f, 0.8f};

// Strings of the inline functions in x_debug.hpp, not used in this build
extern "C" {
extern const char lbl_8026D720[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_8026D74C[] = "OS HALTED in DebugHalt()\n";
}

inline int Largest(int a, int b) { return a < b ? b : a; }
inline float Smallest(float a, float b) { return a <= b ? a : b; }

// 0x801171C0 (320 bytes)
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

extern "C" {
// 0x80117414 (96 bytes): goes a part of the way in each step, and stops when it is close
void FloatBlend__FffRffi(float* result, int steps, float current, float target, float fraction) {
    steps = Largest(1, steps);
    const float limit = 0.001f;
    while (steps > 0) {
        float difference = target - current;
        float distance = difference < 0.0f ? -difference : difference;
        if (distance < limit) {
            current = target;
            break;
        }
        current += difference * fraction;
        --steps;
    }
    *result = current;
}

// Constants of functions that the original linker removed
extern const float lbl_8026D790[] = {0.001f, 0.0f, 0.016666668f, 1.0f};

// 0x80117474 (152 bytes): the same for an angle, the short way round
void RadianBlend__FffRffi(float current, float target, float fraction, float* result, int steps) {
    float value = current;
    steps = Largest(1, steps);
    if (steps > 0) {
        do {
            float difference = x_ModAngle2__Ff(target - value);
            if (difference == 0.0f)
                break;
            value += difference * fraction;
        } while (--steps > 0);
    }
    *result = value;
}

// 0x8011750C (164 bytes): from 'from' to 'to' along a cosine, faster at the start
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

// Constants of functions that the original linker removed
extern const float lbl_8026D7B4[] = {1.0f, 60.0f, 0.0f, 0.25f, 0.0f, 0.5f};
}

// 0x801175B0 (60 bytes)
int CCosineInterpolation::Setup(float from, float to, float duration) {
    if (duration < 0.0f)
        return 0;
    m_value = m_from = from;
    m_duration = duration;
    m_time = 0.0f;
    m_to = to;
    if (duration == 0.0f)
        m_value = to;
    return 1;
}
