// Vexx (GJXP51) - Shadow minion modes and its companion creature
// Range: 0x801C0004 - 0x801C07A8 (1956 bytes, 33 functions)
#include "game/creature.hpp"

extern "C" {
void* __nw__FUi(unsigned int size);
void setAnimationMultiplier(ActorBase*, int, float);
void UseGroundInfo__6CActorFi(ActorBase*, int);
void AddPublicSetting__6CActorFQ26CActor17PublicSettingType(ActorBase*, int);
void ResetTargets__10CGeneralAiFv(Creature*);
void fn_801D3518(ActorTarget*, Creature*);
}

// A delay picked at random around a base value.
struct RandomDelay {
    float base, spread, duration, elapsed;
    void Reset() {
        duration = base + x_frand__Fff(-spread, spread);
        duration = maxFloat(duration, 0.0f);
        elapsed = 0.0f;
    }
};

// One value per remaining health point.
template <int N> struct HealthTable {
    float values[N];
    float At(int index) const { return values[index]; }
};

struct ShadowMinion : Creature {
    int word1400[62];
    RandomDelay attackDelay;        // 1648
    int word1664[8];
    int hitCount;                   // 1696
    int repeats;                    // 1700
    int word1704;
    HealthTable<15> speeds;         // 1708
    HealthTable<28> waits;          // 1768
    char byte1880[2];
    unsigned char wounded;                  // 1882
    unsigned char charging;                 // 1883
};

extern "C" {
void fn_801C0004(ShadowMinion* self) {
    const float chaseTime = 0.2f;
    if (self->ModeTime() > chaseTime)
        fn_801D3518(&self->target1368, 0);
    if (self->animationDone)
        self->V76(4);
}

void fn_801C008C(ShadowMinion* self) {
    if (self->HealthPoints() < 2.0f)
        self->wounded = true;
    self->V116();
}

void fn_801C00F8(ShadowMinion* self) {
    Level* level = self->level;
    ActorTarget* prey = &self->target1368;
    fn_801D3518(prey, Player__6CLevelCFi(level, 0));
}

void fn_801C013C(ShadowMinion* self) {
    if (self->animationDone)
        self->V76(27);
}

void fn_801C0184(ShadowMinion*) {}
void fn_801C0188(ShadowMinion*) {}

void fn_801C018C(ShadowMinion* self) {
    if (self->animationDone) {
        if (self->repeats > 0) {
            self->repeats--;
            self->V76(26);
        } else {
            self->repeats = -1;
            self->V76(4);
        }
    }
}

void fn_801C0210(ShadowMinion* self) { self->attackDelay.Reset(); }
void fn_801C0284(ShadowMinion*) {}

void fn_801C0288(ShadowMinion* self) {
    if (self->animationDone)
        self->V76(4);
}

void fn_801C02D0(ShadowMinion*) {}

void fn_801C02D4(ShadowMinion* self) {
    ResetTargets__10CGeneralAiFv(self);
    const HealthTable<15>& speeds = self->speeds;
    setAnimationMultiplier(self, 1, speeds.At((int)self->HealthPoints() - 1));
}

void fn_801C0344(ShadowMinion* self) { setAnimationMultiplier(self, 1, 1.0f); }
void fn_801C0370(ShadowMinion* self) { ResetTargets__10CGeneralAiFv(self); }

void fn_801C0390(ShadowMinion* self) {
    if (self->animationDone)
        self->V76(8);
}

void fn_801C03D8(ShadowMinion*) {}
void fn_801C03DC(ShadowMinion*) {}

void fn_801C03E0(ShadowMinion* self) {
    if (self->animationDone)
        self->V76(32);
}

void fn_801C0428(ShadowMinion*) {}
void fn_801C042C(ShadowMinion*) {}

void fn_801C0430(ShadowMinion* self) {
    float time = self->ModeTime();
    const HealthTable<28>& waits = self->waits;
    if (time > waits.At((int)self->HealthPoints() - 1))
        self->V76(12);
}

void fn_801C04C8(ShadowMinion*) {}
void fn_801C04CC(ShadowMinion* self) { self->hitCount++; }

void fn_801C04DC(ShadowMinion* self) {
    if (self->animationDone)
        self->V76(12);
}

void ExitJumpTurnMode__Q26Bosses12CMonsterYabuFv(ShadowMinion* self) {
    setAnimationMultiplier(self, 1, 1.0f);
    self->speed = 1.0f;
    UseGroundInfo__6CActorFi(self, 0);
    self->charging = false;
}

void ExitHitReactionMode__Q26Bosses12CMonsterYabuFv(ShadowMinion*) {}

// The follower code below was a separate source file. Its constants start with
// this word, which nothing in the game reads.
extern const float lbl_80282DF8;
const float lbl_80282DF8 = 0.0f;

void __dt_t8safe_ptr1Z6CActor(ActorPtr*, int);
void __ct__17safe_ptr_6CActor_FP6CActor(ActorPtr*, void*);
Creature* __cl__Ct8safe_ptr1Z6CActor(const ActorPtr*);
extern void* const lbl_802BD360[];
extern const char lbl_80282BC8[], lbl_80282B84[];
}

