#ifndef GAME_BLEND_BACKDROP_HUD_TYPES_HPP
#define GAME_BLEND_BACKDROP_HUD_TYPES_HPP
// Declarations that Blending.cpp, Backdrop.cpp, HUD.cpp, DynamicMeshBaseA.cpp share.
// Vexx (GJXP51) - block pool, box transform, backdrop, HUD and the base of animated meshes
// Range: 0x8020860C - 0x8020C050
#include "game/resource_table.hpp"

typedef float ps_pair __attribute__((mode(PS)));

struct vector3 {
    float x, y, z;
    vector3() {}
    vector3(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}
    vector3(const vector3& other) : x(other.x), y(other.y), z(other.z) {}
    void Set(float x_, float y_, float z_) {
        x = x_;
        y = y_;
        z = z_;
    }
    void SetZero() { x = y = z = 0.0f; }
    float& operator[](int index) { return (&x)[index]; }
    float operator[](int index) const { return (&x)[index]; }
    float Length() const;
    vector3& operator+=(const vector3& other) {
        x += other.x;
        y += other.y;
        z += other.z;
        return *this;
    }
};
extern "C" float x_sqrt__Ff(float);
inline float vector3::Length() const { return x_sqrt__Ff(x * x + y * y + z * z); }
inline vector3 operator+(const vector3& a, const vector3& b) { return vector3(a.x + b.x, a.y + b.y, a.z + b.z); }
inline vector3 operator-(const vector3& a, const vector3& b) { return vector3(a.x - b.x, a.y - b.y, a.z - b.z); }
inline float Lerp(float a, float b, float t) { return a + t * (b - a); }
inline vector3 Lerp(const vector3& a, const vector3& b, float t) {
    return vector3(Lerp(a.x, b.x, t), Lerp(a.y, b.y, t), Lerp(a.z, b.z, t));
}

struct vector4 {
    float x, y, z, w;
    vector4() {}
    vector4(const vector3& v, float w_) : x(v.x), y(v.y), z(v.z), w(w_) {}
    vector4(float x_, float y_, float z_, float w_) : x(x_), y(y_), z(z_), w(w_) {}
    void SetZero() { x = y = z = w = 0.0f; }
};
inline vector4 Point(const vector3& v) { return vector4(v.x, v.y, v.z, 0.0f); }
struct quaternion {
    float x, y, z, w;
    quaternion() {}
    quaternion(float x_, float y_, float z_, float w_) : x(x_), y(y_), z(z_), w(w_) {}
    void SetIdentity() {
        x = y = z = 0.0f;
        w = 1.0f;
    }
    // Cheap normalization for a length near 1.
    void Renormalize() {
        float square = x * x + y * y + z * z + w * w;
        float scale = 2.043719f - square * 1.611413f + square * 0.56835127f * square;
        x *= scale;
        y *= scale;
        z *= scale;
        w *= scale;
    }
};

