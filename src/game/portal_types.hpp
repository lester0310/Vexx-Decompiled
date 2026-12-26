#ifndef GAME_PORTAL_TYPES_HPP
#define GAME_PORTAL_TYPES_HPP

// Types of Portal.cpp. The names of classes and functions come from the symbols of the PS2 build. Member names are INFERRED,
// except those that a property names (Status, Mirror, Snapshot, XFOV, YFOV, XResolution, YResolution).

#include "game/actor.hpp"

class CPortal;
class CCamera;

inline void Identity(matrix4& m) {
    m.M[0][1] = m.M[0][2] = m.M[0][3] = m.M[1][0] = m.M[1][2] = m.M[1][3] = m.M[2][0] = m.M[2][1] = m.M[2][3] = m.M[3][0] = m.M[3][1] = m.M[3][2] = 0.0f;
    m.M[0][0] = m.M[1][1] = m.M[2][2] = m.M[3][3] = 1.0f;
}
struct Allocator { Allocator() {} };                                            // an empty x_std::allocator

// x_std::vector. Its members that are not inline are in the container units.
template <class T> struct Vector {
    Vector(const Allocator& allocator);
    Vector(unsigned int count, const T& value, const Allocator& allocator);
    ~Vector();
    int allocator;
    T* first;
    T* last;
    T* capacity;
    unsigned int size() const { return last - first; }
    bool empty() const { return last <= first; }
    T* begin() const { return first; }
    T* end() const { return last; }
    T& front() const { return *begin(); }
    T& back() const { return *(end() - 1); }
    T& operator[](int index) const { return first[index]; }
};

// A link to an actor that is cleared when the actor is destroyed.
template <class T> struct safe_ptr {
    safe_ptr* previous;
    safe_ptr* next;
    T* target;
    safe_ptr();
    safe_ptr(T* actor);
    ~safe_ptr();
    operator T*() const;
    void link(T* actor);
    bool Exists() const {
        bool exists = true;
        if (!target)
            exists = false;
        return exists;
    }
};
typedef safe_ptr<CActor> ActorPtr;

struct CProperty { const char* name; int type; int offset; const float* scale; };

#define VIRTUALS4(n) virtual void n##0(); virtual void n##1(); virtual void n##2(); virtual void n##3();
#define VIRTUALS8(n) VIRTUALS4(n) virtual void n##4(); virtual void n##5(); virtual void n##6(); virtual void n##7();

struct CTextFileParser {
    VIRTUALS8(A)
    virtual void V9(); virtual void V10();
    virtual int Is(const char* name);                           // 11
};

// x_std::string. The length is stored before the characters.
extern const char* emptyString __asm__("m_EmptyData__Q25x_std6string");
struct String {
    const char* data;
    String() : data(emptyString) {}
    ~String() {
        if (data != emptyString)
            Delete();
    }
    void Delete();
    int Length() const { return reinterpret_cast<const int*>(data)[-2]; }
    String& operator=(const char* text);
    String& operator=(const String& other);
};

typedef CActor::dynamic_cast_info_type CTypeInfo;

// The rotation as angles.
inline radian3 AnglesOf(const CActor* actor) {
    return actor->m_rotation.m_isQuaternion ? CSchizoRotation::BuildAngles(actor->m_rotation.m_quaternion) : actor->m_rotation.m_angles;
}
static inline vector3 CopyOfPosition(const CActor* actor) { return actor->m_position; }
static inline bool IsDead(const CActor* actor) {
    bool dead = false;
    if (!actor->m_health.Get() || actor->m_health->m_health <= 0.0f)
        dead = true;
    return dead;
}
static inline bool HasState(const CActor* actor, unsigned int mask) {
    bool has = true;
    if (!(actor->m_privateSettings & mask))
        has = false;
    return has;
}
static inline bool IsKind(const CActor* actor, unsigned int mask) {
    bool is = true;
    if (!(actor->m_kinds & mask))
        is = false;
    return is;
}
static inline const vector3& VelocityOf(const CActor* actor) { return actor->m_physics ? actor->m_physics->m_velocity : CActor::m_ZeroVector; }
static inline void SetVelocity(CActor* actor, const vector3& velocity) {
    if (!actor->m_physics)
        actor->AddPhysics();
    actor->m_physics->m_velocity = velocity;
}
static inline void SetMovement(CActor* actor, const vector3& v) { actor->m_movement = v; }
static inline const matrix4& ObjectToWorldOf(const CActor* actor) {
    if (actor->m_oldParts) {
        actor->RecomputeMatrices(actor->m_parent ? actor->m_parent->Refresh() : 0);
        actor->m_oldParts = 0;
    }
    return actor->m_objectToWorld;
}
static inline const matrix4& WorldToObjectOf(const CActor* actor) {
    ObjectToWorldOf(actor);
    return actor->m_worldToObject;
}

