// Vexx (GJXP51): actor_hierarchy_behavior_suite: movement, hierarchy, regions and rendering of CActor
// Range: 0x800C23E4 - 0x800CAB80 (34716 bytes, 25 functions). An empty body is a stub: that function is not written yet.
#include "game/actor_hierarchy_behavior_suite_types.hpp"

struct CVertexColor;
struct CBox {
    vector3 low, high;
    CBox() {}
    CBox(const float* s) {
        low.x = s[0] - s[3];
        low.y = s[1] - s[3];
        low.z = s[2] - s[3];
        high.x = s[0] + s[3];
        high.y = s[1] + s[3];
        high.z = s[2] + s[3];
    }
};
extern "C" {
int FindClosestSolidCollisionOnScale__6CLevelCFR10CCollisionPC6CActorRC7vector3(const CLevel*, CCollision&, const CActor*, const vector3&);
int FindClosestSolidCollision__6CLevelCFR10CCollisionRC6CActorRC7vector3(const CLevel*, CCollision&, const CActor&, const vector3&);
int FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(
    const CLevel*, CCollision&, const CActor*, int, const vector3&, const vector3&, float);
void HandleMoveCollision__6CLevelFR6CActorR6CActorR10CCollisionR18CCollisionResponse(CLevel*, CActor&, CActor&, CCollision&, CCollisionResponse&);
void Enclose__Q212Intersection4CBoxFRC6sphereRC7vector3(CBox*, const vector3& sphere, const vector3& move);
void ListCollidingActors__6CLevelCFR22CQuickVector_P6CActor_RCQ212Intersection4CBoxi(const CLevel*, CActorArray&, const CBox&, int mask);
int FindClosestSolidCollision__6CLevelCFR10CCollisionRC6CActorRC7vector3RC22CQuickVector_P6CActor_(const CLevel*, CCollision&, const CActor&, const vector3& move, const CActorArray&);  // first collision on the way
void HandleGhostCollisions__6CLevelFR6CActorRC7vector3RC22CQuickVector_P6CActor_PC6CActor(CLevel*, CActor*, const vector3& move, const CActorArray&, CActor* hit);
int RecursionCount_9430 = 0;  // depth of CActor::Move
int RecursionCount_9988 = 0;  // depth of CActor::Turn
int FindClosestSolidCollisionOnTurn__6CLevelCFR10CCollisionR7vector3PC6CActorRC10quaternionRC22CQuickVector_P6CActor_(const CLevel*, CCollision&, vector3& move, const CActor*, const quaternion&, const CActorArray&);  // FindClosestSolidCollisionOnTurn
extern int _IsDoingBaseUpdate;
// What the update of one actor keeps for the functions that it calls; in Actor.cpp. INFERRED: the names.
struct UpdateState {
    vector3 m_start;        // 0: the position before the update
    vector3 m_gravityStep;  // 12: the last change of the position by gravity
    int m_isPushed;         // 24
    vector3 m_push;         // 28: the direction
    float m_pushLength;     // 40
};
extern UpdateState UpdateState;
void ListActors__20CActorCollisionGridsCFR22CQuickVector_P6CActor_RC7vector3i(void* grid, CActorArray&, const vector3&, int);
void FindRegions__6CLevelCFR20CActorList_7CRegion_RC7vector3PC18CCollisionSubspacePC6CActor(CLevel*, ActorRefList&, const vector3&, CCollisionSubspace&, CActor*);
void DRAW_Triangles__FiPC7vector3PC5colorPC7vector2PC7vector3(int count, const vector3*, const CVertexColor* colors, const vector2*, const vector3*);

void DrawShadowAsMaterial__FiRC7vector3ff(int, const vector3&, float, float);
void DrawShadowAsMesh__FRC6CActorP9CGeometryRC7vector3PC10CCollisionff(const CActor&, CGeometry*, const vector3&, const CCollision*, float, float);
}
struct RenderStatistics { char field0[24]; int checks; };
extern "C" RenderStatistics ActorRenders__18DebugEventCounters;
struct RenderCounter { void Add(int) __asm__("sym_addCount"); int field0[5]; };
extern "C" RenderCounter SimpleShadowsRenderedCounter__13GameProfiling, SimpleShadowsCulledCounter__13GameProfiling;
struct RenderOptions { int field0[9]; int shadows; };
extern "C" RenderOptions Rendering__13DebugSettings;

static inline float Infinity() { return 1e30f; }
static inline vector3 RealInertia(const vector3* inertia) {
    vector3 result;
    result.x = inertia && inertia->x > 0.0f ? inertia->x : Infinity();
    result.y = inertia && inertia->y > 0.0f ? inertia->y : Infinity();
    result.z = inertia && inertia->z > 0.0f ? inertia->z : Infinity();
    return result;
}

// CActor::ResolveCollisionFromSpinningObject: `other` touches `this`, which turns.
CActor::SpinResult CActor::ResolveCollisionFromSpinningObject(CActor& self, CActor& other, const vector3& point, const vector3& normal, int) {
    const float one = 1.0f;
    SpinResult result;
    result.unknown0 = result.unknown4 = 0;
    vector3 axisX = self.XAxisInWorld();
    vector3 axisY = self.YAxisInWorld();
    vector3 axisZ = self.ZAxisInWorld();
    vector3 offset = point - PositionOf(self);
    vector3 local(offset.Dot(axisX), offset.Dot(axisY), offset.Dot(axisZ));
    vector3 radii(x_sqrt__Ff(local.y * local.y + local.z * local.z),
                  x_sqrt__Ff(local.x * local.x + local.z * local.z),
                  x_sqrt__Ff(local.x * local.x + local.y * local.y));
    float mass = Mass(other) == 0.0f ? Infinity() : Mass(other);
    vector3 inertia = RealInertia(&self.m_angularPhysics->m_inertia);
    float speed = Velocity(other).Dot(normal);
    vector3 spin = self.m_angularPhysics->m_velocity;
    // Direction in which the point moves when it turns around each axis.
    vector3 turnX = radii.x <= 0.0f ? CActor::m_ZeroVector : Cross(axisX, offset - axisX * offset.Dot(axisX)) * (one / radii.x);
    vector3 turnY = radii.y <= 0.0f ? CActor::m_ZeroVector : Cross(axisY, offset - axisY * offset.Dot(axisY)) * (one / radii.y);
    vector3 turnZ = radii.z <= 0.0f ? CActor::m_ZeroVector : Cross(axisZ, offset - axisZ * offset.Dot(axisZ)) * (one / radii.z);
    vector3 along(turnX.Dot(normal), turnY.Dot(normal), turnZ.Dot(normal));
    vector3 arm(along.x * radii.x, along.y * radii.y, along.z * radii.z);
    float surface = spin.Dot(arm);
    float ratio = mass * (arm.x * arm.x / inertia.x + arm.y * arm.y / inertia.y + arm.z * arm.z / inertia.z);
    float newSpeed = (speed * (ratio - 1.0f) + 2.0f * surface) / (ratio + 1.0f);
    float change = speed - newSpeed;
    vector3 newSpin(mass * arm.x / inertia.x * change + spin.x,
                    mass * arm.y / inertia.y * change + spin.y,
                    mass * arm.z / inertia.z * change + spin.z);
    if (speed * surface <= 0.0f || Abs(speed) >= Abs(surface)) {
        if (mass != Infinity() && other.m_physics)
            other.m_physics->m_velocity += normal * (newSpeed * other.m_physics->m_elasticity - speed);
        if (!HasPrivate(self, 4)) {
            if (inertia.x != Infinity()) self.m_angularPhysics->m_velocity.x = newSpin.x;
            if (inertia.y != Infinity()) self.m_angularPhysics->m_velocity.y = newSpin.y;
            if (inertia.z != Infinity()) self.m_angularPhysics->m_velocity.z = newSpin.z;
        }
    }
    result.m_isImmovable = 0;
    return result;
}

// CActor::BounceBack
// Returns what the physics returns, or -1 when this actor cannot be pushed (the callers in fn_80175a7c use the value).
// `factor` holds the friction of the material first and that of this actor later: retail keeps the two in one register (f0),
// apart from `friction` (f1). Same lever as Nudge__6CActorFR6CActorRC10CCollisioni.
float CActor::BounceBack(CActor& other, const CCollision& collision) {
    float result = -1.0f;
    if (m_physics && m_physics->m_inverseMass != 0.0f) {
        float friction;
        float factor;
        if (collision.m_material && (factor = collision.m_material->m_friction) >= 0.0f) friction = factor;
        else friction = Friction(other);
        factor = m_physics->m_friction;
        friction *= factor;
        float bounce = Elasticity(other) * m_physics->m_elasticity;
        result = m_physics->BounceBack(other.m_physics, collision.m_contact.m_normal, friction, bounce);
    }
    return result;
}

