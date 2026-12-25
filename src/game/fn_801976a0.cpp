#include "game/player.hpp"

extern "C" {
extern double lbl_8027CEB8;
extern float lbl_8027CEC0;
extern const float lbl_8027CEC4;
extern const double lbl_8027CEC8;
extern const double lbl_8027CED0;

double fn_801357B8(double* outInt, double val);

struct FrameLocals {
    double intpart;
    double pad;
};

}

float CPlayerObject::GetLiftActorRotationForTime(float t) {
    FrameLocals locals;
    locals.intpart = lbl_8027CEB8;
    double dprod = (double)(t * lbl_8027CEC0);
    double frac = fn_801357B8(&locals.intpart, dprod);

    if (t < lbl_8027CEC4 || locals.intpart >= lbl_8027CEC8) {
        return m_climbLeans[29];
    }

    int i0 = (int)locals.intpart;
    int i1 = (int)(locals.intpart + lbl_8027CED0);
    float a = m_climbLeans[i0];
    float b = m_climbLeans[i1];
    float f = (float)frac;
    return a + (b - a) * f;
}
