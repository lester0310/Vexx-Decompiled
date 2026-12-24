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
    vector3(float a, float b, float c) : x(a), y(b), z(c) {}
};
struct radian3 { float x, y, z; };
struct quaternion { float x, y, z, w; };
struct matrix4 { float rows[4][4]; };

// x_std::vector. Its members that are not inline are in the container units.
template <class T> struct Vector {
    int allocator;
    T* first;
    T* last;
    T* capacity;
    unsigned int size() const { return last - first; }
    bool empty() const { return last <= first; }
    T& back() const { return first[size() - 1]; }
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

struct CActorBase {
    char pad0[40];
    signed char order;                                          // 40
    char pad41[5];
    unsigned char isOn;                                         // 46
    char pad47[25];
    vector3 position;                                           // 72
    int word84;
    CLevel* level;                                              // 88
    char pad92[56];
    vector3 scale;                                              // 148
    char pad160[84];
    int usesQuaternion;                                         // 244
    quaternion rotation;                                        // 248
    radian3 angles;                                             // 264
    char pad276[332];
};
struct CActor : CActorBase {                                    // the pointer to the virtual functions is at 608
    virtual void V1(); virtual void V2(); virtual void V3(); virtual void V4();
    virtual void Render();                                      // 5
    virtual void V6(); virtual void V7();
    VIRTUALS8(A)
    virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    VIRTUALS8(B) VIRTUALS8(C) VIRTUALS8(D) VIRTUALS8(E) VIRTUALS8(F) VIRTUALS8(G) VIRTUALS8(H) VIRTUALS8(I) VIRTUALS8(J)
    virtual void V92();
    virtual void HandlePortalCrossed(CPortal* portal, CActor* actor);   // 93
    virtual void V94(); virtual void V95(); virtual void V96(); virtual void V97();

    // The rotation as angles.
    void GetAngles(radian3& out) const;
};

struct CPortalManagerHelper;
struct CPortalManager {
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
};

struct String { const char* data; };

struct CAutomaticPortalState { int word0; int word4; };

void clearTargets(Vector<ActorPtr>* targets) __asm__("fn_802439AC");
void addTarget(Vector<ActorPtr>* targets, const ActorPtr& target) __asm__("fn_8023F078");

struct CPortal : CActor {
    virtual void RigForCrossPortalActors();                     // 98
    virtual void UnRigForCrossPortalActors();                   // 99
    virtual void PreProcess(matrix4* matrix, unsigned char pass);   // 100
    virtual void PreRender(CCamera& camera, unsigned char pass);    // 101
    virtual void PostProcess(unsigned char pass);               // 102
    virtual void V103(unsigned char pass);
    virtual void RenderPortal(CCamera& camera);                 // 104
    virtual void V105(); virtual void V106();

    int word612;
    int Status;                                                 // 616
    int Mirror;                                                 // 620
    int Snapshot;                                               // 624
    float float628;
    Vector<ActorPtr> targets;                                   // 632
    int word648, word652, word656;
    float XFOV, YFOV;                                           // 660
    CPortalManager* manager;                                    // 668
    int XResolution, YResolution;                               // 672
    float automaticDistance;                                    // 680, property po_t
    int word684, word688;
    String targetName;                                          // 692, property po_n
    String targetLevel;                                         // 696, property po_l
    int automaticFlags;                                         // 700, property po_f
    CAutomaticPortalState automaticState;                       // 704
    char nearbyActors[152];                                     // 712, a CActorInfoList
    float rotationThroughPortal;                                // 864
    int word868;

    bool HasTarget() const { return targets.size() != 0; }
    bool IsVisible(unsigned char pass) const {
        if (scale.x < 0.1f || scale.y < 0.1f || scale.z < 0.1f)
            return false;
        return pass <= 1 && (HasTarget() || Mirror) && isOn;
    }
    // Leaves one target, the given actor.
    void SetTarget(CActor* actor) {
        clearTargets(&targets);
        addTarget(&targets, ActorPtr());
        targets.back().link(actor);
    }
};

#endif
