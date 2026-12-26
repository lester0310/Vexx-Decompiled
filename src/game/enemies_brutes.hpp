#ifndef GAME_ENEMIES_BRUTES_HPP
#define GAME_ENEMIES_BRUTES_HPP
// Shared by the units of the hobbletrod, the hulk and two enemies like them (0x801D58DC - 0x801D6F94).
//
// INFERRED: the names of the types and fields come from what the code does with them.
#include "game/enemies_projectile_enemies.hpp"

// Walks faster and faster to the player.
struct Brute : Creature {
    float walkSpeed;                // 1400
    int words1404[3];
    int word1416;                   // 1416
    int word1420;                   // 1420
};

struct BruteTable {
    char pad0[608];
    const void* table;              // 608
    char pad612[312];
    float value924;                 // 924
    char pad928[480];
};

extern "C" {
extern const int __vt__5CHulk[], __vt__6CKrunk[], __vt__7CModdax[];
extern char m_ModeHierarchy__5CHulk[], m_ModeTable__5CHulk[], m_ModeHierarchy__6CKrunk[], m_ModeTable__6CKrunk[], m_ModeHierarchy__7CModdax[], m_ModeTable__7CModdax[];
extern const Property MemberProperties__5CHulk, MemberProperties__6CKrunk;
extern const int lbl_80284F74[3];
extern int lbl_8031EC28;

void sym_CActor_SetAnimationMultiplier(Creature*, int, float);
void sym_CCreature_ExitApproachMode(Creature*);
int sym_CGeneralAi_CTarget_operator(const ActorTarget*);
int EnterApproachOrNextBestMode__9CCreatureFv(Creature*);
void DetectAndTargetPlayer__9CCreatureFv(Creature*);
void EnterAlertMode__9CCreatureFv(Creature*);
void EnterApproachMode__9CCreatureFv(Creature*);
void ExitAlertMode__9CCreatureFv(Creature*);
void AdvanceApproachMode__9CCreatureFf(Creature*, float);
void ExitStunFarMode__9CCreatureFv(Creature*);
void __sinit_HobbleTrod_cpp(int, unsigned short);
BruteTable* __ct__5CHulkFPCcPCcPCc(BruteTable*, int, int, int);
void __sinit_Krunk_cpp(int, int);
}

// INFERRED: what this flag means.
inline bool IsAttackable(const Creature* actor) { return (actor->flags & 0x40000) != 0; }

// Both targets go to one point.
inline void AimAt(Creature* self, const Vec3& point) {
    Set__Q210CGeneralAi7CTargetFRC7vector3(&self->target, point);
    Set__Q210CGeneralAi7CTargetFRC7vector3(&self->target1368, point);
}

// Makes the direction one unit long. Scales a very short one up before the second try.
inline int Normalize(Vec3& v) {
    float square = v.SquaredLength();
    float scale;
    if (square >= 1e-7f) {
        scale = x_1oversqrt__Ff(square);
        v *= scale;
        return 1;
    }
    float x = v.x * 1e6f, y = v.y * 1e6f, z = v.z * 1e6f;
    square = x * x + y * y + z * z;
    if (square >= 1e-7f) {
        scale = x_1oversqrt__Ff(square);
        v.Set(x * scale, y * scale, z * scale);
        return 1;
    }
    return 0;
}

#endif
