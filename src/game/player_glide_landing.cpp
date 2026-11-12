// NONMATCHING: 416/420 instructions (+16 bytes)
// BLOCKER: frame-size
// NOTES: player_glide_landing | BLOCKED | 104/105 | frame +8 / block placement (tail merge)

#include "game/actor_internal.hpp"

extern "C" {
struct Vec3 { float x, y, z; };

extern const float lbl_8027A02C;
extern const float lbl_8027A030;
extern const float lbl_8027A034;
extern const float lbl_8027A038;
extern const float lbl_8027A03C;
extern const float m_ZeroVector__6CActor[3];

void BuildAngles__15CSchizoRotationFRC10quaternion(Vec3*, const void*);
float x_ModAngle2__Ff(float);
void fn_80197A34(void*);

static inline void ChangeMode(void* self, int mode)
{
    char* p = static_cast<char*>(self);
    char* table = *reinterpret_cast<char**>(p + 0x260);
    short adjustment = *reinterpret_cast<short*>(table + 0x260);
    void (*change)(void*, int) =
        *reinterpret_cast<void (**)(void*, int)>(table + 0x264);
    change(p + adjustment, mode);
}

void fn_8016AF80(void* player)
{
    char* p = static_cast<char*>(player);
    Vec3 angles;
    if (*reinterpret_cast<int*>(p + 0xF4) != 0)
        BuildAngles__15CSchizoRotationFRC10quaternion(&angles, p + 0xF8);
    else
        angles = *reinterpret_cast<Vec3*>(p + 0x108);
    float pitch = x_ModAngle2__Ff(angles.x) * lbl_8027A02C;
    fn_80197A34(player);
    *reinterpret_cast<int*>(p + 0x8AC) = 0;
    if (pitch >= lbl_8027A030)
    {
        ChangeMode(player, 1);
    }
    else if (pitch < -(*reinterpret_cast<float*>(p + 0x4B0)) * lbl_8027A034)
    {
        ChangeMode(player,
                   *reinterpret_cast<float*>(p + 0x8B8) >
                           *reinterpret_cast<float*>(p + 0x4B4) * lbl_8027A038
                       ? 0x73
                       : 0x59);
    }
    else
    {
        void* physics = *reinterpret_cast<void**>(p + 0x114);
        const Vec3* source = physics != 0
            ? reinterpret_cast<const Vec3*>(static_cast<char*>(physics) + 0x1C)
            : reinterpret_cast<const Vec3*>(m_ZeroVector__6CActor);
        angles = *source;
        angles.y = lbl_8027A030;
        float speed = x_sqrt(angles.x * angles.x +
                                 angles.y * angles.y +
                                 angles.z * angles.z);
        ChangeMode(player,
                   speed > *reinterpret_cast<float*>(p + 0x4B4) * lbl_8027A03C
                       ? 0x59
                       : 1);
    }
}
}
