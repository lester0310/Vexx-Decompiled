// Vexx (GJXP51) - follow camera behavior, terrain avoidance cone, space probe and shadow camera
// Range: 0x80213BB0 - 0x80218608
#include "game/x_vector.hpp"
#include "game/follow_camera_parameters.hpp"

extern "C" {
float x_sqrt__Ff(float);
float x_1oversqrt__Ff(float);
float x_cos__Ff(float);
float x_tan__Ff(float);
float x_atan__Ff(float);
float x_acos__Ff(float);
void x_sincos__FfRfRf(float angle, float& sine, float& cosine);
float x_ModAngle__Ff(float);
int x_strcmp__FPCcT0(const char*, const char*);
int x_sprintf__FPcPCce(char* out, const char* format, ...);
void __builtin_delete(void*);
}

inline float Absolute(float value) { return value < 0.0f ? -value : value; }

struct vector3 {
    float x, y, z;
    vector3() {}
    vector3(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}
    void Set(float x_, float y_, float z_) {
        x = x_;
        y = y_;
        z = z_;
    }
    void SetZero() { x = y = z = 0.0f; }
    vector3& operator+=(const vector3& other) {
        x += other.x;
        y += other.y;
        z += other.z;
        return *this;
    }
    vector3& operator-=(const vector3& other) {
        x -= other.x;
        y -= other.y;
        z -= other.z;
        return *this;
    }
    vector3& operator*=(float scale) {
        x *= scale;
        y *= scale;
        z *= scale;
        return *this;
    }
    vector3& operator/=(float divisor) { return *this *= 1.0f / divisor; }
    float Dot(const vector3& other) const { return x * other.x + y * other.y + z * other.z; }
    float LengthSquared() const { return x * x + y * y + z * z; }
    float Length() const { return x_sqrt__Ff(LengthSquared()); }
    vector3 Cross(const vector3& other) const {
        return vector3(y * other.z - z * other.y, z * other.x - x * other.z, x * other.y - y * other.x);
    }
    // Scales to a given length; a zero vector stays zero.
    void SetLength(float length) {
        float current = Length();
        *this *= current > 0.0f ? length / current : 0.0f;
    }
    // Scales a very short vector up before the second try. Returns 0 when there is no direction.
    int Normalize() {
        float square = LengthSquared();
        float scale;
        if (square >= 1e-7f) {
            scale = x_1oversqrt__Ff(square);
            *this *= scale;
            return 1;
        }
        float bigX = x * 1e6f;
        float bigY = y * 1e6f;
        float bigZ = z * 1e6f;
        square = bigX * bigX + bigY * bigY + bigZ * bigZ;
        if (square >= 1e-7f) {
            scale = x_1oversqrt__Ff(square);
            Set(bigX * scale, bigY * scale, bigZ * scale);
            return 1;
        }
        return 0;
    }
};
inline vector3 operator+(const vector3& a, const vector3& b) { return vector3(a.x + b.x, a.y + b.y, a.z + b.z); }
inline vector3 operator-(const vector3& a, const vector3& b) { return vector3(a.x - b.x, a.y - b.y, a.z - b.z); }
inline vector3 operator-(const vector3& a) { return vector3(-a.x, -a.y, -a.z); }
inline void Reverse(vector3& out, const vector3& a) { out = -a; }
inline vector3 operator*(const vector3& a, float scale) { return vector3(a.x * scale, a.y * scale, a.z * scale); }
inline vector3 operator/(const vector3& a, float divisor) { return a * (1.0f / divisor); }

struct quaternion {
    float x, y, z, w;
    quaternion() {}
    quaternion(const vector3& axis, float angle) {
        float sine, cosine;
        x_sincos__FfRfRf(angle * 0.5f, sine, cosine);
        w = cosine;
        x = axis.x * sine;
        y = axis.y * sine;
        z = axis.z * sine;
    }
    void Set(const vector3& axis, float angle) {
        float sine, cosine;
        x_sincos__FfRfRf(angle * 0.5f, sine, cosine);
        w = cosine;
        x = axis.x * sine;
        y = axis.y * sine;
        z = axis.z * sine;
    }
};
inline vector3 operator*(const quaternion& q, const vector3& v) {
    vector3 axis(q.x, q.y, q.z);
    vector3 once, twice;
    once = axis.Cross(v);
    twice = axis.Cross(once);
    once *= 2.0f * q.w;
    twice *= 2.0f;
    axis = v + once;
    axis += twice;
    return axis;
}

struct matrix4 {
    float m[4][4];
};

class view {
public:
    int unknown0[110];
    view();
    ~view();
};

struct xcolor {
    unsigned char r, g, b, a;
    void Set(unsigned char r_, unsigned char g_, unsigned char b_, unsigned char a_ = 255) {
        a = a_;
        r = r_;
        g = g_;
        b = b_;
    }
    xcolor(unsigned char r_, unsigned char g_, unsigned char b_, unsigned char a_ = 255) {
        a = a_;
        r = r_;
        g = g_;
        b = b_;
    }
};
// The debug branches below still build their colours, points and text, but the drawing itself is not in this version.

struct bbox {
    vector3 low, high;
    void Set(const vector3& center, float radius) {
        low.x = center.x - radius;
        low.y = center.y - radius;
        low.z = center.z - radius;
        high.x = center.x + radius;
        high.y = center.y + radius;
        high.z = center.z + radius;
    }
};
class CActor;
class CLevel;
// Array with room for a fixed number of items.
template <class T, int kSize> struct FixedVector {
    T* first;
    T* last;
    T* capacity;
    T items[kSize];
    FixedVector() {
        first = items;
        last = first;
        capacity = first + kSize;
    }
};
struct CCollisionSubspace {
    bbox box;
    FixedVector<CActor*, 1000> actors;      // 24
    bbox& Box() { return box; }
};
#include "game/collision_record.hpp"

#include "game/level.hpp"
struct CLightManager {
    int unknown0[2];
    x_std::vector<void*> lights;            // 8
};
struct ActorBounds {
    int unknown0[3];
    vector3 size;                           // 12
};

extern "C" {
const void* Refresh__6CActorCFv(const CActor*);
void SetPosition__6CActorFRC7vector3(CActor*, const vector3&);
vector3 WorldDirection__6CActorCFRC7vector3(const CActor*, const vector3&);
const ActorBounds* Bounds__6CActorCFv(const CActor*);
void __dt__6CActorFv(void*, int);
int FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionRC18CCollisionSubspacePC6CActoriRC7vector3RC7vector3f(const CLevel*, CCollision&, const CCollisionSubspace&, const CActor*, int mask, const vector3& from, const vector3& move, float radius);
int FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(
    const CLevel*, CCollision&, const CActor*, int mask, const vector3& from, const vector3& move, float radius);
void SetActors__18CCollisionSubspaceFRC6CLeveli(CCollisionSubspace&, const CLevel&, int mask);
vector3 SourcePosition__10CCollisionCFv(const CCollision*);
}

