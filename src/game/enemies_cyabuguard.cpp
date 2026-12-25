// Vexx (GJXP51) - Creatures: the functions of the modes, resources, cliffs
// Range: 0x801CCDE0 - 0x801CD790 (2480 bytes, 40 functions)
#include "game/creature_class.hpp"

// Each of these runs one virtual function of a mode; the mode table points at them.
extern "C" {
void AdvanceAttack__9CCreatureFR6CActorf(CCreature& creature, float time) { creature.AdvanceAttackMode(time); }
void ExitAttack__9CCreatureFR6CActor(CCreature& creature) { creature.ExitAttackMode(); }
void EnterFlank__9CCreatureFR6CActor(CCreature& creature) { creature.EnterFlankMode(); }
void AdvanceFlank__9CCreatureFR6CActorf(CCreature& creature, float time) { creature.AdvanceFlankMode(time); }
void ExitFlank__9CCreatureFR6CActor(CCreature& creature) { creature.ExitFlankMode(); }
void EnterEvade__9CCreatureFR6CActor(CCreature& creature) { creature.EnterEvadeMode(); }
void AdvanceEvade__9CCreatureFR6CActorf(CCreature& creature, float time) { creature.AdvanceEvadeMode(time); }
void ExitEvade__9CCreatureFR6CActor(CCreature& creature) { creature.ExitEvadeMode(); }
void EnterStunned__9CCreatureFR6CActor(CCreature& creature) { creature.EnterStunnedMode(); }
void AdvanceStunned__9CCreatureFR6CActorf(CCreature& creature, float time) { creature.AdvanceStunnedMode(time); }
void ExitStunned__9CCreatureFR6CActor(CCreature& creature) { creature.fn_801CEBB8(); }
void EnterStunFar__9CCreatureFR6CActor(CCreature& creature) { creature.EnterStunFarMode(); }
void AdvanceStunFar__9CCreatureFR6CActorf(CCreature& creature, float time) { creature.AdvanceStunFarMode(time); }
void ExitStunFar__9CCreatureFR6CActor(CCreature& creature) { creature.ExitStunFarMode(); }
void EnterStunHigh__9CCreatureFR6CActor(CCreature& creature) { creature.EnterStunHighMode(); }
void AdvanceStunHigh__9CCreatureFR6CActorf(CCreature& creature, float time) { creature.AdvanceStunHighMode(time); }
void EnterStunFury__9CCreatureFR6CActor(CCreature& creature) { creature.EnterStunFuryMode(); }
void AdvanceStunFury__9CCreatureFR6CActorf(CCreature& creature, float time) { creature.AdvanceStunFuryMode(time); }
void ExitStunFury__9CCreatureFR6CActor(CCreature& creature) { creature.ExitStunFuryMode(); }
void ExitStunHigh__9CCreatureFR6CActor(CCreature& creature) { creature.ExitStunHighMode(); }
void EnterRecover__9CCreatureFR6CActor(CCreature& creature) { creature.EnterRecoverMode(); }
void AdvanceRecover__9CCreatureFR6CActorf(CCreature& creature, float time) { creature.AdvanceRecoverMode(time); }
void ExitRecover__9CCreatureFR6CActor(CCreature& creature) { creature.ExitRecoverMode(); }
void EnterTaunt__9CCreatureFR6CActor(CCreature& creature) { creature.EnterTauntMode(); }
void AdvanceTaunt__9CCreatureFR6CActorf(CCreature& creature, float time) { creature.AdvanceTauntMode(time); }
void ExitTaunt__9CCreatureFR6CActor(CCreature& creature) { creature.ExitTauntMode(); }
void EnterRetreat__9CCreatureFR6CActor(CCreature& creature) { creature.EnterRetreatMode(); }
void AdvanceRetreat__9CCreatureFR6CActorf(CCreature& creature, float time) { creature.AdvanceRetreatMode(time); }
void ExitRetreat__9CCreatureFR6CActor(CCreature& creature) { creature.ExitRetreatMode(); }
void EnterReturn__9CCreatureFR6CActor(CCreature& creature) { creature.EnterReturnMode(); }
void AdvanceReturn__9CCreatureFR6CActorf(CCreature& creature, float time) { creature.AdvanceReturnMode(time); }
void ExitReturn__9CCreatureFR6CActor(CCreature& creature) { creature.ExitReturnMode(); }
void EnterDie__9CCreatureFR6CActor(CCreature& creature) { creature.EnterDieMode(); }
void AdvanceDie__9CCreatureFR6CActorf(CCreature& creature, float time) { creature.AdvanceDieMode(time); }
void ExitDie__9CCreatureFR6CActor(CCreature& creature) { creature.ExitDieMode(); }
void EnterTurnAwayFromObstacle__9CCreatureFR6CActor(CCreature& creature) { creature.EnterTurnAwayFromObstacleMode(); }
void AdvanceTurnAwayFromObstacle__9CCreatureFR6CActorf(CCreature& creature, float time) { creature.AdvanceTurnAwayFromObstacleMode(time); }
void ExitTurnAwayFromObstacle__9CCreatureFR6CActor(CCreature& creature) { creature.ExitTurnAwayFromObstacleMode(); }
}

struct CRenderStage {
    int unknown0[2];
    short m_frameCount;  // 8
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
    int index = Mesh()->fn_800FB8F4(0);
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
