// Region, 0x800E8A5C - 0x800EBD7C.
#include "game/region_types.hpp"

#pragma implementation
#pragma interface

extern "C" {
void LogWarning__5CGameFPCce(void* game, const char* format, ...);
CActor* __ct__6CActorFPCcPCcPCc_800BA2D4(CActor*, const char*, const char*, const char*);
void __dt__6CActorFv(CActor*, int);
void Setup__6CActorFv(CActor*);
void End__6CActorFv(CActor*);
void SetCollision__6CActorFfi(CActor*, float, int);
void SetCollides__6CActorFi(CActor*, int);
void fn_800D2FEC(CActor*, float, float, float);
void fn_800D0284(CActor*, int);
void fn_800D0350(CActor*, int);
void fn_800D0454(CActor*, const CPath*);
void fn_800785A0(CPath*);
int fn_800C9194(CActor*, CTextFileParser*);
int GetProperty__15CTextFileParserFPvPC9CProperty(CTextFileParser*, void*, const CProperty*);
vector3 LocalPosition__6CActorCFRC7vector3(const CActor*, const vector3&);
vector3 UnscaledLocalPosition__6CActorCFRC7vector3(const CActor*, const vector3&);
vector3 XAxisInWorld__6CActorCFv(const CActor*);
vector3 YAxisInWorld__6CActorCFv(const CActor*);
vector3 ZAxisInWorld__6CActorCFv(const CActor*);
const vector3& XAxis__6CLevelFv();
const vector3& YAxis__6CLevelFv();
const vector3& ZAxis__6CLevelFv();
int ContainsPoint__18CCollisionGeometryCFRC7vector3(const CCollisionGeometry*, const vector3&);
void fn_8011B3A8(CCollisionGeometry*, const vector3&);
void fn_8011D410(CCollisionGeometry*, const vector3&);
void fn_8011D4B0(CCollisionGeometry*, const vector3&);
float fn_8011C7CC(const CCollisionGeometry*, const vector3&);
const vector3& Position__9CPathNodeCFv(const CPathNode*);
vector3 UnitTangent__9CBasePathCFf(const CPath*, float);
int GetNextPosition__13CPathFollowerCFfP7vector3P10quaternionP7vector3(const CPath*, float, vector3*, quaternion*, vector3*);
int DoesDamageTo__16CDamageBehaviourCFRC6CActor(const CDamageBehaviour*, const CActor&);
void fn_80102210(CDamageBehaviour*, CActor&, CActor&, float);
const float& fn_0x8022DBB4(const float&, const float&);
void* __nw__FUi(unsigned);
RegionVector* fn_80244C1C(RegionVector*, const RegionAllocator&);
void fn_80244840(RegionVector*, int);
void fn_80244C44(RegionVector*, CRegion* const&);
extern void* _g_Game;
extern RegionStatistics lbl_8030A4B8;
extern const char lbl_802AD9C8[], lbl_802AD6A8[], lbl_802AD388[], lbl_802AD068[], lbl_802ACD48[], lbl_802ACA28[];

// Strings of the inline functions in x_debug.hpp.
extern const char lbl_80269390[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_802693BC[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_802693D8[] = "Filename not saved in release builds.";
extern const char lbl_80269400[] = "";

CRegion* fn_800EB6A0(CRegion*, const char*, const char*);
CRegion* fn_800EB760(CRegion*, const char*, const char*);
CRegion* fn_800EB8F4(CRegion*, const char*, const char*);
CRegion* CRegion_ctCylinder(CRegion*, const char*, const char*);
CRegion* fn_800EBC18(CRegion*, const char*, const char*, const char*);
void fn_800EB278(CRegion*);
CRegionScalarEffect* fn_800EB3B4(CRegionScalarEffect*);
CRegionSpatialEffect* fn_800EB3D8(CRegionSpatialEffect*);
CRegionPathEffect* fn_800EB414(CRegionPathEffect*);
}

RegionCount lbl_8030A0A0;

// 0x800EB094: reset the region count/peak when both arguments are set
void fn_800EB094(int a, int b) {
    if (a != 0 && b != 0xFFFF) {
        lbl_8030A0A0.count = 0;
        lbl_8030A0A0.peak = 0;
    }
}

// CRegion::CRegion, only used by the constructors below.
static inline void ConstructRegion(CRegion* self, const char* name, const char* a, const char* b) {
    __ct__6CActorFPCcPCcPCc_800BA2D4(self, name, a, b);
    self->methods = lbl_802AD9C8;
    fn_80244C1C(&self->negative, RegionAllocator());
    fn_80244C1C(&self->positive, RegionAllocator());
    fn_800EB3D8(&self->linear);
    fn_800EB3B4(&self->point);
    fn_800EB3D8(&self->axial);
    fn_800EB3D8(&self->planar);
    fn_800EB3D8(&self->circular);
    fn_800EB414(&self->path);
    fn_800EB278(self);
    lbl_8030A0A0.Increment();
}

extern "C" {
// CSphereRegion::Make
inline CRegion* fn_800EB0C4(const char* name, const char* a) { return fn_800EB6A0((CRegion*)__nw__FUi(sizeof(CRegion)), name, a); }
// CBoxRegion::Make
inline CRegion* fn_800EB104(const char* name, const char* a) { return fn_800EB760((CRegion*)__nw__FUi(sizeof(CRegion)), name, a); }
// CCylinderRegion::Make
inline CRegion* fn_800EB144(const char* name, const char* a) { return CRegion_ctCylinder((CRegion*)__nw__FUi(sizeof(CRegion)), name, a); }
// CComplexRegion::Make
inline CRegion* fn_800EB184(const char* name, const char* a, const char* b) { return fn_800EBC18((CRegion*)__nw__FUi(sizeof(CRegion)), name, a, b); }
// CSplitRegion::Make
inline CRegion* fn_800EB1CC(const char* name, const char* a) { return fn_800EB8F4((CRegion*)__nw__FUi(sizeof(CRegion)), name, a); }

// CRegion::~CRegion
inline void fn_800EB20C(CRegion* self, int flags) {
    self->methods = lbl_802AD9C8;
    lbl_8030A0A0.Decrement();
    fn_80244840(&self->positive, 2);
    fn_80244840(&self->negative, 2);
    __dt__6CActorFv(self, flags);
}

// CRegion::Initialize
inline void fn_800EB278(CRegion* self) {
    self->strength = 1.0f;
    self->mergedInto = 0;
    self->drag = 0.0f;
    self->appliesTo = 0;
    self->targetsItself = 0;
    self->rank = 0;
    self->rankPower = 0.0f;
    self->gravityFactor.Set(0.0f, 0.0f, 0.0f);
    self->addGravity.Clear();
    self->options = 128;
    SetCollision__6CActorFfi(self, 0.0f, 0);
    SetCollides__6CActorFi(self, 0);
}

// CRegion::Strength
inline float fn_800EB310(const CRegion* self) { return self->strength; }

// CRegion::SetStrength
inline void fn_800EB318(CRegion* self, float strength) { self->strength = strength; }

// CRegion::End
inline void fn_800EB320(CRegion* self) {
    if (self->mergedInto) LogWarning__5CGameFPCce(_g_Game, "Cannot remove merged region '%s'", self->name);
    else if (!self->negative.empty() || !self->positive.empty())
        LogWarning__5CGameFPCce(_g_Game, "Cannot remove region '%s' with positive/negative merged regions", self->name);
    else End__6CActorFv(self);
}

// CRegion::CRegionScalarEffect::CRegionScalarEffect
static inline CRegionScalarEffect* ConstructScalarEffect(CRegionScalarEffect* self) {
    self->type = 0;
    self->relative = 0;
    self->field = 0.0f;
    self->ramp = 0.0f;
    return self;
}
inline CRegionScalarEffect* fn_800EB3B4(CRegionScalarEffect* self) {
    self->type = 0;
    self->relative = 0;
    self->field = 0.0f;
    self->ramp = 0.0f;
    return self;
}

// CRegion::CRegionSpatialEffect::CRegionSpatialEffect
inline CRegionSpatialEffect* fn_800EB3D8(CRegionSpatialEffect* self) {
    self->type = 0;
    self->relative = 0;
    self->field.Clear();
    self->ramp.Clear();
    return self;
}

// CRegion::CRegionPathEffect::CRegionPathEffect
inline CRegionPathEffect* fn_800EB414(CRegionPathEffect* self) {
    ConstructScalarEffect(self);
    self->path = 0;
    self->inField = 0.0f;
    self->inRamp = 0.0f;
    self->inHorizontal = 0;
    return self;
}

extern const CProperty lbl_80269704[] = {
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
inline int fn_800EB44C(CRegion* self, CTextFileParser* parser) {
    int found = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, lbl_80269704)) found = 1;
    else if (fn_800C9194(self, parser)) found = 1;
    return found;
}

// CRegion::SetupPath
inline void CRegion_SetupPath(CRegion* self, CPath* path) {
    if (self->path.type) {
        self->path.path = path;
        fn_800D0284(self, 0);
        fn_800D0350(self, 0);
        fn_800785A0(self->path.path);
    } else fn_800D0454(self, path);
}

// CRegion::Setup
inline void CRegion_Setup(CRegion* self) {
    self->options = 128;
    Setup__6CActorFv(self);
    SetCollides__6CActorFi(self, 0);
    self->options = 128;
    self->field540 = 0;
    self->field544 = 0;
    SetCollides__6CActorFi(self, 0);
    if (self->appliesTo == 0) self->appliesTo = 1;
}

// CRegion::Merge
inline int fn_800EB584(CRegion* self, CActor& actor, int negative) {
    int merged = 0;
    if (actor.HasOptions(128)) {
        merged = 1;
        static_cast<CRegion&>(actor).mergedInto = self;
        fn_80244C44(negative ? &self->negative : &self->positive, static_cast<CRegion*>(&actor));
    }
    return merged;
}

// CRegion::SignedDistanceToBoundary
inline float fn_800EB5F4(const CRegion* self, const vector3& point) {
    return fn_8011C7CC(self->collision, LocalPosition__6CActorCFRC7vector3(self, point));
}

// CRegion::FirstFluidRegion
inline CRegion* fn_800EB638(const RegionQuickVector& regions) {
    CRegion* fluid = 0;
    for (CRegion** region = regions.first; !fluid && region != regions.last; ++region) {
        CRegion* candidate = *region;
        if (candidate->Density() > 0.0f) fluid = candidate;
    }
    return fluid;
}

// 0x800E8A5C CRegion::ContainsPoint
int ContainsPoint__7CRegionCFRC7vector3(const CRegion* self, const vector3& point) {
    int inside = 0;
    if (self->collides) {
        ++lbl_8030A4B8.regionTests;
        int excluded = 0;
        for (unsigned i = 0; !excluded && i < self->positive.size(); ++i)
            excluded = ContainsPoint__7CRegionCFRC7vector3(self->positive[i], point);
        if (!excluded) {
            for (unsigned i = 0; !inside && i < self->negative.size(); ++i)
                inside = ContainsPoint__7CRegionCFRC7vector3(self->negative[i], point);
            if (!inside)
                inside = ContainsPoint__18CCollisionGeometryCFRC7vector3(self->collision, LocalPosition__6CActorCFRC7vector3(self, point));
        }
    }
    return inside;
}
}

extern "C" {
// CSphereRegion::Setup
void fn_800EAF24(CRegion* self) {
    SetCollision__6CActorFfi(self, 0.0f, 0);
    CRegion_Setup(self);
    if (self->Size().x == self->Size().y && self->Size().x == self->Size().z) SetCollision__6CActorFfi(self, self->Size().x * 0.5f, 1);
    else {
        SetCollision__6CActorFfi(self, Max(Max(self->Size().x, self->Size().y), self->Size().z) * 0.5f, 0);
        fn_8011D410(self->collision, vector3(self->Size().x * 0.5f, self->Size().y * 0.5f, self->Size().z * 0.5f));
    }
    fn_800D2FEC(self, 1.0f, 1.0f, 1.0f);
    SetCollides__6CActorFi(self, 0);
}

// String of the inline functions that wait for a resource.
extern const char lbl_80269A58[] = "Blocking on an async load for CRC=%x.\n";

// CSphereRegion::CSphereRegion
inline CRegion* fn_800EB6A0(CRegion* self, const char* name, const char* a) {
    ConstructRegion(self, name, a, 0);
    self->methods = lbl_802AD6A8;
    return self;
}

// CBoxRegion::CBoxRegion
inline CRegion* fn_800EB760(CRegion* self, const char* name, const char* a) {
    ConstructRegion(self, name, a, 0);
    self->methods = lbl_802AD388;
    return self;
}

// CBoxRegion::Setup
inline void fn_800EB820(CRegion* self) {
    CRegion_Setup(self);
    SetCollision__6CActorFfi(self, 0.0f, 0);
    float x = self->Size().x, y = self->Size().y, z = self->Size().z;
    fn_8011B3A8(self->collision, vector3(x, y, z));
    fn_800D2FEC(self, 1.0f, 1.0f, 1.0f);
    SetCollides__6CActorFi(self, 0);
}

// CSplitRegion::CSplitRegion
inline CRegion* fn_800EB8F4(CRegion* self, const char* name, const char* a) {
    ConstructRegion(self, name, a, 0);
    self->methods = lbl_802ACA28;
    return self;
}

// CSplitRegion::Setup
inline void fn_800EB9B4(CRegion* self) {
    fn_800EB820(self);
}

// CCylinderRegion::CCylinderRegion
inline CRegion* CRegion_ctCylinder(CRegion* self, const char* name, const char* a) {
    ConstructRegion(self, name, a, 0);
    self->methods = lbl_802AD068;
    return self;
}

// CCylinderRegion::Setup
inline void fn_800EBB44(CRegion* self) {
    CRegion_Setup(self);
    SetCollision__6CActorFfi(self, 0.0f, 0);
    float x = self->Size().x, y = self->Size().y, z = self->Size().z;
    fn_8011D4B0(self->collision, vector3(x, y, z));
    fn_800D2FEC(self, 1.0f, 1.0f, 1.0f);
    SetCollides__6CActorFi(self, 0);
}

// CComplexRegion::CComplexRegion
inline CRegion* fn_800EBC18(CRegion* self, const char* name, const char* a, const char* b) {
    ConstructRegion(self, name, a, b);
    self->methods = lbl_802ACD48;
    return self;
}

// CComplexRegion::Setup
inline void fn_800EBCD4(CRegion* self) {
    CRegion_Setup(self);
    SetCollides__6CActorFi(self, 0);
}
}
