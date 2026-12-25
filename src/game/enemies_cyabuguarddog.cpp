// Vexx (GJXP51) - Creatures: the lists of the level, choice of the mode, targets
// Range: 0x801CD790 - 0x801CE084 (2292 bytes, 29 functions)
#include "game/creature_species.hpp"

extern "C" {
void fn_802551F8(ActorList*, CCreature*);
void fn_802552E4(ActorList*, CCreature*);
extern int m_AllCreaturesAreBrainDead__9CCreature;
int PlayAnyModeAnimationFrom__6CActorFi(CActor*, int mode);
int fn_800518A4(CLevel*, const vector3*);
extern int ModeSelectionRecursion;
}

// 0x801CD790: takes this creature out of the level's list of chasers, or puts it in.
void CCreature::HandleChangeInUpdateStatus(int isUpdated) {
    CActor::HandleChangeInUpdateStatus(isUpdated);
    CLevel* level = m_level;
    if (!isUpdated)
        fn_802551F8(&ChasersOf(level), this);
    else
        fn_802552E4(&ChasersOf(level), this);
}

int CCreature::fn_801CD7E8() { return HasReachablePlayer(this); }

void CCreature::fn_801CD88C() { SetAnimationOverlayPlayListNext(0); }

void CCreature::UpdateMode(float time) {
    if (!m_AllCreaturesAreBrainDead__9CCreature)
        CActor::UpdateMode(time);
}

int CCreature::PlayAnyModeAnimation() {
    int handled = CActor::PlayAnyModeAnimation();
    if (!handled) {
        switch (ModeId()) {
        case 9:
        case 10:
            handled = PlayAnyModeAnimationFrom__6CActorFi(this, 8);
            break;
        }
    }
    return handled;
}

int CCreature::BounceAndDamagePlayerOnCollision() const { return ModeId() == 5; }

// 0x801CD968: slot 48 of the method table, HandleBeingRemovedFromLevel
void CCreature::fn_801CD968() {
    CActor::HandleBeingRemovedFromLevel();
    fn_802551F8(&ChasersOf(m_level), this);
    fn_802551F8(&TargetsOf(m_level), this);
}

void CCreature::DoInfrequentUpdate() {
    if (!IsDead(this) && !IsInWater() && !(m_settings & 0x20) && fn_800518A4(m_level, &m_position))
        HandleEntryIntoWater();
}

int CCreature::DoIdle() { return SetMode(1); }
int CCreature::DoPatrol() { return SetMode(2); }
int CCreature::DoApproach() { return SetMode(4); }
int CCreature::DoEvade() { return SetMode(6); }
int CCreature::DoFlank() { return SetMode(7); }
int CCreature::DoAlert() { return SetMode(3); }
int CCreature::DoAttack() { return SetMode(5); }
int CCreature::DoStunned() { return SetMode(8); }
int CCreature::DoStunFar() { return SetMode(9); }
int CCreature::DoStunHigh() { return SetMode(10); }
int CCreature::DoStunFury() { return SetMode(11); }
int CCreature::DoRecover() { return SetMode(12); }
int CCreature::DoTaunt() { return SetMode(13); }
int CCreature::DoRetreat() { return SetMode(14); }
int CCreature::DoReturn() { return SetMode(15); }
int CCreature::DoDie() { return SetMode(16); }

// 0x801CDDC4: chooses the next mode; the counter stops an endless recursion.
int CCreature::EnterEvadeOrNextBestMode() {
    int result;
    if (++ModeSelectionRecursion > 5)
        result = DoIdle();
    else if (m_canEvade)
        result = DoEvade();
    else
        result = EnterAttackOrNextBestMode();
    --ModeSelectionRecursion;
    return result;
}

extern "C" int targetIsSet(const CGeneralAi::CTarget*);

int CCreature::CheckPatrolTarget(CActor&) {
    if (targetIsSet(&m_moveTarget) && IsOutsidePatrolRange(m_moveTarget.Position()))
        PickNewPatrolTarget(0);
    return 1;
}

int CCreature::CheckRetreatTarget(CActor&) {
    if (targetIsSet(&m_moveTarget) && IsOutsidePatrolRange(m_moveTarget.Position()))
        PickNewRetreatTarget(0);
    return 1;
}

int CCreature::ParseProperty(CTextFileParser& parser) { return ParseCreatureProperty(this, parser); }

void CCreature::TargetPlayer(CActor* player) {
    if (!player)
        player = Player__6CLevelCFi(m_level, 0);
    if (player)
        SetTargets(player);
}
