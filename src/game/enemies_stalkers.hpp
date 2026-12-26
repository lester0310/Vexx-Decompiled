#ifndef GAME_ENEMIES_STALKERS_HPP
#define GAME_ENEMIES_STALKERS_HPP
// Shared by the units of the minion, which fights with a weapon, and the enemy that turns its head to its target
// (0x801DC458 - 0x801DE720).
//
// INFERRED: the names of the types and fields come from what the code does with them. "Minion" is a text of the game.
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


extern "C" {
extern const int __vt__13CShadowMinion[], __vt__6CShark[];
extern char m_ModeHierarchy__13CShadowMinion[], m_ModeTable__13CShadowMinion[], lbl_80285B00[], m_ModeHierarchy__6CShark[], m_ModeTable__6CShark[];
extern const Property MemberProperties__13CShadowMinion, MemberProperties__6CShark;

Creature* DrivenMachinePart__6CActorCFi(Creature*, int);
void HandleHey__6CActorFR6CActorP6CActorPCcf(Creature*, Creature*, Creature*, const char*, float);
void End__6CActorFv(ActorBase*);
void AddCounters__6CActorFi(Creature*, int);
void RefreshCollisionGeometry__6CActorFv(Creature*);
int DrivenMachinePartCount__6CActorCFv(Creature*);
void RemoveDrivenMachinePart__6CActorFP6CActor(Creature*, Creature*);
void DeactivateOverrideBone__6CActorCFi(Creature*, int bone);
int EnterAttackOrNextBestMode__9CCreatureFv(Creature*);
void Begin__9CCreatureFv(Creature*);
int PitchTowardsTarget__9CCreatureFf(Creature*, float);       // returns a value; the order of the instructions at the call depends on it
void HandleBeingHurt__9CCreatureFv(Creature*);
void __sinit_ShadowCreep_cpp(int, int);
const Matrix4* HeadTrackCallBack__6CSharkFPC7matrix4PC7matrix4RC7vector3iPv(const Matrix4*, const Matrix4*, const Vec3&, int bone, void* actor);
void EnterIdleLookMode__13CShadowMinionFv();
void AdvanceIdleLookMode__13CShadowMinionFf(Creature*);
void ExitIdleLookMode__13CShadowMinionFv();
void EnterSwingLowMode__13CShadowMinionFv(Creature*);
void AdvanceSwingLowMode__13CShadowMinionFf(Creature*);
void ExitSwingLowMode__13CShadowMinionFv(Creature*);
void EnterSwingHighMode__13CShadowMinionFv(Creature*);
void AdvanceSwingHighMode__13CShadowMinionFf(Creature*);
void ExitSwingHighMode__13CShadowMinionFv(Creature*);
void EnterThrowMode__13CShadowMinionFv(Creature*);
void AdvanceThrowMode__13CShadowMinionFf(Creature*);
void ExitThrowMode__13CShadowMinionFv();
void EnableWeaponPlayerCollision__13CShadowMinionFv(Creature*);
void DisableWeaponPlayerCollision__13CShadowMinionFv(Creature*);
void EnterIdleAttackMode__13CShadowMinionFv();
void AdvanceIdleAttackMode__13CShadowMinionFf(Creature*);
void ExitIdleAttackMode__13CShadowMinionFv();
}

inline WeaponHolder* HolderOf(const Creature* self) {
    return self->visibility ? reinterpret_cast<const Holders*>(self->visibility)->first : 0;
}
inline int WeaponKind(const Creature* self) { return HolderOf(self)->weapon->kind; }

inline double Square(double value) { return value * value; }

inline LookerTable* ConstructLooker(LookerTable* self, int type, int name, int file) {
    __ct__9CCreatureFPCcPCcPCc(reinterpret_cast<CreatureTable*>(self), type, name, file);
    self->table = __vt__6CShark;
    LookAngles lowest(-0.17453292f, -0.61086524f, 0.0f);
    LookAngles highest(0.17453292f, 0.61086524f, 0.0f);
    self->look.lowest = lowest;
    self->look.highest = highest;
    self->look.current.Set(0.0f, 0.0f, 0.0f);
    self->value1192 = -1.0f;
    self->byte944 = 1;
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
