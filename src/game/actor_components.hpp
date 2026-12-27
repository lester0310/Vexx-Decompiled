#ifndef GAME_ACTOR_COMPONENTS_HPP
#define GAME_ACTOR_COMPONENTS_HPP

// The parts of an actor. CActor owns most of them through pointers, so that an actor pays only for the parts that it uses.
// Class names are from the PS2 build. Member names are descriptive, from the functions that use them; a member called unknownN
// (N is its byte offset) has no evidence for a name yet.
#include "game/actor_math.hpp"

class CActor;
class CBehaviour;
class CBounceBehaviour;
class CEmit;
class CLevel;
class CPendingLinkEvents;
class CTextFileParser;
class CRechargingLinkCauses;

class CGameClassAllocator {
public:
    static void* operator new(unsigned int size);
    static void operator delete(void* object);
};
#include "game/actor_motion.hpp"

// Owns an object made with new. INFERRED: the name.
template <class T>
class OwnedPtr {
public:
    OwnedPtr() : m_object(0) {}
    ~OwnedPtr() { delete m_object; }
    int IsSet() const { return m_object ? 1 : 0; }
    bool IsNull() const { return m_object == 0; }
    // The negation of IsNull as its own function: the compiler keeps two more instructions for it until the loop pass.
    bool IsValid() const { return !IsNull(); }
    T* Get() const { return m_object; }
    T* operator->() const { return m_object; }
    T& operator*() const { return *m_object; }
    operator T*() const { return m_object; }
    void Set(T* object) {
        delete m_object;
        m_object = object;
    }
    T* Release() {
        T* object = m_object;
        m_object = 0;
        return object;
    }

private:
    T* m_object;
};

// x_std::safe_ptr<CActor>: becomes 0 when the actor is deleted. The library has its functions.
class ActorRef {
public:
    CActor* Link(CActor* actor) __asm__("link__t8safe_ptr1Z6CActorP6CActor");
    CActor* operator->() const __asm__("__rf__17safe_ptrCFv");
    int IsSet() const { return m_target ? 1 : 0; }
    bool IsNull() const { return m_target == 0; }
    CActor& operator*() const __asm__("__ml__17safe_ptrCFv");
    CActor* Get() const __asm__("__opP6CActor__Ct8safe_ptr1Z6CActor");
    CActor* operator()() const __asm__("__cl__Ct8safe_ptr1Z6CActor");

    void* m_links[2];
    void* m_target;  // 8
};

// An ActorRef that a class owns: the library links and unlinks it. INFERRED: the name.
class CLinkedRef : public ActorRef {
public:
    CLinkedRef() __asm__("__t8safe_ptr1Z6CActor");
    ~CLinkedRef();
    CActor* GetTarget() const __asm__("get__17safe_ptrCFv");
};

// The storage of an x_std::vector
template <class T>
struct VectorOf {
    int Size() const { return m_last - m_first; }
    unsigned int Count() const { return m_last - m_first; }
    int HasItems() const { return m_last > m_first; }
    bool IsEmpty() const { return m_last <= m_first; }
    T* First() const { return m_first; }
    T* Last() const { return m_last; }
    const T& At(unsigned int i) const { return m_first[i]; }
    T& operator[](int i) const { return m_first[i]; }

    int m_allocator;
    T* m_first;
    T* m_last;
    T* m_end;
};

// The links of one cause. INFERRED: the names.
struct CLinksOfCause {
    struct Link {
        int unknown0[3];
        int m_target;  // 12: the id of an actor
    };

    char unknown0[16];
    VectorOf<Link*> m_links;  // 16
};
class CLinks : public CGameClassAllocator {
public:
    CLinks();
    ~CLinks();
    void Trigger(short cause, CLevel& level, CActor* other, CActor* actor, const void* data, CPendingLinkEvents** pending, CRechargingLinkCauses** recharging);