struct matrix4 {
    union {
        float m[4][4];
        ps_pair ps[8];
    };
    matrix4() {}
    matrix4(ps_pair p0, ps_pair p1, ps_pair p2, ps_pair p3, ps_pair p4, ps_pair p5, ps_pair p6, ps_pair p7) {
        ps[0] = p0; ps[1] = p1; ps[2] = p2; ps[3] = p3;
        ps[4] = p4; ps[5] = p5; ps[6] = p6; ps[7] = p7;
    }
    void SetIdentity() {
        m[0][1] = m[0][2] = m[0][3] = m[1][0] = m[1][2] = m[1][3] = m[2][0] = m[2][1] = m[2][3] = m[3][0] = m[3][1] = m[3][2] = 0.0f;
        m[0][0] = m[1][1] = m[2][2] = m[3][3] = 1.0f;
    }
    vector3 GetTranslation() const { return vector3(m[3][0], m[3][1], m[3][2]); }
    void SetTranslation(const vector3& v) {
        m[3][0] = v.x;
        m[3][1] = v.y;
        m[3][2] = v.z;
    }
    void AddTranslation(vector3 v) {
        m[3][0] += v.x;
        m[3][1] += v.y;
        m[3][2] += v.z;
    }
    void Translate(const vector3& v) {
        m[3][0] += m[0][0] * v.x + m[1][0] * v.y + m[2][0] * v.z;
        m[3][1] += m[0][1] * v.x + m[1][1] * v.y + m[2][1] * v.z;
        m[3][2] += m[0][2] * v.x + m[1][2] * v.y + m[2][2] * v.z;
        m[3][3] += m[0][3] * v.x + m[1][3] * v.y + m[2][3] * v.z;
    }
    vector3 Rotate(const vector3& v) const {
        return vector3(m[0][0] * v.x + m[1][0] * v.y + m[2][0] * v.z, m[0][1] * v.x + m[1][1] * v.y + m[2][1] * v.z,
                       m[0][2] * v.x + m[1][2] * v.y + m[2][2] * v.z);
    }
    vector3 Transform(const vector3& v) const {
        return vector3(m[0][0] * v.x + m[1][0] * v.y + m[2][0] * v.z + m[3][0], m[0][1] * v.x + m[1][1] * v.y + m[2][1] * v.z + m[3][1],
                       m[0][2] * v.x + m[1][2] * v.y + m[2][2] * v.z + m[3][2]);
    }
};
inline matrix4 operator*(const matrix4& a, const matrix4& b) {
    return matrix4(
        __builtin_ps_madds0(a.ps[4], b.ps[1], __builtin_ps_madds1(a.ps[2], b.ps[0], __builtin_ps_muls0(a.ps[0], b.ps[0]))),
        __builtin_ps_madds0(a.ps[5], b.ps[1], __builtin_ps_madds1(a.ps[3], b.ps[0], __builtin_ps_muls0(a.ps[1], b.ps[0]))),
        __builtin_ps_madds0(a.ps[4], b.ps[3], __builtin_ps_madds1(a.ps[2], b.ps[2], __builtin_ps_muls0(a.ps[0], b.ps[2]))),
        __builtin_ps_madds0(a.ps[5], b.ps[3], __builtin_ps_madds1(a.ps[3], b.ps[2], __builtin_ps_muls0(a.ps[1], b.ps[2]))),
        __builtin_ps_madds0(a.ps[4], b.ps[5], __builtin_ps_madds1(a.ps[2], b.ps[4], __builtin_ps_muls0(a.ps[0], b.ps[4]))),
        __builtin_ps_madds0(a.ps[5], b.ps[5], __builtin_ps_madds1(a.ps[3], b.ps[4], __builtin_ps_muls0(a.ps[1], b.ps[4]))),
        __builtin_ps_madds0(a.ps[4], b.ps[7], __builtin_ps_madds1(a.ps[2], b.ps[6], __builtin_ps_madds0(a.ps[0], b.ps[6], a.ps[6]))),
        __builtin_ps_madds0(a.ps[5], b.ps[7], __builtin_ps_madds1(a.ps[3], b.ps[6], __builtin_ps_madds0(a.ps[1], b.ps[6], a.ps[7]))));
}

extern "C" {
void __builtin_delete(void*);
void* fn_8013890C(unsigned int size, const char* tag, int detail);
void fn_80255DF0(char* first, char* last, const int& value);
}


inline int RoundUp(int value, int unit) { return (value + unit - 1) / unit * unit; }

// Blocks of one size, with a flag for each block that is in use.
struct BlockPool {
    int blockSize;
    int count;                      // 4
    char* blocks;                   // 8
    char* used;                     // 12
    int bytes;                      // 16
    BlockPool(int size, int count);
};

extern "C" {
void* fn_802086D0(BlockPool* self, const char* tag, int detail);
}


inline float StepTowards(float current, float target, float limit) {
    float difference = target - current;
    if (difference < -limit)
        return current - limit;
    if (difference > limit)
        return current + limit;
    return target;
}


