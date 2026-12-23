// Span 3: 0x800D3B0C - 0x800D3F30
#include "actor_behavior.hpp"

extern "C" {
// 0x800D3B0C (256 bytes): FindClosestBlockingCollisionFromSphere__6CActorCFR10CCollisionRC7vector3RC7vector3f
void FindClosestBlockingCollisionFromSphere__6CActorCFR10CCollisionRC7vector3RC7vector3f() {
}
}

extern "C" {
// 0x800D3C0C (260 bytes): fn_800D3C0C
void fn_800D3C0C() {
}
}

extern "C" {
// 0x800D3D10 (176 bytes): HandleScaleCollisions__6CActorFRC7vector3iPC6CActor
void HandleScaleCollisions__6CActorFRC7vector3iPC6CActor() {
}
}

extern "C" {
// 0x800D3DC0 (264 bytes): fn_800D3DC0
void fn_800D3DC0() {
}
}

#include "actor_lifecycle.hpp"

extern "C" {
int fn_800D3EE8(LifeActor*, LifeActor*);
int fn_800D3EC8(LifeActor* a, LifeActor* other) {
    return fn_800D3EE8(a, other);
}

int fn_800D3EE8(LifeActor* a, LifeActor* other) {
    return !other ? 0 : other->query(a);
}
}