    unsigned int m_handledCauses;       // 4: one bit for each cause below 32
    VectorOf<CLinksOfCause*> m_causes;  // 8
};

#include "game/x_string_field.hpp"
#include "game/collision_part.hpp"
class CCollisionGeometry : public CGameClassAllocator {
public:
    CCollisionGeometry();
    ~CCollisionGeometry();
    void Clear();
    CCollisionPart* AddPart(CCollisionPart* part);
    void AddSpherePart(float radius);
    void AddSphereParts(int count, float radius);
    void RemovePart(int index);
    int FindClosestBlockingCollisionFromSphere(CCollision& collision, const CActor& actor, const vector3& start, const vector3& movement,
                                               float radius) const;
    int FindClosestBlockingCollisionFromSphere(CCollision& collision, const CActor& actor, const vector3& start, const vector3& movement,
                                               float radius, unsigned int faces) const;
    void SetRadius();
    int ClosestPartWhichIntersectsSphere(vector3& hit, const vector3& center, float radius, const CActor& actor, unsigned int faces) const;

    float m_radius;                     // 4
    VectorOf<CCollisionPart*> m_parts;  // 8
};

#include "game/mesh.hpp"
namespace Anim {
enum ePlayMode { kDefaultPlayMode };
}

class CGeometry : public CGameClassAllocator {
public:
    // The loaded file, counted: a TResourceHandle<CGeometryResources>. Defined in Geometry.cpp, as all inline functions of this class.
    struct CFile {
        inline CFile(const CFile& other);
        inline ~CFile();
        inline int IsLoaded() const;
        inline CMeshResource* Mesh() const;

        int m_number;
        class CGeometryResourceManager* m_manager;
    };

    CGeometry(const char* fileName, int unknown, signed char kind, const CStreamFileNamesList* animations);
    CGeometry(CActor* actor, const char* fileName, const CStreamFileNamesList* animations);
    void Initialize();
    float AnimationMultiplier() const;
    void ReplaceMesh(CMesh* mesh);
    void SetAnimationMultiplier(float multiplier) __asm__("SetAnimationMultiplier__9CGeometryFfi");
    void SetAnimationMultiplier(float multiplier, int isForOneAnimation);
    void SetAnimation(const CAnimData& animation);
    void ForceMaterial(int material);
    int GetMaterial();
    static void LoadIsDoneCallback(void* geometry);
    void LoadFinished();
    void AnimationsLoadedCallback();

    CMesh* m_mesh;      // 4: the base takes the first word
    int m_material;     // 8: -1 for the ones of the mesh
    CFile m_file;       // 12
    const CStreamFileNamesList* m_animations;  // 20
    CActor* m_actor;    // 24
    float m_multiplier; // 28: of the speed of the animations
    int m_isForOneAnimation;  // 32: SetAnimation sets the multiplier back to 1
    int m_isLoaded;     // 36: ResourcesAreLoaded returns it
    CAnimData* m_firstAnimation;       // 40: was set before the mesh was there
    void (*m_loadedFunction)(void*);   // 44
    void* m_loadedArgument;            // 48

    // 52: the virtual functions, in the order of the method table (0x802AF3B8)
    virtual ~CGeometry();                                                  // 1
    virtual void Update(float time);                                       // 2
    virtual void Update(float time, float* from, float* to);               // 3
    virtual void Render(const matrix4* matrix, float alpha);               // 4
    virtual void GetHotPoint(int number, matrix4& matrix) const;           // 5
    virtual void GetCollisionHotPoint(int number, matrix4& matrix) const;  // 6
    virtual void GetBindMatrix(int bone, matrix4& matrix) const;           // 7
    virtual void GetBoneMatrixAtGivenTime(matrix4& matrix, int bone, float time, int flags) const;  // 8
    virtual void InitializeBoneOverrideTable() const;                      // 9
    virtual void InitializeBoneOverride(int bone, BoneOverride function, void* context, int isActive) const;  // 10
    virtual void DeactivateOverrideBone(int bone) const;                   // 11
    virtual void ActivateOverrideBone(int bone) const;                     // 12
    virtual int IsOverrideBoneActive(int bone) const;                      // 13
};

