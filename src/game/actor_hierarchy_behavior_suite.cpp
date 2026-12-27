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
float BounceBack__13CBasicPhysicsFPC13CBasicPhysicsRC7vector3ff(CActorPhysics*, const CActorPhysics*, const vector3& normal, float friction, float bounce);
int DoesDamageTo__16CDamageBehaviourCFRC6CActor(const CDamageBehaviour*, const CActor&);
void ApplyEntryDamage__16CDamageBehaviourFR6CActorR6CActor(CDamageBehaviour*, CActor&, CActor&);
void link__t8safe_ptr1Z6CActorP6CActor(void*, CActor*);
void SetCollides__6CActorFi(CActor*, int);
vector3 XAxisInWorld__6CActorCFv(const CActor*);
vector3 YAxisInWorld__6CActorCFv(const CActor*);
vector3 ZAxisInWorld__6CActorCFv(const CActor*);
vector3 LocalPosition__6CActorCFRC7vector3(const CActor*, const vector3&);
vector3 WorldPosition__6CActorCFRC7vector3(const CActor*, const vector3&);
void HandleScaleCollisions__6CActorFRC7vector3iPC6CActor(CActor*, const vector3&, int, const CActor*);
int FindClosestSolidCollisionOnScale__6CLevelCFR10CCollisionPC6CActorRC7vector3(const CLevel*, CCollision&, const CActor*, const vector3&);
int FindClosestSolidCollision__6CLevelCFR10CCollisionRC6CActorRC7vector3(const CLevel*, CCollision&, const CActor&, const vector3&);
int FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(
    const CLevel*, CCollision&, const CActor*, int, const vector3&, const vector3&, float);
void HandleMoveCollision__6CLevelFR6CActorR6CActorR10CCollisionR18CCollisionResponse(CLevel*, CActor&, CActor&, CCollision&, CCollisionResponse&);
int ContainsPoint__7CRegionCFRC7vector3(const CActor*, const vector3&);
vector3 SourcePosition__10CCollisionCFv(const CCollision*);
void GetBouncedMovement__10CCollisionCFR7vector3(const CCollision*, vector3&);
void SetActors__18CCollisionSubspaceFRC6CLeveli(CCollisionSubspace*, const CLevel&, int);
CActor* __opP6CActor__Ct8safe_ptr1Z6CActor(const void*);
void Enclose__Q212Intersection4CBoxFRC6sphereRC7vector3(CBox*, const vector3& sphere, const vector3& move);
void ListCollidingActors__6CLevelCFR22CQuickVector_P6CActor_RCQ212Intersection4CBoxi(const CLevel*, CActorArray&, const CBox&, int mask);
int FindClosestSolidCollision__6CLevelCFR10CCollisionRC6CActorRC7vector3RC22CQuickVector_P6CActor_(const CLevel*, CCollision&, const CActor&, const vector3& move, const CActorArray&);  // first collision on the way
void HandleGhostCollisions__6CLevelFR6CActorRC7vector3RC22CQuickVector_P6CActor_PC6CActor(CLevel*, CActor*, const vector3& move, const CActorArray&, CActor* hit);
vector3 LeftOverMovement__10CCollisionCFv(const CCollision*);
vector3 UnitTangent__10CCollisionCFv(const CCollision*);
void CheckForSpecialRegionConsiderations__6CActorFRC7vector3PCPC6CActorPCPC6CActor(CActor*, const vector3&, CActor* const*, CActor* const*);
int RecursionCount_9430 = 0;  // depth of CActor::Move
int RecursionCount_9988 = 0;  // depth of CActor::Turn
int FindClosestSolidCollisionOnTurn__6CLevelCFR10CCollisionR7vector3PC6CActorRC10quaternionRC22CQuickVector_P6CActor_(const CLevel*, CCollision&, vector3& move, const CActor*, const quaternion&, const CActorArray&);  // FindClosestSolidCollisionOnTurn
vector3 LocalDirection__6CActorCFRC7vector3(const CActor*, const vector3&);
vector3 WorldDirection__6CActorCFRC7vector3(const CActor*, const vector3&);
vector3 UnscaledLocalPosition__6CActorCFRC7vector3(const CActor*, const vector3&);
vector3 UnscaledWorldPosition__6CActorCFRC7vector3(const CActor*, const vector3&);
void GetLeftOverMovement__10CCollisionCFR7vector3(const CCollision*, vector3&);
const vector3& YAxis__6CLevelFv();
float x_acos__Ff(float);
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
void FindRegions__6CLevelCFR20CActorList_7CRegion_RC7vector3PC18CCollisionSubspacePC6CActor(CLevel*, RegionList&, const vector3&, CCollisionSubspace&, CActor*);
void SetGlobalRenderFlags__5CGameFUi(CGame*, int);  // CGame::SetGlobalRenderFlags
int IsFacing2D__6CActorCFRC7vector3(const CActor*, const vector3&);
void DRAW_Triangles__FiPC7vector3PC5colorPC7vector2PC7vector3(int count, const vector3*, const CVertexColor* colors, const vector2*, const vector3*);
void LogWarning__5CGameFPCce(void*, const char*, ...);
extern CGame* _g_Game;
extern CMaterialManager* _g_pMaterialManager;

int Move__6CActorFRC7vector3R10CCollisionR18CCollisionResponseP18CCollisionSubspace(
    CActor*, const vector3&, CCollision&, CCollisionResponse&, CCollisionSubspace*);
void MoveWithStepping__6CActorFR18CCollisionSubspace(CActor*, CCollisionSubspace&);
void MoveWithoutStepping__6CActorFR18CCollisionSubspace(CActor*, CCollisionSubspace&);
void GetShoved__6CActorFRC7vector3P6CActorPC7vector3(CActor*, const vector3&, CActor*, const vector3*);
void DrawShadowAsMaterial__FiRC7vector3ff(int, const vector3&, float, float);
void DrawShadowAsMesh__FRC6CActorP9CGeometryRC7vector3PC10CCollisionff(const CActor&, CShadowMesh*, const vector3&, const CCollision*, float, float);
void RenderShadow__6CActorFf(CActor*, float);
void RenderChildren__6CActorFv(CActor*);
}
struct RenderStatistics { char field0[24]; int checks; };
extern "C" RenderStatistics ActorRenders__18DebugEventCounters;
struct RenderCounter { void Add(int) __asm__("sym_addCount"); int field0[5]; };
extern "C" RenderCounter SimpleShadowsRenderedCounter__13GameProfiling, SimpleShadowsCulledCounter__13GameProfiling;
struct RenderOptions { int field0[9]; int shadows; };
extern "C" RenderOptions Rendering__13DebugSettings;

extern "C" {
static inline vector3 RealInertia(const vector3* inertia) {
    vector3 result;
    result.x = inertia && inertia->x > 0.0f ? inertia->x : Infinity();
    result.y = inertia && inertia->y > 0.0f ? inertia->y : Infinity();
    result.z = inertia && inertia->z > 0.0f ? inertia->z : Infinity();
    return result;
}
struct SpinResult { int field0, field4, field8; };

// CActor::ResolveCollisionFromSpinningObject: `other` touches `self`, which turns.
SpinResult ResolveCollisionFromSpinningObject__6CActorFR6CActorR6CActorRC7vector3RC7vector3i(CActor& self, CActor& other, const vector3& point, const vector3& normal, int) {
    const float one = 1.0f;
    SpinResult result;
    result.field0 = result.field4 = 0;
    vector3 axisX = XAxisInWorld__6CActorCFv(&self);
    vector3 axisY = YAxisInWorld__6CActorCFv(&self);
    vector3 axisZ = ZAxisInWorld__6CActorCFv(&self);
    vector3 offset = point - self.Position();
    vector3 local(offset.Dot(axisX), offset.Dot(axisY), offset.Dot(axisZ));
    vector3 radii(x_sqrt__Ff(local.y * local.y + local.z * local.z),
                  x_sqrt__Ff(local.x * local.x + local.z * local.z),
                  x_sqrt__Ff(local.x * local.x + local.y * local.y));
    float mass = other.Mass() == 0.0f ? Infinity() : other.Mass();
    vector3 inertia = RealInertia(self.spin.object->Inertia());
    float speed = other.Velocity().Dot(normal);
    vector3 spin = self.spin.object->velocity;
    // Direction in which the point moves when it turns around each axis.
    vector3 turnX = radii.x <= 0.0f ? m_ZeroVector__6CActor : Cross(axisX, offset - axisX * offset.Dot(axisX)) * (one / radii.x);
    vector3 turnY = radii.y <= 0.0f ? m_ZeroVector__6CActor : Cross(axisY, offset - axisY * offset.Dot(axisY)) * (one / radii.y);
    vector3 turnZ = radii.z <= 0.0f ? m_ZeroVector__6CActor : Cross(axisZ, offset - axisZ * offset.Dot(axisZ)) * (one / radii.z);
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
        if (mass != Infinity() && other.physics)
            other.physics->velocity += normal * (newSpeed * other.physics->elasticity - speed);
        if (!self.HasSettings(4)) {
            if (inertia.x != Infinity()) self.spin.object->velocity.x = newSpin.x;
            if (inertia.y != Infinity()) self.spin.object->velocity.y = newSpin.y;
            if (inertia.z != Infinity()) self.spin.object->velocity.z = newSpin.z;
        }
    }
    result.field8 = 0;
    return result;
}

