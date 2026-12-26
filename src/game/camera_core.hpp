#ifndef GAME_CAMERA_CORE_HPP
#define GAME_CAMERA_CORE_HPP

// Shared by CBlendedCamera and CCameraBehavior. Member names are descriptive.
#include "game/camera_behaviors.hpp"

struct CCameraSettings {
    char pad0[16];
    unsigned char m_noCollisionFaceFlags; // 16
    char pad17[3];
    int m_collisionMask;                  // 20
    char pad24[40];
    float m_stiffness;                    // 64
    float m_damping;                      // 68
};
struct CGame {
    char pad0[156];
    CCameraSettings* m_cameraSettings; // 156
};

struct CProperty {
    const char* m_name;
    int m_kind;
    int m_offset;
    const float* m_scale;
};

extern "C" {
unsigned char NonCollidingFaceFlags__15CollisionOctreev();
void SetNonCollidingFaceFlags__15CollisionOctreeUc(unsigned char flags);
void Setup__6CActorFv(CActor* self);
void Update__6CActorFf(CActor* self, float dt);
void SetRendered__6CActorFi(CActor* self, int rendered);
void AddPublicSetting__6CActorFQ26CActor17PublicSettingType(CActor* self, int setting);
void RemovePublicSetting__6CActorFQ26CActor17PublicSettingType(CActor* self, int setting);
extern CGame* _g_Game;
extern const TypeInfo m_dynamic_cast_info__14CBlendedCamera; // CBlendedCamera
extern const TypeInfo m_dynamic_cast_info__15CCameraBehavior; // CCameraBehavior
}

inline float Smallest(float a, float b) { return a <= b ? a : b; }
inline float Largest(float a, float b) { return a >= b ? a : b; }

template <const TypeInfo* Type>
inline bool IsKindOf(const CActor* actor) {
    bool result = false;
    const TypeInfo* type = actor->Type();
    const TypeInfo* wanted = Type;
    if (wanted == type ||
        (type && dynamic_cast_type_is_in_hierarchy__6CActorFPCQ26CActor22dynamic_cast_info_typePCQ26CActor22dynamic_cast_info_type(
                     wanted, type->m_base)))
        result = true;
    return result;
}
template <class T, const TypeInfo* Type>
inline T* ActorCast(CActor* actor) {
    return actor && IsKindOf<Type>(actor) ? static_cast<T*>(actor) : 0;
}

#endif