class CActor;
class CCamera;
#include "game/level.hpp"
class CActor {
public:
    char unknown0[46];
    unsigned char active;           // 46
    char unknown47[17];
    unsigned int flags;             // 64
    unsigned int renderFlags;       // 68
    vector3 position;               // 72
    int unknown84;
    CLevel* level;                  // 88
    char unknown92[23];
    unsigned char updateMode;       // 115
    char unknown116[492];
    // 608: table of virtual functions
#define SLOT(n) virtual void Slot##n();
#define SLOTS(n) SLOT(n##0) SLOT(n##1) SLOT(n##2) SLOT(n##3) SLOT(n##4) SLOT(n##5) SLOT(n##6) SLOT(n##7) SLOT(n##8) SLOT(n##9)
    SLOTS(1) SLOTS(2) SLOTS(3) SLOTS(4) SLOTS(5) SLOTS(6) SLOTS(7) SLOTS(8) SLOTS(9)
    SLOT(100) SLOT(101) SLOT(102) SLOT(103) SLOT(104) SLOT(105) SLOT(106)
    virtual void PlaceAtCamera();   // 98
#undef SLOTS
#undef SLOT
};
class CCamera : public CActor {
public:
    char unknown612[460];
    int following;                  // 1072
    vector3 followPosition;         // 1076
    void GetViewPosition(vector3& out) const {
        if (following)
            out = level->m_renderCamera->followPosition;
        else
            out = position;
    }
};
struct CGame {
    char unknown0[184];
    unsigned int renderFlags;       // 184
};

extern "C" {
extern CGame* _g_Game;
extern const float lbl_80289CCC;
CActor* __ct__6CActorFPCcPCcPCc_800BA2D4(CActor*, const char*, const char*, const char*);
void __dt__6CActorFv(CActor*, int);
void SetRenderOrder__6CActorFSc(CActor*, int);
}

inline void SetTable(CActor* self, void** table) { *reinterpret_cast<void***>(&self->unknown116[492]) = table; }


// Both functions below have their own zero in retail. The first one is just before the 8-byte aligned constants of this unit.
struct EarlierZero {
    static float Get() { return lbl_80289CCC; }
};
struct Zero {
    static float Get() { return 0.0f; }
};
template <class ZeroSource> inline void CameraPosition(const CActor* self, vector3& out) {
    if (self->level && self->level->m_renderCamera)
        self->level->m_renderCamera->GetViewPosition(out);
    else
        out.x = out.y = out.z = ZeroSource::Get();
}

class CScreenSprite {
public:
    char unknown0[76];
    // 76: table of virtual functions
    virtual void Slot1();
    virtual void Update(float time);
    virtual void Render();
};
typedef x_std::list<CScreenSprite*> SpriteList;
inline bool Differs(const SpriteList::link* a, const SpriteList::link* b) { return a != b; }


class CHUD : public CActor {
public:
    int unknown612;
    char sprites[20];               // 616
    CCamera* camera;                // 636

    SpriteList* Sprites() { return reinterpret_cast<SpriteList*>(sprites); }
    bool IsShown() const {
        bool shown = true;
        if (!(flags & 64))
            shown = false;
        return shown;
    }
    bool IsVisible() const { return IsShown() && active; }
    void Update(float time);
    void AddSprite(void* sprite);
};

// Counted handle of an animation or a morph animation.
struct AnimationHandle {
    unsigned int index;
    ResourceTable* table;
    void* Get() const { return table->Data(index); }
};
// Animation of a skeleton.
inline const AnimationHandle& HandleAt(const AnimationHandle* handles, unsigned int index) { return handles[index]; }
struct AnimationStream {
    int unknown0[3];
    int frameCount;                 // 12
    int unknown16[15];
    float duration;                 // 76
    int frameRate;                  // 80
};
struct MeshData {
    int unknown0;
    AnimationHandle* animations;    // 4
    int unknown8[3];
    AnimationHandle* morphs;        // 20
    int unknown24[3];
    short* morphOfAnimation;        // 36, -1: none
    int unknown40[2];
    int animationCount;             // 48
    const short& MorphOf(int index) const { return morphOfAnimation[index]; }
};