// CActor::BounceBack
// Returns what the physics returns, or -1 when this actor cannot be pushed (the callers in fn_80175a7c use the value).
// `factor` holds the friction of the material first and that of this actor later: retail keeps the two in one register (f0),
// apart from `friction` (f1). Same lever as Nudge__6CActorFR6CActorRC10CCollisioni.
float BounceBack__6CActorFR6CActorRC10CCollision(CActor* self, CActor& other, const CCollision& collision) {
    float result = -1.0f;
    if (self->physics && self->physics->inverseMass != 0.0f) {
        float friction;
        float factor;
        if (collision.m_material && (factor = collision.m_material->friction) >= 0.0f) friction = factor;
        else friction = other.Friction();
        factor = self->physics->friction;
        friction *= factor;
        float bounce = other.Elasticity() * self->physics->elasticity;
        result = BounceBack__13CBasicPhysicsFPC13CBasicPhysicsRC7vector3ff(self->physics, other.physics, collision.m_contact.m_normal, friction, bounce);
    }
    return result;
}

// CActor::HandleEntryByActor
void HandleEntryByActor__6CActorFR6CActor(CActor* self, CActor& actor) {
    if (self->active) {
        self->HandleEvent(11, &actor, 0);
        if (self->active && actor.HasOptions(8)) self->HandleEvent(12, &actor, 0);
    }
    if (self->DamageBehaviour() && self->HasFlags(2) && DoesDamageTo__16CDamageBehaviourCFRC6CActor(self->DamageBehaviour(), actor))
        ApplyEntryDamage__16CDamageBehaviourFR6CActorR6CActor(self->Damage(), *self, actor);
}

// CActor::UseStep
void UseStep__6CActorFi(CActor* self, int use) {
    if (use && !self->HasStep()) self->Specialties()->step.Set(new CStepInfo);
    if (self->HasStep()) self->StepPart()->used = use;
}

