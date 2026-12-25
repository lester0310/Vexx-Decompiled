// Vexx (GJXP51) - Creatures: the functions of the modes, resources, cliffs
// Range: 0x801CCDE0 - 0x801CD790 (2480 bytes, 40 functions)
#include "game/creature_class.hpp"

// Each of these runs one virtual function of a mode; the mode table points at them.
extern "C" {
void fn_801CCDE0(CCreature& creature, float time) { creature.AdvanceAttackMode(time); }
void fn_801CCE14(CCreature& creature) { creature.ExitAttackMode(); }
void fn_801CCE48(CCreature& creature) { creature.EnterFlankMode(); }
void fn_801CCE7C(CCreature& creature, float time) { creature.AdvanceFlankMode(time); }
void fn_801CCEB0(CCreature& creature) { creature.ExitFlankMode(); }
void fn_801CCEE4(CCreature& creature) { creature.EnterEvadeMode(); }
void fn_801CCF18(CCreature& creature, float time) { creature.AdvanceEvadeMode(time); }
void fn_801CCF4C(CCreature& creature) { creature.ExitEvadeMode(); }
void fn_801CCF80(CCreature& creature) { creature.EnterStunnedMode(); }
void fn_801CCFB4(CCreature& creature, float time) { creature.AdvanceStunnedMode(time); }
void fn_801CCFE8(CCreature& creature) { creature.fn_801CEBB8(); }
void fn_801CD01C(CCreature& creature) { creature.EnterStunFarMode(); }
void fn_801CD050(CCreature& creature, float time) { creature.AdvanceStunFarMode(time); }
void fn_801CD084(CCreature& creature) { creature.ExitStunFarMode(); }
void fn_801CD0B8(CCreature& creature) { creature.EnterStunHighMode(); }
void fn_801CD0EC(CCreature& creature, float time) { creature.AdvanceStunHighMode(time); }
void fn_801CD120(CCreature& creature) { creature.EnterStunFuryMode(); }
void fn_801CD154(CCreature& creature, float time) { creature.AdvanceStunFuryMode(time); }
void fn_801CD188(CCreature& creature) { creature.ExitStunFuryMode(); }
void fn_801CD1BC(CCreature& creature) { creature.ExitStunHighMode(); }
void fn_801CD1F0(CCreature& creature) { creature.EnterRecoverMode(); }
void fn_801CD224(CCreature& creature, float time) { creature.AdvanceRecoverMode(time); }
void fn_801CD258(CCreature& creature) { creature.ExitRecoverMode(); }
void fn_801CD28C(CCreature& creature) { creature.EnterTauntMode(); }
void fn_801CD2C0(CCreature& creature, float time) { creature.AdvanceTauntMode(time); }
void fn_801CD2F4(CCreature& creature) { creature.ExitTauntMode(); }
void fn_801CD328(CCreature& creature) { creature.EnterRetreatMode(); }
void fn_801CD35C(CCreature& creature, float time) { creature.AdvanceRetreatMode(time); }
void fn_801CD390(CCreature& creature) { creature.ExitRetreatMode(); }
void fn_801CD3C4(CCreature& creature) { creature.EnterReturnMode(); }
void fn_801CD3F8(CCreature& creature, float time) { creature.AdvanceReturnMode(time); }
void fn_801CD42C(CCreature& creature) { creature.ExitReturnMode(); }
void fn_801CD460(CCreature& creature) { creature.EnterDieMode(); }
void fn_801CD494(CCreature& creature, float time) { creature.AdvanceDieMode(time); }
void fn_801CD4C8(CCreature& creature) { creature.ExitDieMode(); }
void fn_801CD4FC(CCreature& creature) { creature.EnterTurnAwayFromObstacleMode(); }
void fn_801CD530(CCreature& creature, float time) { creature.AdvanceTurnAwayFromObstacleMode(time); }
void fn_801CD564(CCreature& creature) { creature.ExitTurnAwayFromObstacleMode(); }
}

struct CRenderStage {
    int unknown0[2];
    short m_frameCount;  // 8
};
// INFERRED: the names
class CMaterialMesh : public CMesh {
public:
    virtual void unknown1();
    virtual void unknown2();
    virtual void unknown3();
    virtual void unknown4();
    virtual void unknown5();
    virtual void unknown6();
    virtual void unknown7();
    virtual int MaterialIndex(int part);
};
extern "C" {
extern void* _g_pMaterialManager;
CRenderStage* GetBaseRenderStageFromMaterial__16CMaterialManagerCFii(void*, int material, int stage);
}

// 0x801CD598: leaves the mode 0 and remembers the last frame of the skin material.
void CCreature::HandleAllResourcesLoaded(CGeometry* geometry) {
    CActor::HandleAllResourcesLoaded(geometry);
    if (ModeId() == 0)
        EnterIdleOrNextBestMode();
    int index = static_cast<CMaterialMesh*>(Mesh())->MaterialIndex(0);
    if (index != -1)
        m_lastSkinFrame = GetBaseRenderStageFromMaterial__16CMaterialManagerCFii(_g_pMaterialManager, index, 0)->m_frameCount - 1;
    else
        m_lastSkinFrame = 0;
}

// 0x801CD650: is there no ground below a point ahead?
int CCreature::CliffCheckSphereCast(const vector3& direction, float distance, float height, float depth, float radius) const {
    vector3 start = direction;
    const vector3& position = m_position;
    start *= distance;
    start += position;
    start.y += height;
    vector3 down = YAxis__6CLevelFv();
    down *= -(depth + height);
    // Retail keeps 128 bytes for the collision here. CCollision has 104; what the last 24 are is not known.
    struct { int words[32]; } storage;
    CCollision& collision = reinterpret_cast<CCollision&>(storage);
    return !FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(
        m_level, collision, this, m_collidesWith, start, down, radius);
}
