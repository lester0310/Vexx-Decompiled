// Vexx (GJXP51) - GooBeast and MiniGooBeast: update
// Range: 0x801D40BC - 0x801D4468 (940 bytes, 11 functions)
// Built with -mps-float. Owns .rodata 0x80284C54-0x80284C58, so the constants must stay literals.
#include "game/enemies_goobeast.hpp"

extern "C" {
// 0x801D40BC (316 bytes)
// The small one lives for a limited time; then a big one takes its place.
void Update__13CMiniGooBeastFf(MiniGooBeast* self, float time) {
    if (!fn_801CD7E8(self))
        return;
    if (Player(self)) {
        fn_800D6328(self, 9);
        if (m_AllCreaturesAreBrainDead__9CCreature) {
            Update__6CActorFf(self, time);
        } else {
            MoveTowardsTarget__9CCreatureFf(self, time);
            self->V122(time);
            Update__9CCreatureFf(self, time);
        }
    }
    self->lifeTime -= time;
    if (self->lifeTime <= 0.0f && self->ModeId() != 16) {
        SetTrackingId__6CActorFPCv(self, self->spawnId);
        self->V13(6, self, SPAWN_GOOBEAST_CAUSE_1092);
        self->V55();
    }
}

// 0x801D41F8 (12 bytes)
const void* ModeTable__13CBaseGooBeastCFv() {
    return m_ModeTable__13CBaseGooBeast;
}

// 0x801D4204 (12 bytes)
const void* ModeHierarchy__13CBaseGooBeastCFv() {
    return m_ModeHierarchy__13CBaseGooBeast;
}

// 0x801D4210 (48 bytes)
void __dt__13CBaseGooBeastFv(GooBeastTable* self, int) {
    self->table = __vt__13CBaseGooBeast;
    __dt__9CCreatureFv(reinterpret_cast<CreatureTable*>(self));
}

// 0x801D4240 (148 bytes)
void Setup__13CBaseGooBeastFv(GooBeast* self) {
    PrepareGooBeast(self);
}

// 0x801D42D4 (168 bytes)
void fn_801D42D4(Creature* self, float time) {
    if (!Player(self))
        return;
    fn_800D6328(self, 9);
    if (m_AllCreaturesAreBrainDead__9CCreature) {
        Update__6CActorFf(self, time);
    } else {
        MoveTowardsTarget__9CCreatureFf(self, time);
        self->V122(time);
        Update__9CCreatureFf(self, time);
    }
}

// 0x801D437C (96 bytes)
void HandleAllResourcesLoaded__13CBaseGooBeastFP9CGeometry(Creature* self, int a) {
    HandleAllResourcesLoaded__9CCreatureFP9CGeometry(self, a);
    fn_800D62B8(self, 9, HeadTrackCallBack__13CBaseGooBeastFPC7matrix4PC7matrix4RC7vector3iPv, self, 0);
    self->V127();
}

// 0x801D43DC (68 bytes)
void AdvanceDieMode__13CBaseGooBeastFf(Creature* self) {
    if (self->animationDone)
        self->V55();
}

// 0x801D4420 (12 bytes)
const void* ModeTable__9CGooBeastCFv() {
    return m_ModeTable__9CGooBeast;
}

// 0x801D442C (12 bytes)
const void* ModeHierarchy__9CGooBeastCFv() {
    return m_ModeHierarchy__9CGooBeast;
}

// 0x801D4438 (48 bytes)
void __dt__9CGooBeastFv(GooBeastTable* self, int) {
    self->table = __vt__13CBaseGooBeast;
    __dt__9CCreatureFv(reinterpret_cast<CreatureTable*>(self));
}
}
