#ifndef GAME_PORTAL_TYPES_HPP
#define GAME_PORTAL_TYPES_HPP

// Types of Portal.cpp. The names of classes and functions come from the symbols of the PS2 build. Member names are INFERRED,
// except those that a property names (Status, Mirror, Snapshot, XFOV, YFOV, XResolution, YResolution).

struct CActor;
struct CPortal;
struct CLevel;
struct CCamera;

struct vector3 {
    float x, y, z;
    vector3() {}
    vector3& operator+=(const vector3& v) { x += v.x; y += v.y; z += v.z; return *this; }
    vector3& operator-=(const vector3& v) { x -= v.x; y -= v.y; z -= v.z; return *this; }
    vector3(float a, float b, float c) : x(a), y(b), z(c) {}
};
struct radian3 { float x, y, z; };
struct quaternion { float x, y, z, w; };
struct matrix4 {
    float rows[4][4];
    void Identity() {
        rows[0][1] = rows[0][2] = rows[0][3] = rows[1][0] = rows[1][2] = rows[1][3] = rows[2][0] = rows[2][1] = rows[2][3] = rows[3][0] = rows[3][1] = rows[3][2] = 0.0f;
        rows[0][0] = rows[1][1] = rows[2][2] = rows[3][3] = 1.0f;
    }
    void RotateX(float angle);
    void RotateY(float angle);
    void SetRotation(const radian3& angles);
    void Rotate(const radian3& angles);
    bool Invert();
    void operator*=(const matrix4& other);
};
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

struct CBounds { vector3 center; vector3 size; };

struct CPhysics { char pad0[28]; vector3 velocity; };             // INFERRED
struct CTypeInfo { const CTypeInfo* parent; };                  // INFERRED
struct CHealth { int word0; float amount; };

struct CActorBase {
    char pad0[40];
    signed char order;                                          // 40
    char pad41[5];
    unsigned char isOn;                                         // 46
    char pad47[2];
    unsigned char isUpdated;                                    // 49
    unsigned char inverseIsOld;                                 // 50, INFERRED
    char pad51;
    unsigned int kinds;                                         // 52
    char pad56[12];
    unsigned int state;                                         // 68
    vector3 position;                                           // 72
    int word84;
    CLevel* level;                                              // 88
    char pad92[24];
    const char* name;                                           // 116
    int word120;
    CActor* parent;                                             // 124
    char pad128[16];
    void* geometry;                                             // 144, INFERRED
    vector3 scale;                                              // 148
    char pad160[84];
    int usesQuaternion;                                         // 244
    quaternion rotation;                                        // 248
    radian3 angles;                                             // 264
    struct CPhysics* physics;                                   // 276
    int word280;
    vector3 vector284;                                          // INFERRED: a direction, it turns with the actor
    char pad296[32];
    matrix4 inverse;                                            // 328, INFERRED
    matrix4 matrix392;                                          // INFERRED: belongs to the matrix at 328, updated with it
    CActor* nextOfName;                                         // 456, INFERRED
    char pad460[52];
    CHealth* health;                                            // 512
    char pad516[92];
};
extern "C" void __dl__19CGameClassAllocatorPv(void*);
extern const vector3 zeroVector __asm__("m_ZeroVector__6CActor");
extern "C" void AddPhysics__6CActorFv(CActor*);
extern "C" CActor* Refresh__6CActorCFv(const CActor*);
struct CActor : CActorBase {                                    // the pointer to the virtual functions is at 608
    virtual const CTypeInfo* TypeInfo() const;                  // 1
    virtual void V2(); virtual void V3(); virtual void V4();
    virtual void Render();                                      // 5
    virtual void V6(); virtual void V7(); virtual void V8(); virtual void V9(); virtual void V10(); virtual void V11(); virtual void V12();
    virtual int HandleEvent(int event, const void* sender, const void* data);   // 13
    virtual void V14();
    virtual void HandleFingeredActor(CActor* actor);            // 15
    virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    VIRTUALS8(B) VIRTUALS8(C) VIRTUALS8(D) VIRTUALS8(E) VIRTUALS8(F) VIRTUALS8(G) VIRTUALS8(H) VIRTUALS8(I)
    VIRTUALS4(J) virtual void V88(); virtual void V89(); virtual void V90();
    virtual ~CActor();                                          // 91
    virtual void V92();
    virtual void HandlePortalCrossed(CPortal* portal, CActor* actor);   // 93
    virtual void HandleImpendingPortalCrossing(CPortal* portal);        // 94
    virtual void V95(); virtual void V96();
    virtual void UpdateInverse(CActor* parent);                 // 97, INFERRED

    CActor(const char* type, const char* name, const char* values);

    // The rotation as angles.
    radian3 Angles() const;
    vector3 Position() const { return position; }
    bool IsDead() const {
        bool dead = false;
        if (!health || health->amount <= 0.0f)
            dead = true;
        return dead;
    }
    bool Has(unsigned int mask) const {
        bool has = true;
        if (!(state & mask))
            has = false;
        return has;
    }
    const vector3& Velocity() const { return physics ? physics->velocity : zeroVector; }
    void SetVelocity(const vector3& velocity) {
        if (!physics)
            AddPhysics__6CActorFv(this);
        physics->velocity = velocity;
    }
    void SetVector284(const vector3& v) { vector284 = v; }
    bool IsKind(unsigned int mask) const {
        bool is = true;
        if (!(kinds & mask))
            is = false;
        return is;
    }
    const matrix4& Inverse() {
        if (inverseIsOld) {
            UpdateInverse(parent ? Refresh__6CActorCFv(parent) : 0);
            inverseIsOld = 0;
        }
        return inverse;
    }
    const matrix4& Matrix392() {
        Inverse();
        return matrix392;
    }
};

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
struct CCamera : CActor {
    CCamera(const char* type, const char* name, const char* values);
    virtual void V98(); virtual void V99();
    virtual void ActorCrossedPortal(CActor* actor, CPortal* portal, CActor* target);    // 100
    int word612;
    CView view;                                                 // 616
    char pad1056[16];
    int renderKind;                                             // 1072, INFERRED: 1 through a portal, 2 mirror, 3 snapshot
    vector3 portalPosition;                                     // 1076, INFERRED
    void SetPortalPosition(vector3 position) { portalPosition = position; }
};

struct CPortalManagerHelper;
struct CPortalManager {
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
    virtual int PreRenderEnd();
    virtual int Render(CCamera& camera);                        // 4
    virtual int PostPostRender(CCamera& camera);                // 5
    virtual CPortal* CreatePortalActor(const char* type, const char* name, const char* values);   // 6

    CPortalManagerHelper(CPortalManager* manager, CLevel* level);
    void operator delete(void* memory) { __dl__19CGameClassAllocatorPv(memory); }
};

struct CAutomaticPortalState {
    enum { kClosed, kLoading, kOpen, kCrossing, kCrossed, kClosing };   // INFERRED
    int state;
    unsigned int updates;                                       // since the last change of the state
    CAutomaticPortalState();
    void Set(int newState) { state = newState; updates = 0; }
};

struct CNearbyActorInfo { int isInFront; float distance; };     // INFERRED members
extern "C" void __dl__19CGameClassAllocatorPv(void*);
struct CNearbyActorList {                                       // x_std::list
    void operator delete(void* memory) { __dl__19CGameClassAllocatorPv(memory); }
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

struct CPortal : CActor {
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

    int word612;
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