struct CBounds {
    vector3 m_center;
    vector3 m_size;
};
class CActorModeInfo;
// An animation of a mode
class CAnimationVariation {
public:
    float m_weight;              // 0: how often it is chosen
    int m_animation;             // 4
    Anim::ePlayMode m_playMode;  // 8
    float m_speed;               // 12
};
#include "game/hot_points.hpp"
class CModeProperties {
public:
    int unknown0[3];
    int m_flags;  // 12
};
class CActorTypeInfo {
public:
    class CModeInformation : public CGameClassAllocator {
    public:
        int m_mode;                                  // 4: 0 until CActor::CreateModeTableLookup finds the name
        const char* m_name;                          // 8: an x_std::string
        VectorOf<CAnimationVariation> m_animations;  // 12
        CModeProperties* m_properties;               // 28
    };
    // The blend between two animations when no transition is given
    struct CAnimationBlendValues {
        CMesh::eBlendType m_blend;  // 0
        float m_duration;           // 4
        int m_first;                // 8
        int m_second;               // 12
        int m_isValid;              // 16
    };
    class CTransitionTarget {
    public:
        int m_mode;                 // 0: 0 until CActor::CreateAnimationTransitions finds the name
        CMesh::eBlendType m_blend;  // 4
        float m_duration;           // 8
        int m_first;                // 12
        int m_second;               // 16
        const char* m_animation;    // 20: an x_std::string
        const char* m_name;         // 24: an x_std::string
    };
    class CTransition : public CGameClassAllocator {
    public:
        int m_mode;                             // 4
        VectorOf<CTransitionTarget> m_targets;  // 8
        const char* m_name;                     // 24: an x_std::string
    };
    class CMorph : public CGameClassAllocator {
    public:
        const char* m_name;  // 4: an x_std::string
        const char* m_file;  // 8: an x_std::string
        int unknown12;
    };

    int AddReference() const;
    int RemoveReference() const;
    int HasHotPoints() const;
    int FindHotPointIndex(const char* name) const;  // below 0 when there is none
    int HotPointCount() const;
    const CHotPoint* HotPoint(int index) const;
    int GetMorphIndex(const char* name) const;
    void LoadGeometry();

    int unknown0;
    CMesh* m_mesh;               // 4: LoadGeometry
    char unknown8[8];
    const char* m_fileName;      // 16: an x_std::string
    const char* m_geometryName;  // 20: GeometryFileName returns it
    const char* m_className;     // 24: ClassName returns it
    char unknown28[40];
    void* m_hotPoints;           // 68: CHotPoints
    const CHotPointResource* m_attachPoints;  // 72: made of the hot points and the parts of the collision geometry that have a bone
    char unknown76[16];          // 76: the names of the streamed files (CStreamFileNamesList)
    VectorOf<CModeInformation*> m_modes;   // 92
    int unknown108;
    int m_modesAreFound;                   // 112: CreateModeTableLookup
    CAnimationBlendValues m_blend;         // 116
    VectorOf<CTransition*> m_transitions;  // 136
    int m_transitionsAreFound;             // 152: CreateAnimationTransitions
    VectorOf<CMorph*> m_morphs;            // 156
    int unknown172;
    vector3 m_scale;             // 176: of a prop
    CBounds m_bounds;            // 188: Bounds returns it
    char unknown212[12];
    float m_radius;              // 224: of a prop, before its scale
    const char* unknown228;      // an x_std::string
    char unknown232[16];
    CLinks* m_links;             // 248: used when the actor has no link of its own for a cause
    const CActorModeInfo* m_modeTable;  // 252: ModeTable returns it
};