// One animation to play.
struct AnimationRequest {
    int index;
    int mode;                       // 4
    int masks;                      // 8
    float speed;                    // 12
    int blendCurve;                 // 16
    float blendTime;                // 20
    int flags;                      // 24, 1: wait for the end, 2: keep the phase
    AnimationRequest() : index(-1), mode(0), masks(0), speed(1.0f), blendCurve(0), blendTime(0.0f), flags(0) {}
};
inline const AnimationRequest& RequestAt(const x_std::vector<AnimationRequest>& list, unsigned int index) { return list.first[index]; }
// Position in an animation stream.
struct StreamControl {
    int index;                      // -1: none
    float time;                     // 4
    float speed;                    // 8
    float weight;                   // 12
    int mode;                       // 16
    short forward;                  // 20
    short frame;                    // 22
    short nextFrame;                // 24
    float fraction;                 // 28, between the two frames
    float blend;                    // 32
    vector3 keep;                   // 36
    vector3 remove;                 // 48
    StreamControl()
        : index(-1), time(0.0f), speed(1.0f), weight(1.0f), mode(0), forward(1), frame(0), nextFrame(0), fraction(0.0f), blend(1.0f),
          keep(1.0f, 1.0f, 1.0f), remove(0.0f, 0.0f, 0.0f) {}
};
struct BonePose {
    quaternion rotation;
    vector4 translation;            // 16
    BonePose() : rotation(0.0f, 0.0f, 0.0f, 1.0f), translation(0.0f, 0.0f, 0.0f, 0.0f) {}
};
struct HotPoint {
    int bone;                       // -1: none
    vector3 offset;                 // 4
};
struct MeshOverride {
    int enabled;
    int index;                      // 4
    int unknown8;
    int unknown12;
    MeshOverride() : enabled(0), index(-1), unknown8(0), unknown12(0) {}
};
struct MorphLayer {
    int active;
    float time;                     // 4
    float weight;                   // 8
    int stream;                     // 12
    float scale;                    // 16
    float fadeIn;                   // 20
    float hold;                     // 24
    float fadeOut;                  // 28
    MorphLayer() : active(0), time(0.0f), weight(0.0f), stream(-1), scale(1.0f), fadeIn(0.0f), hold(0.0f), fadeOut(0.0f) {}
};
struct MorphTable {
    int count;
    char* entries;                  // 4
    ~MorphTable() {
        delete[] entries;
        entries = 0;
    }
};
struct MorphData {
    int unknown0[8];
    float weight;                   // 32
};
struct MeshPart {
    float visibility;
    int material;                   // 4
    int unknown8;
    int next;                       // 12, -1: last
};
inline const MeshPart& Part(const x_std::vector<MeshPart>& parts, unsigned int index) { return parts.first[index]; }
inline MeshPart& Part(x_std::vector<MeshPart>& parts, unsigned int index) { return parts.first[index]; }
struct MeshResource {
    int unknown0[4];
    x_std::vector<MeshPart> parts;  // 16
    int unknown32[12];
    int boneCount;                  // 80: start of the skeleton
    int unknown84[3];
    void* morphTargets;             // 96
    x_std::vector<HandleD> morphs;  // 100
    void* Skeleton() { return &boneCount; }
    int MaterialOf(int index) const { return index >= 0 ? Part(parts, index).material : -1; }
    int NextOf(int index) const { return Part(parts, index).next; }
};
inline const AnimationHandle& MorphHandle(const x_std::vector<HandleD>& list, unsigned int index) {
    return reinterpret_cast<const AnimationHandle&>(list.first[index]);
}
inline void* MorphAt(int index, const MeshResource* resource) {
    void* stream = 0;
    if (index >= 0 && index < static_cast<int>(resource->morphs.size()))
        stream = MorphHandle(resource->morphs, index).Get();
    return stream;
}
typedef float (*BlendCurve)(float);

