#ifndef GAME_ACTOR_COMPONENTS_HPP
#define GAME_ACTOR_COMPONENTS_HPP

// The parts of an actor. CActor owns most of them through pointers, so that an actor pays only for the parts that it uses.
// Class names are from the PS2 build. Member names are descriptive, from the functions that use them; a member called unknownN
// (N is its byte offset) has no evidence for a name yet.
#include "game/actor_math.hpp"

class CActor;
class CBounceBehaviour;
class CEmit;

class CGameClassAllocator {
public:
    static void* operator new(unsigned int size);
    static void operator delete(void* object);
};

// Owns an object made with new. INFERRED: the name.
template <class T>
class OwnedPtr {
public:
    OwnedPtr() : m_object(0) {}
    ~OwnedPtr() { delete m_object; }
    int IsSet() const { return m_object ? 1 : 0; }
    int IsNull() const { return m_object == 0; }
    T* Get() const { return m_object; }
    T* operator->() const { return m_object; }
    T& operator*() const { return *m_object; }
    void Set(T* object) {
        delete m_object;
        m_object = object;
    }

private:
    T* m_object;
};

// x_std::safe_ptr<CActor>: becomes 0 when the actor is deleted. The library has its functions.
class ActorRef {
public:
    CActor* Link(CActor* actor) __asm__("link__t8safe_ptr1Z6CActorP6CActor");
    CActor* operator->() const __asm__("__rf__17safe_ptrCFv");
    CActor* Get() const __asm__("__opP6CActor__Ct8safe_ptr1Z6CActor");
    CActor* operator()() const __asm__("__cl__Ct8safe_ptr1Z6CActor");

    void* m_links[2];
    void* m_target;  // 8
};

// The storage of an x_std::vector
template <class T>
struct VectorOf {
    int Size() const { return m_last - m_first; }
    int HasItems() const { return m_last > m_first; }
    T* First() const { return m_first; }
    T* Last() const { return m_last; }
    const T& At(unsigned int i) const { return m_first[i]; }
    T& operator[](int i) const { return m_first[i]; }

    int m_allocator;
    T* m_first;
    T* m_last;
    T* m_end;
};

class CLinks : public CGameClassAllocator {
public:
    CLinks();
    ~CLinks();
    int unknown4[5];
};

class CCollisionPart {
public:
    int unknown0;
    vector3 m_center;         // 4: of a sphere
    char unknown16[16];
    unsigned char m_kind;     // 32: 4 for a part that comes from the geometry
    char unknown33[15];
    unsigned char m_isActive; // 48
    unsigned char m_isSolid;  // 49
    char unknown50[2];
    // 52: table of virtual functions. INFERRED: the names.
    virtual void Slot1();
    virtual void SetRadius(float radius);  // 2: of a sphere
    virtual void Refresh();                // 3
};
class CCollisionGeometry : public CGameClassAllocator {
public:
    CCollisionGeometry();
    ~CCollisionGeometry();
    void Clear();
    void AddSpherePart(float radius);
    void RemovePart(int index);

    float m_radius;                     // 4
    VectorOf<CCollisionPart*> m_parts;  // 8
};

struct matrix4;
class CAnimData;
class CHotPointResource;
class CMorphExpressionData;
class CStreamFileNamesList;
// Called for a bone in place of its animation
typedef void (*BoneOverride)(const matrix4*, const matrix4*, const vector3&, int, void*);

class CMesh {
public:
    enum eBlendType { kDefaultBlend };

    void* GetCurrentAnimationFile() const;
    void SetBounds(const vector3* bounds);
    void SetMaterialPlayAndHoldAtFrame(int material, int frame);

    int m_kind;         // 0: 2 for a mesh with a skeleton
    char* m_resource;   // 4
    char unknown8[80];