// CActor::HandleEntryByActor
void CActor::HandleEntryByActor(CActor& actor) {
    if (m_isActive) {
        HandleCause(11, &actor, 0);
        if (m_isActive && IsKind(actor, 8)) HandleCause(12, &actor, 0);
    }
    if (CheckedDamager(*this) && HasPublic(*this, 2) && CheckedDamager(*this)->DoesDamageTo(actor))
        NestedDamager(*this)->ApplyEntryDamage(*this, actor);
}

// CActor::UseStep
void CActor::UseStep(int use) {
    if (use && !CheckedStepper(*this)) Replace(EditSpecialties(*this)->m_stepper, new CGroundStepper);
    if (CheckedStepper(*this)) FindStepper(*this)->m_isUsed = use;
}

void CActor::UseGroundInfo(int use) {
    if (use) {
        if (!CheckedGroundInfo(*this)) Replace(EditSpecialties(*this)->m_groundInfo, new CGroundInfo);
        GroundInfo(*this)->m_isActive = 1;
    } else if (CheckedGroundInfo(*this)) FindGround(*this)->m_isActive = 0;
}

static inline int NormalizeHorizontal(vector3& v) {
    v.y = 0.0f;
    float length = v.x * v.x + v.z * v.z;
    int valid = length >= 1e-25f;
    if (valid) {
        float scale = x_1oversqrt__Ff(length);
        v.x *= scale;
        v.z *= scale;
    }
    return valid;
}

// CActor::HandleFailedStep
int CActor::HandleFailedStep(int tries, const CCollision& collision, vector3& move) {
    int again = 0;
    if (tries <= 2) {
        vector3 normal = collision.m_contact.m_normal;
        if (NormalizeHorizontal(normal)) {
            if (collision.m_contact.m_normal.Dot(move) <= 0.0f) {
                move.y = 0.0f;
                float along = move.Dot(normal);
                move += normal * (along * -0.01f - along);
                again = 1;
            } else Clear(move);
        } else Clear(move);
    } else Clear(move);
    return again;
}


// Collects the solid actors within `reach` of an actor.
static inline void CollectActors(const CActor& actor, CCollisionSubspace& space, float reach) {
    space.m_bounds.Set(PositionOf(actor), reach);
    const CLevel& level = *actor.m_level;
    int mask = actor.m_collidesWith | actor.m_onlyTouches;
    if (actor.m_settings & 32) mask |= 128;
    space.SetActors(level, mask);
}

void CActor::MoveWithStepping(CCollisionSubspace& space) {
    const CGroundStepper* info = ActiveStepper(*this);
    if (!info) {
        MoveWithoutStepping(space);
        return;
    }
    vector3 up(0.0f, 0.0f, 0.0f);
    vector3 down(0.0f, 0.0f, 0.0f);
    float distance = m_movement.Length();
    up.y = info->m_up;
    down.y = -info->m_down;
    float reach = distance;
    reach += x_std::max(up.LengthSquared(), down.LengthSquared());
    if (m_motion.Get()) {
        reach += m_motion->m_wallHeight;
        if (Has(m_floatingPhysics) && m_floatingPhysics->m_buoyancy != 1.0f) reach += 0.3f;
    }
    if (ActorsOf(space).empty()) CollectActors(*this, space, m_radius + reach + 0.2f);
    vector3 start = PositionOf(*this);
    vector3 raised = start;
    CCollision collision;
    vector3 move = m_movement;
    Clear(m_movement);
    int climbs = 1;
    int walks = 1;
    int steps = 1;
    if (FindClosestSolidCollision__6CLevelCFR10CCollisionRC6CActorRC7vector3RC22CQuickVector_P6CActor_(m_level, collision, *this, move, ActorsOf(space))) {
        if (!HasPublic(*collision.m_target, 256) || collision.m_contact.m_fraction >= 0.95f) {
            CCollisionResponse response;
            HandleMoveCollision__6CLevelFR6CActorR6CActorR10CCollisionR18CCollisionResponse(
                m_level, *this, *collision.m_target, collision, response);
            if (collision.m_contact.m_fraction >= 0.001f) HandleGhostCollisions__6CLevelFR6CActorRC7vector3RC22CQuickVector_P6CActor_PC6CActor(m_level, this, move * collision.m_contact.m_fraction, ActorsOf(space), collision.m_target);
            MoveTo(*this, collision.SourcePosition());
            int again = HandleFailedStep(1, collision, move);
            if (IsSame(move, CActor::m_ZeroVector)) {
                climbs = 0;
                walks = 0;
            } else if (again) {
                climbs = 1;
                walks = 1;
            } else {
                steps = 0;
                walks = 0;
                m_movement = move;
                MoveWithoutStepping(space);
            }
        }
    } else {
        HandleGhostCollisions__6CLevelFR6CActorRC7vector3RC22CQuickVector_P6CActor_PC6CActor(m_level, this, move, ActorsOf(space), 0);
        climbs = 0;
        walks = 0;
        MoveTo(*this, PositionOf(*this) + move);
    }
    if (climbs) {
        up.y += move.y;
        move.y = 0.0f;
        float part = 0.98f;
        if (FindClosestSolidCollision__6CLevelCFR10CCollisionRC6CActorRC7vector3RC22CQuickVector_P6CActor_(m_level, collision, *this, up, ActorsOf(space))) part *= collision.m_contact.m_fraction;
        up *= part;
        raised += up;
        MoveTo(*this, raised);
    } else Clear(up);
    int again = 0;
    int tries = 0;
    do {
        if (walks) {
            vector3 ahead = move;
            float length = x_std::max(StrideOf(*info), distance);
            if (SetLength(ahead, length) && !(Abs(ahead.x) <= 0.0001f && Abs(ahead.z) <= 0.0001f)) {
                if (FindClosestSolidCollision__6CLevelCFR10CCollisionRC6CActorRC7vector3RC22CQuickVector_P6CActor_(m_level, collision, *this, ahead, ActorsOf(space))) {
                    MoveTo(*this, start);
                    ++tries;
                    if (collision.m_contact.m_fraction * length <= distance) {
                        CCollisionResponse response;
                        HandleMoveCollision__6CLevelFR6CActorR6CActorR10CCollisionR18CCollisionResponse(
                            m_level, *this, *collision.m_target, collision, response);
                    }
                    again = HandleFailedStep(tries, collision, move);
                    if (IsSame(move, CActor::m_ZeroVector)) again = 0;
                    else if (!again) {
                        steps = 0;
                        m_movement = move;
                        MoveWithoutStepping(space);
                    }
                } else {
                    MoveTo(*this, PositionOf(*this) + move);
                    HandleGhostCollisions__6CLevelFR6CActorRC7vector3RC22CQuickVector_P6CActor_PC6CActor(m_level, this, move, ActorsOf(space), 0);
                }
            }
        }
        if (steps && !again) {
            down -= up;
            if (FindClosestSolidCollision__6CLevelCFR10CCollisionRC6CActorRC7vector3RC22CQuickVector_P6CActor_(m_level, collision, *this, down, ActorsOf(space))) {
                if (HasPublic(*collision.m_target, 256)) {
                    CCollisionResponse response;
                    HandleMoveCollision__6CLevelFR6CActorR6CActorR10CCollisionR18CCollisionResponse(
                        m_level, *this, *collision.m_target, collision, response);
                    if (collision.m_contact.m_fraction >= 0.001f) HandleGhostCollisions__6CLevelFR6CActorRC7vector3RC22CQuickVector_P6CActor_PC6CActor(m_level, this, down * collision.m_contact.m_fraction, ActorsOf(space), collision.m_target);
                    MoveTo(*this, collision.SourcePosition());
                } else {
                    CCollisionResponse response;
                    ++tries;
                    HandleMoveCollision__6CLevelFR6CActorR6CActorR10CCollisionR18CCollisionResponse(
                        m_level, *this, *collision.m_target, collision, response);
                    if (collision.m_contact.m_fraction >= 0.001f) HandleGhostCollisions__6CLevelFR6CActorRC7vector3RC22CQuickVector_P6CActor_PC6CActor(m_level, this, move * collision.m_contact.m_fraction, ActorsOf(space), collision.m_target);
                    MoveTo(*this, start);
                    again = HandleFailedStep(tries, collision, move);
                    if (IsSame(move, CActor::m_ZeroVector)) again = 0;
                    else if (!again) {
                        steps = 0;
                        m_movement = move;
                        MoveWithoutStepping(space);
                    }
                }
            } else {
                down = up;
                Negate(down);
                HandleGhostCollisions__6CLevelFR6CActorRC7vector3RC22CQuickVector_P6CActor_PC6CActor(m_level, this, down, ActorsOf(space), 0);
                if (!unknown112) MoveTo(*this, PositionOf(*this) + down);
            }
        }
        if (again) MoveTo(*this, raised);
    } while (again);
}