class CMesh {
public:
    int unknown0;
    MeshData* data;                 // 4
    int unknown8[2];
    vector3 center;                 // 16
    vector3 size;                   // 28
    char unknown40[48];
    // 88: table of virtual functions
    CMesh(MeshResource* resource);
    virtual ~CMesh();
#define SLOT(n) virtual void Slot##n();
    SLOT(2) SLOT(3) SLOT(4) SLOT(5) SLOT(6) SLOT(7) SLOT(8) SLOT(9) SLOT(10) SLOT(11) SLOT(12) SLOT(13) SLOT(14)
    SLOT(15) SLOT(16) SLOT(17) SLOT(18) SLOT(19) SLOT(20) SLOT(21) SLOT(22) SLOT(23) SLOT(24) SLOT(25) SLOT(26)
    SLOT(27) SLOT(28) SLOT(29)
    virtual void GetBoneMatrix(int bone, matrix4& out);     // 30
    SLOT(31) SLOT(32) SLOT(33) SLOT(34) SLOT(35) SLOT(36) SLOT(37) SLOT(38) SLOT(39) SLOT(40) SLOT(41) SLOT(42)
    virtual void ResetOverride(int index);                  // 43
#undef SLOT
    void SetAnimation(const AnimationRequest& request);

    int AnimationCount() const {
        int count = 0;
        if (data)
            count = data->animationCount;
        return count;
    }
    AnimationStream* Animation(int index) const {
        AnimationStream* stream = 0;
        if (data && index != -1) {
            if (index >= 0 && index < data->animationCount)
                stream = static_cast<AnimationStream*>(HandleAt(data->animations, index).Get());
        }
        return stream;
    }
    void* MorphOf(int index) const {
        void* stream = 0;
        if (data && index != -1) {
            int morph = data->MorphOf(index);
            if (morph != -1)
                stream = HandleAt(data->morphs, morph).Get();
        }
        return stream;
    }
};

class CDynamicMeshBase : public CMesh {
public:
    virtual ~CDynamicMeshBase();    // __dt__16CDynamicMeshBaseFv; keeps the table of virtual functions out of this file
    MeshResource* resource;         // 92
    int options;                    // 96, 1: always visible, 2: stays at the origin
    // Queue of animations and the one that is playing, for each of the two channels.
    int current;                    // 100, -1: none waiting
    int count;                      // 104
    AnimationRequest requests[3];   // 108
    StreamControl control;          // 192
    int secondCurrent;              // 252
    int secondCount;                // 256
    AnimationRequest secondRequests[3];     // 260
    StreamControl secondControl;    // 344
    float startTimes[2];            // 404
    int waitForEnd;                 // 412
    int state;                      // 416
    int loops[2];                   // 420
    int started;                    // 428, 2: blends from the last pose
    float blendTime;                // 432
    float blendLength;              // 436
    float poseBlend;                // 440
    int blending;                   // 444, both channels play
    float blend;                    // 448
    BlendCurve curve;               // 452
    vector3 rootPosition;           // 456
    vector3 lastRootPosition;       // 468
    vector3 rootMovement;           // 480
    quaternion rootRotation;        // 492
    BonePose* poses[2];             // 508
    int fromPose;                   // 516
    int toPose;                     // 520
    char* unknown524;
    vector3 unknown528;
    vector3 offset;                 // 540
    vector3 lastOffset;             // 552
    int unknown564[3];
    matrix4 root;                   // 576
    float speedRange[2];            // 640
    float secondSpeedRange[2];      // 648
    float unknown656;
    float unknown660;
    MorphTable* morphTable;         // 664
    MorphData* morphData;           // 668
    int activeMorphs;               // 672
    MorphLayer* morphLayers;        // 676
    float lastTime;                 // 680
    float time;                     // 684
    float secondLastTime;           // 688
    float secondTime;               // 692
    int hotPointCount;              // 696
    HotPoint* hotPoints;            // 700
    matrix4* hotPointMatrices;      // 704
    MeshOverride* overrides;        // 708

    CDynamicMeshBase(MeshResource* resource);

    bool Waiting() const { return current != -1; }
    int PlayingAnimation() const {
        if (!blending)
            return control.index;
        if (blend < 0.5f)
            return control.index;
        return secondControl.index;
    }
    int CurrentAnimation() const { return Waiting() ? requests[current].index : PlayingAnimation(); }
};