// The view of a camera. INFERRED: only its size and its destructor are known here.
struct CView {
    int words[110];
    CView();
    ~CView();
    void GetMatrix(matrix4* matrix) const __asm__("GetMatrix__C4viewP7matrix4");
    void SetMatrix(const matrix4& matrix) __asm__("SetMatrix__4viewFRC7matrix4");
    void SetMatrixLocked(int locked) __asm__("SetMatrixLocked__4viewi");
    void SetViewport(int left, int top, int right, int bottom) __asm__("SetViewport__4viewiiii");
    void SetXFOV(float angle) __asm__("SetXFOV__4viewf");
    void SetPixelSize(float size) __asm__("SetPixelSize__4viewf");
    float CalculatePixelSizeForYFOV(float angle) const __asm__("CalculatePixelSizeForYFOV__C4viewf");
};
#include "game/camera.hpp"
inline CView& ViewOf(CCamera& camera) { return reinterpret_cast<CView&>(camera.m_view); }
inline void SetPortalPosition(CCamera& camera, vector3 position) { camera.m_portalPosition = position; }


struct CPortalManagerHelper;
class CPortalManager {
public:
    CPortalManager(CLevel* level);
    ~CPortalManager();
    CLevel* level;
    CPortalManagerHelper* helper;                               // 4
    Vector<ActorPtr> crossActors;                               // 8
};
struct CPortalManagerHelperBase {
    int word0;
    CLevel* level;                                              // 4
    Vector<CPortal*>* portals;                                  // 8
    CPortalManager* manager;                                    // 12
};
struct CPortalManagerHelper : CPortalManagerHelperBase {
    virtual ~CPortalManagerHelper();                            // 1
    virtual int PreRender(CCamera& camera);
    virtual int PreRenderEnd(CCamera& camera);                  // 3
    virtual int Render(CCamera& camera);                        // 4
    virtual int PostPostRender(CCamera& camera);                // 5
    virtual CPortal* CreatePortalActor(const char* type, const char* name, const char* values);   // 6

    CPortalManagerHelper(CPortalManager* manager, CLevel* level);
    void operator delete(void* memory) { CGameClassAllocator::operator delete(memory); }
};

struct CAutomaticPortalState {
    enum { kClosed, kLoading, kOpen, kCrossing, kCrossed, kClosing };   // INFERRED
    int state;
    unsigned int updates;                                       // since the last change of the state
    CAutomaticPortalState();
    void Set(int newState) { state = newState; updates = 0; }
};

struct CNearbyActorInfo { int isInFront; float distance; };     // INFERRED members
struct CNearbyActorList {                                       // x_std::list
    void operator delete(void* memory) { CGameClassAllocator::operator delete(memory); }
    struct Node { Node* next; };
    struct iterator {
        Node* node;
        bool operator!=(const iterator& other) const {
            bool differs = true;
            if (node == other.node)
                differs = false;
            return differs;
        }
        iterator& operator++() { node = node->next; return *this; }
    };
    char pad0[24];
    iterator begin();
    iterator end();
    iterator erase(iterator position);
    CNearbyActorList(const Allocator& allocator);
    ~CNearbyActorList();
};
// CActorInfoList<CActor, CPortal::CNearbyActorInfo>
struct CNearbyActors : CNearbyActorList {
    CNearbyActors() : CNearbyActorList(Allocator()) {}
};