void UseGroundInfo__6CActorFi(CActor* self, int use) {
    if (use) {
        if (!self->HasGround()) self->Specialties()->ground.Set(new CGroundInfo);
        self->Ground()->used = 1;
    } else if (self->HasGround()) self->GroundPart()->used = 0;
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
int HandleFailedStep__6CActorFiRC10CCollisionR7vector3(CActor*, int tries, const CCollision& collision, vector3& move) {
    int again = 0;
    if (tries <= 2) {
        vector3 normal = collision.m_contact.m_normal;
        if (NormalizeHorizontal(normal)) {
            if (collision.m_contact.m_normal.Dot(move) <= 0.0f) {
                move.y = 0.0f;
                float along = move.Dot(normal);
                move += normal * (along * -0.01f - along);
                again = 1;
            } else move.Clear();
        } else move.Clear();
    } else move.Clear();
    return again;
}


// Collects the solid actors within `reach` of an actor.
static inline void CollectActors(const CActor* self, CCollisionSubspace& space, float reach) {
    space.Set(self->Position(), reach);
    const CLevel& level = *self->level;
    int mask = self->collideMask1 | self->collideMask2;
    if (self->flags & 32) mask |= 128;
    SetActors__18CCollisionSubspaceFRC6CLeveli(&space, level, mask);
}

void MoveWithStepping__6CActorFR18CCollisionSubspace(CActor* self, CCollisionSubspace& space) {
    const CStepInfo* info = self->ActiveStep();
    if (!info) {
        MoveWithoutStepping__6CActorFR18CCollisionSubspace(self, space);
        return;
    }
    vector3 up(0.0f, 0.0f, 0.0f);
    vector3 down(0.0f, 0.0f, 0.0f);
    float distance = self->delta.Length();
    up.y = info->height;
    down.y = -info->drop;
    float reach = distance;
    reach += max__H1Zf_5x_stdRCX01T1_RCX01(up.LengthSquared(), down.LengthSquared());
    if (self->motion.object) {
        reach += self->motion.object->wallHeight;
        if (self->HasBody() && self->body.object->buoyancy != 1.0f) reach += 0.3f;
    }
    if (space.Actors().empty()) CollectActors(self, space, self->radius + reach + 0.2f);
    vector3 start = self->Position();
    vector3 raised = start;
    CCollision collision;
    vector3 move = self->delta;
    self->delta.Clear();
    int climbs = 1;
    int walks = 1;
    int steps = 1;
    if (FindClosestSolidCollision__6CLevelCFR10CCollisionRC6CActorRC7vector3RC22CQuickVector_P6CActor_(self->level, collision, *self, move, space.Actors())) {
        if (!collision.m_target->HasFlags(256) || collision.m_contact.m_fraction >= 0.95f) {
            CCollisionResponse response;
            HandleMoveCollision__6CLevelFR6CActorR6CActorR10CCollisionR18CCollisionResponse(
                self->level, *self, *collision.m_target, collision, response);
            if (collision.m_contact.m_fraction >= 0.001f) HandleGhostCollisions__6CLevelFR6CActorRC7vector3RC22CQuickVector_P6CActor_PC6CActor(self->level, self, move * collision.m_contact.m_fraction, space.Actors(), collision.m_target);
            self->SetPosition(SourcePosition__10CCollisionCFv(&collision));
            int again = self->HandleFailedStep(1, collision, move);
            if (move == m_ZeroVector__6CActor) {
                climbs = 0;
                walks = 0;
            } else if (again) {
                climbs = 1;
                walks = 1;
            } else {
                steps = 0;
                walks = 0;
                self->delta = move;
                MoveWithoutStepping__6CActorFR18CCollisionSubspace(self, space);
            }
        }
    } else {
        HandleGhostCollisions__6CLevelFR6CActorRC7vector3RC22CQuickVector_P6CActor_PC6CActor(self->level, self, move, space.Actors(), 0);
        climbs = 0;
        walks = 0;
        self->SetPosition(self->Position() + move);
    }
    if (climbs) {
        up.y += move.y;
        move.y = 0.0f;
        float part = 0.98f;
        if (FindClosestSolidCollision__6CLevelCFR10CCollisionRC6CActorRC7vector3RC22CQuickVector_P6CActor_(self->level, collision, *self, up, space.Actors())) part *= collision.m_contact.m_fraction;
        up *= part;
        raised += up;
        self->SetPosition(raised);
    } else up.Clear();
    int again = 0;
    int tries = 0;
    do {
        if (walks) {
            vector3 ahead = move;
            float length = max__H1Zf_5x_stdRCX01T1_RCX01(info->Stride(), distance);
            if (ahead.SetLength(length) && !(Abs(ahead.x) <= 0.0001f && Abs(ahead.z) <= 0.0001f)) {
                if (FindClosestSolidCollision__6CLevelCFR10CCollisionRC6CActorRC7vector3RC22CQuickVector_P6CActor_(self->level, collision, *self, ahead, space.Actors())) {
                    self->SetPosition(start);
                    ++tries;
                    if (collision.m_contact.m_fraction * length <= distance) {
                        CCollisionResponse response;
                        HandleMoveCollision__6CLevelFR6CActorR6CActorR10CCollisionR18CCollisionResponse(
                            self->level, *self, *collision.m_target, collision, response);
                    }
                    again = self->HandleFailedStep(tries, collision, move);
                    if (move == m_ZeroVector__6CActor) again = 0;
                    else if (!again) {
                        steps = 0;
                        self->delta = move;
                        MoveWithoutStepping__6CActorFR18CCollisionSubspace(self, space);
                    }
                } else {
                    self->SetPosition(self->Position() + move);
                    HandleGhostCollisions__6CLevelFR6CActorRC7vector3RC22CQuickVector_P6CActor_PC6CActor(self->level, self, move, space.Actors(), 0);
                }
            }
        }
        if (steps && !again) {
            down -= up;
            if (FindClosestSolidCollision__6CLevelCFR10CCollisionRC6CActorRC7vector3RC22CQuickVector_P6CActor_(self->level, collision, *self, down, space.Actors())) {
                if (collision.m_target->HasFlags(256)) {
                    CCollisionResponse response;
                    HandleMoveCollision__6CLevelFR6CActorR6CActorR10CCollisionR18CCollisionResponse(
                        self->level, *self, *collision.m_target, collision, response);
                    if (collision.m_contact.m_fraction >= 0.001f) HandleGhostCollisions__6CLevelFR6CActorRC7vector3RC22CQuickVector_P6CActor_PC6CActor(self->level, self, down * collision.m_contact.m_fraction, space.Actors(), collision.m_target);
                    self->SetPosition(SourcePosition__10CCollisionCFv(&collision));
                } else {
                    CCollisionResponse response;
                    ++tries;
                    HandleMoveCollision__6CLevelFR6CActorR6CActorR10CCollisionR18CCollisionResponse(
                        self->level, *self, *collision.m_target, collision, response);
                    if (collision.m_contact.m_fraction >= 0.001f) HandleGhostCollisions__6CLevelFR6CActorRC7vector3RC22CQuickVector_P6CActor_PC6CActor(self->level, self, move * collision.m_contact.m_fraction, space.Actors(), collision.m_target);
                    self->SetPosition(start);
                    again = self->HandleFailedStep(tries, collision, move);
                    if (move == m_ZeroVector__6CActor) again = 0;
                    else if (!again) {
                        steps = 0;
                        self->delta = move;
                        MoveWithoutStepping__6CActorFR18CCollisionSubspace(self, space);
                    }
                }
            } else {
                down = up;
                down.Negate();
                HandleGhostCollisions__6CLevelFR6CActorRC7vector3RC22CQuickVector_P6CActor_PC6CActor(self->level, self, down, space.Actors(), 0);
                if (!self->field112) self->SetPosition(self->Position() + down);
            }
        }
        if (again) self->SetPosition(raised);
    } while (again);
}

static inline void Bounce(vector3& move, const vector3& normal, float elasticity) {
    float along = move.Dot(normal);
    move += normal * (along * elasticity - along);
}

void MoveWithoutStepping__6CActorFR18CCollisionSubspace(CActor* self, CCollisionSubspace& space) {
    // INFERRED: a value that nothing reads. Retail copies `space` before `self` and takes the addresses of the movement and the place before the
    // first test: a trace of a test of something in `space` whose result left no instructions. What was tested, and why, is a guess; a port can drop it.
    CActor** first = space.actors.first;
    if (first) first = 0;
    if (space.Actors().empty()) CollectActors(self, space, self->radius + self->Delta().Length() + 0.2f);
    CCollisionResponse response;
    vector3 move = self->delta;
    self->delta.Clear();
    vector3 target = self->Position() + move;
    vector3 lastNormal;
    int hits = 0;
    float lastFraction = 1.0f;
    CActor* items[100];
    CActorBuffer passed(items, 100);
    CCollision collision;
    while (response.active) {
        int moved = Move__6CActorFRC7vector3R10CCollisionR18CCollisionResponseP18CCollisionSubspace(self, move, collision, response, &space);
        if (moved) response.SetActive(0);
        else if (self->field112) response.SetActive(0);
        else if (self->IsHeld()) response.SetActive(0);
        else {
            ++hits;
            if (self->IsImmovable()) {
                CActor* other = collision.m_target;
                if (space.Actors().remove(other) > 0) {
                    passed.push_back(other);
                    response.SetActive(1);
                } else response.SetActive(0);
                if (other->HasFiniteMass()) {
                    vector3 push = move;
                    push *= 1.0f - collision.m_contact.m_fraction;
                    CCollisionResponse otherResponse;
                    CCollision otherCollision;
                    other->settings |= 0x80000;
                    if (!Move__6CActorFRC7vector3R10CCollisionR18CCollisionResponseP18CCollisionSubspace(other, push, otherCollision, otherResponse, 0))
                        GetShoved__6CActorFRC7vector3P6CActorPC7vector3(other, push * (1.1f - otherCollision.m_contact.m_fraction), self, &collision.m_contact.m_normal);
                }
            } else if (response.HasNext()) move = response.Next();
            else {
                GetBouncedMovement__10CCollisionCFR7vector3(&collision, move);
                const vector3& normal = collision.m_contact.m_normal;
                float elasticity = self->Elasticity();
                Bounce(move, normal, elasticity);
            }
            response.UseMove();
            if (collision.m_contact.m_fraction <= 0.001f && lastFraction <= 0.001f) {
                const vector3& normal = collision.m_contact.m_normal;
                // INFERRED: a value that nothing reads. Retail loads the 0.01 in a block before the sum, a trace of a test at this place that left no
                // instructions (the PS2 build calls CContact::Normal() here). The name and the test are guesses; a port can drop it.
                float nudge = 0.01f;
                if (hits) nudge = 0.0f;
                vector3 away = lastNormal + normal;
                if (away.SetLength(0.01f)) move += away;
            }
            lastNormal = collision.m_contact.m_normal;
            lastFraction = collision.m_contact.m_fraction;
        }
    }
    if (self->IsImmovable() && hits > 0) {
        if (!self->field112) self->SetPosition(target);
        for (CActor** it = passed.begin(); it != passed.end(); ++it) space.Actors().push_back(*it);
    }
}

void Move__6CActorFR18CCollisionSubspace(CActor* self, CCollisionSubspace& space) {
    if (self->Step()) MoveWithStepping__6CActorFR18CCollisionSubspace(self, space);
    else if (!self->IsCollidable()) {
        self->SetPosition(self->Position() + self->delta);
        self->delta.Clear();
    } else MoveWithoutStepping__6CActorFR18CCollisionSubspace(self, space);
}

// 0x800C4654 (2408 bytes)
int Move__6CActorFRC7vector3R10CCollisionR18CCollisionResponseP18CCollisionSubspace(
    CActor* self, const vector3& move, CCollision& collision, CCollisionResponse& response, CCollisionSubspace* space) {
    // INFERRED: a loop that never runs, as in Scale. What stood there is a guess; a port can drop it.
    for (float wait = 0.0f; wait != 0.0f; wait = 0.0f) { }
    int hit = 0;
    if (RecursionCount_9430 > 5) {
        response.active = 0;
        return 1;
    }
    vector3 step = move;
    float shortest = _g_Game->field132 * 0.06f;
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
    if (!self->IsCollidable()) {
        self->SetPosition(self->Position() + move);
        return 1;
    }
    vector3 start = self->Position();
    ++RecursionCount_9430;
    CActor* passengers[20];
    int passengerCount = 0;
    for (CActor* it = self->FirstPassenger(); it; it = it->NextPassenger()) {
        if (passengerCount < 20 && it->IsCollidable()) {
            SetCollides__6CActorFi(it, 0);
            passengers[passengerCount++] = it;
        }
    }
    CActor* linked[20];
    int linkedCount = 0;
    if (self->HasLinks() && !self->links->list.empty()) {
        CActorLink** end = self->links->list.end();
        for (CActorLink** it = self->links->list.begin(); it != end; ++it) {
            CActor* actor = __opP6CActor__Ct8safe_ptr1Z6CActor((*it)->target);
            if (actor && linkedCount < 20 && actor->IsCollidable()) {
                SetCollides__6CActorFi(actor, 0);
                linked[linkedCount++] = actor;
            }
        }
    }
    CActor* items[1000];
    CActorBuffer nearby(items, 1000);
    if (!space) {
        CBox box;
        Enclose__Q212Intersection4CBoxFRC6sphereRC7vector3(&box, self->position, step);
        const CLevel* level = self->level;
        int mask = self->collideMask1 | self->collideMask2;
        if (self->flags & 32) mask |= 128;
        ListCollidingActors__6CLevelCFR22CQuickVector_P6CActor_RCQ212Intersection4CBoxi(level, nearby, box, mask);
    }
    CActorArray* actors;
    if (space) actors = &space->Actors();
    else actors = &nearby;
    hit = FindClosestSolidCollision__6CLevelCFR10CCollisionRC6CActorRC7vector3RC22CQuickVector_P6CActor_(self->level, collision, *self, step, *actors);
    {
        vector3 before = self->Position();
        if (!hit) {
            if (self->physics) self->physics->field40 = m_ZeroVector__6CActor;
            HandleGhostCollisions__6CLevelFR6CActorRC7vector3RC22CQuickVector_P6CActor_PC6CActor(self->level, self, step, *actors, 0);
            if (!self->field112 && before == self->Position()) self->SetPosition(self->Position() + step);
            if (_IsDoingBaseUpdate) UpdateState.m_gravityStep.Clear();
        } else {
            hit = 1;
            if (_IsDoingBaseUpdate) {
                const vector3& normal = collision.m_contact.m_normal;
            float along = UpdateState.m_gravityStep.Dot(normal);
                self->EditVelocity() -= normal * (along * (1.0f - collision.m_contact.m_fraction));
            }
            step *= collision.m_contact.m_fraction;
            HandleMoveCollision__6CLevelFR6CActorR6CActorR10CCollisionR18CCollisionResponse(
                self->level, *self, *collision.m_target, collision, response);
            if (collision.m_contact.m_fraction > 0.0f) {
                if (collision.m_contact.m_fraction >= 0.001f || self->HasSettings(0x8000)) HandleGhostCollisions__6CLevelFR6CActorRC7vector3RC22CQuickVector_P6CActor_PC6CActor(self->level, self, step, *actors, collision.m_target);
                if (!self->field112 && before == self->Position()) self->SetPosition(SourcePosition__10CCollisionCFv(&collision));
            }
        }
    }
    if (self->flags & 32) CheckForSpecialRegionConsiderations__6CActorFRC7vector3PCPC6CActorPCPC6CActor(self, start, actors->first, actors->last);
    vector3 moved = self->Position() - start;
    if (passengerCount > 0) {
        int collides = self->IsCollidable();
        SetCollides__6CActorFi(self, 0);
        for (int i = 0; i < passengerCount; ++i) {
            CActor* passenger = passengers[i];
            SetCollides__6CActorFi(passenger, 1);
            if (!self->HasFlags(0x400000)) {
                CCollisionResponse passengerResponse;
                CCollision passengerCollision;
                if (!Move__6CActorFRC7vector3R10CCollisionR18CCollisionResponseP18CCollisionSubspace(
                        passenger, moved, passengerCollision, passengerResponse, 0)) {
                    float length = LeftOverMovement__10CCollisionCFv(&passengerCollision).Length();
                    vector3 slide = UnitTangent__10CCollisionCFv(&passengerCollision);
                    slide *= length;
                    passenger->delta += slide;
                }
            }
        }
        SetCollides__6CActorFi(self, collides);
    }
    for (int i = 0; i < linkedCount; ++i) SetCollides__6CActorFi(linked[i], 1);
    --RecursionCount_9430;
    return !hit;
}

// INFERRED: three constants that nothing reads (0x802677AC), between the constants of CActor::Move and of CActor::GetShoved. They are the
// constants of GetShoved once more, in the same order: the trace of a function that stood here, used the same three numbers and whose
// code the original linker removed. Which function it was is not known (the PS2 build has CContact::Fraction() at this place); a port can drop them.
extern const float lbl_802677AC[3] = { 0.0f, 1e30f, 0.01f };

// CActor::Move(const vector3&, CCollisionSubspace*, int)
static inline int MoveSimply(CActor* self, const vector3& move, CCollisionSubspace* space, int flags) {
    CCollision collision;
    CCollisionResponse response;
    response.flags = flags;
    return Move__6CActorFRC7vector3R10CCollisionR18CCollisionResponseP18CCollisionSubspace(self, move, collision, response, space);
}

void GetShoved__6CActorFRC7vector3P6CActorPC7vector3(CActor* self, const vector3& shove, CActor* by, const vector3* normal) {
    if (!self->IsHeld() && self->HasFiniteMass()) {
        self->settings |= 0x4000;
        link__t8safe_ptr1Z6CActorP6CActor(self->shovedBy, by);
        float along = shove.Dot(self->shove);
        self->shove += shove;
        if (normal) self->shove -= *normal * 0.01f;
        if (along < 0.0f && self->flags & 4096) {
            if (by) {
                if (!(by->flags & 2048)) return;
                by->HandleCrushing(self);
            }
            self->HandleCrush(by);
        } else {
            if (MoveSimply(self, self->shove, 0, 1))
                self->shove.Clear();
        }
    }
}

// 0x800C5214 (6652 bytes)
}
// INFERRED: a turn that goes on from `a` through `b`; the game calls it with a part of a turn as `amount`.
static inline quaternion Blend(const quaternion& from, const quaternion& to, float amount) {
    quaternion result;
    quaternion a = from;
    quaternion b = to;
    if (a.Dot(b) <= 0.0f) b.Negate();
    result.x = amount * (b.x - a.x) + b.x;
    result.y = amount * (b.y - a.y) + b.y;
    result.z = amount * (b.z - a.z) + b.z;
    result.w = amount * (b.w - a.w) + b.w;
    result.Normalize();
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
extern "C" {
int Turn__6CActorFPC10quaternionPC7radian3P18CCollisionSubspaceiP10CCollisionPi(
    CActor* self, const quaternion* target, const radian3* angles, CCollisionSubspace* space, int flags, CCollision* result, int* active) {
    int hit = 0;
    if (self->CanTurn()) {
        if (!self->IsCollidable()) {
            if (target) self->SetTurn(*target);
            else if (angles) self->AddTurn(*angles);
        } else {
            int byQuaternion = HasValue(target);
            if (!byQuaternion && angles->x == 0.0f && angles->y == 0.0f && angles->z == 0.0f) return 1;
            quaternion from;
            if (byQuaternion) from = self->turn.Quaternion();
            else from = quaternion(self->turn.Angles());
            quaternion inverse = from;
            inverse.w = -inverse.w;
            vector3 probe(10.0f, 0.0f, 10.0f);
            vector3 local = LocalDirection__6CActorCFRC7vector3(self, probe);
            if (active) *active = 0;
            if (RecursionCount_9988 > 5) {
                if (active) *active = 0;
                return 1;
            }
            ++RecursionCount_9988;
            self->RefreshIfDirty();
            matrix4 before = self->inverse;
            CActor* passengers[20];
            int count = 0;
            for (CActor* it = self->FirstPassenger(); it; it = it->NextPassenger()) {
                if (count < 20 && it->IsCollidable()) {
                    SetCollides__6CActorFi(it, 0);
                    passengers[count++] = it;
                }
            }
            if (self->HasSettings(4)) {
                if (byQuaternion) self->SetTurn(*target);
                else {
                    radian3 now = self->turn.Angles();
                    now.x = x_ModAngle__Ff(now.x + angles->x);
                    now.y = x_ModAngle__Ff(now.y + angles->y);
                    now.z = x_ModAngle__Ff(now.z + angles->z);
                    self->SetTurn(now);
                }
            } else {
                quaternion turn;
                if (byQuaternion) turn = inverse * *target;
                else turn.Turn(*angles);
                quaternion whole = turn;
                vector3 move;
                CActorBuffer nearby;
                CCollision collision;
                quaternion part;
                CActor* items[1000];
                nearby.Attach(items, 1000);
                CActorArray* actors = &nearby;
                if (!space) {
                    CBox box(&self->position.x);
                    const CLevel* level = self->level;
                    int mask = self->collideMask1 | self->collideMask2;
                    if (self->flags & 32) mask |= 128;
                    ListCollidingActors__6CLevelCFR22CQuickVector_P6CActor_RCQ212Intersection4CBoxi(level, *actors, box, mask);
                } else actors = &space->Actors();
                CActorBuffer removed;
                CActor* removedItems[100];
                removed.Attach(removedItems, 100);
                int tries = 0;
                int again;
                float fraction;
                do {
                    hit = FindClosestSolidCollisionOnTurn__6CLevelCFR10CCollisionR7vector3PC6CActorRC10quaternionRC22CQuickVector_P6CActor_(self->level, collision, move, self, turn, *actors);
                    again = 0;
                    if (hit) {
                        move *= collision.m_contact.m_fraction;
                        fraction = collision.m_contact.m_fraction;
                        ++tries;
                        hit = 1;
                        quaternion none;
                        none.Identity();
                        part = Blend(none, turn, fraction);
                        CCollisionResponse response;
                        response.flags = flags;
                        HandleMoveCollision__6CLevelFR6CActorR6CActorR10CCollisionR18CCollisionResponse(
                            self->level, *self, *collision.m_target, collision, response);
                        if (result) *result = collision;
                        if (active) *active = response.active;
                        if (self->IsImmovable()) {
                            CActor* other = collision.m_target;
                            if (actors->remove(other) > 0) {
                                again = 1;
                                removed.push_back(other);
                            }
                            if (other->HasFiniteMass()) {
                                CCollisionResponse response;
                                CCollision otherCollision;
                                quaternion rest = Blend(none, turn, 1.0f - collision.m_contact.m_fraction);
                                vector3 where = UnscaledLocalPosition__6CActorCFRC7vector3(self, other->Position());
                                vector3 place = UnscaledWorldPosition__6CActorCFRC7vector3(self, rest * where);
                                vector3 push = place - other->Position();
                                other->settings |= 0x80000;
                                Move__6CActorFRC7vector3R10CCollisionR18CCollisionResponseP18CCollisionSubspace(other, push, otherCollision, response, 0);
                                other->SetPosition(place);
                            }
                        } else if (flags) {
                            vector3 left;
                            GetLeftOverMovement__10CCollisionCFR7vector3(&collision, left);
                            left += collision.Normal() * 0.1f;
                            GetShoved__6CActorFRC7vector3P6CActorPC7vector3(collision.m_target, left, self, &collision.Normal());
                        }
                    } else {
                        fraction = 1.0f;
                        if (self->HasSpin()) self->spin.object->field76.Clear();
                        part = turn;
                    }
                } while (again && tries <= 3);
                if (self->IsImmovable() && tries > 0) {
                    part = whole;
                    for (CActor** it = removed.begin(); it != removed.end(); ++it) actors->push_back(*it);
                }
                if (byQuaternion) {
                    quaternion now = part * self->turn.Quaternion();
                    now.Normalize();
                    self->SetTurn(now);
                } else {
                    radian3 now = self->turn.Angles();
                    now.x = x_ModAngle__Ff(now.x + fraction * angles->x);
                    now.y = x_ModAngle__Ff(now.y + fraction * angles->y);
                    now.z = x_ModAngle__Ff(now.z + fraction * angles->z);
                    self->SetTurn(now);
                }
            }
            if (count > 0) {
                int collides = self->IsCollidable();
                SetCollides__6CActorFi(self, 0);
                vector3 now = WorldDirection__6CActorCFRC7vector3(self, local);
                now.y = 0.0f;
                float angle = AngleBetween(probe, now);
                vector3 side = Cross(probe, YAxis__6CLevelFv());
                if (side.Dot(now) > 0.0f) angle = -angle;
                for (int i = 0; i < count; ++i) {
                    CActor* passenger = passengers[i];
                    SetCollides__6CActorFi(passenger, 1);
                    if (!self->HasFlags(0x400000)) {
                        vector3 move = WorldPosition__6CActorCFRC7vector3(self, before.Transform(passenger->Position())) - passenger->Position();
                        CCollisionResponse response;
                        CCollision collision;
                        if (!Move__6CActorFRC7vector3R10CCollisionR18CCollisionResponseP18CCollisionSubspace(passenger, move, collision, response, 0)) {
                            float length = LeftOverMovement__10CCollisionCFv(&collision).Length();
                            vector3 slide = UnitTangent__10CCollisionCFv(&collision);
                            slide *= length;
                            passenger->delta += slide;
                        }
                        radian3 facing = passenger->turn.Angles();
                        facing.y = x_ModAngle__Ff(facing.y + angle);
                        passenger->SetTurn(facing);
                    }
                }
                SetCollides__6CActorFi(self, collides);
            }
            --RecursionCount_9988;
        }
    }
    return !hit;
}

int Scale__6CActorFRC7vector3iP10CCollision(CActor* self, const vector3& scale, int flags, CCollision* result) {
    // INFERRED: a loop that never runs. Retail shows two traces of code that left no instructions here: it loads the counter only after all
    // parameters are copied, and the constant 0.0 comes first among the constants of this function (0x802677E0), before the 0.01 that
    // the code reads first. A loop on a float that starts at 0 gives both (the PS2 build has the first-time setup of the counter here).
    // What stood there is a guess; a port can drop it.
    for (float wait = 0.0f; wait != 0.0f; wait = 0.0f) { }
    static int _RecursionCount = 0;
    if (_RecursionCount > 5) return 1;
    if (!self->IsCollidable()) {
        self->SetScale(scale);
        return 1;
    }
    ++_RecursionCount;
    int count = 0;
    CActor* passengers[20];
    vector3 places[20];
    for (CActor* actor = self->FirstPassenger(); actor; actor = actor->NextPassenger()) {
        if (count < 20 && actor->IsCollidable()) {
            SetCollides__6CActorFi(actor, 0);
            passengers[count] = actor;
            places[count] = LocalPosition__6CActorCFRC7vector3(self, actor->position);
            ++count;
        }
    }
    int hit;
    const vector3& size = self->Size();
    vector3 factor(scale.x / size.x, scale.y / size.y, scale.z / size.z);
    {
        CCollision collision;
        hit = FindClosestSolidCollisionOnScale__6CLevelCFR10CCollisionPC6CActorRC7vector3(self->level, collision, self, factor);
        if (hit) {
            hit = 1;
            factor *= collision.m_contact.m_fraction;
            self->SetScale(factor.x * size.x, factor.y * size.y, factor.z * size.z);
            collision.SetMovement().Clear();
            CCollisionResponse response;
            response.flags = flags;
            HandleMoveCollision__6CLevelFR6CActorR6CActorR10CCollisionR18CCollisionResponse(self->level, *self, *collision.m_target, collision, response);
            if (result) *result = collision;
        } else self->SetScale(scale);
        HandleScaleCollisions__6CActorFRC7vector3iPC6CActor(self, factor, flags, collision.m_target);
    }
    if (count > 0) {
        int collidable = self->IsCollidable();
        SetCollides__6CActorFi(self, 0);
        for (int i = 0; i < count; ++i) {
            CActor* actor = passengers[i];
            SetCollides__6CActorFi(actor, 1);
            vector3 target = WorldPosition__6CActorCFRC7vector3(self, places[i]);
            vector3 move = target - actor->Position();
            CCollisionResponse response;
            CCollision other;
            Move__6CActorFRC7vector3R10CCollisionR18CCollisionResponseP18CCollisionSubspace(actor, move, other, response, 0);
        }
        SetCollides__6CActorFi(self, collidable);
    }
    --_RecursionCount;
    return hit == 0;
}


void CheckForSpecialRegionConsiderations__6CActorFRC7vector3PCPC6CActorPCPC6CActor(
    CActor* self, const vector3& destination, CActor* const* first, CActor* const* last) {
    if (self->flags & 32 && self->HasBody() && self->regionFlags & 32 && self->body.object->buoyancy != 1.0f && self->HasFiniteMass()
        && self->body.object->density != 0.0f
        && (self->body.object->jumpSpeed == 0.0f || self->Velocity().LengthSquared() <= self->body.object->jumpSpeed * self->body.object->jumpSpeed)
        && destination.y < self->Position().y) {
        int inside = 0;
        if (first) {
            for (CActor* const* it = first; !inside && it != last; ++it) {
                CActor* region = *it;
                if (region->HasOptions(128) && region->collides && region->Density() > 0.0f)
                    inside = ContainsPoint__7CRegionCFRC7vector3(region, self->Position());
            }
        }
        if (!inside) {
            self->EditVelocity().y *= self->body.object->buoyancy;
            float limit = self->body.object->jumpSpeed;
            if (limit == 0.0f) limit = self->body.object->buoyancy * 0.5f;
            if (Abs(self->Velocity().y) <= limit) {
                vector3 old = self->Position();
                vector3 move = old - destination;
                vector3 point = old;
                point.y -= (point.y - destination.y) * 0.75f;
                int found = 0;
                const RegionList* regions = self->Regions();
                if (regions) {
                    for (RegionListIterator it = regions->begin(); !found && it != regions->end(); ++it) {
                        CActor* region = sym_regionActor(it);
                        if (region && region->Density() > 0.0f && ContainsPoint__7CRegionCFRC7vector3(region, point)) found = 1;
                    }
                }
                CCollision collision;
                int inWater = found;  // retail tests a copy
                if (inWater) {
                    self->SetPosition(destination);
                    if (FindClosestSolidCollision__6CLevelCFR10CCollisionRC6CActorRC7vector3(self->level, collision, *self, move))
                        self->SetPosition(destination + move * collision.m_contact.m_fraction);
                    else self->SetPosition(point);
                } else {
                    self->SetPosition(destination);
                    point.y = destination.y;
                    move = point - destination;
                    if (FindClosestSolidCollision__6CLevelCFR10CCollisionRC6CActorRC7vector3(self->level, collision, *self, move))
                        self->SetPosition(destination + move * collision.m_contact.m_fraction);
                    else self->SetPosition(point);
                }
            }
        }
    }
}

// EstimateDepth: how deep a point is in the water
float EstimateDepth__FRC7vector3PCPC6CActorPCPC6CActor(const vector3& point, CActor* const* first, CActor* const* last) {
    float depth = 0.0f;
    if (first) {
        CActor* upper = 0;
        CActor* lower = 0;
        vector3 above = point;
        above.y += 0.3f;
        for (CActor* const* it = first; !upper && it != last; ++it) {
            CActor* region = *it;
            if (region->HasOptions(128) && region->collides && region->Density() > 0.0f) {
                if (!upper && ContainsPoint__7CRegionCFRC7vector3(region, above)) upper = region;
                if (!lower && ContainsPoint__7CRegionCFRC7vector3(region, point)) lower = region;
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
                    if (ContainsPoint__7CRegionCFRC7vector3(lower, test)) low = depth + 0.01f;
                    else high = depth - 0.01f;
                } while (--tries > 0 && low < high);
            }
        }
    }
    return depth;
}

// CActor::CheckRegions
void CheckRegions__6CActorFR18CCollisionSubspace(CActor* self, CCollisionSubspace& space) {
    vector3 position = self->position;
    int outside = 0;
    if (space.actors.last <= space.actors.first || position.x < space.low.x || position.x > space.high.x || position.z < space.low.z
        || position.z > space.high.z || position.y < space.low.y || position.y > space.high.y)
        outside = 1;
    CActor* added[40];
    CActor* removed[40];
    int addedCount = 0;
    int removedCount = 0;
    self->Associates();
    int wasInWater = (self->regionFlags & 32) != 0;
    self->regionFlags &= ~48;
    RegionList& regions = self->associates->regions;
    if (self->RegionCount() > 0) {
        for (RegionListIterator it = regions.begin(); it != regions.end(); ++it) removed[removedCount++] = Actor__20CActorList_7CRegion_FRCQ35x_std66list_17safe_ptr_6CActor__Q25x_std30allocator_17safe_ptr_6CActor___8iterator(it);
    }
    regions.clear();
    if (outside) {
        space.actors.clear();
        ListActors__20CActorCollisionGridsCFR22CQuickVector_P6CActor_RC7vector3i(self->level->m_collisionGrids, space.actors, position, 128);
    }
    FindRegions__6CLevelCFR20CActorList_7CRegion_RC7vector3PC18CCollisionSubspacePC6CActor(self->level, regions, self->position, space, self);
    int inWater = 0;
    for (RegionListIterator it = regions.begin(); it != regions.end(); ++it) {
        CActor* region = Actor__20CActorList_7CRegion_FRCQ35x_std66list_17safe_ptr_6CActor__Q25x_std30allocator_17safe_ptr_6CActor___8iterator(it);
        int known = 0;
        for (int i = 0; i < removedCount; ++i) {
            if (region == removed[i]) {
                known = 1;
                removed[i] = removed[removedCount - 1];
                --removedCount;
            }
            if (region->Density() > 0.0f) inWater = 1;
        }
        if (!known) added[addedCount++] = region;
    }
    if (inWater) self->regionFlags |= 32;
    if (self->HasBody()) {
        if (inWater) {
            self->regionFlags |= 32;
            float depth = self->body.object->buoyancy != 1.0f ? EstimateDepth__FRC7vector3PCPC6CActorPCPC6CActor(position, space.actors.first, space.actors.last) : 0.0f;
            self->body.object->depth = depth;
            if (depth > 0.0f && depth <= 0.12f) self->regionFlags |= 16;
        } else self->body.object->depth = 0.0f;
    }
    if (inWater && !wasInWater && self->HasBody()) self->EditVelocity().y *= self->body.object->splash;
    for (int i = 0; i < removedCount; ++i) {
        CActor* region = removed[i];
        if (region) {
            self->HandleExitFromRegion(region);
            region->HandleExitByActor(self);
        }
    }
    for (int i = 0; i < addedCount; ++i) {
        CActor* region = added[i];
        self->HandleEntryToRegion(region);
        region->HandleEntryByActor(self);
    }
}

// CActor::UpdateChildren
void UpdateChildren__6CActorFf(CActor* self, float dt) {
    for (ChildIterator it = self->children.begin(); self->active && it != self->children.end(); it.node = static_cast<ChildLinks*>(it.node)->next)
        if (it->IsLive()) it->Update(dt);
}

void SuppressParticles__6CActorFi(CActor* self, int suppress) {
    if (self->particlesSuppressed != suppress) {
        if (suppress) {
            for (ParticleIterator it = self->particles.begin(); it != self->particles.end(); ++it) it->emitter->Suppress(1);
            self->particlesSuppressed = 1;
        } else if (self->IsRendered() && self->active) {
            for (ParticleIterator it = self->particles.begin(); it != self->particles.end(); ++it) it->emitter->Suppress(0);
            self->particlesSuppressed = 0;
        }
    }
}

static inline float Distance(const vector3& a, const vector3& b) {
    vector3 offset(a.x - b.x, a.y - b.y, a.z - b.z);
    return offset.Length();
}

// CActor::Render
void Render__6CActorFv(CActor* self) {
    CGame* game = _g_Game;
    CGeometry* geometry = self->Geometry();
    CActor* camera = reinterpret_cast<CActor*>(self->level->m_renderCamera);
    // Two separate early returns with the same tail: the compiler joins the tails after the second scheduling pass, and that decides the order
    // of the loads before the Render call (see the playbook, "tail joined after sched2").
    if (!geometry) {
        if (!self->children.empty()) RenderChildren__6CActorFv(self);
        return;
    }
    if (!camera) {
        ++ActorRenders__18DebugEventCounters.checks;
        self->RefreshIfDirty();
        matrix4 buffer;
        const matrix4& matrix = self->RenderMatrix(buffer);
        geometry->Render(matrix, self->field464);
        if (!self->children.empty()) RenderChildren__6CActorFv(self);
        return;
    }
    float distance = Distance(self->position, camera->position);
    int hasMaterials = 0;
    int renderFlags = 0;
    int oldFlags = 0;
    float alpha = 1.0f;
    float oldAlpha = 0.0f;
    int hasAlpha = 0;
    if (self->HasDrawInfo()) {
        alpha = self->drawInfo.object->alpha;
        if (alpha != 1.0f) {
            oldAlpha = game->alpha;
            hasAlpha = 1;
        }
        renderFlags = self->drawInfo.object->renderFlags;
        if (renderFlags) oldFlags = game->renderFlags;
        if (self->drawInfo.object->materials && !self->drawInfo.object->materials->empty()) hasMaterials = 1;
    }
    if (!self->HasSettings(8192) && !(distance <= self->fadeStart)) {
        oldAlpha = game->alpha;
        hasAlpha = 1;
        alpha *= (self->drawRadius - distance) / (self->drawRadius - self->fadeStart);
    }
    if (hasAlpha && alpha < 0.00390625f) return;
    ++ActorRenders__18DebugEventCounters.checks;
    self->RefreshIfDirty();
    if (renderFlags) {
        int flags = 0;
        if (renderFlags & 1) flags |= 0x5000000;
        if (renderFlags & 2) flags |= 0x50000;
        else flags |= 0x30000;
        SetGlobalRenderFlags__5CGameFUi(game, flags);
    }
    if (hasAlpha) game->SetAlpha(alpha * oldAlpha);
    geometry->distance = distance;
    if (hasMaterials) {
        CMaterialChanges* changes = self->drawInfo.object->materials;
        for (CMaterialChange* it = changes->first; it != changes->last; ++it) geometry->SetMaterial(it->index, it->value);
    }
    {
        matrix4 buffer;
        const matrix4& matrix = self->RenderMatrix(buffer);
        geometry->Render(matrix, self->field464);
    }
    if (hasMaterials) {
        CMaterialChanges* changes = self->drawInfo.object->materials;
        for (CMaterialChange* it = changes->first; it != changes->last; ++it) geometry->SetMaterial(it->index, 1.0f);
    }
    if (renderFlags) SetGlobalRenderFlags__5CGameFUi(game, oldFlags);
    if (hasAlpha) game->SetAlpha(oldAlpha);
    if (self->HasShadow() && self->HasSettings(16) && !self->HasFlags(0x10000) && self->HasFlags(0x200000) && Rendering__13DebugSettings.shadows) {
        int drawn = 0;
        if (distance <= _g_Game->drawing->shadowDistance && IsFacing2D__6CActorCFRC7vector3(camera, self->position)) {
            RenderShadow__6CActorFf(self, distance);
            drawn = 1;
        }
        SimpleShadowsRenderedCounter__13GameProfiling.Add(drawn);
        SimpleShadowsCulledCounter__13GameProfiling.Add(!drawn);
    }
    if (!self->children.empty()) RenderChildren__6CActorFv(self);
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
    _g_pMaterialManager->SetMaterial(material, 0, 0, 0.0f);
    DRAW_Triangles__FiPC7vector3PC5colorPC7vector2PC7vector3(6, points, colors, places, normals);
}

static inline float Clamp(float value, float low, float high) {
    if (value <= low) return low;
    if (value >= high) return high;
    return value;
}

// DrawShadowAsMesh
void DrawShadowAsMesh__FRC6CActorP9CGeometryRC7vector3PC10CCollisionff(const CActor& actor, CShadowMesh* mesh, const vector3& position, const CCollision* collision, float width, float length) {
    matrix4 matrix;
    matrix.Identity();
    matrix.Scale(vector3(width, 1.0f, length));
    if (collision) {
        const vector3& normal = collision->m_contact.m_normal;
        float flat = x_sqrt__Ff(normal.x * normal.x + normal.z * normal.z);
        float pitch = -x_atan2__Fff(normal.y, flat);
        float yaw = x_atan2__Fff(normal.x, normal.z);
        matrix.Rotate(radian3(Clamp(pitch + 1.5707964f, -0.7853982f, 0.7853982f), yaw, 0.0f));
    }
    matrix.SetTranslation(position);
    mesh->Render(matrix, actor.field464);
}

// CActor::RenderShadow
void RenderShadow__6CActorFf(CActor* self, float distance) {
    CGame* game = _g_Game;
    CActorShadow* shadow = self->HasShadow();
    CCollision collision;
    if (FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(
            self->level, collision, self, 258, self->position, vector3(0.0f, -shadow->height, 0.0f), 0.0f)) {
        vector3 point = SourcePosition__10CCollisionCFv(&collision);
        point.y += 0.02f;
        float scale = max__H1Zf_5x_stdRCX01T1_RCX01(collision.m_contact.m_fraction * (shadow->strength - 1.0f) + 1.0f, 0.0f);
        float length = shadow->width * scale * self->size.x;
        float width = shadow->length * scale * self->size.z;
        CShadowMesh* mesh = game->ShadowMesh(0);
        if (mesh) {
            float alpha = game->alpha;
            int faded = 0;
            const CGameSettings* settings = game->drawing;
            if (distance > settings->shadowFadeStart && settings->shadowFadeStart < settings->shadowDistance) {
                faded = 1;
                game->SetAlpha(1.0f - (distance - settings->shadowFadeStart) / (settings->shadowDistance - settings->shadowFadeStart));
            }
            DrawShadowAsMesh__FRC6CActorP9CGeometryRC7vector3PC10CCollisionff(*self, mesh, point, &collision, length, width);
            if (faded) game->SetAlpha(alpha);
        } else {
            int material = game->ShadowMaterial(0);
            if (material >= 0) DrawShadowAsMaterial__FiRC7vector3ff(material, point, length, width);
            else LogWarning__5CGameFPCce(game, "WARNING: Actor '%s' was told to render with a shadow.  There aren't any shadow meshes or shadow materials\n", self->name);
        }
    }
}

// CActor::RenderMatrix
const matrix4& RenderMatrix__6CActorCFR7matrix4(const CActor* self, matrix4& out) {
    const matrix4* result;
    if (self->pivotHeight == 0.0f) result = &self->world;
    else {
        out = self->world;
        vector3 offset(0.0f, self->pivotHeight, 0.0f);
        offset = out.RotateVector(offset);
        out.AddTranslation(offset);
        result = &out;
    }
    return *result;
}

// CActor::RenderChildren
void RenderChildren__6CActorFv(CActor* self) {
    if (self->active && self->IsRendered()) {
        for (ChildIterator it = self->children.begin(); it != self->children.end(); it.node = static_cast<ChildLinks*>(it.node)->next)
            if (it->IsRendered()) it->Render();
    }
}

}

