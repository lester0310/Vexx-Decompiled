// Vexx (GJXP51) - CSimpleCreature, drawing of the bosses, and small functions of CCreature
// Range: 0x801CC49C - 0x801CCDE0 (2372 bytes, 27 functions)
#include "game/creature_species.hpp"

// 0x801CC49C
void CSimpleCreature::fn_801CC49C(float time) {
    if (HasReachablePlayer(this)) {
        MoveTowardsTarget(time);
        TurnTowardsTarget(time);
        if (Motion() && Motion()->m_pitchingSpeed > 0.0f)
            PitchTowardsTarget(time);
        CCreature::Update(time);
    }
}

extern "C" {
extern const CProperty lbl_802841D8;
const CProperty lbl_802841D8 = { 0, 0, 0, 0 };
}

// 0x801CC5B0
int CSimpleCreature::fn_801CC5B0(CTextFileParser& parser) {
    return parser.GetProperty(this, &lbl_802841D8) || ParseCreatureProperty(this, parser);
}

struct FadeView {
    int unknown0[13];
    float m_nearFade;  // 52
    float m_farFade;   // 56
    void SetFade(float nearFade, float farFade) {
        m_nearFade = nearFade;
        m_farFade = farFade;
    }
};
struct Game {
    int unknown0[39];
    FadeView* m_view;  // 156
};
struct Counter { int unknown0[5]; };
extern "C" {
extern Game* _g_Game;
extern int Rendering__13DebugSettings[];  // options object, 19 fields
extern Counter lbl_8030AB20, lbl_8030AB34;
int ApplyPosition__22CLinkEventToSpawnActorCFR7vector3PC6CActor(CActor* camera, const vector3*);
void RenderShadow__6CActorFf(CActor*, float distance);
void addToCounter(Counter*, int);
}

// 0x801CC6C8: draws the shadow too when the camera can see this boss.
void CBossCreature::fn_801CC6C8() {
    RemovePublicSetting(static_cast<PublicSettingType>(0x200000));
    CCreature::Render();
    if (m_drawsShadow && HasShadow(this) && Rendering__13DebugSettings[9]) {
        const vector3& position = m_position;
        bool rendered = false;
        CActor* camera = Camera__6CLevelCFi(m_level, 0);
        if (ApplyPosition__22CLinkEventToSpawnActorCFR7vector3PC6CActor(camera, &position)) {
            rendered = true;
            float distance = x_sqrt__Ff(DistanceSquared(position, camera->m_position));
            m_privateSettings |= 0x10;
            AddPublicSetting(static_cast<PublicSettingType>(0x200000));
            FadeView* view = _g_Game->m_view;
            float nearFade = view->m_nearFade;
            float farFade = view->m_farFade;
            view->SetFade(1.0f, 1.0f);
            RenderShadow__6CActorFf(this, distance);
            view->SetFade(nearFade, farFade);
        }
        addToCounter(&lbl_8030AB20, rendered);
        addToCounter(&lbl_8030AB34, !rendered);
    }
}

extern "C" int targetIsSet(const CGeneralAi::CTarget*);

inline bool HasMoveTarget(const CCreature& creature) { return targetIsSet(&creature.m_moveTarget) != 0; }

// 0x801CC82C: is the target within range? The height counts only for a creature that swims or flies.
int CGeneralAi::HasReachedMoveTarget(float range) const {
    const CCreature& self = Creature();
    if (HasMoveTarget(self)) {
        float squared;
        if (self.MovesVertically()) {
            const vector3& target = self.m_moveTarget.Position();
            const vector3& position = m_position;
            squared = DistanceSquared(position, target);
        } else {
            const vector3& target = self.m_moveTarget.Position();
            squared = FlatDistanceSquared(m_position, target);
        }
        return squared <= range * range;
    }
    return true;
}

