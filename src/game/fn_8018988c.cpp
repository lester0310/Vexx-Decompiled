// Vexx (GJXP51) - 0x8018988C - 0x80189BE4 (size 0x358)
//
// First-person look: turns the player and the view pitch from the stick.
// Built with -mps-float. Owns .rodata 0x8027C334-0x8027C350, so the float
// constants must stay literals.

#include "game/player.hpp"

struct Color {
    unsigned char r, g, b, a;
    Color(unsigned char r_, unsigned char g_, unsigned char b_, unsigned char a_) { a = a_; r = r_; g = g_; b = b_; }
};

extern "C" void x_sincos__FfRfRf(float angle, float& s, float& c);

extern "C" {
extern const CActor::dynamic_cast_info_type m_dynamic_cast_info__13CJinxedCamera;
}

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
void link__t8safe_ptr1Z6CActorP6CActor(ActorRef*, CActor*);
CActor* __opP6CActor__Ct8safe_ptr1Z6CActor(const ActorRef*);
void FirstPersonOff__13CJinxedCameraFv(CActor*);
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

template <const CActor::dynamic_cast_info_type* Type>
static inline bool IsKindOf(CActor* actor) {
    bool result = false;
    const CActor::dynamic_cast_info_type* info = actor->dynamic_cast_info();
    const CActor::dynamic_cast_info_type* type = Type;
    if (type == info ||
        (info != 0 &&
         CActor::dynamic_cast_type_is_in_hierarchy(type, info->m_parent))) {
        result = true;
    }
    return result;
}

template <const CActor::dynamic_cast_info_type* Type>
static inline CActor* ActorCast(CActor* actor) {
    if (actor != 0 && IsKindOf<Type>(actor)) {
        return actor;
    }
    return 0;
}

static inline CActor* Camera(CPlayerObject* player) {
    ActorRef* camera = &player->m_camera;
    if (camera->m_target == 0) {
        link__t8safe_ptr1Z6CActorP6CActor(camera, ActorCast<&m_dynamic_cast_info__13CJinxedCamera>(player->m_level->Camera(0)));
    }
    return __opP6CActor__Ct8safe_ptr1Z6CActor(&player->m_camera);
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

extern "C" void fn_8018988C(CPlayerObject* self, float elapsed) {
    if (!self->m_firstPersonIsOff) {
        Look(self, elapsed);
    }
    const float forward = -1.0f;
    if (self->m_lookPitch > 1.4835298f) {
        self->m_lookPitch = 1.4835298f;
    } else if (self->m_lookPitch < -1.3962634f) {
        self->m_lookPitch = -1.3962634f;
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
    if (_g_JinxedGame->m_debugText) {
        Color color(255, 0, 255, 255);
        CDebugI_PrintToScreen_802269B0(lbl_80309C0C, lbl_8027A120, 10.0f, 300.0f, self->m_lookYaw);
    }
    self->UpdateFPCameraPosition();
    self->GetBlendedCamera()->m_flags |= 8;
    self->GetBlendedCamera()->m_flags |= 16;
    if (self->m_firstPersonIsOff) {
        self->unknown3036 = 0;
        FirstPersonOff__13CJinxedCameraFv(Camera(self));
    }
}
