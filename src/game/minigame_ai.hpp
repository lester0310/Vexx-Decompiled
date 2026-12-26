#ifndef GAME_MINIGAME_AI_HPP
#define GAME_MINIGAME_AI_HPP
// Types of the opponents of the "Jinxed" minigame in enemies_minigame_ai_camera.
// Names are INFERRED from how the code uses the values, unless a retail symbol gives them.

struct AiVec3 {
    float x, y, z;
    AiVec3() {}
    AiVec3(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}
    AiVec3 operator-(const AiVec3& other) const { return AiVec3(x - other.x, y - other.y, z - other.z); }
    float SquaredLength() const { return x * x + y * y + z * z; }
};

struct AiHealth {
    int unknown0;
    float value;                    // 4
};
// A body in the arena: a player or an opponent.
struct AiBody {
    char unknown0[52];
    unsigned int settings;          // 52
    char unknown56[16];
    AiVec3 position;                // 72
    char unknown84[428];
    AiHealth* health;               // 512
    char unknown516[1608];
    int isIt;                       // 2124
    bool IsDead() const { return health == 0 || health->value <= 0.0f; }
    bool HasSetting(unsigned int setting) const {
        bool result = true;
        if (!(settings & setting))
            result = false;
        return result;
    }
    bool IsTarget() const { return HasSetting(512); }
};

struct AiTarget {
    int words[3];
};
struct MinigameAi;
extern "C" {
AiBody* AiTarget_Get(const AiTarget*) __asm__("__cl__Ct8safe_ptr1Z6CActor");
void AiTarget_Set(AiTarget*, AiBody*) __asm__("link__t8safe_ptr1Z6CActorP6CActor");
}

// A step of an opponent: what it does and for how long.
struct AiStep {
    int words[4];
    AiStep(int kind, float seconds) __asm__("__ct__Q211CBaseVexxAI14AIPlayerActionFif");
};
struct AiSteps {
    int unknown0;
    AiStep* first;                  // 4
    AiStep* last;                   // 8
    AiStep* capacity;
    unsigned int size() const { return last - first; }
    bool HasSteps() const { return size() != 0; }
};
extern "C" {
void AiSteps_Add(AiSteps*, const AiStep&) __asm__("push_back__Q25x_std92vector_Q211CBaseVexxAI14AIPlayerAction_Q25x_std42allocator_Q211CBaseVexxAI14AIPlayerAction__FRCQ211CBaseVexxAI14AIPlayerAction");
void AiSteps_Clear(AiSteps*) __asm__("clear__Q25x_std92vector_Q211CBaseVexxAI14AIPlayerAction_Q25x_std42allocator_Q211CBaseVexxAI14AIPlayerAction__Fv");
}
inline void addThreeSteps(AiSteps& steps, int kind, float seconds) {
    AiSteps_Add(&steps, AiStep(kind, seconds));
    AiSteps_Add(&steps, AiStep(kind, seconds));
    AiSteps_Add(&steps, AiStep(kind, seconds));
}
inline void clearSteps(AiSteps& steps) {
    if (steps.last > steps.first)
        AiSteps_Clear(&steps);
}

struct AiPawn {
    char unknown0[676];
    AiTarget target;                // 676
};
struct AiEntry {
    char unknown0[648];
    AiPawn* pawn;                   // 648
};
struct JinxedMinigame {
    char unknown0[676];
    int entryCount;                 // 676
    char unknown680[28];
    int isPlaying;                    // 708
    char unknown712[76];
    AiEntry* entries[17];           // 788
    AiBody* chased;                 // 856
    char unknown860[108];
    AiBody* rival;                  // 968
};
struct AiLevel {
    char unknown0[940];
    JinxedMinigame* minigame;       // 940
};
struct AiModes {
    int first;
    int second;
};
struct MinigameAi {
    char unknown0[88];
    AiLevel* level;                 // 88
    char unknown92[524];
    AiBody* body;                   // 616
    char unknown620[12];
    AiModes* modes;                 // 632
    char unknown636[36];
    float speed;                    // 672
    AiTarget target;                // 676
    AiSteps steps;                  // 688
};
struct AiChaseMode {
    int unknown0;
    float elapsed;                  // 4
};

inline float aiSquare(float value) { return value * value; }
inline float aiFlatDistanceSquared(const AiBody* a, const AiBody* b) {
    return aiSquare(a->position.x - b->position.x) + aiSquare(a->position.z - b->position.z);
}
inline float aiAbs(float value) {
    if (value < 0.0f)
        value = -value;
    return value;
}

extern "C" {
extern const float lbl_8027D4E0;    // 0.0f
extern const float lbl_8027D4E4;    // 0.95f
JinxedMinigame* aiGetMinigame(const MinigameAi*) __asm__("sym_MiniGame_CJinxedMiniGameAI_GetMiniGameRef");
int RoundOver__Q28MiniGame16CMiniGameRefereeCFv(JinxedMinigame*);
int IsPlayerInLedgeGrabMode__13CPlayerObjectCFv(AiBody*);
int GetUpFromStun__Q28MiniGame17CJinxedMiniGameAIFv(MinigameAi*);
int IsPlayerStunned__Q28MiniGame16CMiniGameRefereeCFP6CActor(JinxedMinigame*, AiBody*);
float YawTo__6CActorCFRC6CActor(AiBody*, const AiBody*);
void MoveTo__11CBaseVexxAIFRC7vector3(MinigameAi*, const AiVec3*);
void NavigateToTarget__11CBaseVexxAIFRC7vector3(MinigameAi*, const AiVec3*);
AiBody* GetRingClosestToPlayer__Q28MiniGame17CRingsGameRefereeFP13CPlayerObject(JinxedMinigame*, AiBody*);
void SetGoal__Q28MiniGame17CRingsGameRefereeFP13CStateMachineP6CActor(JinxedMinigame*, MinigameAi*, int);
AiBody* ChooseGoal__Q28MiniGame17CRingsGameRefereeFP13CStateMachine(JinxedMinigame*, MinigameAi*);
int x_rand2__Fii(int, int);
}

#endif
