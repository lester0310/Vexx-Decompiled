// Vexx (GJXP51) - Yabu guard mode entry points
// Range: 0x801CCDE0 - 0x801CD790 (2480 bytes, 40 functions)
#include "game/creature.hpp"

// Each of these runs one virtual mode function; the mode table points at them.
extern "C" {
void fn_801CCDE0(Creature* self) { self->V169(); }
void fn_801CCE14(Creature* self) { self->V170(); }
void fn_801CCE48(Creature* self) { self->V174(); }
void fn_801CCE7C(Creature* self) { self->V175(); }
void fn_801CCEB0(Creature* self) { self->V176(); }
void fn_801CCEE4(Creature* self) { self->V171(); }
void fn_801CCF18(Creature* self) { self->V172(); }
void fn_801CCF4C(Creature* self) { self->V173(); }
void fn_801CCF80(Creature* self) { self->V177(); }
void fn_801CCFB4(Creature* self) { self->V178(); }
void fn_801CCFE8(Creature* self) { self->V179(); }
void fn_801CD01C(Creature* self) { self->V180(); }
void fn_801CD050(Creature* self) { self->V181(); }
void fn_801CD084(Creature* self) { self->V182(); }
void fn_801CD0B8(Creature* self) { self->V183(); }
void fn_801CD0EC(Creature* self) { self->V184(); }
void fn_801CD120(Creature* self) { self->V186(); }
void fn_801CD154(Creature* self) { self->V187(); }
void fn_801CD188(Creature* self) { self->V188(); }
void fn_801CD1BC(Creature* self) { self->V185(); }
void fn_801CD1F0(Creature* self) { self->V189(); }
void fn_801CD224(Creature* self) { self->V190(); }
void fn_801CD258(Creature* self) { self->V191(); }
void fn_801CD28C(Creature* self) { self->V192(); }
void fn_801CD2C0(Creature* self) { self->V193(); }
void fn_801CD2F4(Creature* self) { self->V194(); }
void fn_801CD328(Creature* self) { self->V195(); }
void fn_801CD35C(Creature* self) { self->V196(); }
void fn_801CD390(Creature* self) { self->V197(); }
void fn_801CD3C4(Creature* self) { self->V198(); }
void fn_801CD3F8(Creature* self) { self->V199(); }
void fn_801CD42C(Creature* self) { self->V200(); }
void fn_801CD460(Creature* self) { self->V201(); }
void fn_801CD494(Creature* self) { self->V202(); }
void fn_801CD4C8(Creature* self) { self->V203(); }
void fn_801CD4FC(Creature* self) { self->V207(); }
void fn_801CD530(Creature* self) { self->V208(); }
void fn_801CD564(Creature* self) { self->V209(); }

struct Material { int words[2]; short frameCount; };
struct AnimatedMesh {
    int words[22];
    virtual void V1(); virtual void V2(); virtual void V3(); virtual void V4();
    virtual void V5(); virtual void V6(); virtual void V7();
    virtual int MaterialIndex(int part);
};
extern void* _g_pMaterialManager;
void HandleAllResourcesLoaded__6CActorFP9CGeometry(Creature*);
AnimatedMesh* Mesh__6CActorFv(Creature*);
Material* GetBaseRenderStageFromMaterial__16CMaterialManagerCFii(void*, int, int);

// 0x801CD598: leave idle mode and remember the last frame of the skin material.
void HandleAllResourcesLoaded__9CCreatureFP9CGeometry(Creature* self) {
    HandleAllResourcesLoaded__6CActorFP9CGeometry(self);
    if (self->ModeId() == 0)
        self->V100();
    int index = Mesh__6CActorFv(self)->MaterialIndex(0);
    if (index != -1)
        self->lastAnimation = GetBaseRenderStageFromMaterial__16CMaterialManagerCFii(_g_pMaterialManager, index, 0)->frameCount - 1;
    else
        self->lastAnimation = 0;
}

struct Collision { int words[32]; };
const Vec3& YAxis__6CLevelFv();
int FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(
    Level*, Collision&, Creature*, int, const Vec3&, const Vec3&, float);

// 0x801CD650: true when there is no ground below a point ahead.
bool CliffCheckSphereCast__9CCreatureCFRC7vector3ffff(Creature* self, const Vec3& direction, float distance, float height, float depth, float radius) {
    Vec3 start = direction;
    const Vec3& position = self->position;
    start *= distance;
    start += position;
    start.y += height;
    Vec3 down = YAxis__6CLevelFv();
    down *= -(depth + height);
    Collision collision;
    return !FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(
        self->level, collision, self, self->collisionKinds, start, down, radius);
}
}
