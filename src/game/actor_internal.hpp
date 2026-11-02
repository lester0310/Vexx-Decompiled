#ifndef GAME_ACTOR_INTERNAL_HPP
#define GAME_LEVEL_INTERNAL_HPP

#include "game/view.hpp"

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