static inline void Bounce(vector3& move, const vector3& normal, float elasticity) {
    float along = move.Dot(normal);
    move += normal * (along * elasticity - along);
}

void CActor::MoveWithoutStepping(CCollisionSubspace& space) {
    // INFERRED: a value that nothing reads. Retail copies `space` before `this` and takes the addresses of the movement and the place before the
    // first test: a trace of a test of something in `space` whose result left no instructions. What was tested, and why, is a guess; a port can drop it.
    CActor** first = space.m_actors.first;
    if (first) first = 0;
    if (ActorsOf(space).empty()) CollectActors(*this, space, m_radius + EditMovement(*this).Length() + 0.2f);
    CCollisionResponse response;
    vector3 move = m_movement;
    Clear(m_movement);
    vector3 target = PositionOf(*this) + move;
    vector3 lastNormal;
    int hits = 0;
    float lastFraction = 1.0f;
    CActor* items[100];
    CActorBuffer passed(items, 100);
    CCollision collision;
    while (response.m_isBlocked) {
        int moved = Move(move, collision, response, &space);
        if (moved) SetBlocked(response, 0);
        else if (unknown112) SetBlocked(response, 0);
        else if (IsHeld(*this)) SetBlocked(response, 0);
        else {
            ++hits;
            if (IsImmovable(*this)) {
                CActor* other = collision.m_target;
                if (ActorsOf(space).remove(other) > 0) {
                    passed.push_back(other);
                    SetBlocked(response, 1);
                } else SetBlocked(response, 0);
                if (HasMass(*other)) {
                    vector3 push = move;
                    push *= 1.0f - collision.m_contact.m_fraction;
                    CCollisionResponse otherResponse;
                    CCollision otherCollision;
                    other->m_privateSettings |= 0x80000;
                    if (!other->Move(push, otherCollision, otherResponse, 0))
                        other->GetShoved(push * (1.1f - otherCollision.m_contact.m_fraction), this, &collision.m_contact.m_normal);
                }
            } else if (HasVelocity(response)) move = VelocityOf(response);
            else {
                collision.GetBouncedMovement(move);
                const vector3& normal = collision.m_contact.m_normal;
                float elasticity = Elasticity(*this);
                Bounce(move, normal, elasticity);
            }
            UseTry(response);
            if (collision.m_contact.m_fraction <= 0.001f && lastFraction <= 0.001f) {
                const vector3& normal = collision.m_contact.m_normal;
                // INFERRED: a value that nothing reads. Retail loads the 0.01 in a block before the sum, a trace of a test at this place that left no
                // instructions (the PS2 build calls CContact::Normal() here). The name and the test are guesses; a port can drop it.
                float nudge = 0.01f;
                if (hits) nudge = 0.0f;
                vector3 away = lastNormal + normal;
                if (SetLength(away, 0.01f)) move += away;
            }
            lastNormal = collision.m_contact.m_normal;
            lastFraction = collision.m_contact.m_fraction;
        }
    }
    if (IsImmovable(*this) && hits > 0) {
        if (!unknown112) MoveTo(*this, target);
        for (CActor** it = passed.begin(); it != passed.end(); ++it) ActorsOf(space).push_back(*it);
    }
}

void CActor::Move(CCollisionSubspace& space) {
    if (DirectStepper(*this)) MoveWithStepping(space);
    else if (!IsSolid(*this)) {
        MoveTo(*this, PositionOf(*this) + m_movement);
        Clear(m_movement);
    } else MoveWithoutStepping(space);
}

// 0x800C4654 (2408 bytes)
int CActor::Move(const vector3& move, CCollision& collision, CCollisionResponse& response, CCollisionSubspace* space) {
    // INFERRED: a loop that never runs, as in Scale. What stood there is a guess; a port can drop it.
    for (float wait = 0.0f; wait != 0.0f; wait = 0.0f) { }
    int hit = 0;
    if (RecursionCount_9430 > 5) {
        response.m_isBlocked = 0;
        return 1;
    }
    vector3 step = move;
    float shortest = _g_Game->m_timeStep * 0.06f;
    int zeros = 0;
    if (Abs(step.x) < shortest) {
        step.x = 0.0f;
        ++zeros;
    }
    if (Abs(step.y) < shortest) {
        step.y = 0.0f;
        ++zeros;
    }
    if (Abs(step.z) < shortest) {
        step.z = 0.0f;
        ++zeros;
    }
    if (zeros > 2) return 1;
    if (!IsSolid(*this)) {
        MoveTo(*this, PositionOf(*this) + move);
        return 1;
    }
    vector3 start = PositionOf(*this);
    ++RecursionCount_9430;
    CActor* passengers[20];
    int passengerCount = 0;
    for (CActor* it = FirstPassenger(*this); it; it = NextPassenger(*it)) {
        if (passengerCount < 20 && IsSolid(*it)) {
            it->SetCollides(0);
            passengers[passengerCount++] = it;
        }
    }
    CActor* linked[20];
    int linkedCount = 0;
    if (Has(m_connections) && !m_connections->m_drivenParts.IsEmpty()) {
        CMachineConnection** end = Last(m_connections->m_drivenParts);
        for (CMachineConnection** it = First(m_connections->m_drivenParts); it != end; ++it) {
            CActor* actor = (*it)->m_actor.Get();
            if (actor && linkedCount < 20 && IsSolid(*actor)) {
                actor->SetCollides(0);
                linked[linkedCount++] = actor;
            }
        }
    }
    CActor* items[1000];
    CActorBuffer nearby(items, 1000);
    if (!space) {
        CBox box;
        Enclose__Q212Intersection4CBoxFRC6sphereRC7vector3(&box, m_position, step);
        const CLevel* level = m_level;
        int mask = m_collidesWith | m_onlyTouches;
        if (m_settings & 32) mask |= 128;
        ListCollidingActors__6CLevelCFR22CQuickVector_P6CActor_RCQ212Intersection4CBoxi(level, nearby, box, mask);
    }
    CActorArray* actors;
    if (space) actors = &ActorsOf(*space);
    else actors = &nearby;
    hit = FindClosestSolidCollision__6CLevelCFR10CCollisionRC6CActorRC7vector3RC22CQuickVector_P6CActor_(m_level, collision, *this, step, *actors);
    {
        vector3 before = PositionOf(*this);
        if (!hit) {
            if (m_physics) m_physics->m_force = CActor::m_ZeroVector;
            HandleGhostCollisions__6CLevelFR6CActorRC7vector3RC22CQuickVector_P6CActor_PC6CActor(m_level, this, step, *actors, 0);
            if (!unknown112 && IsSame(before, PositionOf(*this))) MoveTo(*this, PositionOf(*this) + step);
            if (_IsDoingBaseUpdate) Clear(UpdateState.m_gravityStep);
        } else {
            hit = 1;
            if (_IsDoingBaseUpdate) {
                const vector3& normal = collision.m_contact.m_normal;
            float along = UpdateState.m_gravityStep.Dot(normal);
                EditVelocity(*this) -= normal * (along * (1.0f - collision.m_contact.m_fraction));
            }
            step *= collision.m_contact.m_fraction;
            HandleMoveCollision__6CLevelFR6CActorR6CActorR10CCollisionR18CCollisionResponse(
                m_level, *this, *collision.m_target, collision, response);
            if (collision.m_contact.m_fraction > 0.0f) {
                if (collision.m_contact.m_fraction >= 0.001f || HasPrivate(*this, 0x8000)) HandleGhostCollisions__6CLevelFR6CActorRC7vector3RC22CQuickVector_P6CActor_PC6CActor(m_level, this, step, *actors, collision.m_target);
                if (!unknown112 && IsSame(before, PositionOf(*this))) MoveTo(*this, collision.SourcePosition());
            }
        }
    }
    if (m_settings & 32) CheckForSpecialRegionConsiderations(start, actors->first, actors->last);
    vector3 moved = PositionOf(*this) - start;
    if (passengerCount > 0) {
        int collides = IsSolid(*this);
        SetCollides(0);
        for (int i = 0; i < passengerCount; ++i) {
            CActor* passenger = passengers[i];
            passenger->SetCollides(1);
            if (!HasPublic(*this, 0x400000)) {
                CCollisionResponse passengerResponse;
                CCollision passengerCollision;
                if (!passenger->Move(moved, passengerCollision, passengerResponse, 0)) {
                    float length = passengerCollision.LeftOverMovement().Length();
                    vector3 slide = passengerCollision.UnitTangent();
                    slide *= length;
                    passenger->m_movement += slide;
                }
            }
        }
        SetCollides(collides);
    }
    for (int i = 0; i < linkedCount; ++i) linked[i]->SetCollides(1);
    --RecursionCount_9430;
    return !hit;
}

