// Vexx (GJXP51): enemies_ctiktok
// Shared creature code: choice of the next mode, turning, sight and targets.
//
// INFERRED: field names come from what the code does with them. The class is probably CCreature.
#include "game/enemies_tiktok.hpp"

struct NavData;
struct NavNode {
    char pad0[104];
    float radius;                   // 104
};

extern "C" {
extern int lbl_802A7D04;            // stops the thinking of all creatures
extern int lbl_802A7D10;            // depth of nested mode changes
extern void* lbl_802A7D14;
extern int lbl_8030A908[];

PlayerActor* FindPlayer(Level*, int) __asm__("Player__6CLevelCFi");
ActorBase* __cl__Ct8safe_ptr1Z6CActor(const ActorPtr*);
ActorBase* __rf__17safe_ptrCFv(const ActorPtr*);
bool HasTarget(const ActorTarget*) __asm__("sym_CGeneralAi_CTarget_operator");
const Vec3& fn_801D345C(ActorTarget*);
void fn_801D3518(ActorTarget*, ActorBase*);
void fn_801D3550(ActorTarget*, const Vec3&);
int fn_801CC82C(CreatureCore*, float);
float fn_801CC9C4(CreatureCore*);
float fn_801CE118(CreatureCore*);
void fn_801CF8C8(CreatureCore*, const Vec3&);
int fn_801CF9AC(CreatureCore*, float);
float fn_800D55A0(const ActorBase*, const Vec3&);
float fn_800D56D0(const ActorBase*, const Vec3&);
float fn_800D5650(const ActorBase*, const ActorBase*);
float fn_800D574C(const ActorBase*, const ActorBase*);
Vec3 fn_800D2BEC(const ActorBase*);
int fn_800D2424(const ActorBase*);
int fn_80196A84(PlayerActor*);
int fn_80196720(PlayerActor*);
int fn_8019837C(PlayerActor*);
float x_1oversqrt__Ff(float);
float x_ModAngle2__Ff(float);
void AddPhysics__6CActorFv(ActorBase*);
void NoHeightTuningOnJump__13CPlayerObject(PlayerActor*);
const Vec3& XAxis__6CLevelFv();
int ContainsPoint__7CRegionCFRC7vector3(Region*, const Vec3&);
int fn_800767E4(NavData*, const Vec3&);
NavNode* GetNode(NavData*, int) __asm__("sym_CNavData_GetNode");
const Vec3& NodePosition(NavNode*) __asm__("sym_CNavNode_Position");
void fn_80076654(NavData*);
void fn_80076604(NavData*, int);
void fn_800756FC(NavData*, int, CreatureCore*);
void fn_80075C0C(NavData*, int*, int);

float fn_801C7760(CreatureCore*);
int fn_801C7A98(CreatureCore*, const Vec3&);
int fn_801C80E4(CreatureCore*, ActorBase*);
}

inline ActorBase* TargetActor(const ActorTarget& target) {
    return target.kind == 1 ? __cl__Ct8safe_ptr1Z6CActor(&target.actor) : 0;
}

inline bool IsPlayer(const ActorBase* actor) {
    bool player = true;
    if (!(actor->kinds & 8))
        player = false;
    return player;
}

inline bool IsSet(const ActorPtr& pointer) {
    bool set = true;
    if (!pointer.words[2])
        set = false;
    return set;
}

// Keeps a value within a distance of a center.
inline float ClampAround(float value, float center, float limit) {
    if (value - center < -limit)
        return center - limit;
    if (value - center > limit)
        return limit + center;
    return value;
}

inline Vec3& EditAngles(ActorBase* self) {
    self->flags50 |= 2;
    return self->rotation.Angles();
}

inline bool Normalize(Vec3& v) {
    float lengthSquared = v.SquaredLength();
    bool valid = lengthSquared >= 1e-25f;
    if (valid)
        v *= x_1oversqrt__Ff(lengthSquared);
    return valid;
}

