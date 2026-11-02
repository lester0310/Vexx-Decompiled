#ifndef GAME_ACTOR_INTERNAL_HPP
#define GAME_ACTOR_INTERNAL_HPP

#include "game/view.hpp"

extern "C" {
void* allocGameClass(unsigned int size) __asm__("__nw__19CGameClassAllocatorUi");
void  freeGameClass(void* p) __asm__("__dl__19CGameClassAllocatorPv");
}

class CActor
{
public:
    void AddTumblingPhysics();
    void AddPhysics();
    void AddAssociates();
    void AddSpecialties();
    void AddFloatingPhysics();
    void AddDrawInfo();
    void AddHealthInfo();

    float Alpha() const;
    void  SetAlpha(float alpha);
    void  SetGravityEffect(float gravity);
    bool  IsDamagedByKind(int kind) const;
    void  SetTrackingId(const void* id);
    void  SetNormalDrawDistance(float dist);
    void  SetMaxDrawDistance(float dist);
    void  SetActorTypeInfo(const void* pInfo);

    const char* ClassName() const;
    const char* GeometryFileName() const;

public:
    char pad[0x200];
};

#endif // GAME_ACTOR_INTERNAL_HPP