extern "C" {
void GetBindMatrix__Q24Anim9CSkeletonCFiR7matrix4(void* skeleton, int bone, matrix4& out);
void EvaluateLocalRoot__Q24Anim9CSkeletonCFR7vector3R10quaternioniPPCQ24Anim15CSkeletonStreamPPCQ24Anim11CStreamDataPQ24Anim16CEvaluatedStreamPQ24Anim16CEvaluatedStreamf(void* skeleton, vector3& position, quaternion& rotation, int count, AnimationStream** streams, StreamControl** controls,
                 BonePose* from, BonePose* to, float blend);
void Evaluate__Q24Anim9CSkeletonCFP7matrix4RC7matrix4iPPCQ24Anim15CSkeletonStreamPPCQ24Anim11CStreamDataPQ24Anim16CEvaluatedStreamPQ24Anim16CEvaluatedStreamfPQ24Anim13CBoneOverride(void* skeleton, matrix4* bones, const matrix4& root, int count, AnimationStream** streams, StreamControl** controls,
                 BonePose* from, BonePose* to, float blend, MeshOverride* overrides);
void fn_800F6FA8(void* skeleton, matrix4* bones, const matrix4& root);
int UpdateTime__Q24Anim15CSkeletonStreamCFRQ24Anim11CStreamDataf(const AnimationStream* stream, StreamControl& control, float time);
void GetRotateKey__Q24Anim15CSkeletonStreamCFiiR10quaternion(const AnimationStream* stream, int bone, int frame, quaternion& rotation);
void GetTranslateKey__Q24Anim15CSkeletonStreamCFiiRQ24Anim8CVector3(const AnimationStream* stream, int bone, int frame, vector3& translation);
vector3 TransformByBindMatrix__Q24Anim9CSkeletonCFiRC7vector3(void* skeleton, int bone, const vector3& offset);
void UpdateKeys__Q25Morph12CMorphStreamCFRQ24Anim11CStreamDataf(void* stream, MorphData*, float time);
void Evaluate__Q25Morph12CMorphStreamCFRQ25Morph11CMorphTableRCQ25Morph17CMorphTargetsBaseRCQ24Anim11CStreamDatai(void* stream, MorphTable*, void* targets, MorphData*, int layer);
void Evaluate__Q25Morph12CMorphStreamCFRQ25Morph11CMorphTableRCQ25Morph17CMorphTargetsBasefi(void* stream, MorphTable*, void* targets, float weight, int layer);
matrix4 fn_802213BC(const matrix4&, const matrix4&);
void GetTranslationMasks__16CDynamicMeshBaseFUiR7vector3R7vector3(CDynamicMeshBase*, unsigned int masks, vector3& keep, vector3& remove);
void EvaluateHotPoints__16CDynamicMeshBaseFRC7matrix4PC7matrix4(CDynamicMeshBase*, const matrix4& root, const matrix4* bones);
}

inline void MoveInto(matrix4& matrix, const matrix4& parent) { matrix = fn_802213BC(parent, matrix); }


inline void Blend(const quaternion& a, const quaternion& b, float t, quaternion& result) {
    if (a.x * b.x + a.y * b.y + a.z * b.z + a.w * b.w < 0.0f) {
        result.x = Lerp(a.x, -b.x, t);
        result.y = Lerp(a.y, -b.y, t);
        result.z = Lerp(a.z, -b.z, t);
        result.w = Lerp(a.w, -b.w, t);
    } else {
        result.x = Lerp(a.x, b.x, t);
        result.y = Lerp(a.y, b.y, t);
        result.z = Lerp(a.z, b.z, t);
        result.w = Lerp(a.w, b.w, t);
    }
}
struct StreamFileName {
    int unknown0;
    const char* name;               // 4
};
inline const StreamFileName& FileAt(const x_std::vector<StreamFileName>& files, unsigned int index) { return files.first[index]; }

#endif