class CActorModeInfo {
public:
    int HasFlag(int flag) const {
        if (!(m_flags & flag)) return 0;
        return 1;
    }

    int m_id;            // 0: 0 ends a list
    const char* m_name;  // 4
    void (*m_enter)(CActor& actor);                // 8
    void (*m_advance)(CActor& actor, float time);  // 12
    void (*m_leave)(CActor& actor);                // 16
    int m_priority;      // 20
    int m_flags;         // 24
    int (*const* m_tasks)(CActor&);  // 28: SetModeTaskList
};
// INFERRED: the name
struct CActorModeInfoList {
    const CActorModeInfo* m_infos;
    const CActorModeInfoList* m_next;
};
class CActorMode {
public:
    CActorMode();
    static void* operator new(unsigned int size);
    static void operator delete(void* object);
    void Reset();
    int HasFlag(int flag) const {
        if (m_info) return m_info->HasFlag(flag);
        return 0;
    }

    int m_current;                 // 0
    int m_previous;                // 4
    const CActorModeInfo* m_info;  // 8
    void* m_details;               // 12
    float m_time;                  // 16
    int (*const* m_firstTask)(CActor&);  // 20
    int (*const* m_task)(CActor&);       // 24
    int m_isUpdated;               // 28
    int m_isManaged;               // 32
    int m_isLocked;                // 36
};

class CActorHealth : public CGameClassAllocator {
public:
    CActorHealth();
    int ParseProperty(CTextFileParser& parser);
    static bool IsProperty(const CTextFileParser& parser);

    float m_health;         // 4
    float m_maximumHealth;  // 8
    float m_minimumDamage;  // 12
    int m_damageKinds;      // 16: 0 for every kind
    float m_hitStunTime;    // 20
    float m_hitStunLeft;    // 24
};

class CMaterial : public CGameClassAllocator {
public:
    char unknown4[8];
    int m_flags;                  // 12
    float m_friction;             // 16: negative when the actor decides
    int unknown20;
    int m_damageKinds;            // 24: the kinds of damage that the surface does. INFERRED: the name
    float m_damage;               // 28
    int unknown32;
    CBounceBehaviour* m_bouncer;  // 36
    int unknown40;
    // 44: table of virtual functions
    virtual ~CMaterial();                                          // 1
    virtual void Apply1(const CActor& self, CActor& other) const;  // 2
    virtual void Apply2(const CActor& self, CActor& other) const;  // 3
};
#include "game/collision_record.hpp"
class CCollisionResponse {
public:
    CCollisionResponse() {
        m_isBlocked = 1;
        m_flags = 0;
        m_mode = 4;
        m_hasVelocity = 0;
    }
    CCollisionResponse(int tries) : m_isBlocked(1), m_flags(0), m_mode(tries), m_hasVelocity(0) {}

    int m_isBlocked;     // 0
    int m_flags;         // 4
    int m_mode;          // 8
    vector3 m_velocity;  // 12
    int m_hasVelocity;   // 24
    int unknown28;
};

class CActorTimers : public CGameClassAllocator {
public:
    struct Timers : VectorOf<float> {
        ~Timers();
    };

    CActorTimers();
    ~CActorTimers() {}
    int IsEmpty() const;
    int ParseProperty(CTextFileParser& parser);
    static bool IsProperty(const CTextFileParser& parser);

    float m_hold;             // 4
    float m_hide;             // 8
    float m_time;             // 12: SetTimer
    Timers m_timers;          // 16
};

class CActorUpdateInfo : public CGameClassAllocator {
public:
    CActorUpdateInfo();
    int ParseProperty(CTextFileParser& parser);

    int m_flags;          // 4
    float m_activeRange;  // 8
};

class CActorDrawInfo : public CGameClassAllocator {
public:
    CActorDrawInfo();
    ~CActorDrawInfo();
    CActorDrawInfo& operator=(const CActorDrawInfo& other);
    int IsEmpty() const;
    int ParseProperty(CTextFileParser& parser);
    static bool IsProperty(const CTextFileParser& parser);

