// Vexx (GJXP51): enemies_ctiktok
// Shared creature code: choice of the next mode, turning, sight and targets.
//
// INFERRED: field names come from what the code does with them. The class is probably CCreature.
#include "game/enemies_tiktok.hpp"

struct DebugFlag {
    int allowed, unused, wanted;
    bool IsOn() const {
        bool on = false;
        if (wanted && allowed)
            on = true;
        return on;
    }
};
struct Color {
    unsigned char r, g, b, a;
    Color(unsigned char red, unsigned char green, unsigned char blue, unsigned char alpha) { a = alpha; r = red; g = green; b = blue; }
};
struct NavData;
struct NavNode {
    char pad0[104];
    float radius;                   // 104
};

extern "C" {
extern int lbl_802A7D04;            // stops the thinking of all creatures
extern int lbl_802A7D10;            // depth of nested mode changes
extern void* lbl_802A7D14;
extern DebugFlag lbl_8030A908;

PlayerActor* FindPlayer(Level*, int) __asm__("Player__6CLevelCFi");
ActorBase* __cl__Ct8safe_ptr1Z6CActor(const ActorPtr*);
ActorBase* __rf__17safe_ptrCFv(const ActorPtr*);
int FindsTarget(const ActorTarget*) __asm__("sym_CGeneralAi_CTarget_operator");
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
int fn_800756FC(NavData*, int, CreatureCore*);
void fn_80075C0C(NavData*, int*, int);

void fn_800CB864(ActorBase*, int, int, float);
float fn_80196D34(PlayerActor*);
void fn_801CE478(CreatureCore*, PlayerActor*);
void fn_8019945C(PlayerActor*, const Vec3&, int, float);
extern const int lbl_802A7D00;      // type of CCreature
extern const Vec3 lbl_80309FAC, m_ZeroVector__6CActor;
float x_sqrt__Ff(float);
int IsDerived(const void*, const void*)
    __asm__("dynamic_cast_type_is_in_hierarchy__6CActorFPCQ26CActor22dynamic_cast_info_typePCQ26CActor22dynamic_cast_info_type");
void HandleCollision(ActorBase*, ActorBase*, Contact*, void*)
    __asm__("HandleCollisionToActor__6CActorFR6CActorR10CCollisionR18CCollisionResponse");
int fn_80167288(void*, AttackHit&, ActorBase*, const Vec3&, ActorBase*);
int fn_801C9B84(CreatureCore*);
int fn_801C9C04(CreatureCore*, Vec3&, int, int, Contact*, int);
void fn_801C9D88(CreatureCore*, const Vec3&, Vec3&);
Vec3 ForwardInWorld__6CActorCFv(const ActorBase*);
void fn_801C75D8(CreatureCore*);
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

inline bool HasTarget(const ActorTarget* target) {
    return FindsTarget(target) != 0;
}

inline float FlatDistance(const ActorBase* self, const Vec3& point) {
    float x = self->position.x - point.x, z = self->position.z - point.z;
    return x * x + z * z;
}

inline float ActorDistanceSquared(const ActorBase* a, const ActorBase* b) { return distanceSquared(a->Position(), b->Position()); }

inline float FirstSet(float first, float second, float fallback) {
    if (first == 0.0f)
        first = second != 0.0f ? second : fallback;
    return first;
}

inline int KindBit(int kind) { return 1 << (kind - 1); }

inline bool IsSet(const ActorPtr& pointer) {
    bool set = true;
    if (!pointer.words[2])
        set = false;
    return set;
}

inline bool PointsToPlayer(const ActorPtr& pointer) {
    bool player = false;
    if (IsSet(pointer) && IsPlayer(__rf__17safe_ptrCFv(&pointer)))
        player = true;
    return player;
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

inline Vec3 CopyAngles(const ActorBase* self) {
    if (self->rotation.isQuaternion)
        return BuildAngles__15CSchizoRotationFRC10quaternion(self->rotation.quaternion);
    return self->rotation.angles;
}

inline float Clamp(float value, float low, float high) { return value <= low ? low : value >= high ? high : value; }

inline bool Normalize(Vec3& v) {
    float lengthSquared = v.SquaredLength();
    bool valid = lengthSquared >= 1e-25f;
    if (valid)
        v *= x_1oversqrt__Ff(lengthSquared);
    return valid;
}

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

struct Shape {
    int word0;
    float height;                   // 4
};
struct ShapedActor {
    char pad0[46];
    unsigned char solid;            // 46
    char pad47[117];
    Shape* shape;                   // 164
};
inline const ShapedActor* ShapeOf(const ActorBase* actor) { return reinterpret_cast<const ShapedActor*>(actor); }

inline bool IsKind(const ActorBase* actor, int mask) {
    bool set = true;
    if (!(actor->kinds & mask))
        set = false;
    return set;
}
inline bool HasFlag(const ActorBase* actor, int mask) {
    bool set = true;
    if (!(actor->flags & mask))
        set = false;
    return set;
}
inline bool HasFlag68(const ActorBase* actor, int mask) {
    bool set = true;
    if (!(actor->flags68 & mask))
        set = false;
    return set;
}
inline bool Collides(const ActorBase* actor, const ActorBase* other) {
    bool set = true;
    int kinds = actor->collisionKinds;
    if (!(other->kinds & kinds))
        set = false;
    return set;
}
inline bool Avoids(const ActorBase* actor, int kinds) {
    bool set = true;
    if (!(kinds & (actor->collisionMask | actor->settings548)))
        set = false;
    return set;
}
inline bool HasShape(const ActorBase* actor) {
    bool set = true;
    if (!ShapeOf(actor)->shape)
        set = false;
    return set;
}
inline bool IsSolid(const ActorBase* actor) {
    bool solid = false;
    if (HasFlag(actor, 128) && ShapeOf(actor)->solid && HasShape(actor))
        solid = true;
    return solid;
}
inline bool CanCollide(CreatureTables* a, CreatureTables* b) {
    bool can = false;
    if (IsSolid(a) && IsSolid(b) && Collides(a, b) && !Avoids(b, a->kinds) && !Avoids(a, b->kinds)
        && (!HasFlag68(a, 2) || a->V30(b)) && (!HasFlag68(b, 2) || b->V30(a)))
        can = true;
    return can;
}

inline Vec3 operator*(const Vec3& v, float s) { return Vec3(v.x * s, v.y * s, v.z * s); }
inline bool AnimationHas(const Animation* animation, int mask) {
    bool set = true;
    if (!(animation->flags & mask))
        set = false;
    return set;
}

inline float Dot(const Vec3& a, const Vec3& b) { return a.x * b.x + a.y * b.y + a.z * b.z; }

// The mode as a test in two steps: is there a mode, then which one.
inline bool HasNoMode(const ActorBase* self) { return self->mode == 0; }
inline int Mode(const ActorBase* self) { return HasNoMode(self) ? 0 : self->mode->id; }

inline void Add(Vec3& v, const Vec3& offset) {
    float x = offset.x, y = offset.y, z = offset.z;
    v.x += x;
    v.y += y;
    v.z += z;
}
inline void Subtract(Vec3& v, const Vec3& offset) {
    float x = offset.x, y = offset.y, z = offset.z;
    v.x -= x;
    v.y -= y;
    v.z -= z;
}
inline float Square(float value) { return value * value; }
inline float Absolute(float value) { return value < 0.0f ? -value : value; }

inline int ModeOf(const ActorBase* self) { return self->mode ? self->mode->id : 0; }

inline float ActorDistanceSquared(const ActorBase* a, const Vec3& b) { return distanceSquared(a->Position(), b); }
inline float TargetDistanceSquared(CreatureCore* self) {
    float away;
    if (self->InWater())
        away = ActorDistanceSquared(self, fn_801D345C(&self->target1312));
    else
        away = FlatDistance(self, fn_801D345C(&self->target1312));
    return away;
}
inline float TargetHeight(CreatureCore* self, const ActorBase* actor, float height) {
    if (!actor)
        return fn_801D345C(&self->target1312).y + height;
    return fn_800D2BEC(actor).y + height;
}

extern "C" {
int fn_801C63F4(CreatureCore* self) {
    int result = 0;
    if (++lbl_802A7D10 > 5)
        result = self->V126();
    else if (self->ModeId() != 13) {
        if (self->state1000 && !self->word828)
            result = self->V138();
        else
            result = self->V103();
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
        else if (PointsToPlayer(self->target1312.actor))
            fn_801D3518(&self->target1312, 0);
    }
}

// A new attack of the player near this creature: it can dodge.
void fn_801C6A10(CreatureCore* self) {
    if (self->dodgeChance > 0.0f && self->ModeId() != 6) {
        PlayerActor* player = FindPlayer(self->level, 0);
        if (player && player->attack) {
            int attack = player->attack;
            int number = player->attackNumber;
            float reach = FirstSet(self->dodgeReach, self->reach864, 2.0f);
            float reachSquared = reach * reach;
            if (attack && number != self->lastAttack && (!self->targetKinds || (KindBit(attack) & self->targetKinds))
                && flatDistanceSquared(self->position, player->position) <= reachSquared
                && Absolute(fn_800D5650(self, player)) <= 1.39626336f) {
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
        if (HasTarget(&self->target1368) && self->turnScale > 0.0f) {
            bool direct = true;
            Vec3 point;
            if (self->Setting(64) && self->path[0] != -1 && HasTarget(&self->target) && *(NavData**)((char*)self->level + 260)) {
                direct = false;
                point = self->pathPoint;
            }
            if (direct)
                point = !self->hasLookPoint ? fn_801D345C(&self->target1368) : self->lookPoint;
            float angle = fn_800D55A0(self, point);
            float turn = ClampAround(angle, 0.0f, self->V125() * self->speed * time);
            EditAngles(self).y += turn * self->turnScale;
        }
    }
    return 1;
}

// Turns up or down toward the target.
int fn_801C6DAC(CreatureCore* self, float time) {
    ActorTarget* target = &self->target1368;
    if (!lbl_802A7D04 && FindsTarget(target) && fn_801CE118(self) != 0.0f && self->turnScale > 0.0f) {
        Vec3 point = fn_801D345C(target);
        if (TargetActor(self->target1368) && IsPlayer(TargetActor(*target))) {
            float above = 0.7f;
            Vec3 top = fn_800D2BEC(TargetActor(*target));
            point.y = top.y + above;
        }
        float angle = fn_800D56D0(self, point);
        float scale = self->turnScale;
        float turn = scale * ClampAround(angle, 0.0f, fn_801CE118(self) * self->speed * time);
        if (turn != 0.0f) {
            Vec3& angles = EditAngles(self);
            angles.x = Clamp(x_ModAngle2__Ff(CopyAngles(self).x) + turn, -self->lowestPitch, self->highestPitch);
        }
    }
    return 1;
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

// Moves toward the target, or along the path to it.
int fn_801C7148(CreatureCore* self, float time) {
    ActorTarget* target = &self->target;
    if (!lbl_802A7D04 && FindsTarget(target) && self->scale904 > 0.0f) {
        Vec3 point = !self->hasLookPoint ? fn_801D345C(target) : self->lookPoint;
        if (self->Setting(64)) {
            NavData* nav = *(NavData**)((char*)self->level + 260);
            if (nav) {
                self->lastNode = self->node;
                self->node = fn_800767E4(nav, point);
                if (self->node != -1) {
                    fn_801C75D8(self);
                    point = self->pathPoint;
                }
            }
        }
        if (TargetActor(*target) && IsPlayer(TargetActor(*target))) {
            {
                float above = 0.7f;
                Vec3 top = fn_800D2BEC(TargetActor(*target));
                point.y = top.y + above;
            }
            if (self->height868 != 0.0f && (Mode(self) == 4 || Mode(self) == 7)) {
                float above = self->height868;
                Vec3 top = fn_800D2BEC(TargetActor(*target));
                point.y = top.y + above;
            }
        }
        const Animation* animation = self->animation;
        Vec3 way;
        if (self->byte944)
            way = ForwardInWorld__6CActorCFv(self);
        else {
            way = point;
            const Vec3& position = self->position;
            Subtract(way, position);
        }
        way.y *= self->speed;
        if (!animation || !AnimationHas(animation, 178))
            way.y = 0.0f;
        Normalize(way);
        bool blocked = false;
        if (!animation || (self->movesOnlyAhead && self->minimumCosine > -1.0f))
            blocked = Dot(ForwardInWorld__6CActorCFv(self), way) <= self->minimumCosine;
        if (!blocked) {
            float pace = self->ModeId() != 18 ? self->V124() : 4.0f;
            way *= pace * time * self->scale904 * self->pushScale;
            Vec3& push = self->push;
            Add(push, way);
        }
    }
    return 1;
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
        if (FlatDistance(self, NodePosition(next)) <= radius) {
            for (int i = 1; i < 4; i++)
                self->path[i - 1] = self->path[i];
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
        float away = ActorDistanceSquared(self, player);
        float angle = self->property640[1] * fn_801CC9C4(self) + self->property640[0];
        float reach = 20.0f;
        if (fn_8019837C(player))
            reach *= 0.5f;
        if (!(away > reach * reach)) {
            if (self->bodyScale > 0.0f || !(angle < 3.14159274f) || !(Absolute(fn_800D574C(self, player)) > angle * 0.5f))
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
        if (reach <= 0.0f || TargetDistanceSquared(self) <= Square(scale * reach))
            near = true;
        if (near && self->height868 != 0.0f) {
            ActorBase* actor = TargetActor(self->target1312);
            near = Absolute(self->position.y - TargetHeight(self, actor, self->height868)) <= 0.3f;
        }
    }
    return near;
}

inline float HomeReach(CreatureCore* self) { return self->range.scale660 * fn_801CC9C4(self) + self->range.reach656; }
inline float HomeHeight(CreatureCore* self) { return self->range.heightScale * fn_801CC9C4(self) + self->range.height; }
inline bool IsBetween(float value, float low, float high) { return value >= low && value <= high; }
inline float SquaredDistance(const Vec3& a, const Vec3& b) {
    float x = a.x - b.x, y = a.y - b.y, z = a.z - b.z;
    return x * x + y * y + z * z;
}

// Is a point outside the home range?
int fn_801C7A98(CreatureCore* self, const Vec3& point) {
    bool walks = false;
    float reach = HomeReach(self);
    if (!self->animation || !AnimationHas(self->animation, 0xA0))
        walks = true;
    Vec3 place = point;
    Vec3 home = self->origin;
    int outside = 0;
    if ((reach <= 0.0f && !fn_801CF9AC(self, 0.5f))
        || (HomeHeight(self) > 0.0f && !IsBetween(point.y, home.y - HomeHeight(self), home.y + HomeHeight(self)))
        || (reach > 0.0f && walks && flatDistanceSquared(home, place) >= reach * reach)
        || (reach > 0.0f && !walks && SquaredDistance(place, home) >= reach * reach)
        || (self->range.region && !ContainsPoint__7CRegionCFRC7vector3(self->range.region, point)))
        outside = 1;
    return outside;
}

// Picks a random point in the home range to walk to and to look at.
void fn_801C7CC8(CreatureCore* self) {
    const float most = 0.99f;
    float reach = HomeReach(self) * x_frand__Fff(0.0f, most);
    float height = HomeHeight(self);
    Vec3 point(0.0f, 0.0f, 0.0f);
    if (reach > 0.0f) {
        float sine, cosine;
        x_sincos__FfRfRf(x_frand__Fff(0.0f, 6.28318548f), sine, cosine);
        point.x += reach * cosine;
        point.z += reach * sine;
        if (height > 0.0f)
            point.y += height * x_frand__Fff(-1.0f, 1.0f);
        const Vec3& origin = self->origin;
        Add(point, origin);
        if (fn_801C7A98(self, point))
            point = origin;
    }
    const Vec3& goal = point;
    fn_801D3550(&self->target, goal);
    fn_801D3550(&self->target1368, goal);
    // The original drew the point here in debug builds.
    if (lbl_8030A908.IsOn())
        Color color(255, 255, 255, 255);
}

// Runs away from the player.
void sym_CCreature_PickNewRetreatTarget(CreatureCore* self) {
    const Vec3& position = self->position;
    const Vec3& player = FindPlayer(self->level, 0)->position;
    Vec3 away;
    float x = position.x - player.x, z = position.z - player.z;
    away.x = x;
    away.z = z;
    away.y = 0.0f;
    if (!Normalize(away))
        away = XAxis__6CLevelFv();
    Vec3 goal = away;
    goal.x = goal.x * self->retreatDistance + position.x;
    goal.z = goal.z * self->retreatDistance + position.z;
    goal.y = self->origin.y;
    fn_801CF8C8(self, goal);
}

inline float Larger(float a, float b) { return maxFloat(a, b); }
inline bool Within(float squared, float reach) { return squared <= reach * reach; }

// Must the creature give up the chase and go home?
int fn_801C7FD0(CreatureCore* self, ActorBase* other) {
    const Vec3& point = other->position;
    bool leave = self->range.reach > 0.0f;
    float away = FlatDistance(self, point);
    if (Within(away, Larger(self->reach864, 5.0f)))
        leave = false;
    else {
        float home = FlatDistance(self, self->origin);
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
        || (IsPlayer(other) && (!IsHeld(player) || IsDead(other) || (self->InWater() && !fn_80196A84(player))
            || (!self->InWater() && fn_80196A84(player))))
        || self->ModeId() == 8 || (self->V145(other) && self->V143(&other->position)))
        ignore = 1;
    return ignore;
}

void fn_801C8264(CreatureCore* self) {
    switch (self->ModeId()) {
    case 4:
        self->V109();
        break;
    case 5:
        self->V109();
        break;
    case 14:
        self->V110();
        break;
    case 15:
        self->V102();
        break;
    case 1:
        self->V102();
        break;
    case 2:
        self->V102();
        break;
    case 3:
        self->V102();
        break;
    default:
        self->V109();
        break;
    case 8:
    case 12:
    case 16:
        break;
    }
}

// The player lands on the head of this creature and jumps off it.
void sym_CCreature_PlayerBounceOffOfHeadEffect(CreatureCore* self, PlayerActor* player) {
    if (!fn_80196720(player)) {
        if (ModeOf(player) != 56) {
            int jump = 29;
            bool held = true;
            if (!player->held3376)
                held = false;
            if (held)
                jump = 10;
            player->V76(jump);
            if (!player->physics)
                AddPhysics__6CActorFv(player);
            Vec3& velocity = player->physics->velocity;
            velocity.y *= 0.75f;
            NoHeightTuningOnJump__13CPlayerObject(player);
        }
        if (self->timer1288 < 1.0f)
            self->timer1284 = 0.0f;
        player->V13(6, self, lbl_802A7D14);
        self->V13(6, player, lbl_802A7D14);
    }
}

// The player touches the creature: bounce off its head, be hurt, or be pushed away.
void fn_801C84A0(CreatureCore* self, PlayerActor* player) {
    if (player->bounceKind == 2 && !IsKind(self, 64)) {
        self->dying = 1;
        fn_800CB864(self, 1, 1, 0.0f);
        return;
    }
    float feet = player->Position().y - fn_80196D34(player);
    float top = self->Position().y;
    const Shape* shape = ShapeOf(self)->shape;
    if (shape)
        top += shape->height * 0.5f;
    bool collides = CanCollide(self, player);
    if (feet > top && !IsKind(self, 64))
        sym_CCreature_PlayerBounceOffOfHeadEffect(self, player);
    else if (self->V99() && !fn_801C80E4(self, player)) {
        fn_801CE478(self, player);
        self->V115(player);
    } else if (collides) {
        Vec3 way = player->Position();
        way.SubtractFlat(self->Position());
        if (!NormalizeOnly(way))
            way.Set(1.0f, 0.0f, 0.0f);
        if (!self->Setting(1) && !fn_80196720(player))
            fn_8019945C(player, way * 6.0f, 0, 0.1f);
    }
}

struct ActorState {
    char pad0[104];
    unsigned char now, before;      // 104
};
inline int AnimationState(const ActorBase* self) {
    const ActorState* state = reinterpret_cast<const ActorState*>(self);
    return state->before | state->now;
}
inline float ModeTime(const ActorBase* self) { return self->mode ? self->mode->time : 0.0f; }
inline Vec3& Velocity(ActorBase* self) {
    if (!self->physics)
        AddPhysics__6CActorFv(self);
    return self->physics->velocity;
}
inline const Vec3& CurrentVelocity(const ActorBase* self) { return self->physics ? self->physics->velocity : m_ZeroVector__6CActor; }
inline void SetLength(Vec3& v, float length) {
    float old = x_sqrt__Ff(v.SquaredLength());
    v *= old > 0.0f ? length / old : 0.0f;
}
inline bool IsA(const void* type, const void* base) {
    return base == type || (type && IsDerived(base, *(const void* const*)type));
}
inline bool IsCreature(CreatureTables* actor) { return IsA(actor->V1(), &lbl_802A7D00); }
inline CreatureTables* AsCreature(CreatureTables* actor) { return actor && IsCreature(actor) ? actor : 0; }

// Turns the part of the speed along a normal around, and keeps 0.3 of it.
inline void SlowAlong(Vec3& velocity, const Vec3& normal) {
    float speed = Dot(velocity, normal);
    velocity += normal * (speed * 0.3f - speed);
}
inline bool IsAbove(const ActorBase* actor, const ActorBase* other) {
    Vec3 top = fn_800D2BEC(actor);
    Vec3 otherTop = fn_800D2BEC(other);
    return top.y - otherTop.y >= 0.7f;
}

inline bool NormalizeFlat(Vec3& v) {
    v.y = 0.0f;
    return NormalizeOnly(v);
}
inline bool MovesOnlyAhead(const CreatureCore* self) { return self->movesOnlyAhead; }

// The creature hits another actor.
void fn_801C88B8(CreatureCore* self, CreatureTables* other, Contact* contact, void* response) {
    if (contact->surface && (contact->surface->flags & 8) && contact->surface->damage > 0.0f && !IsKind(self, 64)) {
        self->dying = 1;
        if (!IsDead(self))
            fn_800CB864(self, 1, 1, 0.0f);
        else
            self->V60();
        return;
    }
    if (IsKind(other, 8)) {
        HandleCollision(self, other, contact, response);
        AttackHit hit;
        if (!fn_80167288((char*)other + 1992, hit, other, other->position, self))
            self->V114(other, contact);
        return;
    }
    if (Mode(self) == 10 || Mode(self) == 9) {
        HandleCollision(self, other, contact, response);
        int state = AnimationState(self);
        bool changed = !(state & 1);
        if (changed && (state & 2) && (self->bounceTimer < 0.0f || self->bounceTimer > 0.2f) && ModeTime(self) > 0.2f) {
            const float speed = 5.0f;
            Vec3 way = contact->motion;
            Vec3 along = contact->normal * Dot(way, contact->normal);
            way -= along * 2.0f;
            Normalize(way);
            way *= speed;
            Velocity(self) = way;
            self->bounceTimer = 0.0f;
        }
        return;
    }
    if (MovesOnlyAhead(self) && (IsKind(other, 2) || IsKind(other, 256)) && (contact->part92 >= 0 || contact->part88 >= 0)) {
        HandleCollision(self, other, contact, response);
        if (fn_801C9B84(self)) {
            Vec3 way = self->position;
            way.SubtractFlat(self->point196);
            if (!NormalizeOnly(way)) {
                way = lbl_80309FAC;
                NormalizeFlat(way);
            }
            Vec3 normal = contact->normal;
            NormalizeFlat(normal);
            if (Mode(self) == 7 || Mode(self) == 6 || Dot(normal, way) >= -0.1) {
                if (fn_801C9C04(self, way, 1, 1, contact, 0))
                    fn_801C9D88(self, way, way);
            }
        }
        return;
    }
    if (self->movesOnlyAhead) {
        CreatureTables* creature = AsCreature(other);
        if (creature && CanCollide(self, creature)) {
            SlowAlong(Velocity(other), contact->normal);
            SlowAlong(Velocity(self), contact->normal);
            if (IsAbove(self, creature) && CurrentVelocity(self).SquaredLength() <= Square(3.0f)) {
                Velocity(self).y = 0.0f;
                Vec3 away = self->position;
                away -= creature->position;
                away.y = 0.0f;
                SetLength(away, 2.0f);
                Velocity(self) += away;
                Velocity(self).y = 2.0f;
            }
        }
    }
    HandleCollision(self, other, contact, response);
}
}
