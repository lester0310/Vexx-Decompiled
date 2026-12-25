// Vexx (GJXP51) - 0x8016D0F8 - 0x8016D41C (size 0x324)
//
// First-person look state (mode 63): turns the player and the view pitch from
// the stick, then records the eye position for the camera. See also
// fn_8018988c, which shares most of this code.
// Built with -mps-float. Owns .rodata 0x8027A130-0x8027A148, so the float
// constants must stay literals.

#include "game/player.hpp"

struct Color {
    unsigned char r, g, b, a;
    Color(unsigned char r_, unsigned char g_, unsigned char b_, unsigned char a_) { a = a_; r = r_; g = g_; b = b_; }
};

extern "C" void x_sincos__FfRfRf(float angle, float& s, float& c);

struct CJinxedGame {
    char pad0[304];
    int m_debugText; // 304
};

extern "C" {
extern CJinxedGame* _g_JinxedGame;
extern char lbl_80309C0C[];
extern const char lbl_8027A120[];
extern const vector3 lbl_8031E3C0; // eye offset

float x_ModAngle2__Ff(float);
void CDebugI_PrintToScreen_802269B0(void*, const char*, float, float, ...);
}

static inline void SetEye(CPlayerObject* player, vector3 point) {
    player->m_interests.m_lookAt = point;
    player->m_interests.m_hasLookAt = 1;
}

static inline void RotateX(vector3& v, float angle) {
    float s, c;
    x_sincos__FfRfRf(angle, s, c);
    float y0 = v.y;
    float z0 = v.z;
    v.y = c * y0 - s * z0;
    v.z = c * z0 + s * y0;
}

static inline void RotateY(vector3& v, float angle) {
    float s, c;
    x_sincos__FfRfRf(angle, s, c);
    float x0 = v.x;
    float z0 = v.z;
    v.x = c * x0 + s * z0;
    v.z = c * z0 - s * x0;
}

static inline const vector3& PositionOf(const CActor* actor) { return actor->m_position; }

static inline radian3 Rotations(const CActor* actor) {
    if (actor->m_rotation.m_isQuaternion) {
        return CSchizoRotation::BuildAngles(actor->m_rotation.m_quaternion);
    }
    return actor->m_rotation.m_angles;
}

static inline void Look(CPlayerObject* player, float elapsed) {
    float yawRate = player->m_parameters.fYawRate;
    if (player->m_stickX == 0.0f) {
        player->m_yawStep = 0.0f;
    } else {
        player->m_yawStep = yawRate * 0.017453292f * -player->m_stickX * elapsed;
    }
    player->m_lookYaw = x_ModAngle2__Ff(player->m_lookYaw + player->m_yawStep);
    float pitchRate = player->m_parameters.fPitchRate;
    if (player->m_stickY == 0.0f) {
        player->m_pitchStep = 0.0f;
    } else {
        player->m_pitchStep = pitchRate * 0.017453292f * player->m_stickY * elapsed;
    }
    player->m_lookPitch += player->m_pitchStep;
}

void CPlayerObject::FirstPersonWaterAdvance(CActor& actor, float elapsed) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    if (!self->m_firstPersonIsOff) {
        Look(self, elapsed);
    }
    const float forward = -1.0f;
    const float maxPitch = 1.4835298f;
    float minPitch = self->m_parameters.fPitchDownMax * 0.017453292f;
    if (self->m_lookPitch > maxPitch) {
        self->m_lookPitch = maxPitch;
    } else if (self->m_lookPitch < minPitch) {
        self->m_lookPitch = minPitch;
    }
    radian3 rotations = Rotations(self);
    rotations.y += self->m_yawStep;
    self->SetRotations(rotations);
    self->m_yawStep = 0.0f;
    vector3 eye(0.0f, 0.0f, forward);
    RotateX(eye, self->m_lookPitch);
    RotateY(eye, rotations.y);
    eye += lbl_8031E3C0;
    eye += PositionOf(self);
    SetEye(self, eye);
    if (_g_JinxedGame->m_debugText) {
        ::Color color(255, 0, 255, 255);
        CDebugI_PrintToScreen_802269B0(lbl_80309C0C, lbl_8027A120, 10.0f, 300.0f, self->m_lookYaw);
    }
    self->UpdateFPCameraPosition();
    self->GetBlendedCamera()->m_flags |= 8;
    self->GetBlendedCamera()->m_flags |= 16;
    if (self->m_firstPersonIsOff) {
        self->SetMode(63);
    }
}
