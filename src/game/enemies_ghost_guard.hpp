#ifndef GAME_ENEMIES_GHOST_GUARD_HPP
#define GAME_ENEMIES_GHOST_GUARD_HPP
// Shared by the units of the ghost, the guards and the Flink enemy (0x801E1B98 - 0x801E4414).
//
// INFERRED: the names of the types and fields come from what the code does with them. The class names CGhost, CYabuGuard and CFlink
// are suggested by the PS2 version.
#include "game/enemies_creature_modes.hpp"

struct Ghost : Creature {
    int stunned;                    // 1400: hit while it was visible
};

// An enemy that jumps to a point behind the player.
struct Lunger : Creature {
    int word1400, word1404;
    int lunging;                    // 1408
};

struct Flink : Creature {
    float modeLimit;                // 1400
    float modeElapsed;              // 1404
    float chance;                   // 1408: of mode 19 after a mode ends
};

// The table pointer as a plain field, for the functions that set it.
struct FlinkTable {
    char pad0[608];
    const void* table;              // 608
    char pad612[335];
    unsigned char fixedSpeeds;      // 947
    char pad948[452];
    float modeLimit, modeElapsed, chance;
};
struct LungerTable {
    char pad0[608];
    const void* table;              // 608
    char pad612[788];
    int word1400, word1404, lunging;
};

struct DamageInfo {
    char pad0[52];
    int kinds;                      // 52
};
struct Attacker {
    char pad0[1980];
    int attackKind;                 // 1980: from 1, 0 for none
    int attackNumber;               // 1984
    char pad1988[232];
    int bounceKind;                 // 2220
};
inline int AttackKind(const Creature* actor) { return reinterpret_cast<const Attacker*>(actor)->attackKind; }
inline int KindBit(int kind) { return 1 << (kind - 1); }
inline int AttackNumber(const Creature* actor) { return reinterpret_cast<const Attacker*>(actor)->attackNumber; }

struct GuardedActor {
    char pad0[232];
    int hotPoint, bone;             // 232
};
struct Matrix { float m[4][4]; };

extern "C" {
extern char m_ModeTable__6CGhost[], m_ModeHierarchy__6CGhost[], m_ModeTable__8CWhisper[], m_ModeHierarchy__8CWhisper[], m_ModeTable__8CSnicker[], m_ModeHierarchy__8CSnicker[], m_ModeTable__10CYabuGuard[], m_ModeHierarchy__10CYabuGuard[];
extern const int __vt__6CGhost[], __vt__8CWhisper[], __vt__8CSnicker[], __vt__10CYabuGuard[], __vt__11CAttachment[];
extern const Property MemberProperties__8CWhisper, MemberProperties__8CSnicker, MemberProperties__10CYabuGuard;
extern void* FADEOUT_NORMAL_CAUSE_NAME__21_unnamed_Whisper_cpp_;
extern void* FADEOUT_FAST_CAUSE_NAME__21_unnamed_Whisper_cpp_;
extern void* FADEOUT_STUNNED_CAUSE_NAME__21_unnamed_Whisper_cpp_;
extern const float lbl_802831A4;    // 0.5
extern int lbl_8031ECC8, lbl_8031ECD8;
extern const int FlankAnimationOverlays__23_unnamed_YabuGuard_cpp_[2];

Vec3 BuildAngles__15CSchizoRotationFRC10quaternion(const float* quaternion);
void* Refresh__6CActorCFv(void*);
void Update__6CActorFf(ActorBase*, float);
void SpawnActor__6CLevelFP6CActorP6CActor(Level*, ActorBase*, ActorBase*);
void GetHotPoint__6CActorCFiR7matrix4(GuardedActor*, int, Matrix&);
void __as__t8safe_ptr1Z6CActorRCt8safe_ptr1Z6CActor(ActorPtr*, const ActorPtr*);
void* __ct__6CActorFPCcPCcPCc_800BA2D4(void*, int, int, int);
float x_atan2__Fff(float, float);
float x_acos__Ff(float);
float x_cos__Ff(float);
float x_sqrt__Ff(float);
float x_MinAngleDiff__Fff(float, float);
float x_ModAngle2__Ff(float);
struct CameraView;
int SphereInView__4viewFQ24view6systemRC7vector3f(CameraView&, int, const Vec3&, float);
void SetObjectToWorld__6CActorFRC7matrix4(ActorBase*, const Matrix&);
void Render__6CActorFv(ActorBase*);
GuardedActor* DrivingMachinePart__6CActorCFv(ActorBase*);
GuardedActor* FindMachineConnection__6CActorCFP6CActor(GuardedActor*, ActorBase*);
float YawTo__6CActorCFRC6CActor(const ActorBase*, const ActorBase*);
float Alpha__6CActorCFv(const ActorBase*);
void SetNormalDrawDistance__6CActorFf(ActorBase*, float);
void SetMaxDrawDistance__6CActorFf(ActorBase*, float);
void Setup__9CCreatureFv(Creature*);
void FlankTarget__9CCreatureFv(Creature*);
float HowWellPlayerIsSeen__9CCreatureFv(Creature*);
int TargetIsWithinAttackRange__9CCreatureCFf(Creature*, float);
int HasReachedMoveTarget__10CGeneralAiCFf(Creature*, float);
void BounceAndDamage__9CCreatureFR6CActor(Creature*, Attacker*);
void AdvanceIdleMode__9CCreatureFf(Creature*, float);
void AdvanceRecoverMode__9CCreatureFf(Creature*);
void SetTargets__10CGeneralAiFRC7vector3(Creature*, const Vec3&);
void SetTargets__10CGeneralAiFP6CActor(Creature*, Creature*);
const Vec3& Position__Q210CGeneralAi7CTargetCFv(ActorTarget*);
void Set__Q210CGeneralAi7CTargetFRC7vector3(ActorTarget*, const Vec3&);

void __sinit_Whisper_cpp(int, unsigned short);
void __sinit_YabuGuard_cpp(int, unsigned short);
void EnterSwoopAttackMode__8CSnickerFv(Creature*);
void AdvanceSwoopAttackMode__8CSnickerFf(Creature*);
void ExitSwoopAttackMode__8CSnickerFv(Creature*);
void EnterSwingAxeMode__10CYabuGuardFv(Flink*);
void AdvanceSwingAxeMode__10CYabuGuardFf(Flink*, float);
void ExitSwingAxeMode__10CYabuGuardFv(Creature*);
void EnterPullAxeMode__10CYabuGuardFv(Creature*);
void AdvancePullAxeMode__10CYabuGuardFf(Creature*);
void ExitPullAxeMode__10CYabuGuardFv(Creature*);
}

