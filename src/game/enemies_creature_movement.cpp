// Vexx (GJXP51) - Creatures: movement, sight and targets
// Range: 0x801C7020 - 0x801C8368 (4936 bytes, 11 functions)
// Built with -mps-float. Owns .rodata 0x80283FAC-0x80284014, so the constants must stay literals.
#include "game/enemies_tiktok.hpp"

extern "C" {
// 0x801C7020 (296 bytes)
// Turns toward the player.
int TurnTowardsPlayer__9CCreatureFf(CreatureCore* self, float time) {
    ActorBase* player = FindPlayer(self->level, 0);
    if (player) {
        Vec3 point = player->position;
        float angle = YawTo__6CActorCFRC7vector3(self, point);
        float turn = ClampAround(angle, 0.0f, self->V125() * self->speed * time);
        EditAngles(self).y += turn;
    }
    return 1;
}

// 0x801C7148 (1168 bytes)
// Moves toward the target, or along the path to it.
int MoveTowardsTarget__9CCreatureFf(CreatureCore* self, float time) {
    ActorTarget* target = &self->target;
    if (!m_AllCreaturesAreBrainDead__9CCreature && FindsTarget(target) && self->scale904 > 0.0f) {
        Vec3 point = !self->hasLookPoint ? Position__Q210CGeneralAi7CTargetCFv(target) : self->lookPoint;
        if (self->Setting(64)) {
            NavData* nav = *(NavData**)((char*)self->level + 260);
            if (nav) {
                self->lastNode = self->node;
                self->node = GetClosestNode__8CNavDataCFRC7vector3(nav, point);
                if (self->node != -1) {
                    fn_801C75D8(self);
                    point = self->pathPoint;
                }
            }
        }
        if (TargetActor(*target) && IsPlayer(TargetActor(*target))) {
            {
                float above = 0.7f;
                Vec3 top = BasePosition__6CActorCFv(TargetActor(*target));
                point.y = top.y + above;
            }
            if (self->height868 != 0.0f && (Mode(self) == 4 || Mode(self) == 7)) {
                float above = self->height868;
                Vec3 top = BasePosition__6CActorCFv(TargetActor(*target));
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

// 0x801C75D8 (392 bytes)
// Picks the point to walk to: the target itself, or the next node of a path to it.
void fn_801C75D8(CreatureCore* self) {
    NavData* nav = *(NavData**)((char*)self->level + 260);
    int node = GetClosestNode__8CNavDataCFRC7vector3(nav, self->position);
    if (node == self->node)
        self->pathPoint = Position__Q210CGeneralAi7CTargetCFv(&self->target);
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
        ClearPathfindData__8CNavDataFv(nav);
        AddGoalNode__8CNavDataFi(nav, self->node);
        DoAStarPathfind__8CNavDataFiP6CActor(nav, node, self);
        FillPathfindList__8CNavDataFPii(nav, self->path, 4);
        self->lastNode = self->node;
        self->pathPoint = NodePosition(GetNode(nav, self->path[0]));
    } else
        self->pathPoint = NodePosition(GetNode(nav, self->node));
}

// 0x801C7760 (388 bytes)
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
            if (self->bodyScale > 0.0f || !(angle < 3.14159274f) || !(Absolute(PitchTo__6CActorCFRC6CActor(self, player)) > angle * 0.5f))
                seen = 1.0f;
        }
    }
    return seen;
}

// 0x801C78E4 (436 bytes)
// Is the target near enough?
int TargetIsWithinAttackRange__9CCreatureCFf(CreatureCore* self, float scale) {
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

// 0x801C7A98 (560 bytes)
// Is a point outside the home range?
int IsOutsidePatrolRange__9CCreatureCFRC7vector3(CreatureCore* self, const Vec3& point) {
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

// 0x801C7CC8 (448 bytes)
// Picks a random point in the home range to walk to and to look at.
void PickNewPatrolTarget__9CCreatureFPC7vector3(CreatureCore* self) {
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
        if (IsOutsidePatrolRange__9CCreatureCFRC7vector3(self, point))
            point = origin;
    }
    const Vec3& goal = point;
    Set__Q210CGeneralAi7CTargetFRC7vector3(&self->target, goal);
    Set__Q210CGeneralAi7CTargetFRC7vector3(&self->target1368, goal);
    // The original drew the point here in debug builds.
    if (lbl_8030A908.IsOn())
        Color color(255, 255, 255, 255);
}

// 0x801C7E88 (328 bytes)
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
    SetTargets__10CGeneralAiFRC7vector3(self, goal);
}

// 0x801C7FD0 (276 bytes)
// Must the creature give up the chase and go home?
int IgnoresTargetOutsideLeashRange__9CCreatureCFRC6CActor(CreatureCore* self, ActorBase* other) {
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

// 0x801C80E4 (384 bytes)
// Must the creature leave this actor alone?
int IgnoreThisTarget__9CCreatureCFRC6CActor(CreatureCore* self, ActorBase* other) {
    int ignore = 0;
    PlayerActor* player = FindPlayer(self->level, 0);
    if (self->value1308 > 0.0f || !(other->flags & 0x40000)
        || (IsPlayer(other) && (!IsHeld(player) || IsDead(other) || (self->InWater() && !IsOnWaterSurface__13CPlayerObjectCFv(player))
            || (!self->InWater() && IsOnWaterSurface__13CPlayerObjectCFv(player))))
        || self->ModeId() == 8 || (self->V145(other) && self->V143(&other->position)))
        ignore = 1;
    return ignore;
}

// 0x801C8264 (260 bytes)
void EnterModeAfterCollisionWithPlayer__9CCreatureFR6CActor(CreatureCore* self) {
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
}