extern "C" {
extern int lbl_8031EBB0;
extern const CActor::dynamic_cast_info_type m_dynamic_cast_info__9CCreature;
extern const CActorModeInfo m_ModeTable__9CCreature[];
extern const CActorModeInfoList m_ModeHierarchy__9CCreature;

// 0x801CC948
void fn_801CC948(int initialize, int priority) {
    if (priority == 0xFFFF && initialize)
        lbl_8031EBB0 = 0;
}

// 0x801CC970: slot 1 of the method table. A plain function: the file that defines the first virtual function gets the method table.
const CActor::dynamic_cast_info_type* fn_801CC970() { return &m_dynamic_cast_info__9CCreature; }

CSimpleCreature* fn_801CF7A0(void*, const char* name, const char* className, const char* geometryFileName);

// 0x801CC97C: Make
CSimpleCreature* Make__15CSimpleCreatureFPCcPCcPCc(const char* name, const char* className, const char* geometryFileName) {
    return fn_801CF7A0(operator new(1400), name, className, geometryFileName);
}

float GetDefaultNudgeBackMultiplier__22_unnamed_Creature_cpp_FQ213CPlayerAttack16PlayerAttackType(int attack);
float GetDefaultNudgeUpMultiplier__22_unnamed_Creature_cpp_FQ213CPlayerAttack16PlayerAttackType(int attack);
}

// 0x801CC9C4
float CCreature::fn_801CC9C4() const { return m_increaseScale; }

float CCreature::NudgeBackMultiplier(CPlayerAttack::PlayerAttackType attack) const {
    float multiplier;
    if (HasFixedNudges() || m_hasFixedNudges)
        multiplier = m_nudgeBackMultipliers[attack];
    else
        multiplier = GetDefaultNudgeBackMultiplier__22_unnamed_Creature_cpp_FQ213CPlayerAttack16PlayerAttackType(attack);
    return m_nudgeScale * multiplier;
}

float CCreature::NudgeUpMultiplier(CPlayerAttack::PlayerAttackType attack) const {
    float multiplier;
    if (HasFixedNudges() || m_hasFixedNudges)
        multiplier = m_nudgeUpMultipliers[attack];
    else
        multiplier = GetDefaultNudgeUpMultiplier__22_unnamed_Creature_cpp_FQ213CPlayerAttack16PlayerAttackType(attack);
    return m_nudgeScale * multiplier;
}

// The tasks and the functions of the modes: each runs one virtual function. The mode table points at them.
extern "C" int fn_801CCAB4(CCreature& creature) {
    creature.DetectAndTargetPlayer();
    return 1;
}
const CActorModeInfo* CCreature::ModeTable() const { return m_ModeTable__9CCreature; }
const CActorModeInfoList* CCreature::ModeHierarchy() const { return &m_ModeHierarchy__9CCreature; }
extern "C" {
int fn_801CCB04(CCreature& creature) {
    creature.DetectPlayerAttack();
    return 1;
}
void EnterIdle__9CCreatureFR6CActor(CCreature& creature) { creature.EnterIdleMode(); }
void AdvanceIdle__9CCreatureFR6CActorf(CCreature& creature, float time) { creature.AdvanceIdleMode(time); }
void ExitIdle__9CCreatureFR6CActor(CCreature& creature) { creature.ExitIdleMode(); }
void EnterAlert__9CCreatureFR6CActor(CCreature& creature) { creature.EnterAlertMode(); }
void AdvanceAlert__9CCreatureFR6CActorf(CCreature& creature, float time) { creature.AdvanceAlertMode(time); }
void ExitAlert__9CCreatureFR6CActor(CCreature& creature) { creature.ExitAlertMode(); }
void EnterPatrol__9CCreatureFR6CActor(CCreature& creature) { creature.EnterPatrolMode(); }
void AdvancePatrol__9CCreatureFR6CActorf(CCreature& creature, float time) { creature.AdvancePatrolMode(time); }
void ExitPatrol__9CCreatureFR6CActor(CCreature& creature) { creature.ExitPatrolMode(); }
void EnterApproach__9CCreatureFR6CActor(CCreature& creature) { creature.EnterApproachMode(); }
void AdvanceApproach__9CCreatureFR6CActorf(CCreature& creature, float time) { creature.AdvanceApproachMode(time); }
void ExitApproach__9CCreatureFR6CActor(CCreature& creature) { creature.ExitApproachMode(); }
void EnterAttack__9CCreatureFR6CActor(CCreature& creature) { creature.EnterAttackMode(); }
}
