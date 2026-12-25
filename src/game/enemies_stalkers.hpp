#ifndef GAME_ENEMIES_STALKERS_HPP
#define GAME_ENEMIES_STALKERS_HPP
// Shared by the units of the minion, which fights with a weapon, the enemy that turns its head to its target, and the enemy that hides
// (0x801DC458 - 0x801E0134).
//
// INFERRED: the names of the types and fields come from what the code does with them. "Minion" and "Hide" are texts of the game.
#include "game/enemies_head_turn.hpp"

struct MinionWeapon { int word0; int kind; };       // 3, 4: short; 5: long; INFERRED
struct WeaponHolder { int words[2]; MinionWeapon* weapon; };
struct Holders { int words[17]; WeaponHolder* first; };

struct Minion : Creature {
    float alertTime;                // 1400
};

// Turns its head to its target.
struct Looker : Creature {
    Matrix4 head;                   // 1400
    Look look;                      // 1464
};

struct LookPitch { float lowest, highest, current, start; };
struct HideTimes { float first, second, third, fourth; };
// Hides until the player comes near.
struct Hider : Creature {
    Matrix4 head;                   // 1400
    LookPitch pitch;                // 1464
    Vec3 aim;                       // 1480
    Vec3 headPosition;              // 1492
    HideTimes times;                // 1504
};

// The table pointer as a plain field, for the functions that set it.
struct MinionTable {
    char pad0[608];
    const void* table;              // 608
    char pad612[335];
    unsigned char byte947;          // 947
    char pad948[452];
    float alertTime;                // 1400
    int word1404;
};
struct LookerTable {
    char pad0[608];
    const void* table;              // 608
    char pad612[332];
    unsigned char byte944;          // 944
    char pad945[247];
    float value1192;                // 1192
    char pad1196[204];
    Matrix4 head;                   // 1400
    Look look;                      // 1464
    int word1500;
};
struct HiderTable {
    char pad0[608];
    const void* table;              // 608
    char pad612[335];
    unsigned char byte947;          // 947
    char pad948[452];
    Matrix4 head;                   // 1400
    LookPitch pitch;                // 1464
    Vec3 aim, headPosition;         // 1480, 1492
    HideTimes times;                // 1504
};

struct Bounds { char pad0[200]; Vec3 scale; };
struct Bounded { char pad0[508]; Bounds* bounds; };

