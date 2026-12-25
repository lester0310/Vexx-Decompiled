// Vexx (GJXP51) - The player moves along a wall that they climb (PS2 name: CPlayerObject::CommonClimbAdvance, medium)
// Range: 0x80187A78 - 0x80188234 (1980 bytes, 1 function)
// Built with -mps-float. Owns .rodata 0x8027C298-0x8027C2B0, so the constants must stay literals.
//
// INFERRED: the names of fields and helpers come from what the code does with them.
#include "game/creature.hpp"

// A pointer to an actor that is cleared when the actor is deleted.
struct SafeActor {
    void* words[3];
    SafeActor(const SafeActor& other) __asm__("__t8safe_ptr1Z6CActorRCt8safe_ptr1Z6CActor");
    ~SafeActor() __asm__("_._t8safe_ptr1Z6CActor");
    SafeActor& operator=(const SafeActor& other) __asm__("__as__t8safe_ptr1Z6CActorRCt8safe_ptr1Z6CActor");
};

// INFERRED: the size of a CCollision.
struct CollisionSpace { int words[26]; };

// How one hand holds a wall.
struct CWallClimber {
    int isActive;                   // 0
    const Level* level;             // 4
    int mask;                       // 8
    int materialKinds;              // 12
    unsigned char faceKinds;        // 16
    float radius;                   // 20
    float value24, value28;         // 24
    float forwardLimit;             // 32
    float backwardLimit;            // 36
    SafeActor actor;                // 40
    Vec3 position;                  // 52: in the space of the actor
    Vec3 normal;                    // 64
    Vec3 faceNormal;                // 76

    Vec3 Position() const __asm__("sym_CWallClimber_Position");
};

struct ClimbHands {
    Vec3 places[2];
};

struct ClimbingPlayer : CreatureModes {
    char pad612[1872];
    CWallClimber* climbers[2];      // 2484
    char pad2492[52];
    int upperHand;                  // 2544
    int lowerHand;                  // 2548
    int isOnBar;                    // 2552
    char pad2556[12];
    Vec3 handMove;                  // 2568
    char pad2580[80];
    int movingHand;                 // 2660: 0 or 1, 2 for none
    char pad2664[168];
    int word2832, word2836;         // 2832
    char pad2840[412];
    float grabDelay;                // 3252
    char pad3256[360];
    int word3616;                   // 3616
    char pad3620[324];
    ClimbHands climb;               // 3944: CPlayerClimb
    char pad3968[10372];
    int held;                       // 14340: what the hands of the player hold

    bool HasFlag(unsigned flag) const {
        bool has = true;
        if (!(flags & flag))
            has = false;
        return has;
    }
    float ModeTime() const { return mode ? mode->time : 0.0f; }
    unsigned char IsOn() const { return pad0[46]; }
    bool HasBody() const {
        bool has = true;
        if (!*reinterpret_cast<const int*>(&pad152[12]))
            has = false;
        return has;
    }
};

extern "C" {
extern const float lbl_802A7AD8;
float x_sqrt__Ff(float);
void SetCollides__6CActorFi(ClimbingPlayer*, int);
void SetPosition__6CActorFRC7vector3(ClimbingPlayer*, const Vec3&);
void AddPhysics__6CActorFv(ClimbingPlayer*);
int CheckHandsAreNotTooFarApartReleaseIfTheyAre__12CPlayerClimbFv(ClimbHands*);
int DoClimbingLeap__12CPlayerClimbFv(ClimbHands*);
int CanIGrabAWall__12CPlayerClimbFv(ClimbHands*);
void LimitArmMovement__12CPlayerClimbFR7vector3(ClimbHands*, Vec3& move);
int GrabTest__12CShimmyProbeFv(int*);
int CheckForDropFromWall__13CPlayerObjectFv(ClimbingPlayer*);
void GetClimbState__13CPlayerObjectFv(ClimbingPlayer*);
void GetTrue2DDistanceBetweenHandsIntoClimbState__13CPlayerObjectFv(ClimbingPlayer*);
void fn_80174920(ClimbingPlayer*);
Vec3 fn_8017416C(ClimbingPlayer*);
Vec3 GetPositionBetweenClimbers__13CPlayerObjectFv(ClimbingPlayer*);
int MovePlayerWhileShimmyingOrClimbing__13CPlayerObjectF7vector3f(ClimbingPlayer*, Vec3 place, float distance);
int JinxCanStandHere__13CPlayerObjectFv(ClimbingPlayer*, float);
int sym_CPlayerObject_MoveActiveHandClimbing(ClimbingPlayer*, const Vec3& move);
void sym_CPlayerObject_OrientPlayerOnCliff(ClimbingPlayer*);
}