// Parts of the level file that say what an actor is. A part is made only if the file gives it a value that is not the usual one.
extern "C" {
extern const float lbl_80267CC8;       // the factor for "TurnOn"
extern CActorSpin* s_pReserveAngularPhysics;      // parts in reserve
extern CActorDrawInfo* s_pReserveDrawInfo;
// Parts with the usual values, each with a flag that tells whether it was made
extern CActorMotion NoMotion_12675 __asm__("NoMotion_12675");
extern int init_12676;
extern CAutoSpin NoAutoSpin_12689 __asm__("NoAutoSpin_12689");
extern int init_12691;
extern CActorPhysics Default_12723 __asm__("Default_12723");
extern int init_12724;
extern CActorBody Default_12765 __asm__("Default_12765");
extern int init_12766;
extern CActorSpin NoAngularPhysics_12779 __asm__("NoAngularPhysics_12779");
extern int init_12780;
int atexit(void (*)());  // atexit
void __tcf_0_Actor_cpp();           // destroys NoAutoSpin_12689
int AddCounters__6CActorFi(CActor*, int);  // CActor::AddCounters
void AddTimers__6CActorFv(CActor*);
void AddPublicSetting__6CActorFQ26CActor17PublicSettingType(CActor*, int);
void RemovePublicSetting__6CActorFQ26CActor17PublicSettingType(CActor*, int);
void SetUpdateGridPlacement__6CActorFv(CActor*);
void SetRenderGridPlacement__6CActorFv(CActor*);
void SetHideTime__6CActorFf(CActor*, float);
}
static inline void Show(CActor* self, bool on) {
    if (on) AddPublicSetting__6CActorFQ26CActor17PublicSettingType(self, 64);
    else RemovePublicSetting__6CActorFQ26CActor17PublicSettingType(self, 64);
    if (!self->HasSettings(0x1000)) SuppressParticles__6CActorFi(self, !on);
}
static inline void SetActive(CActor* self, int active) {
    int before = self->active;
    self->active = active;
    if (active != before) SuppressParticles__6CActorFi(self, !active);
    if (self->HasTimers()) {
        if (self->HasNoTimers()) AddTimers__6CActorFv(self);
        self->timers->hide = 0.0f;
    }
    SetUpdateGridPlacement__6CActorFv(self);
    SetRenderGridPlacement__6CActorFv(self);
}