extern "C" {
extern const int lbl_802CA6C0[], lbl_802CAD68[], lbl_802CB410[];
extern char lbl_802859F4[], lbl_80285A34[], lbl_80285B00[], lbl_80285C20[], lbl_80285C28[], lbl_80285D6C[], lbl_80285DD4[];
extern const Property lbl_80285B20, lbl_80285C60, lbl_80285FA4;
extern const char* lbl_802A7E00;    // "AttachPlayer"
extern const char* lbl_802A7E04;
extern const char* lbl_802A7E08;
extern int lbl_8031ECA8;
// 6.0. Not owned by enemies_hider_attack: a text of another file follows directly, and our object would end with a gap of 4 bytes.
extern const float lbl_80286058;

Creature* DrivenMachinePart__6CActorCFi(Creature*, int);
void HandleHey__6CActorFR6CActorP6CActorPCcf(Creature*, Creature*, Creature*, const char*, float);
void End__6CActorFv(ActorBase*);
void AddCounters__6CActorFi(Creature*, int);
void RefreshCollisionGeometry__6CActorFv(Creature*);
int DrivenMachinePartCount__6CActorCFv(Creature*);
void RemoveDrivenMachinePart__6CActorFP6CActor(Creature*, Creature*);
void fn_800D62F0(Creature*, int bone);
int EnterAttackOrNextBestMode__9CCreatureFv(Creature*);
void Begin__9CCreatureFv(Creature*);
int PitchTowardsTarget__9CCreatureFf(Creature*, float);       // returns a value; the order of the instructions at the call depends on it
void HandleBeingHurt__9CCreatureFv(Creature*);
void fn_801DB414(int, int);
const Matrix4* HeadTrackCallBack__6CSharkFPC7matrix4PC7matrix4RC7vector3iPv(const Matrix4*, const Matrix4*, const Vec3&, int bone, void* actor);
const Matrix4* HeadTrackCallBack__6CSliphFPC7matrix4PC7matrix4RC7vector3iPv(const Matrix4*, const Matrix4*, const Vec3&, int bone, void* actor);
void fn_801DD070();
void fn_801DD074(Creature*);
void fn_801DD0B8();
void fn_801DD0BC(Creature*);
void fn_801DD0DC(Creature*);
void fn_801DD188(Creature*);
void fn_801DD1A8(Creature*);
void fn_801DD1C8(Creature*);
void fn_801DD274(Creature*);
void fn_801DD294(Creature*);
void fn_801DD2B4(Creature*);
void fn_801DD374();
void EnableWeaponPlayerCollision__13CShadowMinionFv(Creature*);
void DisableWeaponPlayerCollision__13CShadowMinionFv(Creature*);
void EnterIdleAttackMode__13CShadowMinionFv();
void AdvanceIdleAttackMode__13CShadowMinionFf(Creature*);
void ExitIdleAttackMode__13CShadowMinionFv();
void EnterHideMode__6CSliphFv(int);
void AdvanceHideMode__6CSliphFf(int, float);
void ExitHideMode__6CSliphFv(int);
void EnterPeekMode__6CSliphFv();
void AdvancePeekMode__6CSliphFf(int);
void ExitPeekMode__6CSliphFv();
void EnterEnterHoleMode__6CSliphFv();
void AdvanceEnterHoleMode__6CSliphFf(int);
void ExitEnterHoleMode__6CSliphFv();
void EnterExitHoleMode__6CSliphFv();
void AdvanceExitHoleMode__6CSliphFf(int);
void ExitExitHoleMode__6CSliphFv();
void fn_801E053C();
void fn_801E0540(int);
void fn_801E05A8();
void fn_801E05AC();
void fn_801E05B0(int);
void fn_801E0618();
void fn_801E061C();
void fn_801E0620(int);
void fn_801E0688();
void fn_801E068C();
void fn_801E0690(int);
void fn_801E06F8();
void fn_801E06FC();
void fn_801E0700(int);
void fn_801E0768();
void fn_801E076C();
void fn_801E0770(int);
void fn_801E07D8();
void fn_801E07DC();
void fn_801E07E0(int);
void fn_801E0848();
void fn_801E084C();
void fn_801E0850(int);
void fn_801E0914();
}

inline WeaponHolder* HolderOf(const Creature* self) {
    return self->visibility ? reinterpret_cast<const Holders*>(self->visibility)->first : 0;
}
inline int WeaponKind(const Creature* self) { return HolderOf(self)->weapon->kind; }

inline double Square(double value) { return value * value; }

inline LookerTable* ConstructLooker(LookerTable* self, int type, int name, int file) {
    fn_801C3840(reinterpret_cast<CreatureTable*>(self), type, name, file);
    self->table = lbl_802CAD68;
    LookAngles lowest(-0.17453292f, -0.61086524f, 0.0f);
    LookAngles highest(0.17453292f, 0.61086524f, 0.0f);
    self->look.lowest = lowest;
    self->look.highest = highest;
    self->look.current.Set(0.0f, 0.0f, 0.0f);
    self->value1192 = -1.0f;
    self->byte944 = 1;
    return self;
}

inline void ClearTimes(HideTimes& times) {
    times.first = -1.0f;
    times.second = -1.0f;
    times.third = -1.0f;
    times.fourth = -1.0f;
}
inline HiderTable* ConstructHider(HiderTable* self, int type, int name, int file) {
    fn_801C3840(reinterpret_cast<CreatureTable*>(self), type, name, file);
    self->table = lbl_802CB410;
    ClearTimes(self->times);
    self->times.first = 0.0f;
    self->times.second = 0.0f;
    self->pitch.lowest = -1.0471976f;
    self->pitch.highest = 1.0471976f;
    self->pitch.current = 0.0f;
    self->pitch.start = 1.5707964f;
    self->byte947 = 1;
    return self;
}

// The mode before the present one.
inline int PreviousMode(const Creature* self) { return LacksMode(self) ? 0 : self->mode->words[0]; }

// INFERRED: is it at the place where it lives?
inline bool IsAtHome(Creature* self) {
    bool home = false;
    if (self->range.reach656 > 0.0f && IsOutsidePatrolRange__9CCreatureCFRC7vector3(self, self->Position()))
        home = true;
    return home;
}

#endif