    // 88: the virtual functions, in the order of the method table (0x802AF430)
    virtual ~CMesh();                                                      // 1
    virtual void Update(float time, float* from, float* to);               // 2
    virtual void Render(const matrix4& matrix, float alpha);               // 3
    virtual void fn_800FB8A0();                                            // 4
    virtual void fn_800FB8A8();                                            // 5
    virtual void fn_800FB8E4();                                            // 6
    virtual int fn_800FB8EC(int part);                                     // 7: a material
    virtual int fn_800FB8F4(int part);                                     // 8: the index of a material, -1 for none
    virtual void ShowSubspaces(int count, int* subspaces);                 // 9
    virtual void HideSubspaces(int count, int* subspaces);                 // 10
    virtual void SetMaterialVisibility(int material, float visibility);    // 11
    virtual int GetLocalMaterialIndexByName(const char* name) const;       // 12
    virtual int GetNRenderTargetMaterials();                               // 13
    virtual int GetRenderTargetMaterialN(int number);                      // 14
    virtual void SetMaterialNToRenderTargetAtN(int material, int number);  // 15
    virtual void SetAnimation(const CAnimData& animation);                 // 16
    virtual void SetAnimation(const void* animations);                     // 17: an x_std::vector of CAnimData
    virtual void SetAnimationPair(const CAnimData& first, const CAnimData& second);  // 18
    virtual void SetAnimationPairDelta(float delta);                       // 19
    virtual int GetCurrentAnimation() const;                               // 20
    virtual float GetCurrentAnimationDuration() const;                     // 21
    virtual int GetCurrentAnimationPlayMode() const;                       // 22
    virtual float GetCurrentAnimationTime() const;                         // 23
    virtual void SetCurrentAnimationTime(float time);                      // 24
    virtual void SetAnimationSpeedScaler(float scale);                     // 25
    virtual void LoadStreams(const CStreamFileNamesList* names);           // 26
    virtual void SetHotPoints(const CHotPointResource* points, int count); // 27
    virtual void GetHotPoint(int number, matrix4& matrix) const;           // 28
    virtual void GetCollisionHotPoint(int number, matrix4& matrix) const;  // 29
    virtual void GetBindMatrix(int bone, matrix4& matrix) const;           // 30
    virtual void GetBoneMatrixAtGivenTime(matrix4& matrix, int bone, float time, int flags) const;  // 31
    virtual int GetAnimReachedEnd() const;                                 // 32
    virtual int GetAnimLooped() const;                                     // 33
    virtual void LoadMorphStreams(const CStreamFileNamesList* names);      // 34
    virtual void LoadMorphExpressionStreams(const CStreamFileNamesList* names);  // 35
    virtual int SetMorphLayerAnimation(const CMorphExpressionData& morph); // 36
    virtual float GetMorphSampleRate(int morph) const;                     // 37
    virtual void GetAbsoluteRootTranslate(vector3& translation) const;     // 38
    virtual void GetRelativeRootTranslate(vector3& translation) const;     // 39
    virtual void GetAbsoluteRootRotate(quaternion& rotation) const;        // 40
    virtual void InitializeBoneOverrideTable() const;                      // 41
    virtual void InitializeBoneOverride(int bone, BoneOverride function, const matrix4& matrix, void* context, int flags) const;  // 42
    virtual void DeactivateOverrideBone(int bone) const;                   // 43
    virtual void ActivateOverrideBone(int bone) const;                     // 44
    virtual int IsOverrideBoneActive(int bone) const;                      // 45
    virtual void ForceMaterial(int material);                              // 46
    virtual int GetMaterial();                                             // 47
};

class CGeometry : public CGameClassAllocator {
public:
    CMesh* Mesh() const { return m_mesh; }
    float AnimationMultiplier() const;
    void ReplaceMesh(CMesh* mesh);
    void SetAnimationMultiplier(float multiplier) __asm__("SetAnimationMultiplier__9CGeometryFfi");

    CMesh* m_mesh;      // 4: the base takes the first word
    int unknown8;
    int m_number;       // 12: of the geometry in the file
    void* m_source;     // 16
    char unknown20[16];
    int m_isLoaded;     // 36: ResourcesAreLoaded returns it
    char unknown40[12];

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
    virtual void InitializeBoneOverride(int bone, BoneOverride function, const matrix4& matrix, void* context, int flags) const;  // 10
    virtual void DeactivateOverrideBone(int bone) const;                   // 11
    virtual void ActivateOverrideBone(int bone) const;                     // 12
    virtual int IsOverrideBoneActive(int bone) const;                      // 13
};