    float m_alpha;             // 4
    int m_renderFlags;         // 8
    struct CMaterialChanges* m_materialChanges;  // 12
};

class CBasicPhysics : public CGameClassAllocator {
public:
    CBasicPhysics();
    void SetMass(float mass);
    void CorrectSpeed();
    float BounceBack(const CBasicPhysics* other, const vector3& normal, float friction, float elasticity);
    float Nudge(CBasicPhysics& other, const vector3& normal, float friction, float elasticity);
    int ParseProperty(CTextFileParser& parser);
    static bool IsProperty(const CTextFileParser& parser);
    void AddForce(const vector3& force) { m_force += force; }

    float m_mass;          // 4
    float m_inverseMass;   // 8
    float m_gravity;       // 12
    float m_maximumSpeed;  // 16
    float m_friction;      // 20
    float m_elasticity;    // 24
    vector3 m_velocity;    // 28
    vector3 m_force;       // 40
    vector3 m_lastForce;   // 52
};
class CFloatingPhysics : public CGameClassAllocator {
public:
    CFloatingPhysics();
    int ParseProperty(CTextFileParser& parser);
    static bool IsProperty(const CTextFileParser& parser);

    float m_area;       // 4: property "DragE", scales the drag of a region
    float m_splash;     // 8: property "a_fenm", factor of the vertical speed at the entry. INFERRED: this name and the next ones
    float m_buoyancy;   // 12: property "FlExF"
    float m_jumpSpeed;  // 16: property "a_fexs"
    float m_depth;      // 20
    float m_density;    // 24: property "Density"
};
class CAngularPhysics : public CGameClassAllocator {
public:
    CAngularPhysics();
    void Update(const radian3& angles, float time);
    int IsEmpty() const;
    int ParseProperty(CTextFileParser& parser);
    static bool IsProperty(const CTextFileParser& parser);

    vector3 m_inertia;   // 4: 0 for an axis that does not turn
    char unknown16[48];
    vector3 m_velocity;  // 64
    vector3 m_force;     // 76
    char unknown88[36];
};
class CTumblingPhysics {
public:
    CTumblingPhysics();

    vector3 m_axis;
    float m_rate;  // 12: around the axis
};

class CSoundInfo;
class CLevel;
#include "game/sounds.hpp"

class CAnimationLinksList;
class CTimeEvents : public CGameClassAllocator {
public:
    CTimeEvents(CAnimationLinksList* links);
    ~CTimeEvents();

    // Runs the links of the times between two times of an animation
    void UpdateAnimationEvents(CActor& actor, int animation, float from, float to) __asm__("sym_UpdateAnimationEvents");

    char unknown4[16];
    int m_mode;                 // 20: 2 while the links of an animation time run
    float m_previousTime;       // 24
    float m_currentTime;        // 28
    float unknown32;
    float m_previousAnimation;  // 36
    float m_currentAnimation;   // 40
    int unknown44;
};

// The number of a controller
class CJoystick {
public:
    CJoystick(int number) : m_number(number) {}
    CJoystick() {}

    int unknown0;
    int m_number;  // 4
};
class CActorJoystickInfo {
public:
    CActorJoystickInfo();
    ~CActorJoystickInfo();
    void SetNumber(int number) __asm__("SetJoystick__18CActorJoystickInfoFQ212CPs2Joystick6Number");  // INFERRED: the names of the three functions
    void SetMultiple() __asm__("UseAll__18CActorJoystickInfoFv");
    void SetInUse() __asm__("UseAllInUse__18CActorJoystickInfoFv");

    unsigned char m_isActive;    // 0
    unsigned char m_isMultiple;  // 1
    unsigned char m_isInUse;     // 2
    unsigned char unknown3;
    CJoystick m_joystick;        // 4: the last one
    int m_frame;                 // 12
};

