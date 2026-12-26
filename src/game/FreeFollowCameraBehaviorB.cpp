// Vexx (GJXP51) - FreeFollowCameraBehaviorB
// Range: 0x80213BB0 - 0x80215604.
#include "game/follow_cone_probe_types.hpp"

extern "C" {
vector3 WorldDirection__6CActorCFRC7vector3(const CActor*, const vector3&);
void __dt__6CActorFv(void*, int);
}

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

void push_back__Q25x_std46vector_7vector3_Q25x_std19allocator_7vector3__FRC7vector3(PointList*, const vector3&);       // push_back
void reserve__Q25x_std46vector_7vector3_Q25x_std19allocator_7vector3__FUi(PointList*, unsigned int);         // reserve
void clear__Q25x_std46vector_7vector3_Q25x_std19allocator_7vector3__Fv(PointList*);
void push_back__Q25x_std32vector_f_Q25x_std12allocator_f__FRCf(DistanceList*, const float&);      // push_back
void reserve__Q25x_std32vector_f_Q25x_std12allocator_f__FUi(DistanceList*, unsigned int);      // reserve
void clear__Q25x_std32vector_f_Q25x_std12allocator_f__Fv(DistanceList*);                    // clear
void fn_8022F88C(DistanceList*, int) __asm__("__dt__Q25x_std32vector_f_Q25x_std12allocator_f__Fv");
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

inline void DestroyPoints(PointList& points) {
    clear__Q25x_std46vector_7vector3_Q25x_std19allocator_7vector3__Fv(&points);
    x_std::deallocate(points.first);
}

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

// 0x80215558: operator new
void* fn_80215558(unsigned int) { return fn_802086A8(&lbl_8031F4C4); }

// 0x80215580: operator delete
void fn_80215580(void* memory) { fn_802087C0(&lbl_8031F4C4, memory); }

// 0x802155AC
void fn_802155AC() { fn_80214F74(1, 65535); }

// 0x802155D8
void fn_802155D8() { fn_80214F74(0, 65535); }
}
