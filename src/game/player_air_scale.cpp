#include "game/player.hpp"

extern "C" {
extern const float lbl_80279FBC;
extern const float lbl_80279FC0;
extern const float lbl_80279FC4;
extern const float lbl_80279FC8;
extern const float lbl_80279FCC;
extern const float lbl_80279FD0;
extern const float lbl_80279FD4;
extern const float lbl_80279FD8;
extern const float lbl_80279FDC;
extern const float lbl_80279FE0;
extern const float lbl_80279FE4;
float x_sqrt__Ff(float);
}

struct Frame {
    float velocity[3];
    char gap[4];
    float scale;
};

static inline bool IsNull(const CPlayerObject* player) {
    return player->m_mode.Get() == 0;
}

static inline int GetMode(const CPlayerObject* player) {
    return IsNull(player) ? 0 : player->m_mode->m_current;
}

static inline int GetPrevMode(const CPlayerObject* player) {
    return IsNull(player) ? 0 : player->m_mode->m_previous;
}

float CPlayerObject::AirControlSideAttenuation() {
    Frame frame;
    frame.scale = m_airControl;
    int current = GetMode(this);
    switch (current) {
    case 0x25:
        frame.scale = lbl_80279FBC;
        break;
    case 0x1F:
    case 0x20: {
        float* scale = &frame.scale;
        CBasicPhysics* physics = m_physics;
        const vector3* source = physics ? &physics->m_velocity : &CActor::m_ZeroVector;
        int x = *(const int*)&source->x, y = *(const int*)&source->y, z = *(const int*)&source->z;
        *(int*)&frame.velocity[2] = z;
        *(int*)&frame.velocity[0] = x;
        *(int*)&frame.velocity[1] = y;
        float speed = x_sqrt__Ff(frame.velocity[0] * frame.velocity[0] + frame.velocity[2] * frame.velocity[2]);
        float limit = lbl_80279FC0;
        float clamped = speed;
        if (speed > limit) clamped = limit;
        speed = lbl_80279FC4 - clamped / limit;
        speed = speed * lbl_80279FC8 + lbl_80279FCC;
        *scale *= speed;
        break;
    }
    }
    return frame.scale;
}

extern "C" float fn_8016A95C(CPlayerObject* player) {
    Frame frame;
    frame.scale = player->AirControlSideAttenuation();
    if (player->m_powerup == 2)
        frame.scale = player->m_parameters.fStoneSideAirContAttenuate;

    int current = GetMode(player);
    switch (current) {
    case 0x25:
        frame.scale = lbl_80279FD0;
        break;
    case 0x1E:
        if (GetPrevMode(player) == 0x25)
            frame.scale = lbl_80279FD4;
        break;
    case 0x1F:
    case 0x20: {
        float* scale = &frame.scale;
        CBasicPhysics* physics = player->m_physics;
        const vector3* source = physics ? &physics->m_velocity : &CActor::m_ZeroVector;
        int x = *(const int*)&source->x, y = *(const int*)&source->y, z = *(const int*)&source->z;
        *(int*)&frame.velocity[2] = z;
        *(int*)&frame.velocity[0] = x;
        *(int*)&frame.velocity[1] = y;
        float speed = x_sqrt__Ff(frame.velocity[0] * frame.velocity[0] + frame.velocity[2] * frame.velocity[2]);
        float limit = lbl_80279FD8;
        float clamped = speed;
        if (speed > limit) clamped = limit;
        speed = lbl_80279FDC - clamped / limit;
        speed = speed * lbl_80279FE0 + lbl_80279FE4;
        *scale *= speed;
        break;
    }
    }
    return frame.scale;
}