// INFERRED: three constants that nothing reads (0x802677AC), between the constants of CActor::Move and of CActor::GetShoved. They are the
// constants of GetShoved once more, in the same order: the trace of a function that stood here, used the same three numbers and whose
// code the original linker removed. Which function it was is not known (the PS2 build has CContact::Fraction() at this place); a port can drop them.
extern "C" const float lbl_802677AC[3] = { 0.0f, 1e30f, 0.01f };

// CActor::Move(const vector3&, CCollisionSubspace*, int)
static inline int MoveSimply(CActor& actor, const vector3& move, CCollisionSubspace* space, int flags) {
    CCollision collision;
    CCollisionResponse response;
    response.m_flags = flags;
    return actor.Move(move, collision, response, space);
}

void CActor::GetShoved(const vector3& shove, CActor* by, const vector3* normal) {
    if (!IsHeld(*this) && HasMass(*this)) {
        m_privateSettings |= 0x4000;
        m_shovedBy.Link(by);
        float along = shove.Dot(m_shove);
        m_shove += shove;
        if (normal) m_shove -= *normal * 0.01f;
        if (along < 0.0f && m_settings & 4096) {
            if (by) {
                if (!(by->m_settings & 2048)) return;
                by->HandleCrushingOther(*this);
            }
            HandleBeingCrushed(by);
        } else {
            if (MoveSimply(*this, m_shove, 0, 1))
                Clear(m_shove);
        }
    }
}

// INFERRED: a turn that goes on from `a` through `b`; the game calls it with a part of a turn as `amount`.
static inline quaternion Blend(const quaternion& from, const quaternion& to, float amount) {
    quaternion result;
    quaternion a = from;
    quaternion b = to;
    if (Dot(a, b) <= 0.0f) Negate(b);
    result.x = amount * (b.x - a.x) + b.x;
    result.y = amount * (b.y - a.y) + b.y;
    result.z = amount * (b.z - a.z) + b.z;
    result.w = amount * (b.w - a.w) + b.w;
    SetLengthTo1(result);
    return result;
}
static inline float AngleBetween(const vector3& a, const vector3& b) {
    float lengths = a.Length() * b.Length();
    if (lengths == 0.0f) return 0.0f;
    float cosine = a.Dot(b) / lengths;
    if (cosine > 1.0f) cosine = 1.0f;
    else if (cosine < -1.0f) cosine = -1.0f;
    return x_acos__Ff(cosine);
}
static inline bool HasValue(const void* p) { return p != 0; }
// 0x800C5214 (6652 bytes)
int CActor::Turn(const quaternion* target, const radian3* angles, CCollisionSubspace* space, int flags, CCollision* result, int* active) {
    int hit = 0;
    if (CanTurn(*this)) {
        if (!IsSolid(*this)) {
            if (target) ::SetRotation(*this, *target);
            else if (angles) AddRotation(*this, *angles);
        } else {
            int byQuaternion = HasValue(target);
            if (!byQuaternion && angles->x == 0.0f && angles->y == 0.0f && angles->z == 0.0f) return 1;
            quaternion from;
            if (byQuaternion) from = QuaternionOf(m_rotation);
            else from = quaternion(AnglesOf(m_rotation));
            quaternion inverse = from;
            inverse.w = -inverse.w;
            vector3 probe(10.0f, 0.0f, 10.0f);
            vector3 local = LocalDirection(probe);
            if (active) *active = 0;
            if (RecursionCount_9988 > 5) {
                if (active) *active = 0;
                return 1;
            }
            ++RecursionCount_9988;
            RefreshMatrices(*this);
            matrix4 before = m_worldToObject;
            CActor* passengers[20];
            int count = 0;
            for (CActor* it = FirstPassenger(*this); it; it = NextPassenger(*it)) {
                if (count < 20 && IsSolid(*it)) {
                    it->SetCollides(0);
                    passengers[count++] = it;
                }
            }
            if (HasPrivate(*this, 4)) {
                if (byQuaternion) ::SetRotation(*this, *target);
                else {
                    radian3 now = AnglesOf(m_rotation);
                    now.x = x_ModAngle__Ff(now.x + angles->x);
                    now.y = x_ModAngle__Ff(now.y + angles->y);
                    now.z = x_ModAngle__Ff(now.z + angles->z);
                    ::SetRotation(*this, now);
                }
            } else {
                quaternion turn;
                if (byQuaternion) turn = inverse * *target;
                else ::SetTurn(turn, *angles);
                quaternion whole = turn;
                vector3 move;
                CActorBuffer nearby;
                CCollision collision;
                quaternion part;
                CActor* items[1000];
                nearby.Attach(items, 1000);
                CActorArray* actors = &nearby;
                if (!space) {
                    CBox box(&m_position.x);
                    const CLevel* level = m_level;
                    int mask = m_collidesWith | m_onlyTouches;
                    if (m_settings & 32) mask |= 128;
                    ListCollidingActors__6CLevelCFR22CQuickVector_P6CActor_RCQ212Intersection4CBoxi(level, *actors, box, mask);
                } else actors = &ActorsOf(*space);
                CActorBuffer removed;
                CActor* removedItems[100];
                removed.Attach(removedItems, 100);
                int tries = 0;
                int again;
                float fraction;
                do {
                    hit = FindClosestSolidCollisionOnTurn__6CLevelCFR10CCollisionR7vector3PC6CActorRC10quaternionRC22CQuickVector_P6CActor_(m_level, collision, move, this, turn, *actors);
                    again = 0;
                    if (hit) {
                        move *= collision.m_contact.m_fraction;
                        fraction = collision.m_contact.m_fraction;
                        ++tries;
                        hit = 1;
                        quaternion none;
                        ::Identity(none);
                        part = Blend(none, turn, fraction);
                        CCollisionResponse response;
                        response.m_flags = flags;
                        HandleMoveCollision__6CLevelFR6CActorR6CActorR10CCollisionR18CCollisionResponse(
                            m_level, *this, *collision.m_target, collision, response);
                        if (result) *result = collision;
                        if (active) *active = response.m_isBlocked;
                        if (IsImmovable(*this)) {
                            CActor* other = collision.m_target;
                            if (actors->remove(other) > 0) {
                                again = 1;
                                removed.push_back(other);
                            }
                            if (HasMass(*other)) {
                                CCollisionResponse response;
                                CCollision otherCollision;
                                quaternion rest = Blend(none, turn, 1.0f - collision.m_contact.m_fraction);
                                vector3 where = UnscaledLocalPosition(PositionOf(*other));
                                vector3 place = UnscaledWorldPosition(rest * where);
                                vector3 push = place - PositionOf(*other);
                                other->m_privateSettings |= 0x80000;
                                other->Move(push, otherCollision, response, 0);
                                MoveTo(*other, place);
                            }
                        } else if (flags) {
                            vector3 left;
                            collision.GetLeftOverMovement(left);
                            left += collision.Normal() * 0.1f;
                            collision.m_target->GetShoved(left, this, &collision.Normal());
                        }
                    } else {
                        fraction = 1.0f;
                        if (Has(m_angularPhysics)) Clear(m_angularPhysics->m_force);
                        part = turn;
                    }
                } while (again && tries <= 3);
                if (IsImmovable(*this) && tries > 0) {
                    part = whole;
                    for (CActor** it = removed.begin(); it != removed.end(); ++it) actors->push_back(*it);
                }
                if (byQuaternion) {
                    quaternion now = part * QuaternionOf(m_rotation);
                    SetLengthTo1(now);
                    ::SetRotation(*this, now);
                } else {
                    radian3 now = AnglesOf(m_rotation);
                    now.x = x_ModAngle__Ff(now.x + fraction * angles->x);
                    now.y = x_ModAngle__Ff(now.y + fraction * angles->y);
                    now.z = x_ModAngle__Ff(now.z + fraction * angles->z);
                    ::SetRotation(*this, now);
                }
            }
            if (count > 0) {
                int collides = IsSolid(*this);
                SetCollides(0);
                vector3 now = WorldDirection(local);
                now.y = 0.0f;
                float angle = AngleBetween(probe, now);
                vector3 side = Cross(probe, CLevel::YAxis());
                if (side.Dot(now) > 0.0f) angle = -angle;
                for (int i = 0; i < count; ++i) {
                    CActor* passenger = passengers[i];
                    passenger->SetCollides(1);
                    if (!HasPublic(*this, 0x400000)) {
                        vector3 move = WorldPosition(before * PositionOf(*passenger)) - PositionOf(*passenger);
                        CCollisionResponse response;
                        CCollision collision;
                        if (!passenger->Move(move, collision, response, 0)) {
                            float length = collision.LeftOverMovement().Length();
                            vector3 slide = collision.UnitTangent();
                            slide *= length;
                            passenger->m_movement += slide;
                        }
                        radian3 facing = AnglesOf(passenger->m_rotation);
                        facing.y = x_ModAngle__Ff(facing.y + angle);
                        ::SetRotation(*passenger, facing);
                    }
                }
                SetCollides(collides);
            }
            --RecursionCount_9988;
        }
    }
    return !hit;
}