class CActor {
public:
    char unknown0[41];
    unsigned char unknown41;
    char unknown42[4];
    unsigned char visible;                  // 46
    char unknown47;
    unsigned char deleted;                  // 48
    char unknown49;
    unsigned char viewDirty;                // 50
    char unknown51[21];
    vector3 position;                       // 72
    char unknown84[4];
    CLevel* level;                          // 88
    char unknown92[32];
    CActor* parent;                         // 124
    char unknown128[480];
    // 608: table of virtual functions
#define SLOT(n) virtual void Slot##n();
    SLOT(1) SLOT(2) SLOT(3) SLOT(4)
    virtual void PreRender();               // 5
    SLOT(6) SLOT(7) SLOT(8) SLOT(9)
    SLOT(10) SLOT(11) SLOT(12) SLOT(13) SLOT(14) SLOT(15) SLOT(16) SLOT(17) SLOT(18) SLOT(19)
    SLOT(20) SLOT(21) SLOT(22) SLOT(23) SLOT(24) SLOT(25) SLOT(26) SLOT(27) SLOT(28) SLOT(29)
    SLOT(30) SLOT(31) SLOT(32) SLOT(33) SLOT(34) SLOT(35) SLOT(36) SLOT(37) SLOT(38) SLOT(39)
    SLOT(40) SLOT(41) SLOT(42) SLOT(43) SLOT(44) SLOT(45) SLOT(46) SLOT(47) SLOT(48) SLOT(49)
    SLOT(50) SLOT(51) SLOT(52) SLOT(53) SLOT(54) SLOT(55) SLOT(56) SLOT(57) SLOT(58) SLOT(59)
    SLOT(60) SLOT(61) SLOT(62) SLOT(63) SLOT(64) SLOT(65) SLOT(66) SLOT(67) SLOT(68) SLOT(69)
    SLOT(70) SLOT(71) SLOT(72) SLOT(73) SLOT(74) SLOT(75) SLOT(76) SLOT(77) SLOT(78) SLOT(79)
    SLOT(80) SLOT(81) SLOT(82) SLOT(83) SLOT(84) SLOT(85) SLOT(86) SLOT(87) SLOT(88) SLOT(89)
    SLOT(90) SLOT(91)
    virtual vector3 FollowPosition();       // 92
    SLOT(93) SLOT(94) SLOT(95) SLOT(96)
    virtual void PlaceView(const void* parent);     // 97
};
class CCamera : public CActor {
public:
    int unknown612;
    view world;                             // 616
    view& View() {
        if (viewDirty) {
            PlaceView(parent ? Refresh__6CActorCFv(parent) : 0);
            viewDirty = 0;
        }
        return world;
    }
};

struct safe_ptr {
    int words[3];
};
extern "C" CActor* __opP6CActor__Ct8safe_ptr1Z6CActor(const safe_ptr*);

// An actor that the camera follows, with the way to do it.
struct ActorToFollowInfo {
    int words[3];
    float time;                             // 12
    vector3 position;                       // 16
    int removed;                            // 28
};
struct FollowMap {
    int words[9];
};

// Rays from a camera to a ring of points around what it looks at.
class CTerrainAvoidanceCone {
public:
    const CLevel* level;
    vector3 apex;                           // 4
    vector3 base;                           // 16
    float baseRadius;                       // 28
    float apexRadius;                       // 32
    int againstTerrain;                     // 36
    int unshifted;                          // 40
    int count;                              // 44
    vector3 points[32];                     // 48
    int debug;                              // 432
    int mask;                               // 436
    CTerrainAvoidanceCone();
};

class CFreeFollowCameraBehavior : public CActor {
public:
    char unknown612[52];
    int debug;                              // 664
    char unknown668[92];
    float unknown760;
    float unknown764;
    char unknown768[4];
    float heightOffset;                     // 772
    int yawWanted;                          // 776
    float desiredYaw;                       // 780
    unsigned int yawFlags;                  // 784
    char unknown788[292];
    float unknown1080;
    int maintainingRelativeVector;          // 1084
    vector3 relativeVector;                 // 1088
    float relativeDistance;                 // 1100
    float unknown1104;
    float unknown1108;
    float unknown1112;
    float unknown1116;
    float unknown1120;
    int maintainingLookatVector;            // 1124
    vector3 lookatVector;                   // 1128
    char unknown1140[16];
    float unknown1156;
    float unknown1160;
    float unknown1164;
    float unknown1168;
    float distanceBelow;                    // 1172
    float distanceAbove;                    // 1176
    float unknown1180;
    float unknown1184;
    float unknown1188;
    float unknown1192;
    float unknown1196;
    char unknown1200[12];
    CTerrainAvoidanceCone cone;             // 1212
    float unknown1652;
    char unknown1656[32];
    float unknown1688;
    char unknown1692[4];
    vector3 lookatPrevious;                 // 1696
    vector3 lookatCurrent;                  // 1708
    FollowMap followed;                     // 1720
    float followBlend;                      // 1756
    char unknown1760[16];
    int fixedHeight;                        // 1776
    char unknown1780[24];
    float unknown1804;
    char unknown1808[4];
    float unknown1812;
    float unknown1816;
};

// The camera of a player.
class CThirdPersonCamera : public CCamera {
public:
    char unknown1056[300];
    vector3 lookatPoint;                    // 1356
    char unknown1368[108];
    unsigned int flags;                     // 1476
    char unknown1480[304];
    safe_ptr focusActor;                    // 1784
    vector3 LookatPoint() const { return lookatPoint; }
};

struct BlockPool {
    int words[5];
};
typedef x_std::vector<vector3> PointList;
typedef x_std::vector<float> DistanceList;
// A list whose constructor and destructor are calls: __ct__Q25x_std46vector_7vector3_Q25x_std19allocator_7vector3__FRCQ25x_std19allocator_7vector3_ and __dt__Q25x_std46vector_7vector3_Q25x_std19allocator_7vector3__Fv.
struct LocalPointList : PointList {
    LocalPointList(const x_std::allocator& allocator = x_std::allocator());
    ~LocalPointList();
};

extern "C" {
CThirdPersonCamera* GetThirdPersonCamera__15CCameraBehaviorCFv(const CActor*);     // GetThirdPersonCamera__15CCameraBehaviorCFv
CThirdPersonCamera* Camera__15CCameraBehaviorCFv(const CActor*);     // Camera__15CCameraBehaviorCFv
vector3 FocusActorPosition__18CThirdPersonCameraCFv(const CActor*);                 // FocusActorPosition__18CThirdPersonCameraCFv
float Radius3__25CFreeFollowCameraBehaviorCFv(const CActor*);                   // Radius3__25CFreeFollowCameraBehaviorCFv
void TurnOn__15CCameraBehaviorFv(CActor*);
void Setup__15CCameraBehaviorFv(CActor*);
void FloatBlend__FffRffi(float current, float target, float& result, float rate, int ticks);    // FloatBlend__FffRffi

void push_back__Q25x_std46vector_7vector3_Q25x_std19allocator_7vector3__FRC7vector3(PointList*, const vector3&);       // push_back
void reserve__Q25x_std46vector_7vector3_Q25x_std19allocator_7vector3__FUi(PointList*, unsigned int);         // reserve
void clear__Q25x_std46vector_7vector3_Q25x_std19allocator_7vector3__Fv(PointList*);
void push_back__Q25x_std32vector_f_Q25x_std12allocator_f__FRCf(DistanceList*, const float&);      // push_back
void reserve__Q25x_std32vector_f_Q25x_std12allocator_f__FUi(DistanceList*, unsigned int);      // reserve
void clear__Q25x_std32vector_f_Q25x_std12allocator_f__Fv(DistanceList*);                    // clear
void fn_8022F88C(DistanceList*, int) __asm__("__dt__Q25x_std32vector_f_Q25x_std12allocator_f__Fv");

void fn_8020860C(BlockPool*, int size, int count);
void fn_80208640(BlockPool*, int);
void* fn_802086A8(BlockPool*);
void fn_802087C0(BlockPool*, void*);

ActorToFollowInfo* fn_80256E10(FollowMap*, CActor*);
ActorToFollowInfo* fn_802569C0(FollowMap*, CActor*);
int fn_80256E74(FollowMap*, CActor*);
int FollowMap_size(const FollowMap*);
void fn_80256D48(FollowMap*, int);

extern PointList lbl_8031F4A4;                      // directions of the dome
extern DistanceList lbl_8031F4B4;                   // distances of the dome points
extern BlockPool lbl_8031F4C4;                      // memory of the behaviors
extern int m_dynamic_cast_info__25CFreeFollowCameraBehavior[];
extern int kCollisionAvoidanceTypes;                            // collision mask of the occlusion test
extern int lbl_802A80FC;                            // the dome is made
extern float lbl_802A63D4;                          // radius of the occlusion test
extern const char __vt__25CFreeFollowCameraBehavior[];
extern const char __vt__15CCameraBehavior[];
extern const float lbl_8028A8F4;
}