inline float Square(float value) { return value * value; }
inline float Absolute(float value) { return value < 0.0f ? -value : value; }

extern "C" {
int fn_801C63F4(CreatureCore* self) {
    int result = 0;
    if (++lbl_802A7D10 > 5)
        result = self->V126();
    else if (self->ModeId() != 13) {
        if (self->state1000 && !self->word828)
            result = self->V138();
        else
            self->V103();
    }
    lbl_802A7D10--;
    return result;
}

int fn_801C64B8(CreatureCore* self) {
    int result = 0;
    if (++lbl_802A7D10 > 5)
        result = self->V126();
    else if (self->ModeId() != 12) {
        if (self->state800)
            result = self->V137();
        else
            self->V103();
    }
    lbl_802A7D10--;
    return result;
}

int fn_801C6580(CreatureCore* self) {
    int result = 0;
    if (++lbl_802A7D10 > 5)
        result = self->V126();
    else if (self->ModeId() != 14) {
        if (self->state2000) {
            self->value1308 = self->attackTime.Pick();
            result = self->V139();
        } else {
            self->value1308 = self->attackTime.Pick();
            result = self->V111();
        }
    }
    lbl_802A7D10--;
    return result;
}

int fn_801C6710(CreatureCore* self) {
    int result = 0;
    lbl_802A7D10++;
    ActorBase* enemy = TargetActor(self->target1312);
    if (lbl_802A7D10 > 5)
        result = self->V126();
    else if (enemy && !fn_801C80E4(self, enemy))
        self->V103();
    else if (self->ModeId() != 15) {
        if (self->state4000)
            result = self->V140();
        else
            result = self->V100();
    }
    lbl_802A7D10--;
    return result;
}

// Does the creature see the player? If not, it can go home.
int fn_801C6828(CreatureCore* self) {
    int seen = 0;
    if (!lbl_802A7D04) {
        ActorBase* player = FindPlayer(self->level, 0);
        if (player && !fn_801C80E4(self, player))
            seen = fn_801C7760(self) > 0.0f;
    }
    if (!seen && self->Setting(8) && self->ModeId() != 15) {
        fn_801D3550(&self->target, self->origin);
        if (!fn_801CC82C(self, 0.5f))
            self->V140();
        else
            fn_801D3518(&self->target, 0);
    }
    return seen;
}

void fn_801C693C(CreatureCore* self) {
    if (!lbl_802A7D04) {
        if (self->V120())
            self->V121(0);
        else {
            const ActorPtr& actor = self->target1312.actor;
            if (IsSet(actor) && IsPlayer(__rf__17safe_ptrCFv(&actor)))
                fn_801D3518(&self->target1312, 0);
        }
    }
}

// A new attack of the player near this creature: it can dodge.
void fn_801C6A10(CreatureCore* self) {
    if (self->dodgeChance > 0.0f && self->ModeId() != 6) {
        PlayerActor* player = FindPlayer(self->level, 0);
        if (player && player->attack) {
            int attack = player->attack;
            int number = player->attackNumber;
            float reach = self->dodgeReach != 0.0f ? self->dodgeReach : self->reach864 != 0.0f ? self->reach864 : 2.0f;
            float reachSquared = reach * reach;
            if (attack && number != self->lastAttack && (!self->targetKinds || (self->targetKinds & 1 << (attack - 1)))
                && flatDistanceSquared(self->position, player->position) <= reachSquared
                && Absolute(fn_800D5650(self, player)) <= 1.39626f) {
                self->lastAttack = number;
                if (x_frand__Fff(0.0f, 1.0f) <= self->dodgeChance) {
                    self->V121((int)player);
                    self->V129();
                }
            }
        }
    }
}

// Turns toward the look point or the target.
int fn_801C6BAC(CreatureCore* self, float time) {
    if (!lbl_802A7D04) {
        ActorTarget* target = &self->target1368;
        if (HasTarget(target) && self->turnScale > 0.0f) {
            bool direct = true;
            Vec3 point;
            if (self->Setting(64) && self->path[0] != -1 && HasTarget(&self->target) && *(NavData**)((char*)self->level + 260)) {
                direct = false;
                point = self->pathPoint;
            }
            if (direct)
                point = self->hasLookPoint ? self->lookPoint : fn_801D345C(target);
            float angle = fn_800D55A0(self, point);
            float turn = ClampAround(angle, 0.0f, self->V125() * self->speed * time);
            EditAngles(self).y += turn * self->turnScale;
        }
    }
    return 1;
}

void fn_801C6DAC() {
    // not written yet
}

// Turns toward the player.
int fn_801C7020(CreatureCore* self, float time) {
    ActorBase* player = FindPlayer(self->level, 0);
    if (player) {
        Vec3 point = player->position;
        float angle = fn_800D55A0(self, point);
        float turn = ClampAround(angle, 0.0f, self->V125() * self->speed * time);
        EditAngles(self).y += turn;
    }
    return 1;
}

void fn_801C7148() {
    // not written yet
}

// Picks the point to walk to: the target itself, or the next node of a path to it.
void fn_801C75D8(CreatureCore* self) {
    NavData* nav = *(NavData**)((char*)self->level + 260);
    int node = fn_800767E4(nav, self->position);
    if (node == self->node)
        self->pathPoint = fn_801D345C(&self->target);
    else if (self->path[0] != -1 && self->lastNode == self->node) {
        NavNode* next = GetNode(nav, self->path[0]);
        self->pathPoint = NodePosition(next);
        float radius = next->radius * next->radius;
        if (flatDistanceSquared(self->position, NodePosition(next)) <= radius) {
            for (int i = 0; i < 3; i++)
                self->path[i] = self->path[i + 1];
            self->path[3] = -1;
        }
    } else if (node != -1) {
        fn_80076654(nav);
        fn_80076604(nav, self->node);
        fn_800756FC(nav, node, self);
        fn_80075C0C(nav, self->path, 4);
        self->lastNode = self->node;
        self->pathPoint = NodePosition(GetNode(nav, self->path[0]));
    } else
        self->pathPoint = NodePosition(GetNode(nav, self->node));
}

// 1 when the creature can see the player, else 0.
float fn_801C7760(CreatureCore* self) {
    float seen = 0.0f;
    PlayerActor* player = FindPlayer(self->level, 0);
    bool waiting = self->value1308 > 0.0f;
    float sight = waiting ? 0.0f : 1.0f;
    if (player && sight > 0.0f) {
        float away = distanceSquared(self->position, player->position);
        float angle = self->property640[1] * fn_801CC9C4(self) + self->property640[0];
        float reach = 20.0f;
        if (fn_8019837C(player))
            reach *= 0.5f;
        if (away <= reach * reach) {
            if (self->bodyScale > 0.0f || angle >= 3.14159f || Absolute(fn_800D574C(self, player)) <= angle * 0.5f)
                seen = 1.0f;
        }
    }
    return seen;
}

// Is the target near enough?
int fn_801C78E4(CreatureCore* self, float scale) {
    bool near = false;
    if (HasTarget(&self->target1312)) {
        float reach = self->reach864;
        if (reach <= 0.0f || (self->inWater ? distanceSquared(self->position, fn_801D345C(&self->target1312))
                : flatDistanceSquared(self->position, fn_801D345C(&self->target1312))) <= Square(scale * reach))
            near = true;
        if (near && self->height868 != 0.0f) {
            ActorBase* actor = TargetActor(self->target1312);
            float height = self->height868 + (actor ? fn_800D2BEC(actor).y : fn_801D345C(&self->target1312).y);
            near = Absolute(self->position.y - height) <= 0.3f;
        }
    }
    return near;
}

// Is a point outside the home range?
int fn_801C7A98(CreatureCore* self, const Vec3& point) {
    bool outside = false;
    bool walks = false;
    float reach = self->range.scale660 * fn_801CC9C4(self) + self->range.reach656;
    if (!self->animation || !(self->animation->flags & 0xA0))
        walks = true;
    return outside;
}

void fn_801C7CC8() {
    // not written yet
}

// Runs away from the player.
void sym_CCreature_PickNewRetreatTarget(CreatureCore* self) {
    const Vec3& position = self->position;
    const Vec3& player = FindPlayer(self->level, 0)->position;
    Vec3 away(position.x - player.x, 0.0f, position.z - player.z);
    if (!Normalize(away))
        away = XAxis__6CLevelFv();
    Vec3 goal = away;
    goal.x = goal.x * self->retreatDistance + position.x;
    goal.z = goal.z * self->retreatDistance + position.z;
    goal.y = self->origin.y;
    fn_801CF8C8(self, goal);
}

inline bool Within(float squared, float reach) { return squared <= reach * reach; }

// Must the creature give up the chase and go home?
int fn_801C7FD0(CreatureCore* self, ActorBase* other) {
    const Vec3& point = other->position;
    float away = flatDistanceSquared(self->position, point);
    bool leave = self->range.reach > 0.0f;
    if (Within(away, maxFloat(self->reach864, 5.0f)))
        leave = false;
    else {
        float home = flatDistanceSquared(self->position, self->origin);
        if (home >= flatDistanceSquared(self->origin, point) && away <= home * 0.5f)
            leave = false;
    }
    return leave;
}

inline bool IsDead(const ActorBase* actor) {
    bool dead = false;
    if (!actor->health || actor->health->points <= 0.0f)
        dead = true;
    return dead;
}

inline bool IsHeld(PlayerActor* player) {
    bool held = false;
    if (player->hold && fn_800D2424(player))
        held = true;
    return held;
}

// Must the creature leave this actor alone?
int fn_801C80E4(CreatureCore* self, ActorBase* other) {
    int ignore = 0;
    PlayerActor* player = FindPlayer(self->level, 0);
    if (self->value1308 > 0.0f || !(other->flags & 0x40000)
        || (IsPlayer(other) && (!IsHeld(player) || IsDead(other) || (self->inWater && !fn_80196A84(player))
            || (!self->inWater && fn_80196A84(player))))
        || self->ModeId() == 8 || (self->V145(other) && self->V143(&other->position)))
        ignore = 1;
    return ignore;
}

int fn_801C8264(CreatureCore* self) {
    switch (self->ModeId()) {
    case 4:
        return self->V109();
    case 5:
        return self->V109();
    case 14:
        return self->V110();
    case 1:
    case 2:
    case 3:
    case 15:
        return self->V102();
    case 8:
    case 12:
    case 16:
        break;
    default:
        return self->V109();
    }
}

// The player lands on the head of this creature and jumps off it.
void sym_CCreature_PlayerBounceOffOfHeadEffect(CreatureCore* self, PlayerActor* player) {
    if (!fn_80196720(player)) {
        if (player->mode ? player->mode->id != 56 : true) {
            int jump = 29;
            bool held = true;
            if (!player->held3376)
                held = false;
            if (held)
                jump = 10;
            player->V76(jump);
            if (!player->physics)
                AddPhysics__6CActorFv(player);
            player->physics->velocity.y *= 0.75f;
            NoHeightTuningOnJump__13CPlayerObject(player);
        }
        if (self->timer1288 < 1.0f)
            self->timer1284 = 0.0f;
        player->V13(6, self, lbl_802A7D14);
        self->V13(6, player, lbl_802A7D14);
    }
}

void fn_801C84A0() {
    // not written yet
}

void fn_801C88B8() {
    // not written yet
}
}