inline float Length(const Vec3& v) { return x_sqrt__Ff(v.SquaredLength()); }
inline void TurnAround(ClimbingPlayer* self) {
    self->flags50 |= 2;
    self->rotation.Angles().y += 3.14159265f;
}
inline void Turn(ClimbingPlayer* self, float angle) {
    self->flags50 |= 2;
    self->rotation.Angles().y += angle;
}
inline void ChooseHand(ClimbingPlayer* self, Vec3 move) {
    if (move.x == 0.0f) {
        if (self->isOnBar)
            self->movingHand = 0;
        else if (move.y > 0.0f)
            self->movingHand = self->upperHand;
        else
            self->movingHand = self->lowerHand;
    } else if (move.y == 0.0f) {
        if (move.x < 0.0f)
            self->movingHand = 0;
        else
            self->movingHand = 1;
    } else if (move.y < 0.0f) {
        self->movingHand = self->lowerHand;
    } else {
        self->movingHand = self->upperHand;
    }
}
inline bool Collides(const ClimbingPlayer* self) {
    bool collides = false;
    if (self->HasFlag(128) && self->IsOn() && self->HasBody())
        collides = true;
    return collides;
}

inline void Hang(ClimbingPlayer* self) { SetPosition__6CActorFRC7vector3(self, fn_8017416C(self)); }
inline int MovesToGrip(ClimbingPlayer* self) {
    Vec3 place = GetPositionBetweenClimbers__13CPlayerObjectFv(self);
    return MovePlayerWhileShimmyingOrClimbing__13CPlayerObjectF7vector3f(self, place, lbl_802A7AD8);
}

extern "C" {
// 0x80187A78 (1980 bytes)
void CommonClimbAdvance__13CPlayerObjectFR7vector3(ClimbingPlayer* self, Vec3& move) {
    if (CheckHandsAreNotTooFarApartReleaseIfTheyAre__12CPlayerClimbFv(&self->climb) || DoClimbingLeap__12CPlayerClimbFv(&self->climb) == 1)
        return;
    if (self->ModeTime() < 0.25f)
        return;
    if (CheckForDropFromWall__13CPlayerObjectFv(self))
        return;
    if (self->movingHand == 2)
        ChooseHand(self, move);
    ClimbHands* climb = &self->climb;
    if (CanIGrabAWall__12CPlayerClimbFv(climb)) {
        TurnAround(self);
        self->V76(52);
        self->word3616 = 1;
        return;
    }
    GetClimbState__13CPlayerObjectFv(self);
    CWallClimber saved = *self->climbers[self->movingHand];
    if (move.x != 0.0f || move.y != 0.0f) {
        LimitArmMovement__12CPlayerClimbFR7vector3(climb, move);
        Vec3 shoulder = self->climb.places[self->movingHand];
        int isHolding;
        int tries = 0;
        do {
            isHolding = sym_CPlayerObject_MoveActiveHandClimbing(self, move);
            Vec3 hand = self->climbers[self->movingHand]->Position();
            Vec3 reach = hand - shoulder;
            float distance = Length(reach);
            if (isHolding == 1 && distance < 0.7f)
                break;
            *self->climbers[self->movingHand] = saved;
            tries++;
            move *= 0.5f;
        } while (tries <= 2);
        if (Length(move) < 0.01f)
            isHolding = 0;
        int isHanging = 0;
        self->handMove = self->climbers[self->movingHand]->Position();
        GetTrue2DDistanceBetweenHandsIntoClimbState__13CPlayerObjectFv(self);
        if (!isHolding) {
            bool collides = Collides(self);
            SetCollides__6CActorFi(self, 0);
            if (self->grabDelay > 0.0f || !GrabTest__12CShimmyProbeFv(&self->held)) {
                isHanging = 0;
            } else {
                // INFERRED: nothing uses this. Retail keeps 104 bytes of the stack here for something that left no code.
                CollisionSpace unusedCollision;
                SetCollides__6CActorFi(self, 1);
                fn_80174920(self);
                Hang(self);
                SetCollides__6CActorFi(self, 1);
                if (!self->physics)
                    AddPhysics__6CActorFv(self);
                self->physics->velocity.Zero();
                self->push.Zero();
                self->V76(38);
                self->word2832 = 1;
                self->word2836 = 1;
                isHanging = 1;
            }
            SetCollides__6CActorFi(self, collides);
        }
        if (!isHanging) {
            sym_CPlayerObject_OrientPlayerOnCliff(self);
            if (JinxCanStandHere__13CPlayerObjectFv(self, 0.0f)) {
                Turn(self, 3.14159265f);
                self->V76(1);
                return;
            }
            if (!MovesToGrip(self))
                *self->climbers[self->movingHand] = saved;
        }
    }
}
}