inline void SetFunctionTable(CActor* self, const char* table) { *reinterpret_cast<const char**>(reinterpret_cast<char*>(self) + 608) = table; }

inline void DestroyPoints(PointList& points) {
    clear__Q25x_std46vector_7vector3_Q25x_std19allocator_7vector3__Fv(&points);
    x_std::deallocate(points.first);
}

inline void Place(CActor* actor, const vector3& position) { SetPosition__6CActorFRC7vector3(actor, position); }

extern "C" {
// 0x80213BB0
void MaintainVectorRelativeToFocusActor__25CFreeFollowCameraBehaviorFRC7vector3fff(
    CFreeFollowCameraBehavior* self, const vector3& relative, float a, float b, float c) {
    self->maintainingRelativeVector = 1;
    self->relativeVector = relative;
    self->relativeDistance = self->relativeVector.Length();
    self->unknown1108 = b;
    self->unknown1104 = a;
    self->unknown1116 = c;
    self->unknown1120 = lbl_8028A8F4;
    if (!self->relativeVector.Normalize())
        self->relativeVector.Set(lbl_8028A8F4, lbl_8028A8F4, 1.0f);
    self->unknown1112 = lbl_8028A8F4;
}

// 0x80213D3C
void MaintainLookatVectorRelativeToFocusActor__25CFreeFollowCameraBehaviorFRC7vector3(CFreeFollowCameraBehavior* self, const vector3& relative) {
    self->maintainingLookatVector = 1;
    self->lookatVector = relative;
    if (!self->lookatVector.Normalize())
        self->lookatVector.Set(0.0f, 0.0f, -1.0f);
}

// 0x80213E78: DesiredLookatMaintainingRelativeVector
vector3 DesiredLookatMaintainingRelativeVector__25CFreeFollowCameraBehaviorFv(const CFreeFollowCameraBehavior* self) {
    vector3 lookat;
    if (!__opP6CActor__Ct8safe_ptr1Z6CActor(&GetThirdPersonCamera__15CCameraBehaviorCFv(self)->focusActor)) {
        lookat = GetThirdPersonCamera__15CCameraBehaviorCFv(self)->LookatPoint();
    } else {
        const CActor* focus = __opP6CActor__Ct8safe_ptr1Z6CActor(&GetThirdPersonCamera__15CCameraBehaviorCFv(self)->focusActor);
        vector3 direction = WorldDirection__6CActorCFRC7vector3(focus, self->lookatVector);
        direction.SetLength(1.0f);
        lookat = direction;
        lookat += focus->position;
    }
    return lookat;
}

// 0x80214008: GenerateGeodesicFacePoints
void GenerateGeodesicFacePoints__FRC7vector3RC7vector3RC7vector3RQ25x_std46vector_7vector3_Q25x_std19allocator_7vector3__i(const vector3& a, const vector3& b, const vector3& c, PointList& points, int depth) {
    vector3 ab1 = (b - a) / 3.0f + a;
    vector3 ab2 = (b - a) / 3.0f + ab1;
    vector3 bc1 = (c - b) / 3.0f + b;
    vector3 bc2 = (c - b) / 3.0f + bc1;
    vector3 ac1 = (c - a) / 3.0f + a;
    vector3 ac2 = (c - a) / 3.0f + ac1;
    vector3 center = (a + b + c) / 3.0f;
    push_back__Q25x_std46vector_7vector3_Q25x_std19allocator_7vector3__FRC7vector3(&points, ab1);
    push_back__Q25x_std46vector_7vector3_Q25x_std19allocator_7vector3__FRC7vector3(&points, ab2);
    push_back__Q25x_std46vector_7vector3_Q25x_std19allocator_7vector3__FRC7vector3(&points, bc1);
    push_back__Q25x_std46vector_7vector3_Q25x_std19allocator_7vector3__FRC7vector3(&points, bc2);
    push_back__Q25x_std46vector_7vector3_Q25x_std19allocator_7vector3__FRC7vector3(&points, ac1);
    push_back__Q25x_std46vector_7vector3_Q25x_std19allocator_7vector3__FRC7vector3(&points, ac2);
    push_back__Q25x_std46vector_7vector3_Q25x_std19allocator_7vector3__FRC7vector3(&points, center);
    if (depth > 0) {
        GenerateGeodesicFacePoints__FRC7vector3RC7vector3RC7vector3RQ25x_std46vector_7vector3_Q25x_std19allocator_7vector3__i(a, ab1, ac1, points, depth - 1);
        GenerateGeodesicFacePoints__FRC7vector3RC7vector3RC7vector3RQ25x_std46vector_7vector3_Q25x_std19allocator_7vector3__i(b, bc1, ab2, points, depth - 1);
        GenerateGeodesicFacePoints__FRC7vector3RC7vector3RC7vector3RQ25x_std46vector_7vector3_Q25x_std19allocator_7vector3__i(c, ac2, bc2, points, depth - 1);
        GenerateGeodesicFacePoints__FRC7vector3RC7vector3RC7vector3RQ25x_std46vector_7vector3_Q25x_std19allocator_7vector3__i(center, ab1, ab2, points, depth - 1);
        GenerateGeodesicFacePoints__FRC7vector3RC7vector3RC7vector3RQ25x_std46vector_7vector3_Q25x_std19allocator_7vector3__i(center, ab2, bc1, points, depth - 1);
        GenerateGeodesicFacePoints__FRC7vector3RC7vector3RC7vector3RQ25x_std46vector_7vector3_Q25x_std19allocator_7vector3__i(center, bc1, bc2, points, depth - 1);
        GenerateGeodesicFacePoints__FRC7vector3RC7vector3RC7vector3RQ25x_std46vector_7vector3_Q25x_std19allocator_7vector3__i(center, bc2, ac2, points, depth - 1);
        GenerateGeodesicFacePoints__FRC7vector3RC7vector3RC7vector3RQ25x_std46vector_7vector3_Q25x_std19allocator_7vector3__i(center, ac2, ac1, points, depth - 1);
        GenerateGeodesicFacePoints__FRC7vector3RC7vector3RC7vector3RQ25x_std46vector_7vector3_Q25x_std19allocator_7vector3__i(center, ac1, ab1, points, depth - 1);
    }
}

// 0x8021439C: GenerateGeodesicDomePoints
PointList& GenerateGeodesicDomePoints__Fv() {
    if (!lbl_802A80FC) {
        LocalPointList points;
        reserve__Q25x_std46vector_7vector3_Q25x_std19allocator_7vector3__FUi(&points, 1000);
        quaternion turn(vector3(0.0f, 1.0f, 0.0f), 2.09439516f);
        vector3 a(0.0f, 0.0f, 1.0f / x_cos__Ff(2.09439516f * 0.5f));
        vector3 b = turn * a;
        vector3 c = turn * b;
        push_back__Q25x_std46vector_7vector3_Q25x_std19allocator_7vector3__FRC7vector3(&points, a);
        push_back__Q25x_std46vector_7vector3_Q25x_std19allocator_7vector3__FRC7vector3(&points, b);
        push_back__Q25x_std46vector_7vector3_Q25x_std19allocator_7vector3__FRC7vector3(&points, c);
        GenerateGeodesicFacePoints__FRC7vector3RC7vector3RC7vector3RQ25x_std46vector_7vector3_Q25x_std19allocator_7vector3__i(a, b, c, points, 2);
        float limit = x_cos__Ff(0.52359879f);
        vector3 up(0.0f, 1.0f, 0.0f);
        reserve__Q25x_std46vector_7vector3_Q25x_std19allocator_7vector3__FUi(&lbl_8031F4A4, points.size());
        for (unsigned int i = 0; i < points.size(); ++i) {
            float square = points[i].LengthSquared();
            if (square <= 1.0f) {
                vector3 direction(points[i].x, x_sqrt__Ff(1.0f - square), points[i].z);
                if (direction.Dot(up) < limit)
                    push_back__Q25x_std46vector_7vector3_Q25x_std19allocator_7vector3__FRC7vector3(&lbl_8031F4A4, direction);
            }
        }
        lbl_802A80FC = 1;
    }
    return lbl_8031F4A4;
}

// 0x802148B0: NewBruteForceOcclusionResolution
vector3 NewBruteForceOcclusionResolution__25CFreeFollowCameraBehaviorFv(CFreeFollowCameraBehavior* self) {
    vector3 focus = FocusActorPosition__18CThirdPersonCameraCFv(GetThirdPersonCamera__15CCameraBehaviorCFv(self));
    float radius = Radius3__25CFreeFollowCameraBehaviorCFv(self);
    CCollisionSubspace space;
    space.Box().Set(focus, radius);
    SetActors__18CCollisionSubspaceFRC6CLeveli(space, *self->level, kCollisionAvoidanceTypes);
    CCollision collision;
    vector3 camera = GetThirdPersonCamera__15CCameraBehaviorCFv(self)->position;
    PointList& points = GenerateGeodesicDomePoints__Fv();
    int casts = 0;
    clear__Q25x_std32vector_f_Q25x_std12allocator_f__Fv(&lbl_8031F4B4);
    reserve__Q25x_std32vector_f_Q25x_std12allocator_f__FUi(&lbl_8031F4B4, points.size());
    {
        vector3 offset = focus - camera;
        for (unsigned int i = 0; i < points.size(); ++i)
            push_back__Q25x_std32vector_f_Q25x_std12allocator_f__FRCf(&lbl_8031F4B4, (points[i] * radius + offset).LengthSquared());
        for (unsigned int i = 0; i < points.size() - 1; ++i) {
            float nearest = lbl_8031F4B4[i];
            for (unsigned int j = i + 1; j < points.size(); ++j) {
                float distance = lbl_8031F4B4[j];
                if (nearest > distance) {
                    lbl_8031F4B4[i] = distance;
                    lbl_8031F4B4[j] = nearest;
                    nearest = distance;
                    vector3 point = points[i];
                    points[i] = points[j];
                    points[j] = point;
                }
            }
        }
    }
    vector3 best = camera;
    float bestSquare = 0.0f;
    int clear = 0;
    for (unsigned int i = 0; i < points.size(); ++i) {
        vector3 offset = points[i] * radius;
        vector3 target = offset + focus;
        float square = radius * radius;
        ++casts;
        if (FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionRC18CCollisionSubspacePC6CActoriRC7vector3RC7vector3f(self->level, collision, space, 0, kCollisionAvoidanceTypes, focus, offset, lbl_802A63D4)) {
            target = SourcePosition__10CCollisionCFv(&collision);
            square = (target - focus).LengthSquared();
            if (self->debug) {
                xcolor lineColor(0, 255, 255);
            }
            if (square > bestSquare) {
                bestSquare = square;
                best = target;
            }
        } else {
            if (self->debug) {
                xcolor lineColor(0, 255, 255);
            }
            ++casts;
            clear = !FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionRC18CCollisionSubspacePC6CActoriRC7vector3RC7vector3f(self->level, collision, space, 0, kCollisionAvoidanceTypes, camera, target - camera, lbl_802A63D4);
            if (square > bestSquare || clear) {
                bestSquare = square;
                best = target;
                if (clear)
                    break;
            }
        }
    }
    if (self->debug) {
        xcolor color(255, 0, 255);
        char text[32];
        x_sprintf__FPcPCce(text, "RayCasts: %d", casts);
    }
    if (clear)
        return best;
    Place(self, best);
    Camera__15CCameraBehaviorCFv(self)->flags |= 4;
    Camera__15CCameraBehaviorCFv(self)->flags |= 8;
    return vector3(0.0f, 0.0f, 0.0f);
}

// Constants that no function here reads: they belong to functions that the original linker removed, and to the
// inline functions in x_debug.hpp. The same holds for the other unused lbl_ constants below.
extern const char lbl_8028A94C[] = "Blocking on an async load for CRC=%x.\n";
extern const float lbl_8028A974[] = {0.0f, 0.0f};

// 0x80214F74: makes and destroys the globals above
void fn_80214F74(int initialize, int priority) {
    if (priority == 65535) {
        if (initialize) {
            lbl_8031F4A4.init();
            lbl_8031F4B4.init();
            fn_8020860C(&lbl_8031F4C4, 1824, 3);
        } else {
            fn_80208640(&lbl_8031F4C4, 2);
            fn_8022F88C(&lbl_8031F4B4, 2);
            DestroyPoints(lbl_8031F4A4);
        }
    }
}

// 0x80215058: type of the behavior
int* dynamic_cast_info__25CFreeFollowCameraBehaviorCFv() { return m_dynamic_cast_info__25CFreeFollowCameraBehavior; }

void fn_80215580(void* memory);

// 0x80215064: destructor
void __dt__25CFreeFollowCameraBehaviorFv(CFreeFollowCameraBehavior* self, int flags) {
    SetFunctionTable(self, __vt__25CFreeFollowCameraBehavior);
    fn_80256D48(&self->followed, 0);
    SetFunctionTable(self, __vt__15CCameraBehavior);
    __dt__6CActorFv(self, 0);
    if (flags & 1)
        fn_80215580(self);
}

// 0x802150D0
void CFreeFollowCameraBehavior__ZeroPreviousMovementsArray(CFreeFollowCameraBehavior*) {}

// 0x802150D4: starts to follow an actor too
int AddActorToKeepInView__25CFreeFollowCameraBehaviorFP6CActoriii(CFreeFollowCameraBehavior* self, CActor* actor, int a, int b, int c) {
    int added = 0;
    if (!actor->deleted) {
        ActorToFollowInfo* info = fn_80256E10(&self->followed, actor);
        if (!info) {
            info = fn_802569C0(&self->followed, actor);
            info->removed = 0;
            info->words[0] = a;
            info->words[1] = b;
            info->words[2] = c;
            info->time = 0.0f;
            info->position = actor->FollowPosition();
            added = 1;
        } else if (info->removed) {
            info->removed = 0;
            info->time = 0.0f;
            info->position = actor->FollowPosition();
        }
        if (FollowMap_size(&self->followed) == 1)
            self->followBlend = 1.0f;
    }
    return added;
}

// 0x802151DC: stops to follow an actor
int RemoveActorToKeepInView__25CFreeFollowCameraBehaviorFP6CActor(CFreeFollowCameraBehavior* self, CActor* actor) {
    int removed = 0;
    if (fn_80256E74(&self->followed, actor)) {
        fn_80256E10(&self->followed, actor)->removed = 1;
        removed = 1;
    }
    if (FollowMap_size(&self->followed) == 0)
        self->followBlend = 0.0f;
    return removed;
}

extern const float lbl_8028A988[] = {0.0f, 0.1f, 0.1f};

// 0x80215258: -1 selects the default
void SetVerticalDifferenceRange__25CFreeFollowCameraBehaviorFff(CFreeFollowCameraBehavior* self, float a, float b) {
    if (a == -1.0f)
        a = lbl_8030A0DC.m_distanceBelow;
    if (b == -1.0f)
        b = lbl_8030A0DC.m_distanceAbove;
    self->unknown1180 = a;
    self->unknown1184 = b;
}

// 0x8021528C
void SetVerticalDifferenceRangeOverride__25CFreeFollowCameraBehaviorFff(CFreeFollowCameraBehavior* self, float a, float b) {
    self->unknown1188 = a;
    self->unknown1192 = b;
}

// 0x80215298
void SetDistanceBelowToBeginVerticalBlendSpeedRampUp__25CFreeFollowCameraBehaviorFf(CFreeFollowCameraBehavior* self, float a) {
    if (a == -1.0f)
        a = lbl_8030A0DC.m_value44;
    self->unknown1196 = a;
}

extern const float lbl_8028A99C = -1.0f;

// 0x802152B8
void SetControlRadii__25CFreeFollowCameraBehaviorFffff(CFreeFollowCameraBehavior* self, float a, float b, float c, float d) {
    if (a == -1.0f)
        a = lbl_8030A0DC.m_radius1;
    if (b == -1.0f)
        b = lbl_8030A0DC.m_radius2;
    if (c == -1.0f)
        c = lbl_8030A0DC.m_radius3;
    if (d == -1.0f)
        d = lbl_8030A0DC.m_radius4;
    self->unknown1156 = a;
    self->unknown1160 = b;
    self->unknown1164 = c;
    self->unknown1168 = d;
}

void fn_802153F8(CActor* self, const vector3& position);

extern const float lbl_8028A9A4[] = {0.1f, -1.0f};

// 0x80215314: TurnOn
void TurnOn__25CFreeFollowCameraBehaviorFv(CFreeFollowCameraBehavior* self) {
    TurnOn__15CCameraBehaviorFv(self);
    if (Camera__15CCameraBehaviorCFv(self))
        fn_802153F8(self, Camera__15CCameraBehaviorCFv(self)->position);
}

// 0x80215364
float DesiredYCoordinate__25CFreeFollowCameraBehaviorCFff(const CFreeFollowCameraBehavior* self, float height) {
    float result = height;
    if (self->fixedHeight)
        result = self->position.y;
    else
        result += (self->distanceBelow + self->distanceAbove) * 0.5f;
    return result + self->heightOffset;
}

void fn_802164CC(CTerrainAvoidanceCone* self, float radius, int unshifted, int count, int againstTerrain);

// 0x802153A0: Setup
void Setup__25CFreeFollowCameraBehaviorFv(CFreeFollowCameraBehavior* self) {
    Setup__15CCameraBehaviorFv(self);
    self->cone.level = self->level;
    fn_802164CC(&self->cone, 0.75f, 0, 3, 1);
    self->unknown41 = 126;
}

extern const float lbl_8028A9B4[] = {0.1f, -1.0f, 0.1f, 0.0f, 0.05f};

// 0x802153F8
void fn_802153F8(CActor* self, const vector3& position) { SetPosition__6CActorFRC7vector3(self, position); }

// 0x80215418
void FocusActorLanded__25CFreeFollowCameraBehaviorFv(CFreeFollowCameraBehavior* self) { self->unknown1080 = 0.0f; }

extern const float lbl_8028A9CC[] = {0.0f, 1.0f, 0.0f};

// 0x80215428
int fn_80215428(const CFreeFollowCameraBehavior* self) { return self->unknown764 != 0.0f && self->unknown760 == 0.0f; }

extern const float lbl_8028A9DC[] = {0.0f, 0.02f, 0.0174532924f, 0.2f, 0.0f, 0.1f};

// 0x80215458: SetDesiredYaw
void SetDesiredYaw__25CFreeFollowCameraBehaviorFfUi(CFreeFollowCameraBehavior* self, float yaw, unsigned int flags) {
    self->yawWanted = 1;
    self->desiredYaw = x_ModAngle__Ff(yaw);
    self->yawFlags = flags;
}

// 0x80215498
void HaltMaintainingRelativeVector__25CFreeFollowCameraBehaviorFv(CFreeFollowCameraBehavior* self) {
    self->maintainingRelativeVector = 0;
    self->relativeVector.SetZero();
}

// 0x802154BC
void HaltMaintainingLookatRelativeVector__25CFreeFollowCameraBehaviorFv(CFreeFollowCameraBehavior* self) {
    self->maintainingLookatVector = 0;
    self->lookatVector.SetZero();
    self->lookatPrevious = self->lookatCurrent;
}

// 0x80215500
void fn_80215500(CFreeFollowCameraBehavior* self) { FloatBlend__FffRffi(self->unknown1816, self->unknown1812, self->unknown1816, 0.1f, 1); }

// 0x8021553C
void fn_8021553C(CFreeFollowCameraBehavior* self, float value) { self->unknown1804 = value; }

// 0x80215544
void fn_80215544(CFreeFollowCameraBehavior* self) { self->unknown1688 = self->unknown1652 = 0.0f; }

extern const float lbl_8028AA04 = 0.0f;
extern const char lbl_8028AA08[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_8028AA34[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_8028AA50[40] = "Filename not saved in release builds.";

// 0x80215558: operator new
void* fn_80215558(unsigned int) { return fn_802086A8(&lbl_8031F4C4); }

// 0x80215580: operator delete
void fn_80215580(void* memory) { fn_802087C0(&lbl_8031F4C4, memory); }

// 0x802155AC
void fn_802155AC() { fn_80214F74(1, 65535); }

// 0x802155D8
void fn_802155D8() { fn_80214F74(0, 65535); }

// 0x80215604: GenerateLocalBasePoints
void GenerateLocalBasePoints__21CTerrainAvoidanceConeFv(CTerrainAvoidanceCone* self) {
    vector3 up(0.0f, 1.0f, 0.0f);
    quaternion turn;
    vector3 axis = self->apex;
    axis -= self->base;
    axis.Normalize();
    vector3 side;
    if (axis.y > 0.99f)
        side.Set(1.0f, 0.0f, 0.0f);
    else
        side = axis.Cross(up);
    vector3 cross = side.Cross(axis);
    vector3 spoke = cross;
    spoke.SetLength(self->baseRadius);
    float step = 360.0f / self->count;
    if (!self->unshifted) {
        turn.Set(axis, step * 0.5f * 0.0174532924f);
        spoke = turn * spoke;
    }
    self->points[0] = spoke;
    turn.Set(axis, step * 0.0174532924f);
    for (int i = 1; i < self->count; ++i) {
        spoke = turn * spoke;
        self->points[i] = spoke;
    }
}

// 0x80215CB8: BasePointsToWorldCoords
void BasePointsToWorldCoords__21CTerrainAvoidanceConeFv(CTerrainAvoidanceCone* self) {
    int i;
    if (self->againstTerrain) {
        CCollision collision;
        vector3 origin = self->base;
        vector3 target, move;
        CCollisionSubspace space;
        space.Box().Set(self->base, self->baseRadius);
        SetActors__18CCollisionSubspaceFRC6CLeveli(space, *self->level, 258);
        for (i = 0; i < self->count; ++i) {
            target = self->points[i];
            target += self->base;
            move = target;
            move -= origin;
            if (FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionRC18CCollisionSubspacePC6CActoriRC7vector3RC7vector3f(self->level, collision, space, 0, self->mask, origin, move, 0.05f))
                self->points[i] = SourcePosition__10CCollisionCFv(&collision);
            else
                self->points[i] += self->base;
        }
    } else {
        for (i = 0; i < self->count; ++i)
            self->points[i] += self->base;
    }
}

const float& max__H1Zf_5x_stdRCX01T1_RCX01(const float&, const float&);

// 0x80215F30: SideCasts. Returns the number of rays that hit nothing.
int SideCasts__21CTerrainAvoidanceConeFR7vector3(CTerrainAvoidanceCone* self, vector3& average) {
    average.SetZero();
    int misses = 0;
    CCollision collision;
    vector3 origin = self->apex;
    vector3 target, move;
    float length = (self->base - self->apex).Length();
    CCollisionSubspace space;
    space.Box().Set(self->base, max__H1Zf_5x_stdRCX01T1_RCX01(length, self->baseRadius));
    SetActors__18CCollisionSubspaceFRC6CLeveli(space, *self->level, self->mask);
    for (int i = 0; i < self->count; ++i) {
        if (self->apexRadius > 0.0f) {
            vector3 spoke = self->points[i];
            spoke -= self->apex;
            spoke.SetLength(self->apexRadius);
            origin = self->apex + spoke;
            if (self->debug) {
                xcolor lineColor(255, 255, 0);
            }
        }
        target = self->points[i];
        move = target;
        move -= origin;
        int hit = FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionRC18CCollisionSubspacePC6CActoriRC7vector3RC7vector3f(self->level, collision, space, 0, self->mask, origin, move, 0.0f);
        if (hit) {
            average += (self->points[i] - self->base) * collision.m_contact.m_fraction;
            const CCollision* contact = &collision;
            if (self->debug) {
                vector3 point = SourcePosition__10CCollisionCFv(contact);
                xcolor pointColor(255, 0, 255);
            }
        } else {
            ++misses;
            average += self->points[i] - self->base;
            if (self->debug) {
                xcolor pointColor(255, 255, 0);
            }
        }
        if (self->debug) {
            xcolor color(255, 255, 0);
            if (hit)
                color.Set(128, 128, 0);
        }
    }
    average += self->base;
    if (self->debug) {
        xcolor pointColor(0, 0, 255);
    }
    return misses;
}

struct GameSettings {
    int unknown0[5];
    int terrainMask;                        // 20
};
class CGame {
public:
    char unknown0[156];
    GameSettings* settings;                 // 156
    char unknown160[100];
    // 260: table of virtual functions
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual const char* Name();
};
extern CGame* _g_Game;

void Initialize__21CTerrainAvoidanceConeFv(CTerrainAvoidanceCone* self);

}

extern const char lbl_8028AAAC[] = "Blocking on an async load for CRC=%x.\n";

// 0x80216410
CTerrainAvoidanceCone::CTerrainAvoidanceCone() { Initialize__21CTerrainAvoidanceConeFv(this); }

extern "C" {
// 0x80216450
void Initialize__21CTerrainAvoidanceConeFv(CTerrainAvoidanceCone* self) {
    self->baseRadius = 1.0f;
    self->apexRadius = 0.0f;
    self->unshifted = 1;
    self->againstTerrain = 1;
    self->count = 0;
    self->debug = 0;
    self->mask = _g_Game->settings->terrainMask | 258;
    self->apex.SetZero();
    self->base.SetZero();
}

extern const float lbl_8028AADC = 0.0f;
extern const char lbl_8028AAE0[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_8028AB0C[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_8028AB28[40] = "Filename not saved in release builds.";
extern const int lbl_8028AB50 = 7;

// 0x802164BC: SetBaseRadius
void SetBaseRadius__21CTerrainAvoidanceConeFf(CTerrainAvoidanceCone* self, float radius) { self->baseRadius = radius; }

// 0x802164C4: SetApexRadius
void SetApexRadius__21CTerrainAvoidanceConeFf(CTerrainAvoidanceCone* self, float radius) { self->apexRadius = radius; }

// 0x802164CC
void fn_802164CC(CTerrainAvoidanceCone* self, float radius, int unshifted, int count, int againstTerrain) {
    self->baseRadius = radius;
    self->unshifted = unshifted;
    self->againstTerrain = againstTerrain;
    self->count = count;
}

// 0x802164E0: GetAverageBasePoint. Returns 0 when nothing is in the way, 1 when something is, 2 when all rays hit.
int GetAverageBasePoint__21CTerrainAvoidanceConeFR7vector3(CTerrainAvoidanceCone* self, vector3& average) {
    GenerateLocalBasePoints__21CTerrainAvoidanceConeFv(self);
    BasePointsToWorldCoords__21CTerrainAvoidanceConeFv(self);
    int misses = SideCasts__21CTerrainAvoidanceConeFR7vector3(self, average);
    int result;
    if (misses == 0)
        result = 2;
    else if (misses == self->count)
        result = 0;
    else
        result = 1;
    if (result != 2 && self->debug) {
        xcolor pointColor(0, 0, 0);
    }
    return result;
}
}

// A sphere that moves along its own axes until it touches something.
class CSpaceProbe {
public:
    const CLevel* level;
    float radius;                           // 4
    vector3 axes[3];                        // 8
    CCollision collision;                   // 44
    vector3 position;                       // 148
    vector3 movement;                       // 160
    int mask;                               // 172
    CSpaceProbe(const CLevel* level, float radius, int mask, const vector3& x, const vector3& y, const vector3& z);
};

extern "C" {
// 0x8021657C: MoveBy
int MoveBy__11CSpaceProbeFfff(CSpaceProbe* self, float x, float y, float z) {
    self->movement.SetZero();
    self->movement += self->axes[0] * x;
    self->movement += self->axes[1] * y;
    self->movement += self->axes[2] * z;
    int hit = FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(
        self->level, self->collision, 0, self->mask, self->position, self->movement, self->radius);
    if (!hit)
        self->position += self->movement;
    return !hit;
}

// 0x8021671C: MoveAsFarAsPossibleBy
int MoveAsFarAsPossibleBy__11CSpaceProbeFfff(CSpaceProbe* self, float x, float y, float z) {
    self->movement.SetZero();
    self->movement += self->axes[0] * x;
    self->movement += self->axes[1] * y;
    self->movement += self->axes[2] * z;
    int hit = FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(
        self->level, self->collision, 0, self->mask, self->position, self->movement, self->radius);
    if (!hit)
        self->position += self->movement;
    else if (self->collision.m_contact.m_fraction > 0.0f)
        self->position += self->movement * self->collision.m_contact.m_fraction;
    return !hit;
}
}

extern const char lbl_8028AB5C[] = "Blocking on an async load for CRC=%x.\n";
extern const char lbl_8028AB84[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_8028ABB0[] = "OS HALTED in DebugHalt()\n";

// 0x80216924
CSpaceProbe::CSpaceProbe(const CLevel* level_, float radius_, int mask_, const vector3& x, const vector3& y, const vector3& z)
 {
    level = level_;
    radius = radius_;
    mask = mask_;
    axes[0] = x;
    axes[1] = y;
    axes[2] = z;
}

extern "C" {
// 0x802169AC: WarpBy. Moves without a look at what is in the way.
void WarpBy__11CSpaceProbeFfff(CSpaceProbe* self, float x, float y, float z) {
    self->position += self->axes[0] * x;
    self->position += self->axes[1] * y;
    self->position += self->axes[2] * z;
}
}

class ShadowLight {
public:
    vector3 position;
    float strength;                         // 12
    ShadowLight();
};

class CShadowManager {
public:
    int empty;
    int unknown4;
    int lightCount;                         // 8
    float unknown12;
    view light;                             // 16
    int unknown456;
    int unknown460;
    matrix4 toLight;                        // 464
    vector3 lightPosition;                  // 528
    vector3 target;                         // 540
    vector3 center;                         // 552
    float low;                              // 564
    float high;                             // 568
    int unknown572;
    vector3 cameraPosition;                 // 576
    int unknown588;
    view cameraView;                        // 592
    unsigned char camera;                   // 1032
    unsigned char lastCamera;               // 1033
    CLevel* level;                          // 1036
    int unknown1040;
    int unknown1044;
    int unknown1048;
    int width;                              // 1052
    int height;                             // 1056
    float lowestAngle;                      // 1060
    float radius;                           // 1064
    float unknown1068;
    float unknown1072;
    vector3 fixedLight;                     // 1076
    int useFixedLight;                      // 1088
    CShadowManager();
    // 1092: table of virtual functions
    virtual ~CShadowManager();
    virtual void BeginRender();
    virtual void ResetRenderToTexture();
    virtual void SetupShadowCamera(CLightManager* lights, const CActor* actor, CCamera* camera, int fromCamera);
    virtual void SetupFrustumShadowCamera(CLightManager* lights, CCamera* camera);
    virtual void Slot6();
    virtual void InitShadowRenderTarget();
    virtual void Slot8();
    virtual void SetShadowRenderTarget();
    virtual void Slot10();
    virtual void Slot11(CActor* actor);
    virtual void Slot12();
};

extern const float lbl_8028ABCC[] = {0.0f, 0.70710677f, -0.70710677f, 0.1f, -1.0f, 15000.0f, 1.0f, 0.0f, 1.414f};

// 0x80216ABC
ShadowLight::ShadowLight() { strength = 0.0f; }

extern const float lbl_8028ABF4 = 0.0f;
extern const char lbl_8028ABF8[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_8028AC24[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_8028AC40[40] = "Filename not saved in release builds.";

// 0x80216AD0
CShadowManager::CShadowManager() {
    width = 512;
    height = 512;
    useFixedLight = 0;
    unknown1040 = 0;
    unknown4 = 0;
    unknown1068 = 4.0f;
    unknown1072 = -8.0f;
    lightCount = 0;
    target.Set(0.0f, 0.0f, 0.0f);
    lightPosition.Set(0.0f, 0.0f, 0.0f);
    unknown1044 = 4;
    radius = 12.0f;
    unknown1048 = 0;
    unknown456 = 0;
    lowestAngle = 75.0f;
    empty = 0;
}

extern "C" {
void GetPosition__C4viewR7vector3(const view*, vector3&);
void GetXFOV__C4viewRf(const view*, float&);
void GetZLimits__C4viewRfT1(const view*, float&, float&);
void GetViewEdges__4viewFQ24view6systemR7vector3R7vector3R7vector3R7vector3(const view*, int system, vector3&, vector3&, vector3&, vector3&);    // GetViewEdges
void GetViewport__C4viewRiN31(const view*, int&, int&, int&, int&);
void SetPosition__4viewQ24view6systemRC7vector3(view*, int system, const vector3&);
void LookAt__4viewFRC7vector3RC7vector3RC7vector3i(view*, const vector3& from, const vector3& to, const vector3& up, int);
void HorizLookAt__4viewFQ24view6systemRC7vector3(view*, int system, const vector3&);
void SetXFOV__4viewf(view*, float);
void SetZLimits__4viewff(view*, float, float);
void SetPixelSize__4viewf(view*, float);
void SetViewport__4viewiiii(view*, int, int, int, int);
void GetW2VMatrix__4viewFR7matrix4(view*, matrix4&);
void ENG_SetActiveView__FRC4view(view*);                                                // makes a view the current one
void SetLookAtPoint__7CCameraFRC7vector3(CCamera*, const vector3&);
void GetPrimaryLightNearPoint__13CLightManagerFiR7vector3fR7vector3R7vector3R7vector3(CLightManager*, int, const vector3& point, vector3& position, vector3&, vector3&, float radius);    // GetPrimaryLightNearPoint
int CameraCount__6CLevelCFv(const CLevel*);                                         // number of cameras
CCamera* Camera__6CLevelCFi(const CLevel*, int);
int PlayerCount__6CLevelCFv(const CLevel*);
CActor* Player__6CLevelCFi(const CLevel*, int);
void ENG_GetResolution__FRiRi(int&, int&);
extern int Rendering__13DebugSettings[];
extern const char __vt__14CShadowManager[];

// 0x80216BA4: SetupFrustumShadowCamera
void SetupFrustumShadowCamera__14CShadowManagerFP13CLightManagerP7CCamera(CShadowManager* self, CLightManager* lights, CCamera* camera) {
    const view& from = camera->View();
    vector3 focus;
    vector3 direction;
    vector3 eye;
    vector3 sight;
    vector3 up;
    vector3 edges[5];
    vector3 position;
    float fov, nearZ, farZ;
    int left, top, right, bottom;
    GetPosition__C4viewR7vector3(&from, position);
    GetXFOV__C4viewRf(&from, fov);
    GetZLimits__C4viewRfT1(&from, nearZ, farZ);
    GetViewEdges__4viewFQ24view6systemR7vector3R7vector3R7vector3R7vector3(&from, 0, edges[1], edges[2], edges[3], edges[4]);
    GetViewport__C4viewRiN31(&from, left, top, right, bottom);
    edges[0].Set(0.0f, 0.0f, 0.0f);
    for (unsigned int i = 1; i < 5; ++i)
        edges[0] += edges[i];
    edges[0].y = 0.0f;
    if (!edges[0].Normalize())
        edges[0].Set(0.0f, 0.0f, 1.0f);
    focus = position + edges[0] * self->radius / 2.0f;
    self->center = position + edges[0] * 4.0f;
    eye = position;
    focus.y -= 2.0f;
    eye.y -= 2.0f;
    float distance;
    vector3 axis, color;
    if (self->useFixedLight) {
        self->lightPosition = self->fixedLight;
        direction = self->lightPosition - focus;
        distance = direction.Length();
        direction /= distance;
        self->useFixedLight = 0;
    } else {
        GetPrimaryLightNearPoint__13CLightManagerFiR7vector3fR7vector3R7vector3R7vector3(lights, 0, focus, self->lightPosition, axis, color, self->radius / 20.0f);
        direction = self->lightPosition - focus;
        distance = direction.Length();
        direction /= distance;
        float angle = (90.0f - self->lowestAngle) * 3.14159265f / 180.0f;
        float limit = x_cos__Ff(angle);
        axis.Set(0.0f, 1.0f, 0.0f);
        float cosine = direction.Dot(axis);
        if (cosine < limit) {
            float across = distance * x_sqrt__Ff(1.0f - cosine * cosine);
            if (Absolute(angle) < 0.01f) {
                self->lightPosition.x = focus.x;
                self->lightPosition.z = focus.z;
                if (self->lightPosition.y <= focus.y)
                    self->lightPosition.y = focus.y + 200.0f;
            } else if (Absolute(self->lowestAngle) < 0.01f) {
                self->lightPosition.y = focus.y;
            } else {
                across /= x_tan__Ff(angle);
                self->lightPosition.y = focus.y + across;
            }
            direction = self->lightPosition - focus;
            distance = direction.Length();
            if (Absolute(distance) < 0.01f) {
                direction.Set(0.0f, 1.0f, 0.0f);
                distance = 1.0f;
            } else {
                direction /= distance;
            }
        }
    }
    float shortest = self->radius * 4.0f;
    if (distance < shortest) {
        self->lightPosition = focus + direction * shortest;
        distance = shortest;
    }
    sight = self->lightPosition - eye;
    float length = sight.Length();
    if (Absolute(length) > 0.01f) {
        sight /= length;
        up = sight.Cross(direction);
        if (!up.Normalize())
            up.Set(0.0f, 1.0f, 0.0f);
    } else {
        up.Set(0.0f, 1.0f, 0.0f);
    }
    float angle = x_acos__Ff(sight.Dot(direction)) * 2.0f;
    if (angle < 0.0174532924f) {
        angle = 0.0174532924f;
        float needed = self->radius / 0.01746f;
        self->lightPosition = focus + direction * needed;
        distance = needed;
    }
    float nearest = 0.1f;
    float farthest = distance + 400.0f;
    self->target = focus;
    SetPosition__4viewQ24view6systemRC7vector3(&self->light, 0, self->lightPosition);
    LookAt__4viewFRC7vector3RC7vector3RC7vector3i(&self->light, self->lightPosition, self->target, up, 0);
    SetXFOV__4viewf(&self->light, angle);
    SetZLimits__4viewff(&self->light, nearest, farthest);
    SetPixelSize__4viewf(&self->light, 1.0f);
    SetViewport__4viewiiii(&self->light, 0, 0, self->width, self->height);
    GetW2VMatrix__4viewFR7matrix4(&self->light, self->toLight);
}

// 0x802176C8: SetupShadowCamera
void SetupShadowCamera__14CShadowManagerFP13CLightManagerP6CActorP7CCamerai(CShadowManager* self, CLightManager* lights, const CActor* actor, CCamera* camera, int fromCamera) {
    vector3 target = actor->position;
    vector3 direction;
    vector3 axis, back;
    float distance;
    float size;
    float shortest;
    if (fromCamera) {
        self->lightPosition = self->cameraPosition;
        self->lightPosition.y += 20.0f;
        const ActorBounds* bounds = Bounds__6CActorCFv(actor);
        size = 0.0f;
        if (bounds) {
            size = bounds->size.x;
            if (bounds->size.y > size)
                size = bounds->size.y;
            if (bounds->size.z > size)
                size = bounds->size.z;
        }
        direction = target - self->lightPosition;
        distance = direction.Length();
        self->center = target;
    } else {
        if (self->useFixedLight) {
            self->lightPosition = self->fixedLight;
            direction = target - self->lightPosition;
            distance = direction.Length();
            shortest = self->radius * 4.0f;
            if (distance < shortest) {
                if (distance < 0.01f) {
                    self->lightPosition = target;
                    self->lightPosition.y += shortest;
                    distance = shortest;
                    direction = target - self->lightPosition;
                } else {
                    self->lightPosition = target - direction * (shortest / distance);
                    distance = shortest;
                    direction = target - self->lightPosition;
                }
            }
            self->useFixedLight = 0;
        } else {
            GetPrimaryLightNearPoint__13CLightManagerFiR7vector3fR7vector3R7vector3R7vector3(lights, 0, target, self->lightPosition, axis, back, 1.0f);
            direction = target - self->lightPosition;
            distance = direction.Length();
            shortest = self->radius * 4.0f;
            if (distance < shortest) {
                if (distance < 0.01f) {
                    self->lightPosition = target;
                    self->lightPosition.y += shortest;
                    distance = shortest;
                    direction = target - self->lightPosition;
                } else {
                    self->lightPosition = target - direction * (shortest / distance);
                    distance = shortest;
                    direction = target - self->lightPosition;
                }
            }
            float angle = (90.0f - self->lowestAngle) * 3.14159265f / 180.0f;
            float limit = x_cos__Ff(angle);
            Reverse(back, direction);
            back.Normalize();
            axis.Set(0.0f, 1.0f, 0.0f);
            float cosine = back.Dot(axis);
            if (cosine < limit) {
                float across = distance * x_sqrt__Ff(1.0f - cosine * cosine);
                if (Absolute(angle) < 0.01f) {
                    self->lightPosition.x = target.x;
                    self->lightPosition.z = target.z;
                    self->lightPosition.y = target.y + shortest;
                } else if (Absolute(self->lowestAngle) < 0.01f) {
                    self->lightPosition.y = target.y;
                } else if (across < 0.1f) {
                    self->lightPosition.x = target.x;
                    self->lightPosition.z = target.z;
                    self->lightPosition.y = target.y + shortest;
                } else {
                    across /= x_tan__Ff(angle);
                    self->lightPosition.y = target.y + across;
                }
                direction = target - self->lightPosition;
                distance = direction.Length();
            }
        }
        const ActorBounds* bounds = Bounds__6CActorCFv(actor);
        size = 0.0f;
        if (bounds) {
            size = bounds->size.x;
            if (bounds->size.y > size)
                size = bounds->size.y;
            if (bounds->size.z > size)
                size = bounds->size.z;
        }
        if (size < 0.01f)
            size = 1.0f;
        self->center = target;
    }
    float fov = x_atan__Ff(size / distance) * 2.0f;
    if (fov < 0.0174532924f) {
        fov = 0.0174532924f;
        float needed = size / 0.00873f;
        self->lightPosition = target - direction * (needed / distance);
        distance = needed;
    }
    self->target = target;
    float nearest = distance - size;
    float farthest = distance + size;
    SetPosition__4viewQ24view6systemRC7vector3(&self->light, 0, self->lightPosition);
    HorizLookAt__4viewFQ24view6systemRC7vector3(&self->light, 0, target);
    SetXFOV__4viewf(&self->light, fov);
    SetPixelSize__4viewf(&self->light, 1.0f);
    SetViewport__4viewiiii(&self->light, 0, 0, self->width, self->height);
    if (nearest < 0.1f)
        nearest = 0.1f;
    farthest += 400.0f;
    if (x_strcmp__FPCcT0(_g_Game->Name(), "Turok4") == 0)
        farthest += 4000.0f;
    SetZLimits__4viewff(&self->light, nearest, farthest);
    SetPosition__6CActorFRC7vector3(camera, self->lightPosition);
    SetLookAtPoint__7CCameraFRC7vector3(camera, target);
    GetW2VMatrix__4viewFR7matrix4(&self->light, self->toLight);
}
}

class CMaterialManager {
public:
    int unknown0[2];
    CLevel* level;                          // 8
    char unknown12[12608];
    // 12620: table of virtual functions
    SLOT(1) SLOT(2) SLOT(3) SLOT(4) SLOT(5) SLOT(6) SLOT(7) SLOT(8) SLOT(9) SLOT(10) SLOT(11) SLOT(12)
    virtual void Render(int, int);          // 13
};
#undef SLOT

extern "C" {
extern CMaterialManager* _g_pMaterialManager;
void CMaterialManager__DeferredPreRender(CMaterialManager*);

extern const float lbl_8028AD00[] = {0.25f, 10000.0f, 1e9f, -1e9f};

// 0x80218088: draws the shadows of the first player into the shadow texture
void fn_80218088(CShadowManager* self, int fromCamera) {
    if (Rendering__13DebugSettings[8]) {
        CCamera* camera = 0;
        view saved;
        self->low = 1e9f;
        self->high = -1e9f;
        self->unknown4 = 0;
        CLevel* level = _g_pMaterialManager->level;
        self->level = level;
        bool any = CameraCount__6CLevelCFv(level) > 0;
        if (!any)
            return;
        CCamera* last = 0;
        for (int i = CameraCount__6CLevelCFv(level) - 1; i >= 0; --i) {
            if (Camera__6CLevelCFi(level, i)->visible) {
                last = Camera__6CLevelCFi(level, i);
                self->lastCamera = i;
                if (last == level->m_renderCamera) {
                    self->camera = i;
                    camera = last;
                }
            }
        }
        if (!camera) {
            camera = last;
            self->camera = self->lastCamera;
            if (!camera)
                return;
        }
        self->cameraPosition = camera->position;
        self->cameraView = camera->View();
        CLightManager* lights = level->m_lightManager;
        self->lightCount = lights->lights.size();
        if (self->lightCount == 0) {
            self->empty = 1;
            return;
        }
        self->empty = 0;
        int width, height;
        ENG_GetResolution__FRiRi(width, height);
        SetZLimits__4viewff(&saved, 0.25f, 1e4f);
        SetViewport__4viewiiii(&saved, 0, 0, width, height);
        if (PlayerCount__6CLevelCFv(level)) {
            CActor* player = Player__6CLevelCFi(level, 0);
            self->SetupShadowCamera(lights, player, camera, fromCamera);
            self->SetShadowRenderTarget();
            camera->world = self->light;
            ENG_SetActiveView__FRC4view(&camera->View());
            self->BeginRender();
            CMaterialManager__DeferredPreRender(_g_pMaterialManager);
            player->PreRender();
            self->Slot11(player);
            _g_pMaterialManager->Render(1, 1);
            self->ResetRenderToTexture();
            self->Slot10();
            ENG_SetActiveView__FRC4view(&saved);
            SetPosition__6CActorFRC7vector3(camera, self->cameraPosition);
            camera->world = self->cameraView;
            ENG_SetActiveView__FRC4view(&camera->View());
            self->Slot12();
        } else {
            self->empty = 1;
        }
    }
}

void __dt__4viewFv(view*, int);

// 0x802185A8: destructor
void __dt__14CShadowManagerFv(CShadowManager* self, int flags) {
    *reinterpret_cast<const char**>(reinterpret_cast<char*>(self) + 1092) = __vt__14CShadowManager;
    __dt__4viewFv(&self->cameraView, 2);
    __dt__4viewFv(&self->light, 2);
    if (flags & 1)
        __builtin_delete(self);
}
}
