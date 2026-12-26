// Region, 0x800E8A5C - 0x800EBD7C.
#include "game/region_types.hpp"

#pragma implementation
#pragma interface

extern "C" {
void LogWarning__5CGameFPCce(void* game, const char* format, ...);
CActor* __ct__6CActorFPCcPCcPCc_800BA2D4(CActor*, const char*, const char*, const char*);
void __dt__6CActorFv(CActor*, int);
void NormalizeToUnitySeparation__9CBasePathFv(CPath*);
int GetProperty__15CTextFileParserFPvPC9CProperty(CTextFileParser*, void*, const CProperty*);
const vector3& XAxis__6CLevelFv();
const vector3& YAxis__6CLevelFv();
const vector3& ZAxis__6CLevelFv();
int ContainsPoint__18CCollisionGeometryCFRC7vector3(const CCollisionGeometry*, const vector3&);
void AddBoxPart__18CCollisionGeometryFRC7vector3(CCollisionGeometry*, const vector3&);
void AddEllipsoidPart__18CCollisionGeometryFRC7vector3(CCollisionGeometry*, const vector3&);
void AddCylinderPart__18CCollisionGeometryFRC7vector3(CCollisionGeometry*, const vector3&);
float SignedDistanceToBoundary__18CCollisionGeometryCFRC7vector3(const CCollisionGeometry*, const vector3&);
const vector3& Position__9CPathNodeCFv(const CPathNode*);
vector3 UnitTangent__9CBasePathCFf(const CPath*, float);
int GetNextPosition__13CPathFollowerCFfP7vector3P10quaternionP7vector3(const CPath*, float, vector3*, quaternion*, vector3*);
int DoesDamageTo__16CDamageBehaviourCFRC6CActor(const CDamageBehaviour*, const CActor&);
void Apply__16CDamageBehaviourFR6CActorR6CActorf(CDamageBehaviour*, CActor&, CActor&, float);
const float& fn_0x8022DBB4(const float&, const float&);
void* __nw__FUi(unsigned);
RegionVector* __ct__Q25x_std48vector_P7CRegion_Q25x_std20allocator_P7CRegion__FRCQ25x_std20allocator_P7CRegion_(RegionVector*, const RegionAllocator&);
void __dt__Q25x_std48vector_P7CRegion_Q25x_std20allocator_P7CRegion__Fv(RegionVector*, int);
void push_back__Q25x_std48vector_P7CRegion_Q25x_std20allocator_P7CRegion__FRCP7CRegion(RegionVector*, CRegion* const&);
extern void* _g_Game;
extern RegionStatistics RegionPointTests__18DebugEventCounters;
extern const char __vt__7CRegion[], __vt__13CSphereRegion[], __vt__10CBoxRegion[], __vt__15CCylinderRegion[], __vt__14CComplexRegion[], __vt__12CSplitRegion[];

// Strings of the inline functions in x_debug.hpp.
extern const char lbl_80269390[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_802693BC[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_802693D8[] = "Filename not saved in release builds.";
extern const char lbl_80269400[] = "";

CRegion* __ct__13CSphereRegionFPCcPCc(CRegion*, const char*, const char*);
CRegion* __ct__10CBoxRegionFPCcPCc(CRegion*, const char*, const char*);
CRegion* __ct__12CSplitRegionFPCcPCc(CRegion*, const char*, const char*);
CRegion* CRegion_ctCylinder(CRegion*, const char*, const char*);
CRegion* __ct__14CComplexRegionFPCcPCcPCc(CRegion*, const char*, const char*, const char*);
void Initialize__7CRegionFv(CRegion*);
CRegionScalarEffect* __ct__Q27CRegion19CRegionScalarEffectFv(CRegionScalarEffect*);
CRegionSpatialEffect* __ct__Q27CRegion20CRegionSpatialEffectFv(CRegionSpatialEffect*);
CRegionPathEffect* __ct__Q27CRegion17CRegionPathEffectFv(CRegionPathEffect*);
}

RegionCount m_TotalCount__7CRegion;

// CRegion::CRegion, only used by the constructors below.
static inline void ConstructRegion(CRegion* self, const char* name, const char* a, const char* b) {
    __ct__6CActorFPCcPCcPCc_800BA2D4(self, name, a, b);
    SetMethodTable(self, __vt__7CRegion);
    __ct__Q25x_std48vector_P7CRegion_Q25x_std20allocator_P7CRegion__FRCQ25x_std20allocator_P7CRegion_(&self->negative, RegionAllocator());
    __ct__Q25x_std48vector_P7CRegion_Q25x_std20allocator_P7CRegion__FRCQ25x_std20allocator_P7CRegion_(&self->positive, RegionAllocator());
    __ct__Q27CRegion20CRegionSpatialEffectFv(&self->linear);
    __ct__Q27CRegion19CRegionScalarEffectFv(&self->point);
    __ct__Q27CRegion20CRegionSpatialEffectFv(&self->axial);
    __ct__Q27CRegion20CRegionSpatialEffectFv(&self->planar);
    __ct__Q27CRegion20CRegionSpatialEffectFv(&self->circular);
    __ct__Q27CRegion17CRegionPathEffectFv(&self->path);
    Initialize__7CRegionFv(self);
    m_TotalCount__7CRegion.Increment();
}

extern "C" {
// CSphereRegion::Make
inline CRegion* Make__13CSphereRegionFPCcPCcPCc(const char* name, const char* a) { return __ct__13CSphereRegionFPCcPCc((CRegion*)__nw__FUi(sizeof(CRegion)), name, a); }
// CBoxRegion::Make
inline CRegion* Make__10CBoxRegionFPCcPCcPCc(const char* name, const char* a) { return __ct__10CBoxRegionFPCcPCc((CRegion*)__nw__FUi(sizeof(CRegion)), name, a); }
// CCylinderRegion::Make
inline CRegion* Make__15CCylinderRegionFPCcPCcPCc(const char* name, const char* a) { return CRegion_ctCylinder((CRegion*)__nw__FUi(sizeof(CRegion)), name, a); }
// CComplexRegion::Make
inline CRegion* Make__14CComplexRegionFPCcPCcPCc(const char* name, const char* a, const char* b) { return __ct__14CComplexRegionFPCcPCcPCc((CRegion*)__nw__FUi(sizeof(CRegion)), name, a, b); }
// CSplitRegion::Make
inline CRegion* Make__12CSplitRegionFPCcPCcPCc(const char* name, const char* a) { return __ct__12CSplitRegionFPCcPCc((CRegion*)__nw__FUi(sizeof(CRegion)), name, a); }

// CRegion::~CRegion
inline void __dt__7CRegionFv(CRegion* self, int flags) {
    SetMethodTable(self, __vt__7CRegion);
    m_TotalCount__7CRegion.Decrement();
    __dt__Q25x_std48vector_P7CRegion_Q25x_std20allocator_P7CRegion__Fv(&self->positive, 2);
    __dt__Q25x_std48vector_P7CRegion_Q25x_std20allocator_P7CRegion__Fv(&self->negative, 2);
    __dt__6CActorFv(self, flags);
}

// CRegion::Initialize
inline void Initialize__7CRegionFv(CRegion* self) {
    self->strength = 1.0f;
    self->mergedInto = 0;
    self->drag = 0.0f;
    self->appliesTo = 0;
    self->targetsItself = 0;
    self->nudge = 0;
    self->nudgePower = 0.0f;
    self->gravityFactor.Set(0.0f, 0.0f, 0.0f);
    Clear(self->addGravity);
    self->m_kinds = 128;
    self->SetCollision(0.0f, 0);
    self->SetCollides(0);
}

// CRegion::Strength
inline float Strength__7CRegionCFv(const CRegion* self) { return self->strength; }

// CRegion::SetStrength
inline void SetStrength__7CRegionFf(CRegion* self, float strength) { self->strength = strength; }

// CRegion::End
// Name INFERRED (not recovered): describes what the code does.
inline void End__7CRegionFv(CRegion* self) {
    if (self->mergedInto) LogWarning__5CGameFPCce(_g_Game, "Cannot remove merged region '%s'", self->m_name);
    else if (!self->negative.empty() || !self->positive.empty())
        LogWarning__5CGameFPCce(_g_Game, "Cannot remove region '%s' with positive/negative merged regions", self->m_name);
    else self->CActor::End();
}

// CRegion::CRegionScalarEffect::CRegionScalarEffect
static inline CRegionScalarEffect* ConstructScalarEffect(CRegionScalarEffect* self) {
    self->type = 0;
    self->relative = 0;
    self->field = 0.0f;
    self->ramp = 0.0f;
    return self;
}
inline CRegionScalarEffect* __ct__Q27CRegion19CRegionScalarEffectFv(CRegionScalarEffect* self) {
    self->type = 0;
    self->relative = 0;
    self->field = 0.0f;
    self->ramp = 0.0f;
    return self;
}

// CRegion::CRegionSpatialEffect::CRegionSpatialEffect
inline CRegionSpatialEffect* __ct__Q27CRegion20CRegionSpatialEffectFv(CRegionSpatialEffect* self) {
    self->type = 0;
    self->relative = 0;
    Clear(self->field);
    Clear(self->ramp);
    return self;
}

// CRegion::CRegionPathEffect::CRegionPathEffect
inline CRegionPathEffect* __ct__Q27CRegion17CRegionPathEffectFv(CRegionPathEffect* self) {
    ConstructScalarEffect(self);
    self->path = 0;
    self->inField = 0.0f;
    self->inRamp = 0.0f;
    self->inHorizontal = 0;
    return self;
}

extern const CProperty MemberProperties__7CRegion[] = {
    {"Drag", 13, 616, 0},
    {"r_nk", 4, 632, 0},
    {"r_np", 13, 636, 0},
    {"r_at", 4, 624, 0},
    {"r_tt", 8, 628, 0},
    {"GravityFactorX", 13, 672, 0},
    {"GravityFactorY", 13, 676, 0},
    {"GravityFactorZ", 13, 680, 0},
    {"AddGravityX", 13, 684, 0},
    {"AddGravityY", 13, 688, 0},
    {"AddGravityZ", 13, 692, 0},
    {"PointEffect", 5, 725, 0},
    {"PointField", 13, 728, 0},
    {"PointRamp", 13, 732, 0},
    {"LinearEffect", 5, 697, 0},
    {"LinearIsRelative", 9, 698, 0},
    {"LinearFieldX", 13, 700, 0},
    {"LinearFieldY", 13, 704, 0},
    {"LinearFieldZ", 13, 708, 0},
    {"AxialEffect", 5, 737, 0},
    {"AxialIsRelative", 9, 738, 0},
    {"AxialFieldX", 13, 740, 0},
    {"AxialFieldY", 13, 744, 0},
    {"AxialFieldZ", 13, 748, 0},
    {"AxialRampX", 13, 752, 0},
    {"AxialRampY", 13, 756, 0},
    {"AxialRampZ", 13, 760, 0},
    {"PlanarEffect", 5, 765, 0},
    {"PlanarIsRelative", 9, 766, 0},
    {"PlanarFieldX", 13, 768, 0},
    {"PlanarFieldY", 13, 772, 0},
    {"PlanarFieldZ", 13, 776, 0},
    {"PlanarRampX", 13, 780, 0},
    {"PlanarRampY", 13, 784, 0},
    {"PlanarRampZ", 13, 788, 0},
    {"CircularEffect", 5, 793, 0},
    {"CircularIsRelative", 9, 794, 0},
    {"CircularFieldX", 13, 796, 0},
    {"CircularFieldY", 13, 800, 0},
    {"CircularFieldZ", 13, 804, 0},
    {"CircularRampX", 13, 808, 0},
    {"CircularRampY", 13, 812, 0},
    {"CircularRampZ", 13, 816, 0},
    {"PathEffect", 5, 821, 0},
    {"PathField", 13, 824, 0},
    {"PathRamp", 13, 828, 0},
    {"PathInField", 13, 836, 0},
    {"PathInRamp", 13, 840, 0},
    {"PathInIsH", 8, 844, 0},
    {0, 0, 0, 0},
};

// CRegion::ParseProperty
inline int ParseProperty__7CRegionFR15CTextFileParser(CRegion* self, CTextFileParser* parser) {
    int found = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, MemberProperties__7CRegion)) found = 1;
    else if (self->CActor::ParseProperty(*parser)) found = 1;
    return found;
}

// CRegion::SetupPath
inline void CRegion_SetupPath(CRegion* self, CPath* path) {
    if (self->path.type) {
        self->path.path = path;
        self->CActor::SetPath(0);
        self->CActor::SetPathFollower(0);
        NormalizeToUnitySeparation__9CBasePathFv(self->path.path);
    } else self->CActor::SetupPath(path);
}

// CRegion::Setup
inline void CRegion_Setup(CRegion* self) {
    self->m_kinds = 128;
    self->CActor::Setup();
    self->SetCollides(0);
    self->m_kinds = 128;
    self->m_collidesWith = 0;
    self->m_ignores = 0;
    self->SetCollides(0);
    if (self->appliesTo == 0) self->appliesTo = 1;
}

// CRegion::Merge
inline int Merge__7CRegionFR6CActori(CRegion* self, CActor& actor, int negative) {
    int merged = 0;
    if (HasKinds(actor, 128)) {
        merged = 1;
        static_cast<CRegion&>(actor).mergedInto = self;
        push_back__Q25x_std48vector_P7CRegion_Q25x_std20allocator_P7CRegion__FRCP7CRegion(negative ? &self->negative : &self->positive, static_cast<CRegion*>(&actor));
    }
    return merged;
}

// CRegion::SignedDistanceToBoundary
inline float SignedDistanceToBoundary__7CRegionCFRC7vector3(const CRegion* self, const vector3& point) {
    return SignedDistanceToBoundary__18CCollisionGeometryCFRC7vector3(self->m_collision.Get(), self->LocalPosition(point));
}

// CRegion::FirstFluidRegion
inline CRegion* FirstFluidRegion__7CRegionFRC23CQuickVector_P7CRegion_(const RegionQuickVector& regions) {
    CRegion* fluid = 0;
    for (CRegion** region = regions.first; !fluid && region != regions.last; ++region) {
        CRegion* candidate = *region;
        if (DensityOf(candidate) > 0.0f) fluid = candidate;
    }
    return fluid;
}

// 0x800E8A5C CRegion::ContainsPoint
int ContainsPoint__7CRegionCFRC7vector3(const CRegion* self, const vector3& point) {
    int inside = 0;
    if (self->m_isOn) {
        ++RegionPointTests__18DebugEventCounters.regionTests;
        int excluded = 0;
        for (unsigned i = 0; !excluded && i < self->positive.size(); ++i)
            excluded = ContainsPoint__7CRegionCFRC7vector3(self->positive[i], point);
        if (!excluded) {
            for (unsigned i = 0; !inside && i < self->negative.size(); ++i)
                inside = ContainsPoint__7CRegionCFRC7vector3(self->negative[i], point);
            if (!inside)
                inside = ContainsPoint__18CCollisionGeometryCFRC7vector3(self->m_collision.Get(), self->LocalPosition(point));
        }
    }
    return inside;
}

// 0x800E8BB0
static inline float SignOf(float value) { return value >= 0.0f ? 1.0f : -1.0f; }
static inline float Absolute(float value) {
    if (value < 0.0f) value = -value;
    return value;
}
static inline float Clamp(float value, float low, float high) { return value <= low ? low : value >= high ? high : value; }

// CRegion::ApplyTo: gravity, lift, drag, the six effects, damage and rank of a region for one actor.
int ApplyTo__7CRegionFR6CActorfR7vector3f(CRegion* self, CActor& actor, float seconds, vector3& gravity, float gravitySeconds) {
    CActor* target = &actor;
    if (self->targetsItself) target = self;
    if (HasKinds(actor, self->appliesTo)) {
        vector3 position = actor.m_position;
        if (HasFiniteMass(target)) {
            if (GravityFactorOf(target) != 0.0f) {
                gravity.x *= self->gravityFactor.x * self->strength;
                gravity.y *= self->gravityFactor.y * self->strength;
                gravity.z *= self->gravityFactor.z * self->strength;
                gravity.x += self->addGravity.x * 9.8f * self->strength;
                gravity.y += self->addGravity.y * 9.8f * self->strength;
                gravity.z += self->addGravity.z * 9.8f * self->strength;
            }
            if (DensityOf(self) > 0.0f && DensityOf(target) > 0.0f) {
                AddForce(target->m_physics, gravity * -((DensityOf(self) - DensityOf(target)) * MassOf(target) / DensityOf(target)) * gravitySeconds);
                Clear(gravity);
            }
            if (self->drag > 0.0f && AreaOf(target) > 0.0f && HasFiniteMass(target)) {
                float step = fn_0x8022DBB4(seconds, 1.0f / 60.0f);
                float speed = VelocityOf(target).Length();
                float base = self->drag * 10.0f;
                float slowing = AreaOf(target) * base * speed * speed;
                slowing /= MassOf(target);
                if (speed >= 0.01f) {
                    float part = Clamp(slowing * step / speed, 0.0f, 1.0f);
                    PhysicsOf(target)->m_velocity *= 1.0f - part;
                }
            }
            if (self->linear.type) {
                vector3 v;
                if (self->linear.relative) {
                    vector3 x = self->XAxisInWorld();
                    vector3 y = self->YAxisInWorld();
                    vector3 z = self->ZAxisInWorld();
                    v = x * self->linear.field.x + y * self->linear.field.y + z * self->linear.field.z;
                } else v = self->linear.field;
                v *= self->strength;
                // The physics is read before the force is computed, here and below (retail order).
                switch (self->linear.type) {
                case EffectNone:
                    break;
                case EffectForce:
                    {
                        CBasicPhysics* physics = target->m_physics;
                        AddForce(physics, v * 100.0f);
                    }
                    break;
                case EffectDragForce:
                    v *= self->drag * AreaOf(target);
                    {
                        CBasicPhysics* physics = target->m_physics;
                        AddForce(physics, v * 100.0f);
                    }
                    break;
                case EffectDelta:
                    AddMovement(target, v * seconds);
                    break;
                case EffectVelocity:
                    PhysicsOf(target)->m_velocity = v;
                    break;
                }
            }
            if (self->point.type) {
                vector3 local = self->UnscaledLocalPosition(position);
                float distance = local.Length();
                float field = self->point.field * self->strength;
                float sign = SignOf(field);
                float power = Max(distance * self->point.ramp + Absolute(field), 0.0f);
                vector3 v(0.0f, 0.0f, 0.0f);
                if (distance > 0.0f) v += local * (-sign * power / distance);
                switch (self->point.type) {
                case EffectNone:
                    break;
                case EffectForce:
                    {
                        CBasicPhysics* physics = target->m_physics;
                        AddForce(physics, v * 100.0f);
                    }
                    break;
                case EffectDragForce:
                    v *= self->drag * AreaOf(target);
                    {
                        CBasicPhysics* physics = target->m_physics;
                        AddForce(physics, v * 100.0f);
                    }
                    break;
                case EffectDelta:
                    AddMovement(target, v * seconds);
                    break;
                case EffectVelocity:
                    PhysicsOf(target)->m_velocity = v;
                    break;
                }
            }
            if (self->axial.type) {
                vector3 local;
                if (self->axial.relative) local = self->LocalPosition(position);
                else local = position - PositionOf(self);
                vector3 fromX(0.0f, local.y, local.z);
                vector3 fromY(local.x, 0.0f, local.z);
                vector3 fromZ(local.x, local.y, 0.0f);
                float distanceX = fromX.Length();
                float distanceY = fromY.Length();
                float distanceZ = fromZ.Length();
                float fieldX = self->axial.field.x * self->strength;
                float fieldY = self->axial.field.y * self->strength;
                float fieldZ = self->axial.field.z * self->strength;
                float signX = SignOf(fieldX);
                float signY = SignOf(fieldY);
                float signZ = SignOf(fieldZ);
                float powerX = Max(distanceX * self->axial.ramp.x + Absolute(fieldX), 0.0f);
                float powerY = Max(distanceY * self->axial.ramp.y + Absolute(fieldY), 0.0f);
                float powerZ = Max(distanceZ * self->axial.ramp.z + Absolute(fieldZ), 0.0f);
                vector3 v(0.0f, 0.0f, 0.0f);
                if (distanceX > 0.0f) v += fromX * (-signX * powerX / distanceX);
                if (distanceY > 0.0f) v += fromY * (-signY * powerY / distanceY);
                if (distanceZ > 0.0f) v += fromZ * (-signZ * powerZ / distanceZ);
                switch (self->axial.type) {
                case EffectNone:
                    break;
                case EffectForce:
                    {
                        CBasicPhysics* physics = target->m_physics;
                        AddForce(physics, v * 100.0f);
                    }
                    break;
                case EffectDragForce:
                    v *= self->drag * AreaOf(target);
                    {
                        CBasicPhysics* physics = target->m_physics;
                        AddForce(physics, v * 100.0f);
                    }
                    break;
                case EffectDelta:
                    AddMovement(target, v * seconds);
                    break;
                case EffectVelocity:
                    PhysicsOf(target)->m_velocity = v;
                    break;
                }
            }
            if (self->planar.type) {
                vector3 local;
                if (self->planar.relative) local = self->LocalPosition(position);
                else local = position - PositionOf(self);
                float sideX = SignOf(local.x);
                float sideY = SignOf(local.y);
                float sideZ = SignOf(local.z);
                float distanceX = Absolute(local.x);
                float distanceY = Absolute(local.y);
                float distanceZ = Absolute(local.z);
                float fieldX = self->planar.field.x * self->strength;
                float fieldY = self->planar.field.y * self->strength;
                float fieldZ = self->planar.field.z * self->strength;
                float signX = SignOf(fieldX);
                float signY = SignOf(fieldY);
                float signZ = SignOf(fieldZ);
                float powerX = Max(distanceX * self->planar.ramp.x + Absolute(fieldX), 0.0f);
                float powerY = Max(distanceY * self->planar.ramp.y + Absolute(fieldY), 0.0f);
                float powerZ = Max(distanceZ * self->planar.ramp.z + Absolute(fieldZ), 0.0f);
                vector3 v(-powerX * signX * sideX, -powerY * signY * sideY, -powerZ * signZ * sideZ);
                if (self->planar.relative) {
                    vector3 x = self->XAxisInWorld();
                    vector3 y = self->YAxisInWorld();
                    vector3 z = self->ZAxisInWorld();
                    v = x * v.x + y * v.y + z * v.z;
                }
                switch (self->planar.type) {
                case EffectNone:
                    break;
                case EffectForce:
                    {
                        CBasicPhysics* physics = target->m_physics;
                        AddForce(physics, v * 100.0f);
                    }
                    break;
                case EffectDragForce:
                    v *= self->drag * AreaOf(target);
                    {
                        CBasicPhysics* physics = target->m_physics;
                        AddForce(physics, v * 100.0f);
                    }
                    break;
                case EffectDelta:
                    AddMovement(target, v * seconds);
                    break;
                case EffectVelocity:
                    PhysicsOf(target)->m_velocity = v;
                    break;
                }
            }
            if (self->circular.type) {
                vector3 local;
                if (self->circular.relative) local = self->LocalPosition(position);
                else local = position - PositionOf(self);
                vector3 fromX(0.0f, local.y, local.z);
                vector3 fromY(local.x, 0.0f, local.z);
                vector3 fromZ(local.x, local.y, 0.0f);
                float distanceX = x_sqrt__Ff(local.y * local.y + local.z * local.z);
                float distanceY = x_sqrt__Ff(local.x * local.x + local.z * local.z);
                float distanceZ = x_sqrt__Ff(local.x * local.x + local.y * local.y);
                float fieldX = self->circular.field.x * self->strength;
                float fieldY = self->circular.field.y * self->strength;
                float fieldZ = self->circular.field.z * self->strength;
                float signX = SignOf(fieldX);
                float signY = SignOf(fieldY);
                float signZ = SignOf(fieldZ);
                float powerX = Max(distanceX * self->circular.ramp.x + Absolute(fieldX), 0.0f);
                float powerY = Max(distanceY * self->circular.ramp.y + Absolute(fieldY), 0.0f);
                float powerZ = Max(distanceZ * self->circular.ramp.z + Absolute(fieldZ), 0.0f);
                vector3 axisX = self->circular.relative ? self->XAxisInWorld() : XAxis__6CLevelFv();
                vector3 axisY = self->circular.relative ? self->YAxisInWorld() : YAxis__6CLevelFv();
                vector3 axisZ = self->circular.relative ? self->ZAxisInWorld() : ZAxis__6CLevelFv();
                vector3 aroundX = distanceX == 0.0f ? vector3(0.0f, 0.0f, 0.0f) : Cross(axisX, fromX) * (signX / distanceX);
                vector3 aroundY = distanceY == 0.0f ? vector3(0.0f, 0.0f, 0.0f) : Cross(axisY, fromY) * (signY / distanceY);
                vector3 aroundZ = distanceZ == 0.0f ? vector3(0.0f, 0.0f, 0.0f) : Cross(axisZ, fromZ) * (signZ / distanceZ);
                vector3 v = aroundX * powerX + aroundY * powerY + aroundZ * powerZ;
                switch (self->circular.type) {
                case EffectNone:
                    break;
                case EffectForce:
                    {
                        CBasicPhysics* physics = target->m_physics;
                        AddForce(physics, v * 100.0f);
                    }
                    break;
                case EffectDragForce:
                    v *= self->drag * AreaOf(target);
                    {
                        CBasicPhysics* physics = target->m_physics;
                        AddForce(physics, v * 100.0f);
                    }
                    break;
                case EffectDelta:
                    AddMovement(target, v * seconds);
                    break;
                case EffectVelocity:
                    PhysicsOf(target)->m_velocity = v;
                    break;
                }
            }
            if (self->path.type && self->path.path) {
                vector3 first = Position__9CPathNodeCFv(self->path.path->nodes[0]);
                vector3 last = Position__9CPathNodeCFv(self->path.path->nodes.back());
                vector3 direction = last - first;
                float length = direction.Length();
                direction *= 1.0f / length;
                vector3 offset = position - first;
                float along = offset.Dot(direction);
                float place = Clamp(along / length, 0.0f, 1.0f);
                float field = self->path.field * self->strength;
                float sign = SignOf(field);
                float power = Max(Absolute(field) + Max(along, 0.0f) * self->path.ramp, 0.0f);
                vector3 tangent = UnitTangent__9CBasePathCFf(self->path.path, place);
                float inField = self->path.inField * self->strength;
                float inRamp = self->path.inRamp * self->strength;
                vector3 inward(0.0f, 0.0f, 0.0f);
                float inSign = SignOf(inField);
                if (inField != 0.0f || inRamp != 0.0f) {
                    vector3 nearest;
                    GetNextPosition__13CPathFollowerCFfP7vector3P10quaternionP7vector3(self->path.path, place, &nearest, 0, 0);
                    vector3 toPath = nearest - position;
                    if (self->path.inHorizontal) toPath.y = 0.0f;
                    float distance = toPath.Length();
                    if (distance >= 0.0001f) {
                        float inPower = Max(distance * inRamp + Absolute(inField), 0.0f);
                        inward = toPath * (inPower / distance);
                        float back = inward.Dot(tangent);
                        if (back < 0.0f) inward += tangent * (0.0f - back);
                    }
                }
                switch (self->path.type) {
                case EffectNone:
                    break;
                case EffectForce:
                    {
                        CBasicPhysics* physics = target->m_physics;
                        AddForce(physics, tangent * (power * 100.0f * sign));
                    }
                    {
                        CBasicPhysics* physics = target->m_physics;
                        AddForce(physics, inward * (inSign * 100.0f));
                    }
                    break;
                case EffectDragForce:
                    power *= self->drag * AreaOf(target);
                    inward *= self->drag * AreaOf(target);
                    {
                        CBasicPhysics* physics = target->m_physics;
                        AddForce(physics, tangent * (power * 100.0f * sign));
                    }
                    {
                        CBasicPhysics* physics = target->m_physics;
                        AddForce(physics, inward * (inSign * 100.0f));
                    }
                    break;
                case EffectDelta:
                    AddMovement(target, tangent * (power * seconds * sign));
                    AddMovement(target, inward * (seconds * inSign));
                    break;
                case EffectVelocity:
                    PhysicsOf(target)->m_velocity = tangent * (power * sign);
                    PhysicsOf(target)->m_velocity += inward * inSign;
                    break;
                }
            }
        }
        if (CheckedDamagerOf(self) && DoesDamageTo__16CDamageBehaviourCFRC6CActor(CheckedDamagerOf(self), *target))
            Apply__16CDamageBehaviourFR6CActorR6CActorf(DamagerOf(self), *self, *target, seconds);
        if (self->nudge) target->HandleNudge(self->nudge, self->nudgePower);
    }
    return 1;
}
}