// x_std::list<safe_ptr<CActor> >. The library has its functions. INFERRED: the name.
class ActorRefList {
public:
    struct Node {
        Node* m_next;
        Node* m_previous;
        ActorRef m_actor;  // 8
    };
    struct iterator {
        ActorRef& operator*() const { return m_node->m_actor; }
        iterator& operator++() {
            m_node = m_node->m_next;
            return *this;
        }
        bool operator!=(const iterator& other) const { return m_node != other.m_node; }

        Node* m_node;
    };
    int size() const __asm__("size__CQ25x_stdt4list2Zt8safe_ptr1Z6CActorZQ25x_stdt9allocator1Zt8safe_ptr1Z6CActor");
    void clear() __asm__("clear__Q25x_stdt4list2Zt8safe_ptr1Z6CActorZQ25x_stdt9allocator1Zt8safe_ptr1Z6CActor");
    // The variable arguments are only for the calling convention of the retail code.
    iterator begin(...) __asm__("begin__Q25x_stdt4list2Zt8safe_ptr1Z6CActorZQ25x_stdt9allocator1Zt8safe_ptr1Z6CActor");
    iterator end(...) __asm__("SetThickness__4CFogPc");  // the linker merged both
    iterator begin(...) const __asm__("begin__CQ25x_stdt4list2Zt8safe_ptr1Z6CActorZQ25x_stdt9allocator1Zt8safe_ptr1Z6CActor");
    iterator end(...) const __asm__("end__CQ25x_stdt4list2Zt8safe_ptr1Z6CActorZQ25x_stdt9allocator1Zt8safe_ptr1Z6CActor");

private:
    int m_words[5];
};

class CActorAssociates : public CGameClassAllocator {
public:
    CActorAssociates();
    ~CActorAssociates();
    CActor* FirstPassenger() const { return m_firstPassenger; }

    ActorRef m_carrier;        // 4
    ActorRef m_lastCarrier;    // 16: HandleCarrierChange was called for it
    CActor* m_nextPassenger;   // 28: of the same carrier
    CActor* m_firstPassenger;  // 32
    ActorRef m_fingered;       // 36: HandleFingeredActor
    ActorRef m_spawned;        // 48: HandleSpawnedActor
    ActorRefList m_regions;    // 60
};

// What an actor stands on: the best ground of the collisions that Consider got
class CGroundInfo : public CGameClassAllocator {
public:
    CGroundInfo();
    ~CGroundInfo();
    void Consider(const CCollision& collision);
    vector3 TouchPoint() const { return m_touchPoint; }

    int m_isActive;         // 4
    float m_lowestNormal;   // 8: steeper ground does not count
    int m_kinds;            // 12: of actors that count as ground
    int m_ignoredKinds;     // 16
    int m_isValid;          // 20: there is ground
    vector3 m_normal;       // 24
    vector3 m_touchPoint;   // 36
    int m_soundKind;        // 48: the material types; GetInformationAboutSoundToBePlayed gives it
    CLinkedRef m_actor;     // 52
    float m_height;         // 64: of the moving actor at the contact
    int unknown68;
};
class CPathFollower;  // path_followers.hpp
class CBounceBehaviour {
public:
    CBounceBehaviour();
    int Bounce(CActor& actor, CActor& target, const CCollision& collision) const;
    int Bounce(CActor& actor, CActor& target, const CCollision& collision);
    int ParseProperty(CTextFileParser& parser);
    static bool IsProperty(const CTextFileParser& parser);

    char unknown0[96];
    int m_targetKinds;    // 96
    int m_state;          // 100
    float m_stateTime;    // 104
    float m_repeatTime;   // 108
    float m_timeLeft;     // 112
};
class CDamageBehaviour : public CGameClassAllocator {
public:
    CDamageBehaviour();
    ~CDamageBehaviour();
    int ParseProperty(CTextFileParser& parser);
    static bool IsProperty(const CTextFileParser& parser);
    void ApplyEntryDamage(CActor& source, CActor& target);
    void Apply(CActor& source, CActor& target, float time);
    int DoesDamageTo(const CActor& target) const;