int CActor::Scale(const vector3& scale, int flags, CCollision* result) {
    // INFERRED: a loop that never runs. Retail shows two traces of code that left no instructions here: it loads the counter only after all
    // parameters are copied, and the constant 0.0 comes first among the constants of this function (0x802677E0), before the 0.01 that
    // the code reads first. A loop on a float that starts at 0 gives both (the PS2 build has the first-time setup of the counter here).
    // What stood there is a guess; a port can drop it.
    for (float wait = 0.0f; wait != 0.0f; wait = 0.0f) { }
    static int _RecursionCount = 0;
    if (_RecursionCount > 5) return 1;
    if (!IsSolid(*this)) {
        ScaleTo(*this, scale);
        return 1;
    }
    ++_RecursionCount;
    int count = 0;
    CActor* passengers[20];
    vector3 places[20];
    for (CActor* actor = FirstPassenger(*this); actor; actor = NextPassenger(*actor)) {
        if (count < 20 && IsSolid(*actor)) {
            actor->SetCollides(0);
            passengers[count] = actor;
            places[count] = LocalPosition(actor->m_position);
            ++count;
        }
    }
    int hit;
    const vector3& size = ScaleOf(*this);
    vector3 factor(scale.x / size.x, scale.y / size.y, scale.z / size.z);
    {
        CCollision collision;
        hit = FindClosestSolidCollisionOnScale__6CLevelCFR10CCollisionPC6CActorRC7vector3(m_level, collision, this, factor);
        if (hit) {
            hit = 1;
            factor *= collision.m_contact.m_fraction;
            ScaleTo(*this, factor.x * size.x, factor.y * size.y, factor.z * size.z);
            Clear(collision.SetMovement());
            CCollisionResponse response;
            response.m_flags = flags;
            HandleMoveCollision__6CLevelFR6CActorR6CActorR10CCollisionR18CCollisionResponse(m_level, *this, *collision.m_target, collision, response);
            if (result) *result = collision;
        } else ScaleTo(*this, scale);
        HandleScaleCollisions(factor, flags, collision.m_target);
    }
    if (count > 0) {
        int collidable = IsSolid(*this);
        SetCollides(0);
        for (int i = 0; i < count; ++i) {
            CActor* actor = passengers[i];
            actor->SetCollides(1);
            vector3 target = WorldPosition(places[i]);
            vector3 move = target - PositionOf(*actor);
            CCollisionResponse response;
            CCollision other;
            actor->Move(move, other, response, 0);
        }
        SetCollides(collidable);
    }
    --_RecursionCount;
    return hit == 0;
}


void CActor::CheckForSpecialRegionConsiderations(const vector3& destination, const CActor* const* first, const CActor* const* last) {
    if (m_settings & 32 && Has(m_floatingPhysics) && unknown105 & 32 && m_floatingPhysics->m_buoyancy != 1.0f && HasMass(*this)
        && m_floatingPhysics->m_density != 0.0f
        && (m_floatingPhysics->m_jumpSpeed == 0.0f || Velocity(*this).LengthSquared() <= m_floatingPhysics->m_jumpSpeed * m_floatingPhysics->m_jumpSpeed)
        && destination.y < PositionOf(*this).y) {
        int inside = 0;
        if (first) {
            for (const CActor* const* it = first; !inside && it != last; ++it) {
                const CActor* region = *it;
                if (IsKind(*region, 128) && region->m_isOn && Density(*region) > 0.0f)
                    inside = static_cast<const CRegion*>(region)->ContainsPoint(PositionOf(*this));
            }
        }
        if (!inside) {
            EditVelocity(*this).y *= m_floatingPhysics->m_buoyancy;
            float limit = m_floatingPhysics->m_jumpSpeed;
            if (limit == 0.0f) limit = m_floatingPhysics->m_buoyancy * 0.5f;
            if (Abs(Velocity(*this).y) <= limit) {
                vector3 old = PositionOf(*this);
                vector3 move = old - destination;
                vector3 point = old;
                point.y -= (point.y - destination.y) * 0.75f;
                int found = 0;
                const ActorRefList* regions = RegionsOf(*this);
                if (regions) {
                    for (RegionListIterator it = FirstRegion(*regions); !found && it != EndOfRegions(*regions); ++it) {
                        CActor* region = sym_regionActor(it);
                        if (region && Density(*region) > 0.0f && static_cast<const CRegion*>(region)->ContainsPoint(point)) found = 1;
                    }
                }
                CCollision collision;
                int inWater = found;  // retail tests a copy
                if (inWater) {
                    MoveTo(*this, destination);
                    if (FindClosestSolidCollision__6CLevelCFR10CCollisionRC6CActorRC7vector3(m_level, collision, *this, move))
                        MoveTo(*this, destination + move * collision.m_contact.m_fraction);
                    else MoveTo(*this, point);
                } else {
                    MoveTo(*this, destination);
                    point.y = destination.y;
                    move = point - destination;
                    if (FindClosestSolidCollision__6CLevelCFR10CCollisionRC6CActorRC7vector3(m_level, collision, *this, move))
                        MoveTo(*this, destination + move * collision.m_contact.m_fraction);
                    else MoveTo(*this, point);
                }
            }
        }
    }
}

// EstimateDepth: how deep a point is in the water
float EstimateDepth(const vector3& point, const CActor* const* first, const CActor* const* last) {
    float depth = 0.0f;
    if (first) {
        const CActor* upper = 0;
        const CActor* lower = 0;
        vector3 above = point;
        above.y += 0.3f;
        for (const CActor* const* it = first; !upper && it != last; ++it) {
            const CActor* region = *it;
            if (IsKind(*region, 128) && region->m_isOn && Density(*region) > 0.0f) {
                if (!upper && static_cast<const CRegion*>(region)->ContainsPoint(above)) upper = region;
                if (!lower && static_cast<const CRegion*>(region)->ContainsPoint(point)) lower = region;
            }
            if (upper) depth = 0.3f;
            else if (!lower) depth = 0.0f;
            else {
                float high = 0.3f - 0.01f;
                float low = 0.01f;
                vector3 test = point;
                int tries = 5;
                do {
                    depth = (high + low) * 0.5f;
                    test.y = point.y + depth;
                    if (static_cast<const CRegion*>(lower)->ContainsPoint(test)) low = depth + 0.01f;
                    else high = depth - 0.01f;
                } while (--tries > 0 && low < high);
            }
        }
    }
    return depth;
}