// Brings an actor back when the camera does not see its place any more.
struct Respawner : CreatureModes {
    int word612;
    ActorBase* subject;             // 616
    float delay;                    // 620
};
struct CameraView { int words[60]; };
struct CameraActor : CreatureModes {
    char pad612[4];
    CameraView view;                // 616
    CameraView& View() {
        if (flags50) {
            V97(parent ? Refresh__6CActorCFv(parent) : 0);
            flags50 = 0;
        }
        return view;
    }
};
inline Creature* Player(const Creature* self) { return Player__6CLevelCFi(self->level, 0); }

inline void* TargetActor(const ActorTarget& target) {
    return target.kind == 1 ? __cl__Ct8safe_ptr1Z6CActor(&target.actor) : 0;
}

inline Vec3 operator+(const Vec3& a, const Vec3& b) { return Vec3(a.x + b.x, a.y + b.y, a.z + b.z); }
inline Vec3 operator*(const Vec3& a, float s) { return Vec3(a.x * s, a.y * s, a.z * s); }

inline char TryMode(Creature* self, int mode) { return self->V76(mode) != 0; }
// INFERRED: that the result goes through a variable. Retail shares the end of these calls, which it never does for a plain call.
inline bool ChangeMode(Creature* self, int mode) {
    bool changed = TryMode(self, mode);
    return changed;
}

// The angles for changes; the transform must be made again.
inline Vec3& ChangeAngles(Creature* self) {
    self->flags50 |= 2;
    return self->rotation.Angles();
}
inline Vec3 CurrentAngles(const Creature* self) {
    if (self->rotation.isQuaternion)
        return BuildAngles__15CSchizoRotationFRC10quaternion(self->rotation.quaternion);
    return self->rotation.angles;
}

inline float Heading(const Vec3& direction) { return x_atan2__Fff(direction.x, direction.z); }

// Goes to the target by one step at most.
inline float Approach(float value, const float& target, float step) {
    float difference = target - value;
    if (difference < -step)
        return value - step;
    return difference > step ? value + step : target;
}
inline float Clamp(float value, float low, float high) { return value <= low ? low : value >= high ? high : value; }

// Can it hurt the player? The ghost cannot while it is nearly invisible.
inline bool IsDangerous(const Creature* self) {
    bool dangerous = false;
    if (Mode(self) == 5 || (Mode(self) == 19 && Alpha__6CActorCFv(self) > 0.4f))
        dangerous = true;
    return dangerous;
}

inline float FlatDistanceSquared(const ActorBase* a, const ActorBase* b) {
    float x = a->position.x - b->position.x, z = a->position.z - b->position.z;
    return x * x + z * z;
}
inline float Square(float value) { return value * value; }

// A point on the line from the creature to the player, beyond the player, at the player's height.
inline void AimBeyondPlayer(Creature* self, float factor) {
    Creature* player = Player(self);
    Vec3 toPlayer = player->position;
    toPlayer -= self->Position();
    Vec3 point(toPlayer.x * factor + player->Position().x, player->Position().y, toPlayer.z * factor + player->Position().z);
    Set__Q210CGeneralAi7CTargetFRC7vector3(&self->target1368, point);
    Set__Q210CGeneralAi7CTargetFRC7vector3(&self->target, point);
}

// Makes the direction one unit long in the X-Z plane; false when it is too short.
inline bool NormalizeOnly(Vec3& v) {
    float lengthSquared = v.x * v.x + v.z * v.z;
    bool valid = lengthSquared >= 1e-25f;
    if (valid) {
        float scale = x_1oversqrt__Ff(lengthSquared);
        v.x *= scale;
        v.z *= scale;
    }
    return valid;
}
inline bool NormalizeFlat(Vec3& v) {
    v.y = 0.0f;
    return NormalizeOnly(v);
}

inline float Dot(const Vec3& a, const Vec3& b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
inline float Length(const Vec3& v) { return x_sqrt__Ff(v.SquaredLength()); }
inline float AngleBetween(const Vec3& a, const Vec3& b) {
    float lengths = Length(a) * Length(b);
    if (lengths == 0.0f)
        return 0.0f;
    float cosine = Dot(a, b) / lengths;
    if (cosine > 1.0f)
        cosine = 1.0f;
    else if (cosine < -1.0f)
        cosine = -1.0f;
    return x_acos__Ff(cosine);
}

#endif
