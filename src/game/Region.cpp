// Region, 0x800E8A5C - 0x800EBD7C.
#pragma implementation "region_types.hpp"
#include "game/region_types.hpp"

extern "C" {
void LogWarning__5CGameFPCce(void* game, const char* format, ...);
void NormalizeToUnitySeparation__9CBasePathFv(CPath*);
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
const float& min_f___5x_stdFRCfRCf(const float&, const float&);
extern void* _g_Game;
extern RegionStatistics RegionPointTests__18DebugEventCounters;

// Strings of the inline functions in x_debug.hpp.
extern const char lbl_80269390[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_802693BC[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_802693D8[] = "Filename not saved in release builds.";
extern const char lbl_80269400[] = "";
}

RegionCount CRegion::m_TotalCount;

// CSphereRegion::Make
inline CActor* CSphereRegion::Make(const char* name, const char* className, const char*) { return new CSphereRegion(name, className); }
// CBoxRegion::Make
inline CActor* CBoxRegion::Make(const char* name, const char* className, const char*) { return new CBoxRegion(name, className); }
// CCylinderRegion::Make
inline CActor* CCylinderRegion::Make(const char* name, const char* className, const char*) { return new CCylinderRegion(name, className); }
// CComplexRegion::Make
inline CActor* CComplexRegion::Make(const char* name, const char* className, const char* geometryFileName) { return new CComplexRegion(name, className, geometryFileName); }
// CSplitRegion::Make
inline CActor* CSplitRegion::Make(const char* name, const char* className, const char*) { return new CSplitRegion(name, className); }

// CRegion::~CRegion
inline CRegion::~CRegion() { m_TotalCount.Decrement(); }

// CRegion::Initialize
inline void CRegion::Initialize() {
    m_strength = 1.0f;
    m_mergedInto = 0;
    m_drag = 0.0f;
    m_appliesTo = 0;
    m_targetsItself = 0;
    m_nudge = 0;
    m_nudgePower = 0.0f;
    m_gravityFactor.Set(0.0f, 0.0f, 0.0f);
    Clear(m_addGravity);
    m_kinds = 128;
    SetCollision(0.0f, 0);
    SetCollides(0);
}

// CRegion::Strength
inline float CRegion::Strength() const { return m_strength; }

// CRegion::SetStrength
inline void CRegion::SetStrength(float strength) { m_strength = strength; }

// CRegion::End
// Name INFERRED (not recovered): describes what the code does.
inline void CRegion::End() {
    if (m_mergedInto) LogWarning__5CGameFPCce(_g_Game, "Cannot remove merged region '%s'", m_name.c_str());
    else if (!m_negative.empty() || !m_positive.empty())
        LogWarning__5CGameFPCce(_g_Game, "Cannot remove region '%s' with positive/negative merged regions", m_name.c_str());
    else CActor::End();
}

// CRegion::CRegionScalarEffect::CRegionScalarEffect
inline CRegion::CRegionScalarEffect::CRegionScalarEffect() {
    type = 0;
    relative = 0;
    field = 0.0f;
    ramp = 0.0f;
}

// CRegion::CRegionSpatialEffect::CRegionSpatialEffect
inline CRegion::CRegionSpatialEffect::CRegionSpatialEffect() {
    type = 0;
    relative = 0;
    Clear(field);
    Clear(ramp);
}

// CRegion::CRegionPathEffect::CRegionPathEffect
inline CRegion::CRegionPathEffect::CRegionPathEffect() {
    path = 0;
    inField = 0.0f;
    inRamp = 0.0f;
    inHorizontal = 0;
}

const CProperty CRegion::MemberProperties[] = {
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
inline int CRegion::ParseProperty(CTextFileParser& parser) {
    int found = 0;
    if (parser.GetProperty(this, MemberProperties)) found = 1;
    else if (CActor::ParseProperty(parser)) found = 1;
    return found;
}

// CRegion::SetupPath
inline void CRegion::SetupPath(const CPath* path) {
    if (m_path.type) {
        m_path.path = const_cast<CPath*>(path);
        CActor::SetPath(0);
        CActor::SetPathFollower(0);
        NormalizeToUnitySeparation__9CBasePathFv(m_path.path);
    } else CActor::SetupPath(path);
}

// CRegion::Setup
inline void CRegion::Setup() {
    m_kinds = 128;
    CActor::Setup();
    SetCollides(0);
    m_kinds = 128;
    m_collidesWith = 0;
    m_onlyTouches = 0;
    SetCollides(0);
    if (m_appliesTo == 0) m_appliesTo = 1;
}

// CRegion::Merge
inline int CRegion::Merge(CActor& actor, int isNegative) {
    int merged = 0;
    if (HasKinds(actor, 128)) {
        merged = 1;
        static_cast<CRegion&>(actor).m_mergedInto = this;
        (isNegative ? m_negative : m_positive).push_back(static_cast<CRegion*>(&actor));
    }
    return merged;
}

// CRegion::SignedDistanceToBoundary
inline float CRegion::SignedDistanceToBoundary(const vector3& point) const {
    return SignedDistanceToBoundary__18CCollisionGeometryCFRC7vector3(m_collision.Get(), LocalPosition(point));
}

// CRegion::FirstFluidRegion
inline CRegion* CRegion::FirstFluidRegion(const CQuickVector<CRegion*>& regions) {
    CRegion* fluid = 0;
    for (CRegion** region = regions.first; !fluid && region != regions.last; ++region) {
        CRegion* candidate = *region;
        if (DensityOf(candidate) > 0.0f) fluid = candidate;
    }
    return fluid;
}

// 0x800E8A5C CRegion::ContainsPoint
int CRegion::ContainsPoint(const vector3& point) const {
    int inside = 0;
    if (m_isOn) {
        ++RegionPointTests__18DebugEventCounters.regionTests;
        int excluded = 0;
        for (unsigned i = 0; !excluded && i < m_positive.size(); ++i)
            excluded = m_positive[i]->ContainsPoint(point);
        if (!excluded) {
            for (unsigned i = 0; !inside && i < m_negative.size(); ++i)
                inside = m_negative[i]->ContainsPoint(point);
            if (!inside)
                inside = ContainsPoint__18CCollisionGeometryCFRC7vector3(m_collision.Get(), LocalPosition(point));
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
int CRegion::ApplyTo(CActor& actor, float seconds, vector3& gravity, float gravitySeconds) {
    CActor* target = &actor;
    if (m_targetsItself) target = this;
    if (HasKinds(actor, m_appliesTo)) {
        vector3 position = actor.m_position;
        if (HasFiniteMass(target)) {
            if (GravityFactorOf(target) != 0.0f) {
                gravity.x *= m_gravityFactor.x * m_strength;
                gravity.y *= m_gravityFactor.y * m_strength;
                gravity.z *= m_gravityFactor.z * m_strength;
                gravity.x += m_addGravity.x * 9.8f * m_strength;
                gravity.y += m_addGravity.y * 9.8f * m_strength;
                gravity.z += m_addGravity.z * 9.8f * m_strength;
            }
            if (DensityOf(this) > 0.0f && DensityOf(target) > 0.0f) {
                AddForce(target->m_physics, gravity * -((DensityOf(this) - DensityOf(target)) * MassOf(target) / DensityOf(target)) * gravitySeconds);
                Clear(gravity);
            }
            if (m_drag > 0.0f && AreaOf(target) > 0.0f && HasFiniteMass(target)) {
                float step = min_f___5x_stdFRCfRCf(seconds, 1.0f / 60.0f);
                float speed = VelocityOf(target).Length();
                float base = m_drag * 10.0f;
                float slowing = AreaOf(target) * base * speed * speed;
                slowing /= MassOf(target);
                if (speed >= 0.01f) {
                    float part = Clamp(slowing * step / speed, 0.0f, 1.0f);
                    PhysicsOf(target)->m_velocity *= 1.0f - part;
                }
            }
            if (m_linear.type) {
                vector3 v;
                if (m_linear.relative) {
                    vector3 x = XAxisInWorld();
                    vector3 y = YAxisInWorld();
                    vector3 z = ZAxisInWorld();
                    v = x * m_linear.field.x + y * m_linear.field.y + z * m_linear.field.z;
                } else v = m_linear.field;
                v *= m_strength;
                // The physics is read before the force is computed, here and below (retail order).
                switch (m_linear.type) {
                case EffectNone:
                    break;
                case EffectForce:
                    {
                        CBasicPhysics* physics = target->m_physics;
                        AddForce(physics, v * 100.0f);
                    }
                    break;
                case EffectDragForce:
                    v *= m_drag * AreaOf(target);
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
            if (m_point.type) {
                vector3 local = UnscaledLocalPosition(position);
                float distance = local.Length();
                float field = m_point.field * m_strength;
                float sign = SignOf(field);
                float power = Max(distance * m_point.ramp + Absolute(field), 0.0f);
                vector3 v(0.0f, 0.0f, 0.0f);
                if (distance > 0.0f) v += local * (-sign * power / distance);
                switch (m_point.type) {
                case EffectNone:
                    break;
                case EffectForce:
                    {
                        CBasicPhysics* physics = target->m_physics;
                        AddForce(physics, v * 100.0f);
                    }
                    break;
                case EffectDragForce:
                    v *= m_drag * AreaOf(target);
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
            if (m_axial.type) {
                vector3 local;
                if (m_axial.relative) local = LocalPosition(position);
                else local = position - PositionOf(this);
                vector3 fromX(0.0f, local.y, local.z);
                vector3 fromY(local.x, 0.0f, local.z);
                vector3 fromZ(local.x, local.y, 0.0f);
                float distanceX = fromX.Length();
                float distanceY = fromY.Length();
                float distanceZ = fromZ.Length();
                float fieldX = m_axial.field.x * m_strength;
                float fieldY = m_axial.field.y * m_strength;
                float fieldZ = m_axial.field.z * m_strength;
                float signX = SignOf(fieldX);
                float signY = SignOf(fieldY);
                float signZ = SignOf(fieldZ);
                float powerX = Max(distanceX * m_axial.ramp.x + Absolute(fieldX), 0.0f);
                float powerY = Max(distanceY * m_axial.ramp.y + Absolute(fieldY), 0.0f);
                float powerZ = Max(distanceZ * m_axial.ramp.z + Absolute(fieldZ), 0.0f);
                vector3 v(0.0f, 0.0f, 0.0f);
                if (distanceX > 0.0f) v += fromX * (-signX * powerX / distanceX);
                if (distanceY > 0.0f) v += fromY * (-signY * powerY / distanceY);
                if (distanceZ > 0.0f) v += fromZ * (-signZ * powerZ / distanceZ);
                switch (m_axial.type) {
                case EffectNone:
                    break;
                case EffectForce:
                    {
                        CBasicPhysics* physics = target->m_physics;
                        AddForce(physics, v * 100.0f);
                    }
                    break;
                case EffectDragForce:
                    v *= m_drag * AreaOf(target);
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
            if (m_planar.type) {
                vector3 local;
                if (m_planar.relative) local = LocalPosition(position);
                else local = position - PositionOf(this);
                float sideX = SignOf(local.x);
                float sideY = SignOf(local.y);
                float sideZ = SignOf(local.z);
                float distanceX = Absolute(local.x);
                float distanceY = Absolute(local.y);
                float distanceZ = Absolute(local.z);
                float fieldX = m_planar.field.x * m_strength;
                float fieldY = m_planar.field.y * m_strength;
                float fieldZ = m_planar.field.z * m_strength;
                float signX = SignOf(fieldX);
                float signY = SignOf(fieldY);
                float signZ = SignOf(fieldZ);
                float powerX = Max(distanceX * m_planar.ramp.x + Absolute(fieldX), 0.0f);
                float powerY = Max(distanceY * m_planar.ramp.y + Absolute(fieldY), 0.0f);
                float powerZ = Max(distanceZ * m_planar.ramp.z + Absolute(fieldZ), 0.0f);
                vector3 v(-powerX * signX * sideX, -powerY * signY * sideY, -powerZ * signZ * sideZ);
                if (m_planar.relative) {
                    vector3 x = XAxisInWorld();
                    vector3 y = YAxisInWorld();
                    vector3 z = ZAxisInWorld();
                    v = x * v.x + y * v.y + z * v.z;
                }
                switch (m_planar.type) {
                case EffectNone:
                    break;
                case EffectForce:
                    {
                        CBasicPhysics* physics = target->m_physics;
                        AddForce(physics, v * 100.0f);
                    }
                    break;
                case EffectDragForce:
                    v *= m_drag * AreaOf(target);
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
            if (m_circular.type) {
                vector3 local;
                if (m_circular.relative) local = LocalPosition(position);
                else local = position - PositionOf(this);
                vector3 fromX(0.0f, local.y, local.z);
                vector3 fromY(local.x, 0.0f, local.z);
                vector3 fromZ(local.x, local.y, 0.0f);
                float distanceX = x_sqrt__Ff(local.y * local.y + local.z * local.z);
                float distanceY = x_sqrt__Ff(local.x * local.x + local.z * local.z);
                float distanceZ = x_sqrt__Ff(local.x * local.x + local.y * local.y);
                float fieldX = m_circular.field.x * m_strength;
                float fieldY = m_circular.field.y * m_strength;
                float fieldZ = m_circular.field.z * m_strength;
                float signX = SignOf(fieldX);
                float signY = SignOf(fieldY);
                float signZ = SignOf(fieldZ);
                float powerX = Max(distanceX * m_circular.ramp.x + Absolute(fieldX), 0.0f);
                float powerY = Max(distanceY * m_circular.ramp.y + Absolute(fieldY), 0.0f);
                float powerZ = Max(distanceZ * m_circular.ramp.z + Absolute(fieldZ), 0.0f);
                vector3 axisX = m_circular.relative ? XAxisInWorld() : XAxis__6CLevelFv();
                vector3 axisY = m_circular.relative ? YAxisInWorld() : YAxis__6CLevelFv();
                vector3 axisZ = m_circular.relative ? ZAxisInWorld() : ZAxis__6CLevelFv();
                vector3 aroundX = distanceX == 0.0f ? vector3(0.0f, 0.0f, 0.0f) : Cross(axisX, fromX) * (signX / distanceX);
                vector3 aroundY = distanceY == 0.0f ? vector3(0.0f, 0.0f, 0.0f) : Cross(axisY, fromY) * (signY / distanceY);
                vector3 aroundZ = distanceZ == 0.0f ? vector3(0.0f, 0.0f, 0.0f) : Cross(axisZ, fromZ) * (signZ / distanceZ);
                vector3 v = aroundX * powerX + aroundY * powerY + aroundZ * powerZ;
                switch (m_circular.type) {
                case EffectNone:
                    break;
                case EffectForce:
                    {
                        CBasicPhysics* physics = target->m_physics;
                        AddForce(physics, v * 100.0f);
                    }
                    break;
                case EffectDragForce:
                    v *= m_drag * AreaOf(target);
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
            if (m_path.type && m_path.path) {
                vector3 first = Position__9CPathNodeCFv(m_path.path->nodes[0]);
                vector3 last = Position__9CPathNodeCFv(m_path.path->nodes.back());
                vector3 direction = last - first;
                float length = direction.Length();
                direction *= 1.0f / length;
                vector3 offset = position - first;
                float along = offset.Dot(direction);
                float place = Clamp(along / length, 0.0f, 1.0f);
                float field = m_path.field * m_strength;
                float sign = SignOf(field);
                float power = Max(Absolute(field) + Max(along, 0.0f) * m_path.ramp, 0.0f);
                vector3 tangent = UnitTangent__9CBasePathCFf(m_path.path, place);
                float inField = m_path.inField * m_strength;
                float inRamp = m_path.inRamp * m_strength;
                vector3 inward(0.0f, 0.0f, 0.0f);
                float inSign = SignOf(inField);
                if (inField != 0.0f || inRamp != 0.0f) {
                    vector3 nearest;
                    GetNextPosition__13CPathFollowerCFfP7vector3P10quaternionP7vector3(m_path.path, place, &nearest, 0, 0);
                    vector3 toPath = nearest - position;
                    if (m_path.inHorizontal) toPath.y = 0.0f;
                    float distance = toPath.Length();
                    if (distance >= 0.0001f) {
                        float inPower = Max(distance * inRamp + Absolute(inField), 0.0f);
                        inward = toPath * (inPower / distance);
                        float back = inward.Dot(tangent);
                        if (back < 0.0f) inward += tangent * (0.0f - back);
                    }
                }
                switch (m_path.type) {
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
                    power *= m_drag * AreaOf(target);
                    inward *= m_drag * AreaOf(target);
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
        if (CheckedDamagerOf(this) && DoesDamageTo__16CDamageBehaviourCFRC6CActor(CheckedDamagerOf(this), *target))
            Apply__16CDamageBehaviourFR6CActorR6CActorf(DamagerOf(this), *this, *target, seconds);
        if (m_nudge) target->HandleNudge(m_nudge, m_nudgePower);
    }
    return 1;
}

// CSphereRegion::Setup
void CSphereRegion::Setup() {
    SetCollision(0.0f, 0);
    CRegion::Setup();
    if (ScaleOf(this).x == ScaleOf(this).y && ScaleOf(this).x == ScaleOf(this).z) SetCollision(ScaleOf(this).x * 0.5f, 1);
    else {
        SetCollision(Max(Max(ScaleOf(this).x, ScaleOf(this).y), ScaleOf(this).z) * 0.5f, 0);
        AddEllipsoidPart__18CCollisionGeometryFRC7vector3(m_collision.Get(), vector3(ScaleOf(this).x * 0.5f, ScaleOf(this).y * 0.5f, ScaleOf(this).z * 0.5f));
    }
    SetScale(1.0f, 1.0f, 1.0f);
    SetCollides(0);
}

// String of the inline functions that wait for a resource.
extern "C" const char lbl_80269A58[] = "Blocking on an async load for CRC=%x.\n";

// CSphereRegion::CSphereRegion
inline CSphereRegion::CSphereRegion(const char* name, const char* className) : CRegion(name, className, 0) {}

// CBoxRegion::CBoxRegion
inline CBoxRegion::CBoxRegion(const char* name, const char* className) : CRegion(name, className, 0) {}

// CBoxRegion::Setup
inline void CBoxRegion::Setup() {
    CRegion::Setup();
    SetCollision(0.0f, 0);
    float x = ScaleOf(this).x, y = ScaleOf(this).y, z = ScaleOf(this).z;
    AddBoxPart__18CCollisionGeometryFRC7vector3(m_collision.Get(), vector3(x, y, z));
    SetScale(1.0f, 1.0f, 1.0f);
    SetCollides(0);
}

// CSplitRegion::CSplitRegion
inline CSplitRegion::CSplitRegion(const char* name, const char* className) : CBoxRegion(name, className) {}

// CSplitRegion::Setup
inline void CSplitRegion::Setup() {
    CBoxRegion::Setup();
}

// CCylinderRegion::CCylinderRegion
inline CCylinderRegion::CCylinderRegion(const char* name, const char* className) : CRegion(name, className, 0) {}

// CCylinderRegion::Setup
inline void CCylinderRegion::Setup() {
    CRegion::Setup();
    SetCollision(0.0f, 0);
    float x = ScaleOf(this).x, y = ScaleOf(this).y, z = ScaleOf(this).z;
    AddCylinderPart__18CCollisionGeometryFRC7vector3(m_collision.Get(), vector3(x, y, z));
    SetScale(1.0f, 1.0f, 1.0f);
    SetCollides(0);
}

// CComplexRegion::CComplexRegion
inline CComplexRegion::CComplexRegion(const char* name, const char* className, const char* geometryFileName) : CRegion(name, className, geometryFileName) {}

// CComplexRegion::Setup
inline void CComplexRegion::Setup() {
    CRegion::Setup();
    SetCollides(0);
}