struct CBounds {
    vector3 m_center;
    vector3 m_size;
};
class CActorModeInfo;
class CActorTypeInfo {
public:
    char unknown0[20];
    const char* m_geometryName;  // 20: GeometryFileName returns it
    const char* m_className;     // 24: ClassName returns it
    char unknown28[40];
    void* m_hotPoints;           // 68: CHotPoints
    int unknown72;
    char unknown76[176 - 76];    // 76: the names of the streamed files (CStreamFileNamesList)
    char unknown176[12];
    CBounds m_bounds;            // 188: Bounds returns it
    char unknown212[36];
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
    void* m_enter;       // 8
    void* m_advance;     // 12
    void* m_leave;       // 16
    int m_priority;      // 20
    int m_flags;         // 24
    int m_details;       // 28
};
// INFERRED: the name
struct CActorModeInfoList {
    const CActorModeInfo* m_infos;
    const CActorModeInfoList* m_next;
};
class CActorMode {
public:
    void Reset();
    const char* Name() const;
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

    float m_health;         // 4
    float m_maximumHealth;  // 8
    float m_minimumDamage;  // 12
    int m_damageKinds;      // 16: 0 for every kind
    float m_hitStunTime;    // 20
    float m_hitStunLeft;    // 24
};

// A face of the geometry that was hit. INFERRED: the name.
struct CCollisionFace {
    char unknown0[25];
    unsigned char m_flags;  // 25
};
class CMaterial {
public:
    char unknown0[12];
    int m_flags;                  // 12
    float m_friction;             // 16: negative when the actor decides
    char unknown20[16];
    CBounceBehaviour* m_bouncer;  // 36
};
class CCollision {
public:
    vector3 FaceNormal() const;
    vector3 BouncedMovement() const;

    const CCollisionFace* m_face;  // 0
    char unknown4[16];
    float m_fraction;      // 20: of the movement, before the collision
    vector3 m_touchPoint;  // 24
    vector3 m_normal;      // 36
    CActor* m_source;      // 48: SetSourceAndTargetInfo
    CActor* m_target;      // 52
    vector3 m_start;       // 56
    vector3 m_movement;    // 68
    CMaterial* m_material; // 80
    int m_materialTypes;   // 84
    int m_targetVertex;    // 88
    int m_targetEdge;      // 92
    int m_sourcePart;      // 96
    int m_targetPart;      // 100
};
class CCollisionResponse {
public:
    CCollisionResponse() : m_isBlocked(1), m_flags(0), m_mode(4), m_hasVelocity(0) {}

    int m_isBlocked;     // 0
    int m_flags;         // 4
    int m_mode;          // 8
    vector3 m_velocity;  // 12
    int m_hasVelocity;   // 24
    int unknown28;
};

class CActorTimers : public CGameClassAllocator {
public:
    CActorTimers();

    float m_hold;             // 4
    float m_hide;             // 8
    float m_time;             // 12: SetTimer
    VectorOf<float> m_timers; // 16
};

class CActorDrawInfo : public CGameClassAllocator {
public:
    CActorDrawInfo();
    ~CActorDrawInfo();

    float m_alpha;             // 4
    int m_renderFlags;         // 8
    void* m_materialChanges;   // 12
};

class CBasicPhysics : public CGameClassAllocator {
public:
    CBasicPhysics();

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
    float m_area;       // 4: scales the drag of a region
    float unknown8[4];
    float m_density;    // 24
};
class CTumblingPhysics {
public:
    CTumblingPhysics();
    float unknown0[4];
};

class CSounds : public CGameClassAllocator {
public:
    enum eSoundSuppressState { kSuppressedByUpdate = 2 };  // INFERRED: the name of the value

    CSounds();
    ~CSounds();
    void SuppressSound(eSoundSuppressState state);
    int unknown4[5];
};

class CTimeEvents {
public:
    char unknown0[20];
    int m_mode;                 // 20: 2 while the links of an animation time run
    float m_previousTime;       // 24
    float m_currentTime;        // 28
    float unknown32;
    float m_previousAnimation;  // 36
    float m_currentAnimation;   // 40
};

