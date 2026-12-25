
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
void* ZeroPitchAndRoll__13CPlayerObjectFv(void*);

static inline void ChangeMode(void* self, int mode)
{
    char* p = static_cast<char*>(self);
    char* table = *reinterpret_cast<char**>(p + 0x260);
    short adjustment = *reinterpret_cast<short*>(table + 0x260);
    void (*change)(void*, int) =
        *reinterpret_cast<void (**)(void*, int)>(table + 0x264);
    change(p + adjustment, mode);
}

void LandFromGlide__13CPlayerObjectFv(void* player)
{
    char* p = static_cast<char*>(player);
    Vec3 angles; volatile float padA,padB;
    if (*reinterpret_cast<int*>(p + 0xF4) != 0)
        BuildAngles__15CSchizoRotationFRC10quaternion(&angles, p + 0xF8);
    else
    { const Vec3* fallback=(const Vec3*)(p+0x108);
        *(int*)&angles=*(const int*)(p+0x108);
        int y=*(const int*)&fallback->y,z=*(const int*)&fallback->z;
        *(int*)&angles.y=y;*(int*)&angles.z=z; }
    float pitch = x_ModAngle2__Ff(angles.x) * lbl_8027A02C;
    ZeroPitchAndRoll__13CPlayerObjectFv(player);
    *reinterpret_cast<int*>(p + 0x8AC) = 0;
    if (pitch >= lbl_8027A030)
    {
        ChangeMode(player, 1);
    }
    else if (pitch < -(*reinterpret_cast<float*>(p + 0x4B0) * lbl_8027A034))
    {
        if(*reinterpret_cast<float*>(p+0x8B8)>*reinterpret_cast<float*>(p+0x4B4)*lbl_8027A038)ChangeMode(player,0x73);else ChangeMode(player,0x59);
    }
    else
    {
        void* physics = *reinterpret_cast<void**>(p + 0x114);
        const Vec3* source = physics != 0
            ? reinterpret_cast<const Vec3*>(static_cast<char*>(physics) + 0x1C)
            : reinterpret_cast<const Vec3*>(m_ZeroVector__6CActor);
        Vec3* vec=&angles; *vec=*source;
        angles.y = lbl_8027A030;
        float threshold=*reinterpret_cast<float*>(p+0x4B4)*lbl_8027A03C;
        float speed = x_sqrt(vec->x*vec->x+vec->y*vec->y+vec->z*vec->z);
        if(speed>threshold) ChangeMode(player,0x59); else ChangeMode(player,1);
    }
}
}
