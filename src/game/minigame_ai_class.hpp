#ifndef GAME_MINIGAME_AI_CLASS_HPP
#define GAME_MINIGAME_AI_CLASS_HPP

// CRingsGameAI: the opponent in the rings game. Class and function names are from the PS2 build. INFERRED: the names of the fields, and what is marked.
// In a header without #pragma interface: so the compiler makes the method tables in RingsGameAI.cpp.
#include "game/rings_game_referee.hpp"
#include "game/minigame_state.hpp"

namespace MiniGame {

// Method table: 0x802D12C0
class CRingsGameAI : public CJinxedMiniGameAI {
public:
    class CStateCollect;
    class CStateAttack;

    CRingsGameAI();
    virtual void Setup();              // 49
    virtual ~CRingsGameAI();           // 91
    virtual void StartAI();            // 99
};

// The first state: goes to its target. Method table: 0x802D1278
class CRingsGameAI::CStateCollect : public CMiniGameState {
public:
    CStateCollect();
    virtual ~CStateCollect();                                    // 1
    virtual void Setup(CStateMachine* machine);                  // 2
    virtual CState* Update(float time, CStateMachine* machine);  // 3
    virtual void Exit(CStateMachine* machine);                   // 4
    int CheckForAttackingNearbyPlayer(CJinxedMiniGameAI* ai);
    void UpdateRingTarget(CJinxedMiniGameAI* ai);
};

// The second state: hits a player that is near. INFERRED: the name; the PS2 build has CStateRings, which does nothing. Method table: 0x802D1230
class CRingsGameAI::CStateAttack : public CMiniGameState {
public:
    virtual ~CStateAttack();
    virtual void Setup(CStateMachine* machine);
    virtual CState* Update(float time, CStateMachine* machine);
    virtual void Exit(CStateMachine* machine);

    float m_elapsed;  // 4
};

}

// Small functions of these files. INFERRED: the names
inline float Square(float value) { return value * value; }
inline float FlatDistanceSquared(const CActor* a, const CActor* b) {
    return Square(a->m_position.x - b->m_position.x) + Square(a->m_position.z - b->m_position.z);
}
inline float Absolute(float value) {
    if (value < 0.0f) value = -value;
    return value;
}
// CPlayerObject: 648 (m_miniGameAI). The shared class of the player can replace this function.
inline MiniGame::CJinxedMiniGameAI* OpponentOf(const CPlayerObject* player) { return reinterpret_cast<MiniGame::CJinxedMiniGameAI* const*>(player)[162]; }
// CPlayerObject: 2124. The shared class of the player can replace this function.
inline int IsIt(const CActor* player) { return reinterpret_cast<const int*>(player)[531]; }
inline bool IsTarget(const CActor* actor) {
    bool result = true;
    if (!(actor->m_kinds & CActor::kCanBePickedUp)) result = false;
    return result;
}

extern "C" {
extern const float lbl_8027D4E0;  // 0.0f
extern const float lbl_8027D4E4;  // 0.95f
extern int lbl_8031ED30;
MiniGame::CRingsGameReferee* aiGetMinigame(const MiniGame::CJinxedMiniGameAI*) __asm__("sym_MiniGame_CJinxedMiniGameAI_GetMiniGameRef");
void AddStep(VectorOf<CBaseVexxAI::CStep>*, const CBaseVexxAI::CStep&) __asm__("push_back__Q25x_std92vector_Q211CBaseVexxAI14AIPlayerAction_Q25x_std42allocator_Q211CBaseVexxAI14AIPlayerAction__FRCQ211CBaseVexxAI14AIPlayerAction");
void ClearSteps(VectorOf<CBaseVexxAI::CStep>*) __asm__("clear__Q25x_std92vector_Q211CBaseVexxAI14AIPlayerAction_Q25x_std42allocator_Q211CBaseVexxAI14AIPlayerAction__Fv");
int IsPlayerInLedgeGrabMode__13CPlayerObjectCFv(CActor*);
int x_rand2__Fii(int low, int high);
}

inline void AddThreeSteps(VectorOf<CBaseVexxAI::CStep>& steps, int kind, float seconds) {
    AddStep(&steps, CBaseVexxAI::CStep(kind, seconds));
    AddStep(&steps, CBaseVexxAI::CStep(kind, seconds));
    AddStep(&steps, CBaseVexxAI::CStep(kind, seconds));
}

#ifdef TARGET_GC
#define OPPONENT_OFFSET(type, member, offset) \
    typedef char type##_##member##_is_at_##offset[(unsigned int)&reinterpret_cast<type*>(0)->member == offset ? 1 : -1]
OPPONENT_OFFSET(CStateMachine, m_states, 628);
OPPONENT_OFFSET(CBaseVexxAI, m_speed, 672);
OPPONENT_OFFSET(CBaseVexxAI, m_steps, 688);
#undef OPPONENT_OFFSET
typedef char CRingsGameReferee_hole_is_at_968[(unsigned int)&reinterpret_cast<MiniGame::CRingsGameReferee*>(0)->m_hole == 968 ? 1 : -1];
#endif

#endif