extern "C" {
// The properties that need no code of their own: name, kind, offset, factor
extern const CProperty MemberProperties__6CActor[] = {
    {"QRot", 20, 244, 0},  {"Scale", 18, 148, 0}, {"Id", 1, 468, 0},     {"a_fl", 4, 56, 0},   {"TurnOn", 12, 68, &lbl_80267CC8}, {"Name", 15, 116, 0},
    {"RelRot", 9, 114, 0}, {"a_ndd", 13, 96, 0},  {"a_mdd", 13, 100, 0}, {"au_d", 13, 92, 0}, {0, 0, 0, 0},
};

// 0x800C9194 (6636 bytes): CActor::ParseProperty
int ParseProperty__6CActorFR15CTextFileParser(CActor* self, CTextFileParser& file) {
    int handled = 0;
    int value = 0;
    int flag = 0;
    float number = 0.0f;
    if (file.GetProperty(self, MemberProperties__6CActor)) {
        handled = 1;
        if (file.Is("a_ndd")) {
            if (self->fadeStart == 0.0f) self->fadeStart = _g_Game->drawing->fadeStart;
            if (self->fadeStart < 0.0f) self->fadeStart = 1e28f;
        } else if (file.Is("a_mdd")) {
            if (self->drawRadius == 0.0f) self->drawRadius = _g_Game->drawing->drawRadius;
            if (self->drawRadius < 0.0f) self->drawRadius = 1e28f;
        }
        if (self->fadeStart > 0.0f) self->drawRadius = max__H1Zf_5x_stdRCX01T1_RCX01(self->drawRadius, self->fadeStart);
        if (file.Is("au_d")) {
            if (self->updateRadius == 0.0f) self->updateRadius = _g_Game->drawing->updateRadius;
            else if (self->updateRadius < 0.0f) self->updateRadius = 1e28f;
        }
    } else if (file.Is("Rot")) {
        handled = 1;
        vector3 degrees;
        file.Get("Rot", degrees);
        self->SetTurn(radian3(degrees.x * 0.017453292f, degrees.y * 0.017453292f, degrees.z * 0.017453292f));
    } else if (file.Is("Pos")) {
        handled = file.Get("Pos", self->position);
    } else if (file.GetInt("a_gn", value)) {
        handled = 1;
        self->gridNumber = value;
    } else if (file.GetBool("Invisible", flag)) {
        handled = 1;
        Show(self, !flag);
    } else if (self->updateInfo.ParseProperty(file)) {
        handled = 1;
    } else if (file.GetInt("Type", value)) {
        handled = 1;
        self->options = value;
    } else if (file.GetInt("Collides", value)) {
        handled = 1;
        self->collideMask1 = value;
    } else if (file.GetInt("Touches", value)) {
        handled = 1;
        self->collideMask2 = value;
    } else if (file.GetInt("Ignores", value)) {
        handled = 1;
        self->ignoreMask = value;
    } else if (file.GetInt("Counters", value)) {
        handled = 1;
        AddCounters__6CActorFi(self, value);
    } else if (file.GetFloat("SpinX", number)) {
        handled = 1;
        if (number != 0.0f) self->Specialties()->Spin()->x = number;
    } else if (file.GetFloat("SpinY", number)) {
        handled = 1;
        if (number != 0.0f) self->Specialties()->Spin()->y = number;
    } else if (file.GetFloat("SpinZ", number)) {
        handled = 1;
        if (number != 0.0f) self->Specialties()->Spin()->z = number;
    } else if (file.GetInt("a_mt", value)) {
        handled = 1;
        if (value) self->Specialties()->material = value;
    } else if (file.GetInt("PathId", value)) {
        handled = 1;
        if (value) self->Specialties()->pathId = value;
    } else if (file.GetBool("IsWorld", flag)) {
        handled = 1;
        if (flag) {
            self->options = 2;
            self->collideMask1 |= 1;
        }
    } else if (file.GetInt("a_son", value)) {
        handled = 1;
        self->flags |= value;
    } else if (file.GetInt("a_soff", value)) {
        handled = 1;
        self->flags &= ~value;
        if (value & 128) self->settings |= 32;
        if (value & 32) self->settings |= 64;
    } else if (file.Is("a_hif")) {
        handled = 1;
        if (*file.Value()) self->Specialties()->history.ParseProperty(file, "a_hif", "a_hii");
    } else if (file.GetInt("a_hii", value)) {
        handled = 1;
        if (value) self->Specialties()->history.ParseProperty(file, "a_hif", "a_hii");
    } else {
        if (!handled) {
            if (self->HasPlatform()) handled = self->Platform()->ParseProperty(file);
            else if (CPlatformBehaviour::IsProperty(file)) {
                CPlatformBehaviour platform;
                if (platform.ParseProperty(file) && platform.DoesSomething()) {
                    CActorSpecialties* parts = self->Specialties();
                    if (!parts->platform) parts->AddPlatform(platform);
                }
                handled = 1;
            }
        }
        if (!handled) {
            if (self->HasMotion()) handled = self->motion.object->ParseProperty(file);
            else if (CActorMotion::IsProperty(file)) {
                if (!init_12676) {
                    NoMotion_12675.Construct();
                    init_12676 = 1;
                }
                CActorMotion motion;
                if (motion.ParseProperty(file) && x_memcmp__FPCvT0i(&motion, &NoMotion_12675, sizeof(motion)))
                    self->motion.Set(new CActorMotion(motion));
                handled = 1;
            }
        }
        if (!handled) {
            if (self->HasAutoSpin()) handled = self->AutoSpin()->ParseProperty(file);
            else if (CAutoSpin::IsProperty(file)) {
                if (!init_12691) {
                    NoAutoSpin_12689.Construct();
                    init_12691 = 1;
                    atexit(__tcf_0_Actor_cpp);
                }
                CAutoSpin spin;
                if (spin.ParseProperty(file) && x_memcmp__FPCvT0i(&spin, &NoAutoSpin_12689, sizeof(spin)))
                    self->Specialties()->autoSpin.Set(new CAutoSpin(spin));
                handled = 1;
            }
        }
        if (!handled) {
            if (self->HasDrawing()) handled = self->drawInfo.object->ParseProperty(file);
            else if (CActorDrawInfo::IsProperty(file)) {
                self->drawInfo.Set(s_pReserveDrawInfo);
                s_pReserveDrawInfo = 0;
                if (!self->drawInfo.object) self->drawInfo.Set(new CActorDrawInfo);
                else *self->drawInfo.object = CActorDrawInfo();
                handled = self->drawInfo.object->ParseProperty(file);
            }
        }
        if (!handled) {
            if (self->HasShadowPart()) handled = self->ShadowPart()->ParseProperty(file);
            else if (CActorShadow::IsProperty(file)) {
                CActorShadow shadow;
                if (shadow.ParseProperty(file) && !shadow.IsEmpty()) self->Specialties()->shadow.Set(new CActorShadow(shadow));
                handled = 1;
            }
        }
        if (!handled) {
            if (self->physics) handled = self->physics->ParseProperty(file);
            else if (CActorPhysics::IsProperty(file)) {
                if (!init_12724) {
                    Default_12723.Construct();
                    init_12724 = 1;
                }
                CActorPhysics physics;
                if (physics.ParseProperty(file) && x_memcmp__FPCvT0i(&physics, &Default_12723, sizeof(physics)))
                    self->physics = new CActorPhysics(physics);
                handled = 1;
            }
        }
        if (!handled) {
            if (self->HasHealth()) handled = self->health.object->ParseProperty(file);
            else if (CActorHealth::IsProperty(file)) {
                CActorHealth health;
                if (health.ParseProperty(file) && health.health != 0.0f) self->health.Set(new CActorHealth(health));
                handled = 1;
            }
        }
        if (!handled) {
            if (self->HasTimers()) handled = self->timers->ParseProperty(file);
            else if (CActorTimers::IsProperty(file)) {
                CActorTimers timers;
                if (timers.ParseProperty(file) && !timers.IsEmpty()) {
                    AddTimers__6CActorFv(self);
                    self->timers->ParseProperty(file);
                }
                handled = 1;
            }
            if (handled && file.Is("Hide")) {
                if (!self->timers || self->timers->hide == 0.0f) SetActive(self, 1);
                else SetHideTime__6CActorFf(self, self->timers->hide);
            }
        }
        if (!handled) {
            if (self->HasBody()) handled = self->body.object->ParseProperty(file);
            else if (CActorBody::IsProperty(file)) {
                if (!init_12766) {
                    Default_12765.Construct();
                    init_12766 = 1;
                }
                CActorBody body;
                if (body.ParseProperty(file) && x_memcmp__FPCvT0i(&body, &Default_12765, sizeof(body)))
                    self->body.Set(new CActorBody(body));
                handled = 1;
            }
        }
        if (!handled) {
            if (self->HasSpin()) handled = self->spin.object->ParseProperty(file);
            else if (CActorSpin::IsProperty(file)) {
                if (!init_12780) {
                    NoAngularPhysics_12779.Construct();
                    init_12780 = 1;
                }
                CActorSpin spin;
                if (spin.ParseProperty(file) && !spin.IsEmpty()) {
                    self->spin.Set(s_pReserveAngularPhysics);
                    s_pReserveAngularPhysics = 0;
                    if (!self->spin.object) self->spin.Set(new CActorSpin(spin));
                    else *self->spin.object = spin;
                }
                handled = 1;
            }
        }
        if (!handled) {
            if (self->HasPathFollower()) handled = self->PathFollower()->ParseProperty(file);
            else if (CPrecisePathFollower::IsProperty(file)) {
                CPrecisePathFollower follower;
                if (follower.CPrecisePathFollower::ParseProperty(file) && !follower.IsEmpty())
                    self->Specialties()->pathFollower.Set(new CPrecisePathFollower(follower));
                handled = 1;
            }
        }
        if (!handled) {
            if (self->HasBounce()) handled = self->Bounce()->ParseProperty(file);
            else if (CBounceBehaviour::IsProperty(file)) {
                CBounceBehaviour bounce;
                if (bounce.ParseProperty(file)) {
                    CActorSpecialties* parts = self->Specialties();
                    if (!parts->bounce) parts->AddBounce(bounce);
                }
                handled = 1;
            }
        }
        if (!handled) {
            if (self->HasDamage()) handled = self->DamagePart()->ParseProperty(file);
            else if (CDamageBehaviour::IsProperty(file)) {
                CDamageBehaviour damage;
                if (damage.ParseProperty(file)) {
                    CActorSpecialties* parts = self->Specialties();
                    if (!parts->damage) parts->AddDamage(damage);
                }
                handled = 1;
            }
        }
        if (!handled) {
            if (self->HasKeys()) handled = self->Keys()->ParseProperty(file);
            else if (CActorKeySequence::IsProperty(file)) {
                CActorKeySequence keys;
                if (keys.ParseProperty(file) && !keys.IsEmpty()) self->Specialties()->keys.Set(new CActorKeySequence(keys));
                handled = 1;
            }
        }
        if (!handled) {
            if (self->HasInterest()) handled = self->Interest()->ParseProperty(file);
            else if (CInterest::IsProperty(file)) {
                CInterest interest;
                if (interest.ParseProperty(file) && !interest.IsEmpty()) self->Specialties()->interest.Set(new CInterest(interest));
                handled = 1;
            }
        }
    }
    if (handled) self->dirty |= 15;
    return handled;
}
}