// CActor::CheckRegions
void CActor::CheckRegions(CCollisionSubspace& space) {
    vector3 position = m_position;
    int outside = 0;
    if (ActorsOf(space).last <= ActorsOf(space).first || position.x < space.m_bounds.m_low.x || position.x > space.m_bounds.m_high.x || position.z < space.m_bounds.m_low.z
        || position.z > space.m_bounds.m_high.z || position.y < space.m_bounds.m_low.y || position.y > space.m_bounds.m_high.y)
        outside = 1;
    CActor* added[40];
    CActor* removed[40];
    int addedCount = 0;
    int removedCount = 0;
    EditAssociates(*this);
    int wasInWater = (unknown105 & 32) != 0;
    unknown105 &= ~48;
    ActorRefList& regions = m_associates->m_regions;
    if (RegionCount(*this) > 0) {
        for (RegionListIterator it = FirstRegion(regions); it != EndOfRegions(regions); ++it) removed[removedCount++] = Actor__20CActorList_7CRegion_FRCQ35x_std66list_17safe_ptr_6CActor__Q25x_std30allocator_17safe_ptr_6CActor___8iterator(it);
    }
    regions.clear();
    if (outside) {
        ActorsOf(space).clear();
        ListActors__20CActorCollisionGridsCFR22CQuickVector_P6CActor_RC7vector3i(m_level->m_collisionGrids, ActorsOf(space), position, 128);
    }
    FindRegions__6CLevelCFR20CActorList_7CRegion_RC7vector3PC18CCollisionSubspacePC6CActor(m_level, regions, m_position, space, this);
    int inWater = 0;
    for (RegionListIterator it = FirstRegion(regions); it != EndOfRegions(regions); ++it) {
        CActor* region = Actor__20CActorList_7CRegion_FRCQ35x_std66list_17safe_ptr_6CActor__Q25x_std30allocator_17safe_ptr_6CActor___8iterator(it);
        int known = 0;
        for (int i = 0; i < removedCount; ++i) {
            if (region == removed[i]) {
                known = 1;
                removed[i] = removed[removedCount - 1];
                --removedCount;
            }
            if (Density(*region) > 0.0f) inWater = 1;
        }
        if (!known) added[addedCount++] = region;
    }
    if (inWater) unknown105 |= 32;
    if (Has(m_floatingPhysics)) {
        if (inWater) {
            unknown105 |= 32;
            float depth = m_floatingPhysics->m_buoyancy != 1.0f ? EstimateDepth(position, ActorsOf(space).first, ActorsOf(space).last) : 0.0f;
            m_floatingPhysics->m_depth = depth;
            if (depth > 0.0f && depth <= 0.12f) unknown105 |= 16;
        } else m_floatingPhysics->m_depth = 0.0f;
    }
    if (inWater && !wasInWater && Has(m_floatingPhysics)) EditVelocity(*this).y *= m_floatingPhysics->m_splash;
    for (int i = 0; i < removedCount; ++i) {
        CActor* region = removed[i];
        if (region) {
            HandleExitFromRegion(static_cast<CRegion&>(*region));
            region->HandleExitByActor(*this);
        }
    }
    for (int i = 0; i < addedCount; ++i) {
        CActor* region = added[i];
        HandleEntryIntoRegion(static_cast<CRegion&>(*region));
        region->HandleEntryByActor(*this);
    }
}

// CActor::UpdateChildren
void CActor::UpdateChildren(float dt) {
    for (CActorSiblings::iterator it = m_children.begin(); m_isActive && it != m_children.end(); it.m_actor = static_cast<CActorSiblingLinks*>(it.m_actor)->m_next)
        if (IsLive(*it.m_actor)) it.m_actor->Update(dt);
}

void CActor::SuppressParticles(int suppress) {
    if (m_particlesAreSuppressed != suppress) {
        if (suppress) {
            for (ParticleIterator it = beginParticles(&m_followingParticles); it != endParticles(&m_followingParticles); ++it) it->emitter->SetRenderDisabled(1);
            m_particlesAreSuppressed = 1;
        } else if (IsShown(*this) && m_isActive) {
            for (ParticleIterator it = beginParticles(&m_followingParticles); it != endParticles(&m_followingParticles); ++it) it->emitter->SetRenderDisabled(0);
            m_particlesAreSuppressed = 0;
        }
    }
}

static inline float Distance(const vector3& a, const vector3& b) {
    vector3 offset(a.x - b.x, a.y - b.y, a.z - b.z);
    return offset.Length();
}

// CActor::Render
void CActor::Render() {
    CGame* game = _g_Game;
    CMesh* geometry = DirectMesh(*this);
    CActor* camera = reinterpret_cast<CActor*>(m_level->m_renderCamera);
    // Two separate early returns with the same tail: the compiler joins the tails after the second scheduling pass, and that decides the order
    // of the loads before the Render call (see the playbook, "tail joined after sched2").
    if (!geometry) {
        if (!IsEmpty(m_children)) RenderChildren();
        return;
    }
    if (!camera) {
        ++ActorRenders__18DebugEventCounters.checks;
        RefreshMatrices(*this);
        matrix4 buffer;
        const matrix4& matrix = RenderMatrix(buffer);
        geometry->Render(matrix, unknown464);
        if (!IsEmpty(m_children)) RenderChildren();
        return;
    }
    float distance = Distance(m_position, camera->m_position);
    int hasMaterials = 0;
    int renderFlags = 0;
    int oldFlags = 0;
    float alpha = 1.0f;
    float oldAlpha = 0.0f;
    int hasAlpha = 0;
    if (m_drawInfo.IsSet()) {
        alpha = m_drawInfo->m_alpha;
        if (alpha != 1.0f) {
            oldAlpha = game->m_alpha;
            hasAlpha = 1;
        }
        renderFlags = m_drawInfo->m_renderFlags;
        if (renderFlags) oldFlags = game->m_renderFlags;
        if (m_drawInfo->m_materialChanges && !m_drawInfo->m_materialChanges->empty()) hasMaterials = 1;
    }
    if (!HasPrivate(*this, 8192) && !(distance <= m_normalDrawDistance)) {
        oldAlpha = game->m_alpha;
        hasAlpha = 1;
        alpha *= (m_maximumDrawDistance - distance) / (m_maximumDrawDistance - m_normalDrawDistance);
    }
    if (hasAlpha && alpha < 0.00390625f) return;
    ++ActorRenders__18DebugEventCounters.checks;
    RefreshMatrices(*this);
    if (renderFlags) {
        int flags = 0;
        if (renderFlags & 1) flags |= 0x5000000;
        if (renderFlags & 2) flags |= 0x50000;
        else flags |= 0x30000;
        game->SetGlobalRenderFlags(flags);
    }
    if (hasAlpha) game->SetAlpha(alpha * oldAlpha);
    geometry->unknown12 = distance;
    if (hasMaterials) {
        CMaterialChanges* changes = m_drawInfo->m_materialChanges;
        for (CMaterialChange* it = changes->first; it != changes->last; ++it) geometry->SetMaterialVisibility(it->index, it->value);
    }
    {
        matrix4 buffer;
        const matrix4& matrix = RenderMatrix(buffer);
        geometry->Render(matrix, unknown464);
    }
    if (hasMaterials) {
        CMaterialChanges* changes = m_drawInfo->m_materialChanges;
        for (CMaterialChange* it = changes->first; it != changes->last; ++it) geometry->SetMaterialVisibility(it->index, 1.0f);
    }
    if (renderFlags) game->SetGlobalRenderFlags(oldFlags);
    if (hasAlpha) game->SetAlpha(oldAlpha);
    if (ShadowOf(*this) && HasPrivate(*this, 16) && !HasPublic(*this, 0x10000) && HasPublic(*this, 0x200000) && Rendering__13DebugSettings.shadows) {
        int drawn = 0;
        if (distance <= _g_Game->m_settings->unknown52.high && camera->IsFacing2D(m_position)) {
            RenderShadow(distance);
            drawn = 1;
        }
        SimpleShadowsRenderedCounter__13GameProfiling.Add(drawn);
        SimpleShadowsCulledCounter__13GameProfiling.Add(!drawn);
    }
    if (!IsEmpty(m_children)) RenderChildren();
}

struct CVertexColor {
    unsigned char r, g, b, a;
    CVertexColor(int r_, int g_, int b_, int a_) {
        a = a_;
        r = r_;
        g = g_;
        b = b_;
    }
};

// DrawShadowAsMaterial
void DrawShadowAsMaterial__FiRC7vector3ff(int material, const vector3& position, float width, float length) {
    float x = width * 0.5f;
    float z = length * 0.5f;
    vector3 points[6];
    vector2 places[6];
    CVertexColor white(255, 255, 255, 255);
    CVertexColor colors[6] = {white, white, white, white, white, white};
    vector3 up(0.0f, 1.0f, 0.0f);
    vector3 normals[6] = {up, up, up, up, up, up};
    points[2] = vector3(position.x - x, position.y, position.z - z);
    places[2] = vector2(0.0f, 0.0f);
    points[1] = vector3(position.x + x, position.y, position.z - z);
    places[1] = vector2(1.0f, 0.0f);
    points[0] = vector3(position.x + x, position.y, position.z + z);
    places[0] = vector2(1.0f, 1.0f);
    points[5] = vector3(position.x - x, position.y, position.z - z);
    places[5] = vector2(0.0f, 0.0f);
    points[4] = vector3(position.x + x, position.y, position.z + z);
    places[4] = vector2(1.0f, 1.0f);
    points[3] = vector3(position.x - x, position.y, position.z + z);
    places[3] = vector2(0.0f, 1.0f);
    _g_pMaterialManager->ActivateMaterial(material, 0, 0.0f, 0);
    DRAW_Triangles__FiPC7vector3PC5colorPC7vector2PC7vector3(6, points, colors, places, normals);
}

static inline float Clamp(float value, float low, float high) {
    if (value <= low) return low;
    if (value >= high) return high;
    return value;
}