    int m_targetKinds;    // 4
    int m_damageKind;     // 8
    float m_touchDamage;  // 12
    float m_entryDamage;  // 16
    int m_isPerSecond;    // 20
    float m_repeatTime;   // 24
    float m_timeLeft;     // 28
};
#include "game/platform_behaviour_class.hpp"
class CCounters : public CGameClassAllocator {
public:
    struct CCounter {
        int m_kind;   // 0
        int m_value;  // 4
    };
    struct Counters : VectorOf<CCounter> {
        ~Counters();
    };

    CCounters(int count);
    ~CCounters() {}
    void Hold(int counter);
    void Release(int counter);
    void Reset(int counter);
    CCounter& At(int counter) { return m_counters[counter - 1]; }
    const CCounter& At(int counter) const { return m_counters[counter - 1]; }

    Counters m_counters;  // 4
};
// An x_std::vector of behaviours. The library has its functions.
class BehaviourList {
public:
    struct Allocator {
        Allocator() {}
    };
    BehaviourList(const Allocator& allocator = Allocator()) __asm__("__ct__Q25x_std56vector_P10CBehaviour_Q25x_std24allocator_P10CBehaviour__FRCQ25x_std24allocator_P10CBehaviour_");
    ~BehaviourList();
    void push_back(CBehaviour* const& behaviour) __asm__("push_back__Q25x_std56vector_P10CBehaviour_Q25x_std24allocator_P10CBehaviour__FRCP10CBehaviour");
    CBehaviour** erase(CBehaviour** position) __asm__("erase__Q25x_std56vector_P10CBehaviour_Q25x_std24allocator_P10CBehaviour__FPP10CBehaviour");
    void pop_back() __asm__("pop_back__Q25x_std56vector_P10CBehaviour_Q25x_std24allocator_P10CBehaviour__Fv");
    bool empty() const { return !(m_last > m_first); }
    CBehaviour*& back() { return m_last[-1]; }
    CBehaviour** begin() { return m_first; }
    CBehaviour** end() { return m_last; }

private:
    Allocator m_allocator;
    CBehaviour** m_first;
    CBehaviour** m_last;
    CBehaviour** m_capacity;
};
class CBehaviours : public CGameClassAllocator {
public:
    CBehaviours();
    ~CBehaviours();
    void Add(CBehaviour* behaviour);
    void Clear();
    void Update(float time);

private:
    BehaviourList m_behaviours;  // 4
};

class CActorSpecialties : public CGameClassAllocator {
public:
    CActorSpecialties();
    ~CActorSpecialties();
    int Reduce();
    void AddSpinPeriods();
    void AddBounce(const CBounceBehaviour& bounce);
    void AddDamage(const CDamageBehaviour& damage);
    void AddPlatform(const CPlatformBehaviour& platform);
    vector3* SpinPeriods() const { return m_spinPeriods; }
    CGroundStepper* Stepper() const { return m_stepper; }
    CGroundInfo* GroundInfo() const { return m_groundInfo; }
    class CAutoSpin* AutoSpin() const { return m_autoSpin; }
    CPathFollower* PathFollower() const { return m_pathFollower; }
    CBounceBehaviour* Bouncer() const { return m_bouncer; }
    CDamageBehaviour* Damager() const { return m_damager; }
    CCounters* Counters() const { return m_counters; }
    CPlatformBehaviour* Platform() const { return m_platform; }