// A minion that follows the player and belongs to another creature.
struct Follower : ActorBase {
    void* const* modes;             // 608
    int word612[145];
    float reach;                    // 1192
    int word1196[51];
    Creature* player;               // 1400
    Vec3 lastPosition;              // 1404
    ActorPtr owner;                 // 1416
    unsigned char flag1428, flag1429, flag1430;
};

extern "C" {
void fn_801C3840(Follower*, const char*, const char*, const char*);
void __dt__9CCreatureFv(Follower*, int);
void Setup__9CCreatureFv(Follower*);
float MovingSpeed__9CCreatureCFv(Follower*);

void __dt__Q36Bosses12CNormalYabu216CYabuBigFireballFv(Follower* self, int flags) {
    self->modes = lbl_802BD360;
    __dt_t8safe_ptr1Z6CActor(&self->owner, 2);
    __dt__9CCreatureFv(self, flags);
}

Follower* Make__Q36Bosses12CNormalYabu216CYabuBigFireballFPCcPCcPCc(const char* name, const char* geometry, const char* animation) {
    Follower* self = (Follower*)__nw__FUi(sizeof(Follower));
    fn_801C3840(self, name, geometry, animation);
    self->modes = lbl_802BD360;
    self->player = 0;
    self->lastPosition.Set(0.0f, 0.0f, 0.0f);
    __ct__17safe_ptr_6CActor_FP6CActor(&self->owner, 0);
    self->flag1428 = false;
    self->flag1429 = false;
    self->flag1430 = false;
    return self;
}

void Setup__Q36Bosses12CNormalYabu216CYabuBigFireballFv(Follower* self) {
    Setup__9CCreatureFv(self);
    self->reach = -1.0f;
    self->player = Player__6CLevelCFi(self->level, 0);
    self->lastPosition = Player__6CLevelCFi(self->level, 0)->position;
    self->settings548 |= 0x140;
    AddPublicSetting__6CActorFQ26CActor17PublicSettingType(self, 0x80000);
}

int BounceAndDamagePlayerOnCollision__Q36Bosses12CNormalYabu216CYabuBigFireballCFv(Follower*) { return 0; }

struct Slots {
    int word0;
    unsigned capacity, used;
    bool HasRoom() const { return used <= capacity; }
};

struct Owner : Creature {
    int word1400[38];
    Slots slots;                    // 1552
};

// 0x801C06F8: turn speed; faster while the owner is at full strength.
float MovingSpeed__Q36Bosses12CNormalYabu216CYabuBigFireballCFv(Follower* self) {
    const float fastTurn = 7.0f;
    Owner* owner = (Owner*)__cl__Ct8safe_ptr1Z6CActor(&self->owner);
    if (owner && owner->slots.HasRoom() && owner->HealthPoints() == 1.0f && self->flag1429)
        return fastTurn;
    return MovingSpeed__9CCreatureCFv(self);
}

const char* ModeTable__Q26Bosses12CNormalYabu2CFv() { return lbl_80282BC8; }
const char* ModeHierarchy__Q26Bosses12CNormalYabu2CFv() { return lbl_80282B84; }
}
