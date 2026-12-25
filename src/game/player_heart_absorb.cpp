

#include "game/player.hpp"

extern "C" {
extern const float lbl_8027C2CC; // 0.0f
extern const float lbl_8027C2D0; // 0.5f
extern const float lbl_8027C2D4; // 0.01f

void fn_801EA1A4(void* sub, int idx, float val);
int Validate__12CShimmyProbeFv(void* sub);
void fn_801966B8(CPlayerObject* self);
void fn_80174920(CPlayerObject* self);

}

void CPlayerObject::LedgeShimmyCommonAdvance(vector3& arg) {
    if (m_climb.CheckHandsAreNotTooFarApartReleaseIfTheyAre() != 0)
        return;

    float zero = lbl_8027C2CC;
    float stickX = m_stickX;
    if (stickX < zero)
        stickX = -stickX;

    if (stickX < lbl_8027C2D0) {
        SetMode(38);
        return;
    }

    float val = arg.x;
    float absVal = (val < zero) ? -val : val;
    if (absVal < lbl_8027C2D4)
        return;

    CTwoActorGrip* sub = &m_grip;
    fn_801EA1A4(sub, m_movingHand, val);

    if (JinxCanStandHere(zero) == 0) {
        int ok = 1;
        if (Validate__12CShimmyProbeFv(sub) == 0) ok = 0;
        if (ok) {
            fn_801966B8(this);
            fn_80174920(this);
        }
        int ok2 = ok;
        if (ok2)
            return;
    }

    SetMode(30);

    vector3 v = ForwardInWorld();
    vector3* pv = &v;
    v.x = -v.x * m_parameters.unknown1076.x;
    v.y = m_parameters.unknown1076.y;
    v.z = -v.z * m_parameters.unknown1076.z;

    if (m_physics == 0)
        AddPhysics();
    m_physics->m_velocity = *pv;
}
