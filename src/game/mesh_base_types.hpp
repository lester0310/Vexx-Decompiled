#ifndef GAME_MESH_BASE_TYPES_HPP
#define GAME_MESH_BASE_TYPES_HPP
// Declarations that DynamicMeshBaseB.cpp, SimpleAnimations.cpp, StaticMeshBase.cpp, WaterMeshBaseResourceA.cpp share.
// Vexx (GJXP51) - animated, simple and static meshes, and the water surface
// Range: 0x8020C050 - 0x8020D7F0
#include "game/resource_table.hpp"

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
    vector3& operator-=(const vector3& other) {
        x -= other.x;
        y -= other.y;
        z -= other.z;
        return *this;
    }
};
struct quaternion {
    float x, y, z, w;
    quaternion() {}
    void Set(float x_, float y_, float z_, float w_) {
        x = x_;
        y = y_;
        z = z_;
        w = w_;
    }
    void SetZero() { x = y = z = w = 0.0f; }
    void SetIdentity() {
        x = y = z = 0.0f;
        w = 1.0f;
    }
};
inline quaternion operator*(const quaternion& a, const quaternion& b) {
    quaternion product;
    product.w = a.w * b.w - a.x * b.x - a.y * b.y - a.z * b.z;
    product.x = a.w * b.x + a.x * b.w + a.y * b.z - a.z * b.y;
    product.y = a.w * b.y + a.y * b.w + a.z * b.x - a.x * b.z;
    product.z = a.w * b.z + a.z * b.w + a.x * b.y - a.y * b.x;
    return product;
}


struct matrix4 {
    float m[4][4];
    matrix4() {}
    void SetIdentity() {
        m[0][1] = m[0][2] = m[0][3] = m[1][0] = m[1][2] = m[1][3] = m[2][0] = m[2][1] = m[2][3] = m[3][0] = m[3][1] = m[3][2] = 0.0f;
        m[0][0] = m[1][1] = m[2][2] = m[3][3] = 1.0f;
    }
};

// Counted handle of an animation. The two counting calls are not inlined here.
struct AnimationHandle {
    unsigned int index;
    ResourceTable* table;
    AnimationHandle() {}
    ~AnimationHandle() { DelReference__42TResourceManager_Q24Anim15CSkeletonStream_FUi(table, index); }
    AnimationHandle& operator=(const AnimationHandle& other) {
        if (&other != this) {
            DelReference__42TResourceManager_Q24Anim15CSkeletonStream_FUi(table, index);
            table = other.table;
            index = other.index;
            AddReference__42TResourceManager_Q24Anim15CSkeletonStream_FUi(table, index);
        }
        return *this;
    }
    void* Get() const { return table->Data(index); }
};

// One animation to play.
struct AnimationRequest {
    int index;
    int mode;                       // 4
    int unknown8;
    float speed;                    // 12
    int unknown16;
    float time;                     // 20
    int unknown24;
    AnimationRequest() : index(-1), mode(0), unknown8(0), speed(1.0f), unknown16(0), time(0.0f), unknown24(0) {}
};
struct MeshData {
    int unknown0[12];
    void* skeleton;                 // 48
};
inline const AnimationHandle& At(const x_std::vector<AnimationHandle>& list, unsigned int index) { return list.first[index]; }

extern "C" {
int GetBindMatrix__Q24Anim9CSkeletonCFiR7matrix4(void* skeleton, int bone, matrix4& out);
int find__Q25x_std7stringsCFPCci(void* mesh, const char* name, int start);
}


class CMesh {
public:
    int unknown0;
    MeshData* data;                 // 4
    char unknown8[80];
    // 88: table of virtual functions
    virtual ~CMesh();
#define SLOT(n) virtual void Slot##n();
    SLOT(2) SLOT(3) SLOT(4) SLOT(5) SLOT(6) SLOT(7) SLOT(8) SLOT(9) SLOT(10) SLOT(11) SLOT(12) SLOT(13) SLOT(14)
    SLOT(15) SLOT(16) SLOT(17) SLOT(18) SLOT(19) SLOT(20) SLOT(21)
    virtual int GetMode();          // 22
    SLOT(23) SLOT(24) SLOT(25) SLOT(26) SLOT(27) SLOT(28) SLOT(29) SLOT(30) SLOT(31) SLOT(32) SLOT(33) SLOT(34)
    SLOT(35) SLOT(36) SLOT(37) SLOT(38) SLOT(39) SLOT(40)
    virtual void AllocateOverrides();   // 41
#undef SLOT
    void SetAnimation(const AnimationRequest& request);
    void* Skeleton() const { return data ? data->skeleton : 0; }
};

// An x_std::string.
extern "C" void __as__Q25x_std6stringFPCc(struct AnimationName*, const char*);
struct AnimationName {
    char* data;
    AnimationName() : data(static_cast<char*>(m_EmptyData)) {}
    ~AnimationName() { reinterpret_cast<Text*>(this)->Free(); }
    AnimationName& operator=(const AnimationName& other) {
        __as__Q25x_std6stringFRCQ25x_std6string(reinterpret_cast<NameText*>(this), reinterpret_cast<const NameText&>(other));
        return *this;
    }
    void Assign(const char* text) { __as__Q25x_std6stringFPCc(this, text); }
    unsigned int Length() const { return reinterpret_cast<const unsigned int*>(data)[-2]; }
};
struct CAnimationInfo {
    AnimationHandle handle;
    AnimationName name;             // 8
};
struct DummySkeleton {
    int unknown0;
    int unknown4;
    int unknown8;
    int unknown12;
    DummySkeleton() {
        unknown0 = 0;
        unknown4 = 0;
        unknown8 = 0;
        unknown12 = 0;
    }
};
typedef x_std::vector<CAnimationInfo*> AnimationInfos;
inline CAnimationInfo*& Item(AnimationInfos& list, unsigned int index) { return list.first[index]; }
// The same list, with its constructor in another file.
struct AnimationInfoList : AnimationInfos {
    AnimationInfoList(const x_std::allocator& allocator);
};
class CSimpleAnimations {
public:
    DummySkeleton skeleton;
    AnimationInfoList animations;   // 16

    CSimpleAnimations();
    bool Has(int index) const { return index > 0 && index < animations.size(); }
};

extern "C" {
CAnimationInfo* __ct__Q217CSimpleAnimations14CAnimationInfoFPCc(CAnimationInfo* self, const char* name);
}
struct SubMesh {
    int unknown0;
    int material;                   // 4
    int unknown8;
    int next;                       // 12, -1: last
};
inline const SubMesh& Part(const x_std::vector<SubMesh>& parts, unsigned int index) { return parts.first[index]; }

struct WaterVertex {
    vector3 normal;
    float height;                   // 12
    WaterVertex() {}
};
class CWaterMeshBaseResource {
public:
    char unknown0[28];
    unsigned char phases[256];      // 28: 16 rows of 16
    int unknown284;
    float speed;                    // 288
    int unknown292[5];
    // 312: table of virtual functions
#define SLOT(n) virtual void Slot##n();
    SLOT(1) SLOT(2) SLOT(3) SLOT(4) SLOT(5) SLOT(6) SLOT(7) SLOT(8) SLOT(9) SLOT(10) SLOT(11) SLOT(12) SLOT(13) SLOT(14)
#undef SLOT
    virtual void SetVertices(const WaterVertex* vertices);

    void UpdateWaterPosition(float time);
};

#endif