class CActorJoystickInfo {
public:
    unsigned char m_isActive;    // 0
    unsigned char m_isMultiple;  // 1
    unsigned char m_isInUse;     // 2
    unsigned char unknown3;
    int unknown4;
    int m_lastId;                // 8
    int m_frame;                 // 12
};

class CActorAssociates : public CGameClassAllocator {
public:
    CActorAssociates();
    ~CActorAssociates();
    CActor* FirstPassenger() const { return m_firstPassenger; }

    ActorRef m_carrier;        // 4
    ActorRef unknown16;
    CActor* m_nextPassenger;   // 28: of the same carrier
    CActor* m_firstPassenger;  // 32
    ActorRef m_fingered;       // 36: HandleFingeredActor
    ActorRef m_spawned;        // 48: HandleSpawnedActor
    int m_regions[4];          // 60: a list of ActorRef
};

class CGroundInfo {
public:
    int unknown0;
    int m_isActive;       // 4
    char unknown8[12];
    int m_material;       // 20
    char unknown24[12];
    vector3 m_touchPoint; // 36
    int m_soundKind;      // 48: GetInformationAboutSoundToBePlayed gives it
};
class CPathFollower {
public:
    char unknown0[16];
    int m_arrivalNode;          // 16
    int m_departureNode;        // 20
    int m_recentArrivalNode;    // 24
    int m_recentDepartureNode;  // 28
};
class CBounceBehaviour {
public:
    char unknown0[112];
    float m_timeLeft;     // 112
};
class CDamageBehaviour {
public:
    char unknown0[28];
    float m_timeLeft;     // 28
};
class CPlatformBehaviour {
public:
    void HandlePassengerEmbarks(CActor& platform, CActor* passenger);
    void HandlePassengerDisembarks(CActor& platform, CActor* passenger);
    int SagWasReached() const;
    int HasReturned() const;
    void Update(CActor& platform, float time);
};
class CCounters {
public:
    void Hold(int counter);
    void Release(int counter);
};
class CBehaviours {
public:
    void Update(float time);
};

class CActorSpecialties : public CGameClassAllocator {
public:
    CActorSpecialties();
    ~CActorSpecialties();
    CPathFollower* PathFollower() const { return m_pathFollower; }
    CBounceBehaviour* Bouncer() const { return m_bouncer; }
    CDamageBehaviour* Damager() const { return m_damager; }
    CCounters* Counters() const { return m_counters; }
    CPlatformBehaviour* Platform() const { return m_platform; }

    vector3* m_spinPeriods;           // 4: the time of one turn around each axis (AddSpinPeriods)
    void* m_stepper;                  // 8: CGroundStepper
    CGroundInfo* m_groundInfo;        // 12
    CBehaviours* m_behaviours;        // 16
    int unknown20;
    int m_defaultHistory[2];          // 24: CHistoryItem
    OwnedPtr<CTumblingPhysics> m_tumblingPhysics;  // 32
    CPathFollower* m_pathFollower;    // 36
    void* m_shadow;                   // 40: CActorShadow
    CBounceBehaviour* m_bouncer;      // 44
    CDamageBehaviour* m_damager;      // 48
    void* m_keySequence;              // 52: CActorKeySequence
    const void* m_path;               // 56
    int m_pathId;                     // 60
    void* m_inventory;                // 64
    CCounters* m_counters;            // 68
    CPlatformBehaviour* m_platform;   // 72
    void* m_autoSpin;                 // 76: CAutoSpin
    void* m_interest;                 // 80: CInterest
    const void* m_trackingId;         // 84: SetTrackingId
};

class CMachineConnection {
public:
    ~CMachineConnection();
    static void operator delete(void* object);
    int Update();

    char unknown0[208];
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
        iterator(CActor* actor, CActorSiblings* siblings) {
            m_siblings = siblings;
            m_actor = actor;
        }
        int operator!=(const iterator& other) const { return m_actor != other.m_actor ? 1 : 0; }

        CActor* m_actor;
        CActorSiblings* m_siblings;
    };
    iterator begin() { return iterator(m_first, this); }
    iterator end() { return iterator(0, this); }

    CActor* m_first;
    CActor* m_last;
    int m_count;
};

#endif