extern "C" {
// CSphereRegion::Setup
void Setup__13CSphereRegionFv(CRegion* self) {
    self->SetCollision(0.0f, 0);
    CRegion_Setup(self);
    if (ScaleOf(self).x == ScaleOf(self).y && ScaleOf(self).x == ScaleOf(self).z) self->SetCollision(ScaleOf(self).x * 0.5f, 1);
    else {
        self->SetCollision(Max(Max(ScaleOf(self).x, ScaleOf(self).y), ScaleOf(self).z) * 0.5f, 0);
        AddEllipsoidPart__18CCollisionGeometryFRC7vector3(self->m_collision.Get(), vector3(ScaleOf(self).x * 0.5f, ScaleOf(self).y * 0.5f, ScaleOf(self).z * 0.5f));
    }
    self->SetScale(1.0f, 1.0f, 1.0f);
    self->SetCollides(0);
}

// String of the inline functions that wait for a resource.
extern const char lbl_80269A58[] = "Blocking on an async load for CRC=%x.\n";

// CSphereRegion::CSphereRegion
inline CRegion* __ct__13CSphereRegionFPCcPCc(CRegion* self, const char* name, const char* a) {
    ConstructRegion(self, name, a, 0);
    SetMethodTable(self, __vt__13CSphereRegion);
    return self;
}

// CBoxRegion::CBoxRegion
inline CRegion* __ct__10CBoxRegionFPCcPCc(CRegion* self, const char* name, const char* a) {
    ConstructRegion(self, name, a, 0);
    SetMethodTable(self, __vt__10CBoxRegion);
    return self;
}

// CBoxRegion::Setup
inline void Setup__10CBoxRegionFv(CRegion* self) {
    CRegion_Setup(self);
    self->SetCollision(0.0f, 0);
    float x = ScaleOf(self).x, y = ScaleOf(self).y, z = ScaleOf(self).z;
    AddBoxPart__18CCollisionGeometryFRC7vector3(self->m_collision.Get(), vector3(x, y, z));
    self->SetScale(1.0f, 1.0f, 1.0f);
    self->SetCollides(0);
}

// CSplitRegion::CSplitRegion
inline CRegion* __ct__12CSplitRegionFPCcPCc(CRegion* self, const char* name, const char* a) {
    ConstructRegion(self, name, a, 0);
    SetMethodTable(self, __vt__12CSplitRegion);
    return self;
}

// CSplitRegion::Setup
inline void Setup__12CSplitRegionFv(CRegion* self) {
    Setup__10CBoxRegionFv(self);
}

// CCylinderRegion::CCylinderRegion
inline CRegion* CRegion_ctCylinder(CRegion* self, const char* name, const char* a) {
    ConstructRegion(self, name, a, 0);
    SetMethodTable(self, __vt__15CCylinderRegion);
    return self;
}

// CCylinderRegion::Setup
inline void Setup__15CCylinderRegionFv(CRegion* self) {
    CRegion_Setup(self);
    self->SetCollision(0.0f, 0);
    float x = ScaleOf(self).x, y = ScaleOf(self).y, z = ScaleOf(self).z;
    AddCylinderPart__18CCollisionGeometryFRC7vector3(self->m_collision.Get(), vector3(x, y, z));
    self->SetScale(1.0f, 1.0f, 1.0f);
    self->SetCollides(0);
}

// CComplexRegion::CComplexRegion
inline CRegion* __ct__14CComplexRegionFPCcPCcPCc(CRegion* self, const char* name, const char* a, const char* b) {
    ConstructRegion(self, name, a, b);
    SetMethodTable(self, __vt__14CComplexRegion);
    return self;
}

// CComplexRegion::Setup
inline void Setup__14CComplexRegionFv(CRegion* self) {
    CRegion_Setup(self);
    self->SetCollides(0);
}
}