    vector3* m_spinPeriods;           // 4: the time of one turn around each axis (AddSpinPeriods)
    CGroundStepper* m_stepper;        // 8: CActor::UseStep
    CGroundInfo* m_groundInfo;        // 12
    CBehaviours* m_behaviours;        // 16
    int unknown20;
    int m_defaultHistory[2];          // 24: CHistoryItem
    CTumblingPhysics* m_tumblingPhysics;  // 32
    CPathFollower* m_pathFollower;    // 36
    class CActorShadow* m_shadow;     // 40
    CBounceBehaviour* m_bouncer;      // 44
    CDamageBehaviour* m_damager;      // 48
    class CActorKeySequence* m_keySequence;  // 52
    const void* m_path;               // 56
    int m_pathId;                     // 60
    void* m_inventory;                // 64
    CCounters* m_counters;            // 68
    CPlatformBehaviour* m_platform;   // 72
    class CAutoSpin* m_autoSpin;      // 76
    class CInterest* m_interest;      // 80
    const void* m_trackingId;         // 84: SetTrackingId
};

class CMachinePartFormula {
public:
    enum InputChannelType { kNoInput };    // INFERRED: the names of the values
    enum OutputChannelType { kNoOutput };

    CMachinePartFormula();
    static void SetChannel(CActor& actor, OutputChannelType channel, float value);
    static void AddToChannel(CActor& actor, OutputChannelType channel, float value);
    static void AddToChannel(CActor& actor, OutputChannelType channel, float value, float minimum, float maximum);
    static float ChannelValue(const CActor& actor, OutputChannelType channel);
    static float ChannelValue(const CActor& actor, InputChannelType channel);
    int ParseProperty(CTextFileParser& parser);
    float Update(float time);  // returns the part of the time that was left
    float Value(const CActor& actor, const vector3& position, const radian3& angles, float time) const;
    void ApplyValue(float value, CActor& actor, const vector3& position) const;

    char unknown0[36];
    float m_timeLeft;  // 36: below 0 the connection ends
    char unknown40[12];
    int m_channel;     // 52: the output channel that drives the part
    int m_kind;        // 56
    char unknown60[80];
};
class CMachineConnection : public CGameClassAllocator {
public:
    enum ConnectionType { kChannels };  // INFERRED: the name of the value

    static void ConnectMachineParts(CActor& driver, CActor& driven, int driverHotPoint, int drivenHotPoint, ConnectionType type,
                                    const CMachinePartFormula& formula);
    ~CMachineConnection();
    int Update();

    vector3 m_position;             // 4: of the driving actor, when the formula was applied last
    radian3 m_angles;               // 16
    vector3 m_drivenPosition;       // 28
    char unknown40[28];
    CMachinePartFormula m_formula;  // 68
    ActorRef m_actor;    // 208: the other actor
    char unknown220[12];
    int m_hotPoint;      // 232: Render of the player
    int m_bone;          // 236: below 0 there is no place
};
typedef VectorOf<CMachineConnection*> MachineConnections;
class CActorChannelConnections : public CGameClassAllocator {
public:
    CActorChannelConnections();
    ~CActorChannelConnections();

    ActorRef m_drivingMachinePart;       // 4
    MachineConnections m_drivenParts;    // 16
    MachineConnections m_channels;       // 32
    VectorOf<ActorRef> m_channelDrivers; // 48
};

// The storage of a list of actors through CActorSiblingLinks
struct CActorSiblings {
    struct iterator {
        iterator() {}
        iterator(CActor* actor, CActorSiblings* siblings) {
            m_siblings = siblings;
            m_actor = actor;
        }
        int operator!=(const iterator& other) const { return m_actor != other.m_actor ? 1 : 0; }
        iterator& operator++();

        CActor* m_actor;
        CActorSiblings* m_siblings;
    };
    iterator begin() { return iterator(m_first, this); }
    iterator end() { return iterator(0, this); }

    CActorSiblings() : m_first(0), m_last(0), m_count(0) {}
    void clear(bool deletes) __asm__("clear__41CInlineList_6CActor_18CActorSiblingLinks_Fb");

    CActor* m_first;
    CActor* m_last;
    int m_count;
};

#endif