struct CSnapshotTexture;
extern "C" void Reset__8x_bitmapFv(CSnapshotTexture*);
struct CSnapshotEffectBase { char pad0[32]; };
struct CSnapshotEffectInterface : CSnapshotEffectBase {         // INFERRED: the names; the pointer to the virtual functions is at 32
    virtual ~CSnapshotEffectInterface();                                 // 1
    virtual void V2(); virtual void V3(); virtual void V4(); virtual void V5();
    virtual void BeginSnapshot();                               // 6
    virtual void BeginRender();                                 // 7
    virtual void EndSnapshot();                                 // 8
    virtual int Texture();                                      // 9
    virtual int BlendedTexture();                               // 10
    virtual void BeginGeometry();                               // 11
    virtual void EndGeometry();                                 // 12
    virtual void SetBaseTexture(CSnapshotTexture* texture);     // 13
};
struct CSnapshotEffect : CSnapshotEffectInterface {
    CSnapshotEffect();
    virtual ~CSnapshotEffect();
    int word36, word40;
    int isPortal;                                               // 44, INFERRED
    CCamera camera;                                             // 48
};
struct CSnapshotTexture {                                       // an x_bitmap
    struct Info { int word0; short width, height; };
    int word0;
    Info* info;                                                 // 4
    int word8, word12;
    short width, height;                                        // 16
    char pad20[11];
    unsigned char hasInfo;                                      // 31
    CSnapshotTexture() { Reset__8x_bitmapFv(this); }
    ~CSnapshotTexture();
    int Width() const { return hasInfo ? info->width : width; }
    int Height() const { return hasInfo ? info->height : height; }
};

void clearTargets(Vector<ActorPtr>* targets) __asm__("clear__Q25x_std68vector_17safe_ptr_6CActor__Q25x_std30allocator_17safe_ptr_6CActor___Fv");
void addTarget(Vector<ActorPtr>* targets, const ActorPtr& target) __asm__("push_back__Q25x_std68vector_17safe_ptr_6CActor__Q25x_std30allocator_17safe_ptr_6CActor___FRC17safe_ptr_6CActor_");

class CPortal : public CActor {
public:
    virtual const dynamic_cast_info_type* dynamic_cast_info() const;        // 1
    virtual void Update(float time);                                        // 2
    virtual void HandleFingeredActor(CActor* other);                        // 15
    virtual int ParseProperty(::CTextFileParser& parser);                   // 46
    virtual void Setup();                                                   // 49
    virtual void TurnOff();                                                 // 67
    virtual void PreProcess(const matrix4& matrix, unsigned char pass);     // 98
    virtual void V99(const matrix4& matrix, unsigned char pass);
    virtual void V100(CCamera& camera, unsigned char pass);
    virtual void RenderPass(CCamera& camera, unsigned char pass);           // 101
    virtual void PostProcess(unsigned char pass);               // 102
    virtual void V103(unsigned char pass);
    virtual void RenderPortal(CCamera& camera);                 // 104
    virtual void RigForCrossPortalActors();                     // 105
    virtual void UnRigForCrossPortalActors();                   // 106

    CPortal(const char* type, const char* name, const char* values, CPortalManager* manager);
    virtual ~CPortal();

    int Status;                                                 // 616
    int Mirror;                                                 // 620
    int Snapshot;                                               // 624
    float float628;
    Vector<ActorPtr> targets;                                   // 632
    CSnapshotEffect* snapshot;                                  // 648
    CSnapshotTexture* snapshotTexture;                          // 652
    int word656;
    float XFOV, YFOV;                                           // 660
    CPortalManager* manager;                                    // 668
    int XResolution, YResolution;                               // 672
    float automaticDistance;                                    // 680, property po_t
    float automaticLow, automaticHigh;                          // 684
    String targetName;                                          // 692, property po_n
    String targetLevel;                                         // 696, property po_l
    int automaticFlags;                                         // 700, property po_f
    CAutomaticPortalState automaticState;                       // 704
    CNearbyActors nearbyActors;                                 // 712
    matrix4 through;                                            // 736
    matrix4 throughBack;                                        // 800
    float rotationThroughPortal;                                // 864
    int word868;

    CActor* Target() const { return targets.front(); }
    int ActorIsNear(const CActor* actor, float factor) const;  // INFERRED
    void OpenAutomaticPortal(CActor* actor);
    void CloseAutomaticPortal();
    void CalculateRotationThroughPortal();
    int IsAutomatic() const { return !(automaticFlags & 1); }   // INFERRED
    // Leaves one target, the given actor.
    void SetTarget(CActor* actor) {
        clearTargets(&targets);
        addTarget(&targets, ActorPtr());
        targets.back().link(actor);
    }
};

#endif
