#ifndef GAME_MINIGAME_AI_CLASS_HPP
#define GAME_MINIGAME_AI_CLASS_HPP

// The opponents of the mini games. Class names: the symbols of the PS2 build. The method table __vt__Q28MiniGame144CTakeAwayUserControlAI_Q38MiniGame20CFallAwayGameReferee29NoControlWhileFallingBehavior_Q38MiniGame20CFallAwayGameReferee20RestorePlayerControl_ belongs to CRingsGameAI
// (its constructor has that name). Fields: the functions of the class; the names are INFERRED.
#include "game/rings_game_referee.hpp"

// One state of a state machine
class CState {
public:
    // 0: table of virtual functions: destructor, Setup, Update, Exit, and three reactions of the mini games
    const void* m_methodTable;
};

namespace MiniGame {

class CRingsGameAI : public CJinxedMiniGameAI {
public:
    CRingsGameAI();
    void fn_801F0E38();  // slot 99 of the method table
};

// The first state of CRingsGameAI (table lbl_802D1278). INFERRED: the name
class CChaseState : public CState {
public:
    CState* fn_801F08D8(float time, CRingsGameAI* ai);  // slot 3, Update
    int fn_801F0B44(CRingsGameAI* ai);                  // does it hold the player?
    void fn_801F0F94(CRingsGameAI* ai);                 // chooses a target
};

// The second state (table __vt__Q38MiniGame144CTakeAwayUserControlAI_Q38MiniGame20CFallAwayGameReferee29NoControlWhileFallingBehavior_Q38MiniGame20CFallAwayGameReferee20RestorePlayerControl_10CStateHold). The PS2 build calls it CStateHold.
class CHoldState : public CState {
public:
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

// For the functions that make or delete an object: the method tables are not in the source yet (step 5b).
inline void SetMethodTable(CActor* actor, const void* table) {
    *reinterpret_cast<const void**>(reinterpret_cast<char*>(actor) + 608) = table;
}

extern "C" {
extern const float lbl_8027D4E0;  // 0.0f
extern const float lbl_8027D4E4;  // 0.95f
extern const void* const __vt__Q38MiniGame144CTakeAwayUserControlAI_Q38MiniGame20CFallAwayGameReferee29NoControlWhileFallingBehavior_Q38MiniGame20CFallAwayGameReferee20RestorePlayerControl_10CStateHold[];
extern const void* const lbl_802D1278[];
extern const void* const __vt__Q28MiniGame144CTakeAwayUserControlAI_Q38MiniGame20CFallAwayGameReferee29NoControlWhileFallingBehavior_Q38MiniGame20CFallAwayGameReferee20RestorePlayerControl_[];
extern int lbl_8031ED30;
MiniGame::CRingsGameReferee* aiGetMinigame(const MiniGame::CJinxedMiniGameAI*) __asm__("sym_MiniGame_CJinxedMiniGameAI_GetMiniGameRef");
void AddStep(VectorOf<CBaseVexxAI::CStep>*, const CBaseVexxAI::CStep&) __asm__("fn_802524F0");
void ClearSteps(VectorOf<CBaseVexxAI::CStep>*) __asm__("fn_8024EC04");
int fn_80198354(CActor*);
int x_rand2__Fii(int low, int high);
void SetState__13CStateMachineFPQ213CStateMachine6CState(CStateMachine*, CState*);
void AddState__13CStateMachineFUiPQ213CStateMachine6CState(CStateMachine*, unsigned int number, CState*);
void __ct__Q28MiniGame17CJinxedMiniGameAIFUi(MiniGame::CJinxedMiniGameAI*, unsigned int states);
void __dt__Q28MiniGame17CJinxedMiniGameAIFv(MiniGame::CJinxedMiniGameAI*, int flags);
void __dt__Q38MiniGame17CJinxedMiniGameAI14CMiniGameStateFv(CState*, int flags);
void fn_801F068C(MiniGame::CJinxedMiniGameAI*);
MiniGame::CChaseState* fn_801F0F4C(MiniGame::CChaseState*);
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