// DrawShadowAsMesh
void DrawShadowAsMesh__FRC6CActorP9CGeometryRC7vector3PC10CCollisionff(const CActor& actor, CGeometry* mesh, const vector3& position, const CCollision* collision, float width, float length) {
    matrix4 matrix;
    matrix.Identity();
    ScaleColumns(matrix, vector3(width, 1.0f, length));
    if (collision) {
        const vector3& normal = collision->m_contact.m_normal;
        float flat = x_sqrt__Ff(normal.x * normal.x + normal.z * normal.z);
        float pitch = -x_atan2__Fff(normal.y, flat);
        float yaw = x_atan2__Fff(normal.x, normal.z);
        matrix4 rotation;
        SetAngles(rotation, radian3(Clamp(pitch + 1.5707964f, -0.7853982f, 0.7853982f), yaw, 0.0f));
        PreMultiply(matrix, rotation);
    }
    matrix.SetTranslation(position);
    mesh->Render(&matrix, actor.unknown464);
}

// CActor::RenderShadow
void CActor::RenderShadow(float distance) {
    CGame* game = _g_Game;
    CActorShadow* shadow = ShadowOf(*this);
    CCollision collision;
    if (FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(
            m_level, collision, this, 258, m_position, vector3(0.0f, -shadow->m_height, 0.0f), 0.0f)) {
        vector3 point = collision.SourcePosition();
        point.y += 0.02f;
        float scale = x_std::max(collision.m_contact.m_fraction * (shadow->m_strength - 1.0f) + 1.0f, 0.0f);
        float length = shadow->m_width * scale * m_scale.x;
        float width = shadow->m_length * scale * m_scale.z;
        CGeometry* mesh = game->ShadowMesh(0);
        if (mesh) {
            float alpha = game->m_alpha;
            int faded = 0;
            const CGameSettings* settings = game->m_settings;
            if (distance > settings->unknown52.low && settings->unknown52.low < settings->unknown52.high) {
                faded = 1;
                game->SetAlpha(1.0f - (distance - settings->unknown52.low) / (settings->unknown52.high - settings->unknown52.low));
            }
            DrawShadowAsMesh__FRC6CActorP9CGeometryRC7vector3PC10CCollisionff(*this, mesh, point, &collision, length, width);
            if (faded) game->SetAlpha(alpha);
        } else {
            int material = game->ShadowMaterial(0);
            if (material >= 0) DrawShadowAsMaterial__FiRC7vector3ff(material, point, length, width);
            else game->LogWarning("WARNING: Actor '%s' was told to render with a shadow.  There aren't any shadow meshes or shadow materials\n", m_name.c_str());
        }
    }
}

// CActor::RenderMatrix
const matrix4& CActor::RenderMatrix(matrix4& out) const {
    const matrix4* result;
    if (m_height == 0.0f) result = &m_objectToWorld;
    else {
        out = m_objectToWorld;
        vector3 offset(0.0f, m_height, 0.0f);
        offset = out.RotateVector(offset);
        out.AddTranslate(offset);
        result = &out;
    }
    return *result;
}

// CActor::RenderChildren
void CActor::RenderChildren() {
    if (m_isActive && IsShown(*this)) {
        for (CActorSiblings::iterator it = m_children.begin(); it != m_children.end(); it.m_actor = static_cast<CActorSiblingLinks*>(it.m_actor)->m_next)
            if (IsShown(*it.m_actor)) it.m_actor->Render();
    }
}

// Parts of the level file that say what an actor is. A part is made only if the file gives it a value that is not the usual one.
extern "C" {
extern const float lbl_80267CC8;       // the factor for "TurnOn"
extern CAngularPhysics* s_pReserveAngularPhysics;      // parts in reserve
extern CActorDrawInfo* s_pReserveDrawInfo;
// Parts with the usual values, each with a flag that tells whether it was made
extern CActorMotion NoMotion_12675 __asm__("NoMotion_12675");
extern int init_12676;
extern CAutoSpin NoAutoSpin_12689 __asm__("NoAutoSpin_12689");
extern int init_12691;
extern CBasicPhysics Default_12723 __asm__("Default_12723");
extern int init_12724;
extern CFloatingPhysics Default_12765 __asm__("Default_12765");
extern int init_12766;
extern CAngularPhysics NoAngularPhysics_12779 __asm__("NoAngularPhysics_12779");
extern int init_12780;
void __ct__12CActorMotionFv(CActorMotion*);
void __ct__9CAutoSpinFv(CAutoSpin*);
void __ct__13CBasicPhysicsFv(CBasicPhysics*);
void __ct__16CFloatingPhysicsFv(CFloatingPhysics*);
void __ct__15CAngularPhysicsFv(CAngularPhysics*);
int atexit(void (*)());  // atexit
void __tcf_0_Actor_cpp();           // destroys NoAutoSpin_12689
}
static inline void Show(CActor& actor, bool on) {
    if (on) actor.AddPublicSetting(CActor::PublicSettingType(64));
    else actor.RemovePublicSetting(CActor::PublicSettingType(64));
    if (!HasPrivate(actor, 0x1000)) actor.SuppressParticles(!on);
}
static inline void SetActive(CActor& actor, int active) {
    int before = actor.m_isActive;
    actor.m_isActive = active;
    if (active != before) actor.SuppressParticles(!active);
    if (Has(actor.m_timers)) {
        if (actor.m_timers.IsNull()) actor.AddTimers();
        actor.m_timers->m_hide = 0.0f;
    }
    actor.SetUpdateGridPlacement();
    actor.SetRenderGridPlacement();
}

extern "C" {
// The properties that need no code of their own: name, kind, offset, factor
extern const CProperty MemberProperties__6CActor[] = {
    {"QRot", 20, 244, 0},  {"Scale", 18, 148, 0}, {"Id", 1, 468, 0},     {"a_fl", 4, 56, 0},   {"TurnOn", 12, 68, &lbl_80267CC8}, {"Name", 15, 116, 0},
    {"RelRot", 9, 114, 0}, {"a_ndd", 13, 96, 0},  {"a_mdd", 13, 100, 0}, {"au_d", 13, 92, 0}, {0, 0, 0, 0},
};
}

// 0x800C9194 (6636 bytes): CActor::ParseProperty
int CActor::ParseProperty(CTextFileParser& file) {
    int handled = 0;
    int value = 0;
    int flag = 0;
    float number = 0.0f;
    if (file.GetProperty(this, MemberProperties__6CActor)) {
        handled = 1;
        if (file == "a_ndd") {
            if (m_normalDrawDistance == 0.0f) m_normalDrawDistance = _g_Game->m_settings->unknown36;
            if (m_normalDrawDistance < 0.0f) m_normalDrawDistance = 1e28f;
        } else if (file == "a_mdd") {
            if (m_maximumDrawDistance == 0.0f) m_maximumDrawDistance = _g_Game->m_settings->unknown40;
            if (m_maximumDrawDistance < 0.0f) m_maximumDrawDistance = 1e28f;
        }
        if (m_normalDrawDistance > 0.0f) m_maximumDrawDistance = x_std::max(m_maximumDrawDistance, m_normalDrawDistance);
        if (file == "au_d") {
            if (m_updateDistance == 0.0f) m_updateDistance = _g_Game->m_settings->unknown32;
            else if (m_updateDistance < 0.0f) m_updateDistance = 1e28f;
        }
    } else if (file == "Rot") {
        handled = 1;
        vector3 degrees;
        file.Get("Rot", &degrees);
        ::SetRotation(*this, radian3(degrees.x * 0.017453292f, degrees.y * 0.017453292f, degrees.z * 0.017453292f));
    } else if (file == "Pos") {
        handled = file.Get("Pos", &m_position);
    } else if (file.Get("a_gn", &value)) {
        handled = 1;
        m_gridNumber = value;
    } else if (file.GetBoolean("Invisible", &flag)) {
        handled = 1;
        Show(*this, !flag);
    } else if (m_updateInfo.ParseProperty(file)) {
        handled = 1;
    } else if (file.Get("Type", &value)) {
        handled = 1;
        m_kinds = value;
    } else if (file.Get("Collides", &value)) {
        handled = 1;
        m_collidesWith = value;
    } else if (file.Get("Touches", &value)) {
        handled = 1;
        m_onlyTouches = value;
    } else if (file.Get("Ignores", &value)) {
        handled = 1;
        m_ignores = value;
    } else if (file.Get("Counters", &value)) {
        handled = 1;
        AddCounters(value);
    } else if (file.Get("SpinX", &number)) {
        handled = 1;
        if (number != 0.0f) EditSpinPeriods(*EditSpecialties(*this))->x = number;
    } else if (file.Get("SpinY", &number)) {
        handled = 1;
        if (number != 0.0f) EditSpinPeriods(*EditSpecialties(*this))->y = number;
    } else if (file.Get("SpinZ", &number)) {
        handled = 1;
        if (number != 0.0f) EditSpinPeriods(*EditSpecialties(*this))->z = number;
    } else if (file.Get("a_mt", &value)) {
        handled = 1;
        if (value) EditSpecialties(*this)->unknown20 = value;
    } else if (file.Get("PathId", &value)) {
        handled = 1;
        if (value) EditSpecialties(*this)->m_pathId = value;
    } else if (file.GetBoolean("IsWorld", &flag)) {
        handled = 1;
        if (flag) {
            m_kinds = 2;
            m_collidesWith |= 1;
        }
    } else if (file.Get("a_son", &value)) {
        handled = 1;
        m_settings |= value;
    } else if (file.Get("a_soff", &value)) {
        handled = 1;
        m_settings &= ~value;
        if (value & 128) m_privateSettings |= 32;
        if (value & 32) m_privateSettings |= 64;
    } else if (file == "a_hif") {
        handled = 1;
        if (*file.Value()) reinterpret_cast<CHistoryItem*>(EditSpecialties(*this)->m_defaultHistory)->ParseProperty(file, "a_hif", "a_hii");
    } else if (file.Get("a_hii", &value)) {
        handled = 1;
        if (value) reinterpret_cast<CHistoryItem*>(EditSpecialties(*this)->m_defaultHistory)->ParseProperty(file, "a_hif", "a_hii");
    } else {
        if (!handled) {
            if (CheckedPlatform(*this)) handled = NestedPlatform(*this)->ParseProperty(file);
            else if (CPlatformBehaviour::IsProperty(file)) {
                CPlatformBehaviour platform;
                if (platform.ParseProperty(file) && platform.DoesSomething()) {
                    CActorSpecialties* parts = EditSpecialties(*this);
                    if (!parts->m_platform) parts->AddPlatform(platform);
                }
                handled = 1;
            }
        }
        if (!handled) {
            if (Has(m_motion)) handled = m_motion->ParseProperty(file);
            else if (CActorMotion::IsProperty(file)) {
                if (!init_12676) {
                    __ct__12CActorMotionFv(&NoMotion_12675);
                    init_12676 = 1;
                }
                CActorMotion motion;
                if (motion.ParseProperty(file) && x_memcmp(&motion, &NoMotion_12675, sizeof(motion)))
                    m_motion.Set(new CActorMotion(motion));
                handled = 1;
            }
        }
        if (!handled) {
            if (AutoSpin(*this)) handled = AutoSpin(*this)->ParseProperty(file);
            else if (CAutoSpin::IsProperty(file)) {
                if (!init_12691) {
                    __ct__9CAutoSpinFv(&NoAutoSpin_12689);
                    init_12691 = 1;
                    atexit(__tcf_0_Actor_cpp);
                }
                CAutoSpin spin;
                if (spin.ParseProperty(file) && x_memcmp(&spin, &NoAutoSpin_12689, sizeof(spin)))
                    Replace(EditSpecialties(*this)->m_autoSpin, new CAutoSpin(spin));
                handled = 1;
            }
        }
        if (!handled) {
            if (Has(m_drawInfo)) handled = m_drawInfo->ParseProperty(file);
            else if (CActorDrawInfo::IsProperty(file)) {
                m_drawInfo.Set(s_pReserveDrawInfo);
                s_pReserveDrawInfo = 0;
                if (!m_drawInfo.Get()) m_drawInfo.Set(new CActorDrawInfo);
                else *m_drawInfo = CActorDrawInfo();
                handled = m_drawInfo->ParseProperty(file);
            }
        }
        if (!handled) {
            if (CheckedShadow(*this)) handled = NestedShadow(*this)->ParseProperty(file);
            else if (CActorShadow::IsProperty(file)) {
                CActorShadow shadow;
                if (shadow.ParseProperty(file) && !shadow.IsEmpty()) Replace(EditSpecialties(*this)->m_shadow, new CActorShadow(shadow));
                handled = 1;
            }
        }
        if (!handled) {
            if (m_physics) handled = m_physics->ParseProperty(file);
            else if (CBasicPhysics::IsProperty(file)) {
                if (!init_12724) {
                    __ct__13CBasicPhysicsFv(&Default_12723);
                    init_12724 = 1;
                }
                CBasicPhysics physics;
                if (physics.ParseProperty(file) && x_memcmp(&physics, &Default_12723, sizeof(physics)))
                    m_physics = new CBasicPhysics(physics);
                handled = 1;
            }
        }
        if (!handled) {
            if (Has(m_health)) handled = m_health->ParseProperty(file);
            else if (CActorHealth::IsProperty(file)) {
                CActorHealth health;
                if (health.ParseProperty(file) && health.m_health != 0.0f) m_health.Set(new CActorHealth(health));
                handled = 1;
            }
        }
        if (!handled) {
            if (Has(m_timers)) handled = m_timers->ParseProperty(file);
            else if (CActorTimers::IsProperty(file)) {
                CActorTimers timers;
                if (timers.ParseProperty(file) && !timers.IsEmpty()) {
                    AddTimers();
                    m_timers->ParseProperty(file);
                }
                handled = 1;
            }
            if (handled && file == "Hide") {
                if (!m_timers || m_timers->m_hide == 0.0f) ::SetActive(*this, 1);
                else SetHideTime(m_timers->m_hide);
            }
        }
        if (!handled) {
            if (Has(m_floatingPhysics)) handled = m_floatingPhysics->ParseProperty(file);
            else if (CFloatingPhysics::IsProperty(file)) {
                if (!init_12766) {
                    __ct__16CFloatingPhysicsFv(&Default_12765);
                    init_12766 = 1;
                }
                CFloatingPhysics body;
                if (body.ParseProperty(file) && x_memcmp(&body, &Default_12765, sizeof(body)))
                    m_floatingPhysics.Set(new CFloatingPhysics(body));
                handled = 1;
            }
        }
        if (!handled) {
            if (Has(m_angularPhysics)) handled = m_angularPhysics->ParseProperty(file);
            else if (CAngularPhysics::IsProperty(file)) {
                if (!init_12780) {
                    __ct__15CAngularPhysicsFv(&NoAngularPhysics_12779);
                    init_12780 = 1;
                }
                CAngularPhysics spin;
                if (spin.ParseProperty(file) && !spin.IsEmpty()) {
                    m_angularPhysics.Set(s_pReserveAngularPhysics);
                    s_pReserveAngularPhysics = 0;
                    if (!m_angularPhysics.Get()) m_angularPhysics.Set(new CAngularPhysics(spin));
                    else *m_angularPhysics = spin;
                }
                handled = 1;
            }
        }
        if (!handled) {
            if (CheckedPathFollower(*this)) handled = FindPathFollower(*this)->ParseProperty(file);
            else if (CPrecisePathFollower::IsProperty(file)) {
                CPrecisePathFollower follower;
                if (follower.CPrecisePathFollower::ParseProperty(file) && !follower.IsEmpty())
                    Replace(EditSpecialties(*this)->m_pathFollower, static_cast<CPathFollower*>(new CPrecisePathFollower(follower)));
                handled = 1;
            }
        }
        if (!handled) {
            if (CheckedBouncer(*this)) handled = NestedBouncer(*this)->ParseProperty(file);
            else if (CBounceBehaviour::IsProperty(file)) {
                CBounceBehaviour bounce;
                if (bounce.ParseProperty(file)) {
                    CActorSpecialties* parts = EditSpecialties(*this);
                    if (!parts->m_bouncer) parts->AddBounce(bounce);
                }
                handled = 1;
            }
        }
        if (!handled) {
            if (CheckedDamager(*this)) handled = FindDamager(*this)->ParseProperty(file);
            else if (CDamageBehaviour::IsProperty(file)) {
                CDamageBehaviour damage;
                if (damage.ParseProperty(file)) {
                    CActorSpecialties* parts = EditSpecialties(*this);
                    if (!parts->m_damager) parts->AddDamage(damage);
                }
                handled = 1;
            }
        }
        if (!handled) {
            if (CheckedKeySequence(*this)) handled = NestedKeySequence(*this)->ParseProperty(file);
            else if (CActorKeySequence::IsProperty(file)) {
                CActorKeySequence keys;
                if (keys.ParseProperty(file) && !keys.IsEmpty()) Replace(EditSpecialties(*this)->m_keySequence, new CActorKeySequence(keys));
                handled = 1;
            }
        }
        if (!handled) {
            if (CheckedInterest(*this)) handled = NestedInterest(*this)->ParseProperty(file);
            else if (CInterest::IsProperty(file)) {
                CInterest interest;
                if (interest.ParseProperty(file) && !interest.IsEmpty()) Replace(EditSpecialties(*this)->m_interest, new CInterest(interest));
                handled = 1;
            }
        }
    }
    if (handled) m_oldParts |= 15;
    return handled;
}
