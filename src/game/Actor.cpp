// Vexx (GJXP51) - CActor: everything in a level that has a place
// Range: .text 0x800CAB80 - 0x800D6FF0
//
// The functions before this range (actor_collision_response.cpp and actor_hierarchy_behavior_suite.cpp) belong to the same file of the
// original. They stay apart until the four movement functions match. The last constants are in actor_constants.cpp.
#pragma implementation "actor_class"
#include "game/paired_matrix.hpp"
#include "game/actor.hpp"
#include "game/path_followers.hpp"
#include "game/safe_ptr.hpp"

class CGame;

struct fcolor3 {
    fcolor3(unsigned int color) __asm__("__ct__7fcolor3F5color");  // a byte for each part

    float r, g, b;
};

class CMorphExpressionData {
public:
    int m_morph;  // 0
};
// Goes through the links that an actor has for one cause
class CLinkCauseIterator {
public:
    int Begin(const CLinks* links, short cause) __asm__("Begin__18CLinkCauseIteratorFPC6CLinkss");
    void operator++() __asm__("__pp__18CLinkCauseIteratorFv");
    int IsValid() const { return m_current ? 1 : 0; }

    const CLinks* m_links;  // 0
    short m_cause;          // 4
    int unknown8;
    const void* m_current;  // 12
};
// A mesh of kind 2. INFERRED: the name.
struct CSkeletonMesh : CMesh {
    char* m_resource;     // 92: the skeleton is at 80
};
// The data of cause 19: CControllerLinkCause::CDetails
struct CControllerDetails {
    CControllerDetails() {}
    void MakeAssignmentDetails(int isAssigned) __asm__("MakeAssignmentDetails__Q220CControllerLinkCause8CDetailsFi");

    int m_kind, m_value;
};

// A particle that follows the actor. INFERRED: the names of the members.
struct CParticleOwnedByActor {
    CParticleOwnedByActor(CEmit* emitter) : m_emitter(emitter), m_endsWithMode(0), m_whenReleased(0) {}

    CEmit* m_emitter;
    int m_endsWithMode;
    int m_whenReleased;
};
struct ParticleNode {
    ParticleNode *m_next, *m_previous;
    CParticleOwnedByActor m_particle;
};
// Iterators of x_std::list
struct RegionIterator {
    void* m_node;
    int operator!=(const RegionIterator& other) const {
        if (m_node == other.m_node) return 0;
        return 1;
    }
    void operator++() { m_node = *static_cast<void**>(m_node); }
};
struct ParticleIterator {
    ~ParticleIterator() {}
    int operator!=(const ParticleIterator& other) const {
        if (m_node == other.m_node) return 0;
        return 1;
    }
    void operator++() { m_node = m_node->m_next; }

    ParticleNode* m_node;
};
struct ErasedParticle : ParticleIterator {
    ErasedParticle() {}
    ErasedParticle(const ErasedParticle& other) { m_node = other.m_node; }
};
extern "C" const float lbl_80267CB0;  // 0.0
struct MaterialChange {
    MaterialChange() : m_material(0), m_value(lbl_80267CB0) {}

    int m_material;
    float m_value;
};

extern "C" {
extern CGame* _g_Game;
extern CActor::dynamic_cast_info_type m_dynamic_cast_info__6CActor;
extern int SubsystemControl__13DebugSettings[];
extern void (*_STDIO_Synchronize)();

// The constants of the small functions, in actor_constants.cpp
extern const float lbl_80267C74;  // 0.0
extern const float lbl_80267C78;  // 1.0
extern const float lbl_80267C7C;  // 1.0
extern const float lbl_80267C8C;  // 0.0
extern const float lbl_80267C90;  // 0.0
extern const float lbl_80267C94;  // 0.0
extern const float lbl_80267C98;  // 0.0
extern const float lbl_80267C9C;  // 0.0
extern const float lbl_80267CA0;  // 0.0
extern const float lbl_80267CA4;  // 0.0
extern const float lbl_80267CA8;  // 0.0
extern const float lbl_80267CAC;  // 1.0
extern const float lbl_80267CB8;  // 0.0
extern const float lbl_80267CBC;  // 1.0
extern const float lbl_80267CC0;  // 1.0
extern const float lbl_80267CC4;  // 0.0

extern char NoAutoSpin_12689[];
void __dt__9CAutoSpinFv(void*, int);
void LogWarning__5CGameFPCce(CGame*, const char*, ...);
int x_stricmp__FPCcT0(const char*, const char*);
float x_atan2__Fff(float, float);
float x_MinAngleDiff__Fff(float, float);
const float& max__H1Zf_5x_stdRCX01T1_RCX01(const float&, const float&);
int ActorCanSkipTurningCollisions__FRC6CActor(const CActor*);
void SetHistoryItem__12CHistoryItemFUi(int* history, unsigned int item);
int LoadSound__7CSoundsFRC10CSoundInfoii(CSounds*, const CSoundInfo&, int, int);
void unsuppressSound(CSounds*);
void updateEvents(CTimeEvents*, CActor&, float);
CGeometry* __ct__9CGeometryFP6CActorPCcPC20CStreamFileNamesList(void*, CActor*, const char*, const char*);
MaterialChange* Find__16CMaterialChangesFi(void*, int);
void Add__14CActorDrawInfoFRC15CMaterialChange(CActorDrawInfo*, const MaterialChange&);

// The grids of the level
void AddActor__17CActorRenderGridsFR6CActorRPCv(void*, CActor*, const void*&);
void AddActor__20CActorCollisionGridsFR6CActorRPCv(void*, CActor*, const void*&);
void RemoveActor__17CActorRenderGridsFR6CActorRPCv(void*, CActor*, const void*&);
void RemoveActor__17CActorUpdateGridsFR6CActorRPCv(void*, CActor*, const void*&);
void RemoveActor__20CActorCollisionGridsFR6CActorRPCv(void*, CActor*, const void*&);

// Functions of the containers of the library
RegionIterator beginRegions(const void*, ...);
RegionIterator endRegions(const void*, ...);
CActor* regionActor(const RegionIterator&);
void clear__Q25x_stdt4list2Zt8safe_ptr1Z6CActorZQ25x_stdt9allocator1Zt8safe_ptr1Z6CActor(int* list);
ParticleIterator beginParticles(void*, ...);
ParticleIterator endParticles(void*, ...);
ParticleIterator eraseParticle(void*, const ParticleIterator&, ...);
void appendParticle(void*, const CParticleOwnedByActor&);
void appendUpdate(VectorOf<CActor::UpdateEntry>*, const CActor::UpdateEntry&);
CActor::UpdateEntry* insertUpdate(VectorOf<CActor::UpdateEntry>*, CActor::UpdateEntry*, const CActor::UpdateEntry&);
void pushChild(CActorSiblings*, CActor*);
CActorSiblings::iterator eraseChild(CActorSiblings*, CActor*, int, ...);
void addBehaviour(CBehaviours*, CBehaviour*);
void push_back__Q25x_std72vector_P18CMachineConnection_Q25x_std32allocator_P18CMachineConnection__FRCP18CMachineConnection(
    MachineConnections*, CMachineConnection* const&);
CMachineConnection** eraseConnection(MachineConnections*, CMachineConnection**);
ActorRef* findDriver(ActorRef*, ActorRef*, const CActor* const&);
ActorRef* find_P17safe_ptr_6CActor__P6CActor___5x_stdFP17safe_ptr_6CActor_P17safe_ptr_6CActor_RCP6CActor(ActorRef*, ActorRef*, const CActor* const&);  // a second copy of the same function
ActorRef* eraseDriver(VectorOf<ActorRef>*, ActorRef*);
}

extern "C" const char* m_EmptyData__Q25x_std6string;

// The names of the files of an animation
class CAnimationStreamFileNames {
public:
    CAnimationStreamFileNames() {
        m_animation = m_EmptyData__Q25x_std6string;
        m_morph = m_EmptyData__Q25x_std6string;
    }
    CAnimationStreamFileNames(const CAnimationStreamFileNames& other);

    const char* m_animation;  // 0: both are an x_std::string
    const char* m_morph;      // 4
};
struct NamesAllocator {
    NamesAllocator() {}
};
// An x_std::vector
struct Names {
    void Construct(const NamesAllocator& allocator)
        __asm__("__ct__Q25x_std84vector_25CAnimationStreamFileNames_Q25x_std38allocator_25CAnimationStreamFileNames__FRCQ25x_std38allocator_25CAnimationStreamFileNames_");
    void Resize(unsigned int size, const CAnimationStreamFileNames& value) __asm__("resize__Q25x_std84vector_25CAnimationStreamFileNames_Q25x_std38allocator_25CAnimationStreamFileNames__FUi25CAnimationStreamFileNames");
    void resize(unsigned int size) { Resize(size, CAnimationStreamFileNames()); }
    Names(unsigned int size) {
        Construct(NamesAllocator());
        resize(size);
    }
    ~Names();
    CAnimationStreamFileNames& operator[](int i) { return m_first[i]; }

    int m_allocator;
    CAnimationStreamFileNames* m_first;
    CAnimationStreamFileNames* m_last;
    CAnimationStreamFileNames* m_end;
};
class CStreamFileNamesList {
public:
    CStreamFileNamesList(unsigned int size) : m_names(size) {}
    ~CStreamFileNamesList() {}

    Names m_names;
};
class CAnimData {
public:
    CAnimData(int animation, int playMode, int flags, float speed, int blend, float duration, int second)
        : m_animation(animation), m_playMode(playMode), m_flags(flags), m_speed(speed), m_blend(blend), m_duration(duration), unknown24(second) {}

    int m_animation, m_playMode, m_flags;
    float m_speed;
    int m_blend;
    float m_duration;
    int unknown24;
};
class CMesh::CAnimations {
public:
    char unknown0[48];
    int m_count;  // 48
};
class CAnimationLinksList {
public:
    bool IsFilled() const { return m_last > m_first; }

    int m_allocator;
    void **m_first, **m_last;
};
class CDamageInfo {
public:
    float m_amount;    // 0
    int m_kind;        // 4
    CActor* m_from;    // 8
};
class CInventory : public CGameClassAllocator {
public:
    char unknown4[12];
    virtual ~CInventory();
};

// The part of an emitter that an actor uses; emit.hpp has all of it.
class CParticleStart {
public:
    int unknown0[2];
    int m_flags;         // 8
    char unknown12[24];
    vector3 m_velocity;  // 36
    char unknown48[404];
    virtual ~CParticleStart();
    virtual void Virtual2();
    virtual void SetRenderDisabled(int disabled);  // 3
};
class CEmit : public CParticleStart {
public:
    void SetIsAlive(int alive) __asm__("SetIsAlive__9CParticleFi");
    void Follow(CActor* actor) { m_followed.Link(actor); }

    char unknown456[8];
    ActorRef m_followed;  // 464
};
// What a new particle gets from the actor that makes it
struct CSpawnParticleVars {
    CSpawnParticleVars() { Reset(); }
    void Reset() __asm__("Clear__18CSpawnParticleVarsFv");

    int m_isPositionOnly;     // 0
    int m_follows;            // 4
    safe_ptr<CActor> m_actor; // 8
    int m_hotPoint;           // 20
    const void* m_trackingId; // 24
    unsigned int m_data;      // 28
};
class CParticleContainer {
public:
    CEmit* SpawnParticle(const char* name, int kind, const matrix4& matrix, const CSpawnParticleVars* vars)
        __asm__("SpawnParticle__18CParticleContainerFPCciRC7matrix4PC18CSpawnParticleVars");
};
class CGameClock {
public:
    char unknown0[12];
    int m_stoppedPlayers;  // 12: a bit for each player
    float m_seconds;       // 16
    int unknown20;
    float m_scale;         // 24
};
class CGame {
public:
    char unknown0[212];
    CGameClock* m_clock;
};

// The iterator of the functions that stand before the small ones: it has no destructor.
struct ParticlePlace {
    int operator!=(const ParticlePlace& other) const {
        if (m_node == other.m_node) return 0;
        return 1;
    }
    void operator++() { m_node = m_node->m_next; }
    CParticleOwnedByActor& operator*() const { return m_node->m_particle; }

    ParticleNode* m_node;
};
// x_std::string, where the code changes one
struct EditedString {
    EditedString& operator=(const EditedString& other) __asm__("__as__Q25x_std6stringFRCQ25x_std6string");
    const char* c_str() const { return m_text; }
    void clear() __asm__("clear__Q25x_std6stringFv");
    void reserve(unsigned int size) __asm__("reserve__Q25x_std6stringFUi");

    const char* m_text;
};
static inline EditedString& StringOf(const char*& text) { return reinterpret_cast<EditedString&>(text); }
static inline const EditedString& StringOf(const char* const& text) { return reinterpret_cast<const EditedString&>(text); }

// A safe_ptr that is made from an actor
class SafeActor {
public:
    SafeActor(CActor* actor) __asm__("__ct__17safe_ptr_6CActor_FP6CActor");
    ~SafeActor();

    void* m_words[3];
};

extern "C" {
ParticlePlace firstParticle(void*, ...) __asm__("beginParticles");
ParticlePlace lastParticle(void*, ...) __asm__("endParticles");
void clearParticles(void*);
void clear__Q25x_std66vector_16CRechargingCause_Q25x_std29allocator_16CRechargingCause__Fv(void*);
void RumblePlay__13CInputManagerFiiff(int player, int motor, float intensity);  // CInputManager::RumblePlay
float Distance__10CCollisionCFv(const CCollision&);
float x_frand__Fff(float low, float high);
extern int lbl_80309C00;
extern const char lbl_80267608[];  // ""
void Print__7CDebugIFiPCce(void*, int, const char*, ...);
void AddActor__17CActorUpdateGridsFR6CActorfRPCv(void*, CActor*, float, const void*&);
}
struct ActorRefs : VectorOf<ActorRef> {
    void push_back(const SafeActor&) __asm__("push_back__Q25x_std68vector_17safe_ptr_6CActor__Q25x_std30allocator_17safe_ptr_6CActor___FRC17safe_ptr_6CActor_");
};
static inline void addConnection(MachineConnections* list, CMachineConnection* const& connection) {
    push_back__Q25x_std72vector_P18CMachineConnection_Q25x_std32allocator_P18CMachineConnection__FRCP18CMachineConnection(list, connection);
}

static inline CBasePath* PathOf(const void* path) { return static_cast<CBasePath*>(const_cast<void*>(path)); }
static inline void Subtract(radian3& a, const radian3& b) {
    a.x -= b.x;
    a.y -= b.y;
    a.z -= b.z;
}
static inline void SetInventoryOf(CActorSpecialties* specialties, CInventory* inventory) {
    delete static_cast<CInventory*>(specialties->m_inventory);
    specialties->m_inventory = inventory;
}

// The functions of the movement, which are in other files until they are finished, use these too. INFERRED: the names.
// What the update of one actor keeps for the functions that it calls
struct UpdateState {
    vector3 m_start;        // 0: the position before the update
    vector3 m_gravityStep;  // 12: the last change of the position by gravity
    int m_isPushed;         // 24
    vector3 m_push;         // 28: the direction
    float m_pushLength;     // 40
};
extern const vector3 s_noTurn __asm__("ZeroRotations");
extern UpdateState s_update __asm__("UpdateState");
struct Cosine {
    Cosine(float angle) { m_value = x_cos__Ff(angle); }
    operator float() const { return m_value; }

    float m_value;
};
extern Cosine s_floorSlope __asm__("Cosine_SlopeToConsiderWall");  // the height of the normal of a floor
extern Cosine s_steepSlope __asm__("Cosine_SlopeToConsiderCeiling");

extern "C" {
extern const float s_one __asm__("lbl_80267B88");
extern const float s_zero __asm__("lbl_80267B8C");
extern const float s_minusOne __asm__("lbl_80267B90");
extern const float s_floorAngle __asm__("lbl_80267B94");
extern const float s_steepAngle __asm__("lbl_80267B98");
}
// Constants of a few small functions; the end of the file has the values.
extern "C" const float s_constants[] __asm__("lbl_80267BA4");

static inline int IsSetToCollide(const CActor* actor) {
    int isSet = 1;
    if (!(actor->m_settings & CActor::kCollides)) isSet = 0;
    return isSet;
}
static inline int Collides(const CActor* actor) {
    int result = 0;
    if (IsSetToCollide(actor) && actor->m_isActive && actor->m_collision.IsSet()) result = 1;
    return result;
}

class CBehaviour {
public:
    char unknown0[8];
    CActor* m_owner;  // 8
    char unknown12[12];
    // 24: table of virtual functions
    virtual void Slot1();
    virtual void Start();  // 2. INFERRED: the name
};

// ---- Small helpers. INFERRED: the names. They are no methods, because the compiler tells the spellings apart.
static inline const vector3& PositionOf(const CActor* actor) { return actor->m_position; }
static inline const radian3& OrientationOf(const CActor* actor) { return actor->m_orientation; }

static inline int Has(int flags, int mask) {
    if (!(flags & mask)) return 0;
    return 1;
}
static inline float Larger(float a, float b) { return a >= b ? a : b; }
static inline float Smaller(float a, float b) { return a <= b ? a : b; }
template <class T>
static inline void Replace(T*& owned, T* object) {
    delete owned;
    owned = object;
}
static inline void SetAll(vector3& v, float value) { v.x = v.y = v.z = value; }
static inline void Reverse(vector3& v) {
    v.x = -v.x;
    v.y = -v.y;
    v.z = -v.z;
}
static inline void AddTo(vector3& v, const vector3& change) {
    v.x += change.x;
    float y = v.y + change.y;
    float z = v.z + change.z;
    v.y = y;
    v.z = z;
}

static inline int PublicSetting(const CActor* actor, int setting) { return (actor->m_settings & setting) ? 1 : 0; }
static inline int IsKind(const CActor* actor, int kind) { return (actor->m_kinds & kind) ? 1 : 0; }
static inline int HasAngularPhysics(const CActor* actor) { return actor->m_angularPhysics ? 1 : 0; }
static inline int IsActiveWith(const CActor* actor, int setting) {
    int result = 0;
    if (PublicSetting(actor, setting) && actor->m_isActive) result = 1;
    return result;
}
static inline int CanCollide(const CActor* actor) {
    int result = 0;
    if (PublicSetting(actor, CActor::kCollides) && actor->m_isActive && actor->m_collision.IsSet()) result = 1;
    return result;
}
static inline int IsUpdated(const CActor* actor) {
    int result = 0;
    if (!actor->HasPublicSettings(CActor::kNeverUpdates) && actor->m_isActive) result = 1;
    return result;
}
static inline int IsDead(const CActor* actor) {
    int result = 0;
    if (!actor->m_health.Get() || actor->m_health->m_health <= 0.0f) result = 1;
    return result;
}
static inline int IsHeld(const CActor* actor) {
    int result = 0;
    if (actor->m_timers.IsSet() && actor->m_timers->m_hold != 0.0f) result = 1;
    return result;
}

// The parts, added first if they are missing
static inline CActorTimers* EditTimers(CActor* actor) {
    if (actor->m_timers.IsNull()) actor->AddTimers();
    return actor->m_timers.Get();
}
static inline CBasicPhysics* EditPhysics(CActor* actor) {
    if (!actor->m_physics) actor->AddPhysics();
    return actor->m_physics;
}
static inline void SetMass(CActor* actor, float mass) { EditPhysics(actor)->SetMass(mass); }
static inline CActorSpecialties* EditSpecialties(CActor* actor) {
    if (actor->m_specialties.IsNull()) actor->AddSpecialties();
    return actor->m_specialties.Get();
}
static inline CActorMode* EditMode(CActor* actor) {
    if (actor->m_mode.IsNull()) actor->AddActorMode();
    return actor->m_mode.Get();
}
static inline CActorChannelConnections* EditConnections(CActor* actor) {
    if (!actor->m_connections.Get()) actor->m_connections.Set(new CActorChannelConnections);
    return actor->m_connections.Get();
}
static inline vector3& EditVelocity(CActor* actor) { return EditPhysics(actor)->m_velocity; }

// The parts, or 0
static inline CPathFollower* FollowerOf(const CActor* actor) {
    if (!actor->m_specialties.IsNull()) return actor->m_specialties->m_pathFollower;
    return 0;
}
static inline CPathFollower* EditFollower(CActor* actor) {
    if (!actor->m_specialties.IsNull()) return actor->m_specialties->PathFollower();
    return 0;
}
static inline CCounters* CountersIn(const CActor* actor) {
    if (!actor->m_specialties.IsNull()) return actor->m_specialties->m_counters;
    return 0;
}
static inline CCounters* EditCounters(CActor* actor) {
    if (!actor->m_specialties.IsNull()) return actor->m_specialties->Counters();
    return 0;
}
static inline const CPlatformBehaviour* PlatformIn(const CActor* actor) {
    if (!actor->m_specialties.IsNull()) return actor->m_specialties->m_platform;
    return 0;
}
static inline CPlatformBehaviour* EditPlatform(CActor* actor) {
    if (!actor->m_specialties.IsNull()) return actor->m_specialties->Platform();
    return 0;
}
static inline CInventory* InventoryOf(const CActor* actor) {
    if (!actor->m_specialties.IsNull()) return static_cast<CInventory*>(actor->m_specialties->m_inventory);
    return 0;
}
static inline CBehaviours* BehavioursOf(const CActor* actor) {
    if (!actor->m_specialties.IsNull()) return actor->m_specialties->m_behaviours;
    return 0;
}
static inline CMesh* MeshIn(const CActor* actor) {
    if (actor->m_geometry) return actor->m_geometry->m_mesh;
    return 0;
}

static inline CActor* NextPassengerOf(const CActor* actor) {
    if (!actor->m_associates.IsNull()) return actor->m_associates->m_nextPassenger;
    return 0;
}
static inline CActor* PassengerOf(const CActor* actor) {
    if (!actor->m_associates.IsNull()) return actor->m_associates->m_firstPassenger;
    return 0;
}
// The same two again, as retail expands them in loops
static inline CActor* FindNextPassenger(const CActor* actor) {
    CActor* passenger;
    if (!actor->m_associates.IsNull()) passenger = actor->m_associates->m_nextPassenger;
    else passenger = 0;
    return passenger;
}
static inline CActor* FindPassenger(const CActor* actor) {
    CActor* passenger;
    if (!actor->m_associates.IsNull()) passenger = actor->m_associates->m_firstPassenger;
    else passenger = 0;
    return passenger;
}

static inline int CurrentMode(const CActor* actor) { return actor->m_mode.IsNull() ? 0 : actor->m_mode->m_current; }
static inline const CActorModeInfo* CurrentModeInfo(const CActor* actor) {
    if (!actor->m_mode.IsNull()) return actor->m_mode->m_info;
    return 0;
}
static inline const CModeProperties* ModeProperties(const CActor* actor) {
    if (!actor->m_mode.IsNull()) return static_cast<const CModeProperties*>(static_cast<const void*>(actor->m_mode->m_details));
    return 0;
}
static inline int HasModeProperty(const CActor* actor, int flag) {
    int result = 0;
    if (ModeProperties(actor) && Has(ModeProperties(actor)->m_flags, flag)) result = 1;
    return result;
}
static inline int HasModePropertyOrNone(const CActor* actor, int flag) {
    int result = 0;
    if (!ModeProperties(actor) || Has(ModeProperties(actor)->m_flags, flag)) result = 1;
    return result;
}

static inline int HasMatrixPart(const CActor* actor, int part) { return actor->m_matrixParts & part; }
static inline const matrix4& ObjectToWorld(const CActor* actor) {
    if (actor->m_oldParts) {
        actor->RecomputeMatrices(actor->m_parent ? actor->m_parent->Refresh() : 0);
        actor->m_oldParts = 0;
    }
    return actor->m_objectToWorld;
}
static inline void MoveTo(CActor* actor, const vector3& position) {
    actor->m_oldParts |= CActor::kMoved;
    actor->m_position = position;
    actor->SetGridPlacements();
}
static inline void TurnTo(CActor* actor, const radian3& angles) {
    actor->m_rotation.EditAngles() = angles;
    actor->m_oldParts |= CActor::kRotated;
}

static inline void PlaceInCollisionGrid(CActor* actor) {
    if (actor->m_level && actor->m_collision.IsSet())
        AddActor__20CActorCollisionGridsFR6CActorRPCv(actor->m_level->m_collisionGrids, actor, actor->m_collisionPlace);
    else if (actor->m_collisionPlace)
        RemoveActor__20CActorCollisionGridsFR6CActorRPCv(actor->m_level->m_collisionGrids, actor, actor->m_collisionPlace);
}
static inline int HasCollision(const CActor* actor) { return actor->m_collision.IsSet() ? 1 : 0; }
static inline void RefreshCollisionGrid(CActor* actor) {
    if (actor->m_level && HasCollision(actor))
        AddActor__20CActorCollisionGridsFR6CActorRPCv(actor->m_level->m_collisionGrids, actor, actor->m_collisionPlace);
    else if (actor->m_collisionPlace)
        RemoveActor__20CActorCollisionGridsFR6CActorRPCv(actor->m_level->m_collisionGrids, actor, actor->m_collisionPlace);
}
static inline void PlaceInRenderGrid(CActor* actor) {
    if (actor->m_level && IsActiveWith(actor, CActor::kIsRendered) && !actor->m_parent && !actor->m_administrativeParent)
        AddActor__17CActorRenderGridsFR6CActorRPCv(actor->m_level->m_renderGrids, actor, actor->m_renderPlace);
    else if (actor->m_renderPlace)
        RemoveActor__17CActorRenderGridsFR6CActorRPCv(actor->m_level->m_renderGrids, actor, actor->m_renderPlace);
}

// CActor::AddUpdateFunction, expanded
static inline void AddUpdate(CActor* actor, int priority, CActor::UpdateFunction function) {
    CActor::UpdateEntry* place = actor->m_updateFunctions.First();
    int isFound = 0;
    for (CActor::UpdateEntry* it = place; !isFound && it != actor->m_updateFunctions.Last(); ++it) {
        if (it->m_function == function) isFound = 1;
        else if (priority > it->m_priority) place = it + 1;
    }
    if (!isFound) {
        if (place == actor->m_updateFunctions.Last()) {
            CActor::UpdateEntry empty = {0, 0};
            appendUpdate(&actor->m_updateFunctions, empty);
            place = actor->m_updateFunctions.Last() - 1;
        } else {
            CActor::UpdateEntry empty = {0, 0};
            place = insertUpdate(&actor->m_updateFunctions, place, empty);
        }
        place->m_function = function;
        place->m_priority = priority;
    }
}
static inline void AddHeldPhysics(CActor* actor) {
    if (!actor->HasPrivateFlag(0x800000)) {
        AddUpdate(actor, -9, CActor::UpdateHeldPhysics);
        actor->m_privateSettings |= 0x800000;
    }
}
static inline void AddJoystick(CActor* actor) {
    if (!actor->m_joystick) {
        actor->m_joystick = new CActorJoystickInfo;
        AddUpdate(actor, -10, CActor::UpdateJoystick);
    }
}
static inline void ReportJoystick(CActor* actor) {
    CControllerDetails details;
    int frame = actor->m_level ? actor->m_level->m_frame : 0;
    actor->m_joystick->m_frame = frame;
    actor->m_joystick->m_isActive = 1;
    details.MakeAssignmentDetails(1);
    actor->HandleCause(19, 0, &details);
}

// ---- Matrices

static inline void SetIdentity(matrix4& m) {
    m.M[0][1] = m.M[0][2] = m.M[0][3] = m.M[1][0] = m.M[1][2] = m.M[1][3] = m.M[2][0] = m.M[2][1] = m.M[2][3] = m.M[3][0] = m.M[3][1] = m.M[3][2] = 0.0f;
    m.M[0][0] = m.M[1][1] = m.M[2][2] = m.M[3][3] = 1.0f;
}
static inline void SetAngles(matrix4& m, const radian3& angles) {
    float sx, cx, sy, cy, sz, cz;
    x_sincos__FfRfRf(angles.x, sx, cx);
    x_sincos__FfRfRf(angles.y, sy, cy);
    x_sincos__FfRfRf(angles.z, sz, cz);
    float sxsz = sx * sz;
    float sxcz = sx * cz;
    m.M[0][0] = cy * cz + sy * sxsz;
    m.M[0][1] = cx * sz;
    m.M[0][2] = cy * sxsz - sy * cz;
    m.M[1][0] = sy * sxcz - sz * cy;
    m.M[1][1] = cx * cz;
    m.M[1][2] = sy * sz + sxcz * cy;
    m.M[2][0] = cx * sy;
    m.M[2][1] = -sx;
    m.M[2][2] = cx * cy;
    m.M[0][3] = m.M[1][3] = m.M[2][3] = m.M[3][0] = m.M[3][1] = m.M[3][2] = 0.0f;
    m.M[3][3] = 1.0f;
}
static inline void SetRotation(matrix4& m, const quaternion& q) {
    float x2 = q.x + q.x, y2 = q.y + q.y, z2 = q.z + q.z;
    float xx = x2 * q.x, yy = y2 * q.y, zz = z2 * q.z;
    float xy = y2 * q.x, xz = z2 * q.x, yz = z2 * q.y;
    float wx = x2 * q.w, wy = y2 * q.w, wz = z2 * q.w;
    m.M[1][0] = xy - wz;
    m.M[2][0] = xz + wy;
    m.M[2][1] = yz - wx;
    m.M[0][0] = 1.0f - (yy + zz);
    m.M[1][1] = 1.0f - (xx + zz);
    m.M[2][2] = 1.0f - (xx + yy);
    m.M[0][1] = xy + wz;
    m.M[0][2] = xz - wy;
    m.M[1][2] = yz + wx;
    m.M[3][0] = m.M[3][1] = m.M[3][2] = m.M[0][3] = m.M[1][3] = m.M[2][3] = 0.0f;
    m.M[3][3] = 1.0f;
}
static inline void Scale(matrix4& m, const vector3& scale) {
    m.M[0][0] *= scale.x;
    m.M[0][1] *= scale.y;
    m.M[0][2] *= scale.z;
    m.M[1][0] *= scale.x;
    m.M[1][1] *= scale.y;
    m.M[1][2] *= scale.z;
    m.M[2][0] *= scale.x;
    m.M[2][1] *= scale.y;
    m.M[2][2] *= scale.z;
    m.M[3][0] *= scale.x;
    m.M[3][1] *= scale.y;
    m.M[3][2] *= scale.z;
}
static inline void Place(matrix4& m, const vector3& position) {
    float x = position.x, y = position.y, z = position.z;
    m.M[3][0] = x;
    m.M[3][1] = y;
    m.M[3][2] = z;
}
static inline void SetIdentity(quaternion& q) {
    q.x = q.y = q.z = 0.0f;
    q.w = 1.0f;
}
static inline void Rotate(const matrix4& m, vector3& v) {
    v.Set(m.M[0][0] * v.x + m.M[1][0] * v.y + m.M[2][0] * v.z, m.M[0][1] * v.x + m.M[1][1] * v.y + m.M[2][1] * v.z,
          m.M[0][2] * v.x + m.M[1][2] * v.y + m.M[2][2] * v.z);
}
matrix4 operator*(const matrix4& a, const matrix4& b) __asm__("__ml__FRC7matrix4RC7matrix4");
static inline void Turn(matrix4& m, const radian3& angles) {
    matrix4 turn;
    SetAngles(turn, angles);
    m = turn * m;
}
static inline void TurnFirst(matrix4& m, const quaternion& rotation) {
    matrix4 turn;
    SetRotation(turn, rotation);
    m = m * turn;
}
static inline quaternion operator*(const quaternion& a, const quaternion& b) {
    quaternion product;
    product.w = a.w * b.w - a.x * b.x - a.y * b.y - a.z * b.z;
    product.x = a.w * b.x + a.x * b.w + a.y * b.z - a.z * b.y;
    product.y = a.w * b.y + a.y * b.w + a.z * b.x - a.x * b.z;
    product.z = a.w * b.z + a.z * b.w + a.x * b.y - a.y * b.x;
    return product;
}

// ---- Collision with the parts of other actors

static inline int IsCloser(const CCollision& a, const CCollision& b) {
    float distance = Distance__10CCollisionCFv(a);
    bool isCloser = distance < Distance__10CCollisionCFv(b);
    return isCloser;
}
static inline float LocalRadius(const CActor* actor, float radius) {
    if (actor->m_matrixParts & CActor::kScaled) radius *= 1.0f / actor->m_scale.x;
    return radius;
}
static inline int FindSphereCollision(const CActor* actor, CCollision& collision, const vector3& start, const vector3& movement, float radius) {
    int isFound = 0;
    if (CanCollide(actor) && actor->m_collision.IsSet()) {
        isFound = actor->m_collision->FindClosestBlockingCollisionFromSphere(collision, *actor, start, movement, LocalRadius(actor, radius));
        if (isFound) collision.SetSourceAndTargetInfo(0, actor, start, movement);
    }
    return isFound;
}
static inline int FindSphereCollision(const CActor* actor, CCollision& collision, const vector3& start, const vector3& movement, float radius, int faces) {
    int isFound = 0;
    if (CanCollide(actor) && actor->m_collision.IsSet()) {
        isFound = actor->m_collision->FindClosestBlockingCollisionFromSphere(collision, *actor, start, movement, LocalRadius(actor, radius), faces);
        if (isFound) collision.SetSourceAndTargetInfo(0, actor, start, movement);
    }
    return isFound;
}

int CActor::FindPartCollisionToActor(CCollision& collision, int partIndex, int solid, int withoutSolid, const CActor& other, const vector3& movement) const {
    int isFound = 0;
    const CCollisionPart* part = m_collision->m_parts[partIndex];
    if (part->m_isActive && other.m_collision.Get() && (IsKind(&other, 2) ? Has(part->m_info.m_flags, 8) : Has(part->m_info.m_flags, 16))
        && part->m_info.m_bone < 0) {
        vector3 offset = WorldDirection(part->m_info.m_position);
        vector3 start = m_position + offset;
        vector3 step = movement;
        switch (part->m_info.m_kind) {
        case CCollisionPart::KIND_OCTREE: {
            int closest = -1;
            int count = other.m_collision->m_parts.Size();
            for (int i = 0; i < count; ++i) {
                const CCollisionPart* otherPart = other.m_collision->m_parts[i];
                if (otherPart->m_isActive && Has(otherPart->m_info.m_flags, 16)
                    && (static_cast<signed char>(otherPart->m_isSolid) == solid || (static_cast<signed char>(otherPart->m_isSolid) == 0) == withoutSolid)) {
                    switch (otherPart->m_info.m_kind) {
                    case CCollisionPart::KIND_OCTREE:
                        isFound = 0;
                        break;
                    case CCollisionPart::KIND_NONE:
                    case CCollisionPart::KIND_SPHERE:
                    case CCollisionPart::KIND_BOX:
                    case CCollisionPart::KIND_CYLINDER: {
                        // The other part moves back against this one
                        const vector3& from = m_position;
                        vector3 offset = start - from;
                        vector3 center = other.WorldPosition(otherPart->m_info.m_position);
                        center -= offset;
                        vector3 back = step;
                        Reverse(back);
                        CCollision found;
                        int isHit = FindSphereCollision(this, found, center, back, otherPart->m_radius * other.m_scale.x);
                        if (isHit && (closest < 0 || IsCloser(found, collision))) {
                            closest = i;
                            found.SetSourceAndTargetInfo(&other, this, center, back);
                            found.Reverse(center);
                            collision = found;
                            collision.m_targetPart = i;
                            isFound = 1;
                        }
                        break;
                    }
                    }
                }
            }
            break;
        }
        case CCollisionPart::KIND_SPHERE:
            isFound = FindSphereCollision(&other, collision, start, step, part->m_radius * m_scale.x, 16);
            break;
        case CCollisionPart::KIND_NONE:
        case CCollisionPart::KIND_BOX:
        case CCollisionPart::KIND_CYLINDER:
            isFound = 0;
            break;
        }
        if (isFound) {
            collision.m_sourcePart = partIndex;
            collision.SetSourceAndTargetInfo(this, &other, m_position, movement);
        }
    }
    return isFound;
}

int CActor::FindClosestBlockingPartCollisionToActor(CCollision& collision, const CActor& other, const vector3& movement) const {
    int isFound = 0;
    if (CanCollide(this) && m_collision.IsSet() && CanCollide(&other) && other.m_collision.IsSet()) {
        vector3 step = movement;
        int closest = -1;
        int count = m_collision->m_parts.Size();
        for (int i = 0; i < count; ++i) {
            const CCollisionPart* part = m_collision->m_parts[i];
            if (part->m_isActive && static_cast<signed char>(part->m_isSolid)) {
                CCollision found;
                if (FindPartCollisionToActor(found, i, 1, 0, other, step)) {
                    if (closest < 0 || IsCloser(found, collision)) {
                        closest = i;
                        collision = found;
                        collision.m_sourcePart = i;
                    }
                }
            }
        }
        isFound = closest >= 0;
    }
    return isFound;
}

// ---- Particles, links and health

void CActor::EndFollowingParticles() {
    for (ParticlePlace it = firstParticle(&m_followingParticles); it != lastParticle(&m_followingParticles); ++it) {
        CEmit* emitter = (*it).m_emitter;
        switch ((*it).m_whenReleased) {
        case 0:
            emitter->Follow(0);
            emitter->SetIsAlive(0);
            break;
        case 1:
            break;
        case 2:
            emitter->m_followed.Link(0);
            emitter->m_flags &= ~0x800;
            if (Has(emitter->m_flags, 0x1000)) emitter->m_flags |= 0x400;
            else emitter->m_flags &= ~0x400;
            emitter->m_flags |= 0x200;
            emitter->m_velocity = m_ZeroVector;
            break;
        case 3:
            emitter->m_followed.Link(0);
            emitter->m_flags &= ~0x800;
            if (Has(emitter->m_flags, 0x1000)) emitter->m_flags |= 0x400;
            else emitter->m_flags &= ~0x400;
            emitter->m_velocity = m_ZeroVector;
            break;
        }
    }
    clearParticles(&m_followingParticles);
}

void CActor::TakeLinksFrom(CActor& other) {
    CLinks* links = other.m_links.Release();
    m_links.Set(links);
    if (links) {
        int count = links->m_causes.Size();
        for (int i = 0; i < count; ++i) {
            VectorOf<CLinksOfCause::Link*>& list = links->m_causes[i]->m_links;
            int linkCount = list.Size();
            for (int j = 0; j < linkCount; ++j) {
                CLinksOfCause::Link* link = list[j];
                if (link->m_target && link->m_target == other.m_id) link->m_target = 0;
            }
        }
    }
}

static inline int Handles(const CLinks* links, int cause) {
    int result = 0;
    if (cause > 31 || (links->m_handledCauses & (1 << cause))) result = 1;
    return result;
}
static inline CLinks* LinksOfType(const CActorTypeInfo* info) { return info->m_links; }

void CActor::HandleCause(short cause, CActor* other, const void* data) {
    if (m_links.IsSet() && Handles(m_links.Get(), cause))
        m_links->Trigger(cause, *m_level, other, this, data, &m_pendingLinkEvents, &m_rechargingLinkCauses);
    CLinks* links;
    if (m_typeInfo && (links = LinksOfType(m_typeInfo)) != 0 && Handles(links, cause))
        links->Trigger(cause, *m_level, other, this, data, &m_pendingLinkEvents, &m_rechargingLinkCauses);
}

void CActor::SetAnimationLinksList(CAnimationLinksList* links) {
    if (links && links->IsFilled()) {
        m_timeEvents.Set(new CTimeEvents(links));
        AddUpdate(this, -5, UpdateTimeEvents);
    }
}

static inline float MaximumHealth(const CActor* actor) { return actor->m_health.Get() ? actor->m_health->m_maximumHealth : 0.0f; }

void CActor::SetHealth(float value, int isLimited, int isReported) {
    if (!m_health.Get()) AddHealthInfo();
    CActorHealth* health = m_health.Get();
    int wasDead = IsDead(this);
    health->m_health = Larger(value, 0.0f);
    if (isLimited) health->m_health = Smaller(health->m_health, MaximumHealth(this));
    if (m_isActive && isReported && IsDead(this) && !wasDead) HandleDeath();
}

static inline int CanBeDamaged(const CActor* actor) { return !(actor->m_settings & 0x2000); }

void CActor::HandleDamage(CDamageInfo& damage, int isReported) {
    float amount = damage.m_amount;
    if (m_isActive && m_health.Get()) {
        if (amount < 0.0f) {
            m_health->m_health = Smaller(m_health->m_health - amount, m_health->m_maximumHealth);
        } else if (CanBeDamaged(this) && IsDamagedByKind(damage.m_kind)) {
            float minimum = m_health.Get() ? m_health->m_minimumDamage : 0.0f;
            if (!(amount < minimum)) {
                float stunLeft = m_health.Get() ? m_health->m_hitStunLeft : 0.0f;
                if (stunLeft == 0.0f) {
                    int wasDead = IsDead(this);
                    m_health->m_health = Larger(m_health->m_health - amount, 0.0f);
                    float stunTime = m_health.Get() ? m_health->m_hitStunTime : 0.0f;
                    AddHealthInfoIntermediate()->m_hitStunLeft = stunTime;
                    if (isReported) {
                        int hasDied = 0;
                        if (IsDead(this) && !wasDead) hasDied = 1;
                        HandleCause(20, damage.m_from, &damage);
                        if (hasDied) HandleDeath();
                    }
                }
            }
        }
    }
}

// ---- Holding, and turning on and off

void CActor::Hold(float time) {
    int wasHeld = IsHeld(this);
    if (time == 0.0f) {
        Release();
    } else {
        EditTimers(this)->m_hold = time;
        AddHeldPhysics(this);
        if (PlatformIn(this)) EditPlatform(this)->SetPosition(m_position);
        if (!wasHeld) HandleHold();
    }
}

void CActor::Release() {
    if (IsHeld(this)) {
        EditTimers(this)->m_hold = 0.0f;
        if (m_physics) {
            m_physics->m_force = m_ZeroVector;
            SetAll(m_physics->m_velocity, 0.0f);
        }
        if (HasAngularPhysics(this)) SetAll(m_angularPhysics->m_velocity, 0.0f);
        HandleRelease();
    }
}

static inline int HasFiniteMass(const CBasicPhysics* physics) {
    int result = 0;
    if (physics->m_mass > 0.0f && physics->m_mass < 1e30f) result = 1;
    return result;
}

void CActor::Fall() {
    if (!IsHeld(this)) {
        if (!(m_physics && HasFiniteMass(m_physics))) SetMass(this, 100.0f);
        if (m_physics->m_gravity == 0.0f) m_physics->m_gravity = 1.0f;
        SetPathFollower(0);
    }
}

void CActor::TurnOn() {
    if (CountersIn(this)) EditCounters(this)->Release(0);
    if (FollowerOf(this)) EditFollower(this)->Resume();
    if (!m_isOn) {
        m_isOn = 1;
        HandleCause(44, 0, 0);
    }
}

// CActor::SetActive, expanded
static inline void Activate(CActor* actor, int isActive) {
    int old = actor->m_isActive;
    actor->m_isActive = isActive;
    if (isActive != old) {
        if (isActive) actor->SuppressParticles(0);
        else actor->SuppressParticles(1);
    }
    if (actor->m_timers.IsSet()) EditTimers(actor)->m_hide = !isActive ? -1.0f : 0.0f;
    actor->SetUpdateGridPlacement();
    actor->SetRenderGridPlacement();
}

void CActor::Reset() {
    if (m_rechargingLinkCauses) clear__Q25x_std66vector_16CRechargingCause_Q25x_std29allocator_16CRechargingCause__Fv(m_rechargingLinkCauses);
    if (FollowerOf(this)) EditFollower(this)->SetResetSoon(1);
    if (PlatformIn(this)) {
        MoveTo(this, PlatformIn(this)->m_start);
        if (PlatformIn(this)->m_isHeld) Hold(-1.0f);
    } else {
        MoveTo(this, m_startPosition);
    }
    ::TurnTo(this, m_startAngles);
    ResetMachineParts();
    Activate(this, 1);
    if (CountersIn(this)) EditCounters(this)->Reset(0);
    if (m_angularPhysics) {
        SetAll(m_angularPhysics->m_velocity, 0.0f);
        SetAll(m_angularPhysics->m_force, 0.0f);
    }
    if (m_physics) {
        SetAll(m_physics->m_velocity, 0.0f);
        SetAll(m_physics->m_force, 0.0f);
    }
    SetAll(m_movement, 0.0f);
    unknown112 = 1;
    HandleCause(38, 0, 0);
}

void CActor::TurnOff() {
    if (m_isOn) {
        m_isOn = 0;
        if (CountersIn(this)) EditCounters(this)->Hold(0);
        HandleCause(45, 0, 0);
    }
    if (FollowerOf(this)) EditFollower(this)->Stop();
}


// ---- Modes

typedef void (*ModeFunction)(CActor& actor);

void CActor::SetModeFromInfo(const CActorModeInfo* info) {
    int old = CurrentMode(this);
    if (m_mode.IsSet()) m_mode->Reset();
    if (info) {
        EditMode(this)->m_current = info->m_id;
        m_mode->m_info = info;
        m_mode->m_details = 0;
        SetModeTaskList(info->m_tasks);
        CActorTypeInfo::CModeInformation* mode = 0;
        if (m_typeInfo) {
            const VectorOf<CActorTypeInfo::CModeInformation*>& modes = m_typeInfo->m_modes;
            unsigned int count = modes.Count();
            for (unsigned int i = 0; !mode && i < count; ++i)
                if (modes[i]->m_mode == info->m_id) mode = modes[i];
            if (mode) m_mode->m_details = mode->m_properties;
        }
    }
    m_mode->m_previous = m_mode->m_current == old ? m_mode->m_previous : old;
}

const CAnimationVariation* CActor::GetModeAnimation(const CActorModeInfo* info) const {
    const CAnimationVariation* result = 0;
    if (info && info->m_id && m_typeInfo && m_typeInfo->m_modes.HasItems()) {
        const VectorOf<CActorTypeInfo::CModeInformation*>& modes = m_typeInfo->m_modes;
        unsigned int modeCount = modes.Count();
        CActorTypeInfo::CModeInformation* mode = 0;
        for (unsigned int i = 0; !mode && i < modeCount; ++i)
            if (modes[i]->m_mode == info->m_id) mode = modes[i];
        if (mode) {
            const CAnimationVariation* end = mode->m_animations.Last();
            unsigned int count = mode->m_animations.Count();
            if (count > 1) {
                const CAnimationVariation* it;
                float total = 0.0f;
                for (it = mode->m_animations.First(); it != end; ++it) total += it->m_weight;
                float choice = x_frand__Fff(0.0f, total);
                for (it = mode->m_animations.First(); it != end && !result; ++it) {
                    choice -= it->m_weight;
                    if (choice <= 0.0f) result = it;
                }
            } else if (count == 1) {
                result = mode->m_animations.First();
            }
        }
    }
    return result;
}

static inline const char* CurrentModeName(const CActor* actor) {
    return actor->m_mode.Get() ? (actor->m_mode->m_info ? actor->m_mode->m_info->m_name : lbl_80267608) : lbl_80267608;
}
static inline int IsModeLocked(const CActor* actor) {
    int result = 0;
    if (actor->m_mode.IsSet() && actor->m_mode->m_isLocked) result = 1;
    return result;
}
static inline int CallsModeFunctions(const CActor* actor) {
    int result = 0;
    if (actor->m_mode.IsSet() && actor->m_mode->m_isManaged && actor->GetIsActive()) result = 1;
    return result;
}
static inline ModeFunction LeaveFunction(const CActor* actor) { return CurrentModeInfo(actor) ? CurrentModeInfo(actor)->m_leave : 0; }
static inline ModeFunction EnterFunction(const CActor* actor) { return CurrentModeInfo(actor) ? CurrentModeInfo(actor)->m_enter : 0; }
static inline int Priority(const CActorModeInfo* info) { return info->m_priority; }

int CActor::SetMode(int id, int checksPriority) {
    int isSet = 0;
    int isSame = 0;
    const char* previousName = CurrentModeName(this);
    ModeFunction leave = LeaveFunction(this);
    if (id == CurrentMode(this)) {
        isSet = 1;
        isSame = 1;
    } else if (!IsModeLocked(this)) {
        if (id == 0) {
            if (leave && CallsModeFunctions(this)) leave(*this);
            SetModeFromInfo(0);
            isSet = 1;
        } else {
            const CActorModeInfo* info = ModeInfo(id);
            int isFound = info ? 1 : 0;
            if (isFound) {
                if (!checksPriority || !CurrentModeInfo(this) || Priority(info) >= Priority(CurrentModeInfo(this))) {
                    isSet = 1;
                    if (leave && CallsModeFunctions(this)) leave(*this);
                    ParticlePlace it = firstParticle(&m_followingParticles);
                    while (it != lastParticle(&m_followingParticles)) {
                        if ((*it).m_endsWithMode) {
                            CEmit* emitter = (*it).m_emitter;
                            ++it;
                            emitter->SetIsAlive(0);
                        } else {
                            ++it;
                        }
                    }
                    SetModeFromInfo(info);
                    PlayAnyModeAnimation();
                    ModeFunction enter = EnterFunction(this);
                    if (enter && CallsModeFunctions(this)) enter(*this);
                }
            }
        }
    }
    if (!isSet && !ModeTable()) {
        EditMode(this)->m_current = id;
        isSet = 1;
    }
    if (isSet && !isSame) HandleModeChange(previousName);
    return isSet;
}

void CActor::HandleModeChange(const char* previousName) {
    HandleCause(5, 0, previousName);
    CActorSiblings::iterator it = m_children.begin();
    for (it = m_children.begin(); it != m_children.end(); it.m_actor = static_cast<CActorSiblingLinks*>(it.m_actor)->m_next)
        it.m_actor->HandleCause(31, this, previousName);
    if (m_connections.IsSet() && m_connections->m_drivenParts.HasItems()) {
        for (CMachineConnection** it = m_connections->m_drivenParts.First(); it != m_connections->m_drivenParts.Last(); ++it) {
            CActor* driven = (*it)->m_actor.Get();
            if (driven) driven->HandleCause(31, this, previousName);
        }
    }
}

// CActor::ModeInfo, expanded
static inline const CActorModeInfo* FindModeInfo(const CActor* actor, int id) {
    const CActorModeInfo* result = 0;
    const CActorModeInfoList* list = actor->ModeHierarchy();
    const CActorModeInfo* info;
    if (!list) info = actor->ModeTable();
    else info = list->m_infos;
    while (!result && (info || list)) {
        if (!info->m_id) {
            info = 0;
            if (list) {
                list = list->m_next;
                if (list) info = list->m_infos;
            }
        } else {
            if (info->m_id == id) result = info;
            ++info;
        }
    }
    if (result && result->HasFlag(1)) result = 0;
    return result;
}

const char* CActor::ModeName(int id) const {
    const CActorModeInfo* info = FindModeInfo(this, id);
    if (info) return info->m_name;
    return lbl_80267608;
}

// ---- Inventory, counters, behaviours and passengers

void CActor::SetInventory(CInventory* inventory) {
    if (inventory != InventoryOf(this)) {
        if (InventoryOf(this)) SetInventoryOf(EditSpecialties(this), 0);
        if (inventory) SetInventoryOf(EditSpecialties(this), inventory);
    }
}

// The data of cause 18
struct CounterChange {
    CounterChange(int counter, int before, int after) : m_counter(counter), m_before(before), m_after(after) {}

    int m_counter;
    int m_before;
    int m_after;
};
static inline const CCounters* ReadCounters(const CActor* actor) { return CountersIn(actor); }

void CActor::AddCounters(int count) {
    if (!count) {
        if (CountersIn(this)) Replace(EditSpecialties(this)->m_counters, static_cast<CCounters*>(0));
    } else {
        Replace(EditSpecialties(this)->m_counters, new CCounters(count));
    }
}

void CActor::AddToCounter(int counter, int amount) {
    if (ReadCounters(this) && ReadCounters(this)->At(counter).m_kind == 0) {
        int before = ReadCounters(this)->At(counter).m_value;
        int after = before + amount;
        EditCounters(this)->At(counter).m_value = after;
        CounterChange change(counter, before, after);
        HandleCause(18, 0, &change);
    }
}

void CActor::SetCounter(int counter, int value) {
    if (ReadCounters(this) && ReadCounters(this)->At(counter).m_kind == 0) {
        int before = ReadCounters(this)->At(counter).m_value;
        EditCounters(this)->At(counter).m_value = value;
        CounterChange change(counter, before, value);
        HandleCause(18, 0, &change);
    }
}

void CActor::ToggleCounter(int counter) {
    if (ReadCounters(this) && ReadCounters(this)->At(counter).m_kind == 0) {
        int before = ReadCounters(this)->At(counter).m_value;
        int after = !before;
        EditCounters(this)->At(counter).m_value = after;
        CounterChange change(counter, before, after);
        HandleCause(18, 0, &change);
    }
}

CBehaviours* CActor::SetBehaviours() {
    if (!BehavioursOf(this)) {
        Replace(EditSpecialties(this)->m_behaviours, new CBehaviours);
        AddUpdate(this, -10, UpdateBehaviours);
    }
    return EditSpecialties(this)->m_behaviours;
}

void CActor::AddPassenger(CActor* actor) {
    if (actor) {
        int isFound = 0;
        CActor* passenger = FindPassenger(this);
        while (!isFound && passenger) {
            isFound = passenger == actor;
            passenger = FindNextPassenger(passenger);
        }
        if (!isFound) {
            CActor* first = PassengerOf(this);
            actor->AddAssociatesIntermediate()->m_nextPassenger = first;
            AddAssociatesIntermediate()->m_firstPassenger = actor;
        }
    }
}

static inline void SetNextPassenger(CActor* actor, CActor* next) { actor->AddAssociatesIntermediate()->m_nextPassenger = next; }

void CActor::RemovePassenger(CActor* actor) {
    if (actor) {
        int isFound = 0;
        CActor* next = NextPassengerOf(actor);
        CActor* previous = 0;
        if (actor == PassengerOf(this)) {
            isFound = 1;
        } else {
            CActor* passenger = FindPassenger(this);
            while (passenger) {
                if (FindNextPassenger(passenger) == actor) {
                    previous = passenger;
                    isFound = 1;
                }
                passenger = FindNextPassenger(passenger);
                if (isFound) break;
            }
        }
        if (isFound) {
            if (!previous) AddAssociatesIntermediate()->m_firstPassenger = next;
            else previous->AddAssociatesIntermediate()->m_nextPassenger = next;
            SetNextPassenger(actor, 0);
            CActor* carrier = actor->m_associates.Get() ? actor->m_associates->m_carrier.Get() : 0;
            if (carrier == this) {
                if (!actor->m_associates.Get()) actor->AddAssociates();
                actor->m_associates->m_carrier.Link(0);
            }
        }
    }
}

// ---- Machines

void CActor::SetDrivingMachinePart(CActor* part) {
    EditConnections(this)->m_drivingMachinePart.Link(part);
    if (part) AddHeldPhysics(this);
}

void CActor::AddChannelConnection(CMachineConnection* connection) {
    if (connection) {
        addConnection(&EditConnections(this)->m_channels, connection);
        CActor* driven = connection->m_actor.Get();
        if (driven) {
            VectorOf<ActorRef>& drivers = EditConnections(driven)->m_channelDrivers;
            ActorRef* first = drivers.First();
            ActorRef* last = drivers.Last();
            const CActor* actor = this;
            int isFound = find_P17safe_ptr_6CActor__P6CActor___5x_stdFP17safe_ptr_6CActor_P17safe_ptr_6CActor_RCP6CActor(first, last, actor) != driven->m_connections->m_channelDrivers.Last() ? 1 : 0;
            if (!isFound) static_cast<ActorRefs&>(driven->m_connections->m_channelDrivers).push_back(SafeActor(this));
        }
    }
}

// ---- Particles and places on the mesh

CEmit* CActor::SpawnParticle(const char* name, ParticleRelationshipType relationship, int follows, int endsWithMode, int hasOffset, int isInActorSpace,
                             const vector3& position, const radian3& angles, const int hotPoint, unsigned int data) {
    matrix4 matrix;
    SetIdentity(matrix);
    if (hasOffset) {
        if (follows) {
            if (isInActorSpace) {
                SetAngles(matrix, angles);
                matrix.SetTranslation(position);
            } else {
                SetAngles(matrix, angles);
                if (hotPoint == -1) {
                    matrix.SetTranslation(position);
                } else {
                    matrix4 place;
                    GetHotPoint(hotPoint, place);
                    matrix.SetTranslation(place.GetTranslation());
                }
            }
        } else if (isInActorSpace) {
            matrix = ObjectToWorld(this);
            ::Turn(matrix, angles);
            const vector3& base = m_position;
            vector3 start = base + WorldDirection(position);
            matrix.SetTranslation(start);
        } else if (hotPoint == -1) {
            SetAngles(matrix, angles);
            const vector3& base = m_position;
            vector3 start(base.x + position.x, base.y + position.y, base.z + position.z);
            matrix.SetTranslation(start);
        } else {
            GetHotPoint(hotPoint, matrix);
        }
    } else if (!follows) {
        if (isInActorSpace) {
            if (hotPoint == -1) matrix = ObjectToWorld(this);
            else GetHotPoint(hotPoint, matrix);
        } else if (hotPoint == -1) {
            Place(matrix, m_position);
        } else {
            matrix4 place;
            GetHotPoint(hotPoint, place);
            matrix.SetTranslation(place.GetTranslation());
        }
    }
    CSpawnParticleVars vars;
    vars.m_actor.link(this);
    vars.m_hotPoint = hotPoint;
    vars.m_follows = follows;
    vars.m_isPositionOnly = isInActorSpace == 0;
    vars.m_trackingId = m_specialties.Get() ? m_specialties->m_trackingId : 0;
    vars.m_data = data;
    CEmit* emitter = m_level->m_particles->SpawnParticle(name, 1, matrix, &vars);
    if (emitter) {
        if (m_particlesAreSuppressed && relationship != 1 && Has(emitter->m_flags, 1)) emitter->SetRenderDisabled(1);
        int isFound = 0;
        for (ParticlePlace it = firstParticle(&m_followingParticles); !isFound && it != lastParticle(&m_followingParticles); ++it) {
            if ((*it).m_emitter == emitter) {
                (*it).m_endsWithMode = endsWithMode;
                isFound = 1;
                (*it).m_whenReleased = relationship;
            }
        }
        if (relationship == 1) {
            emitter->m_followed.Link(0);
            emitter->m_flags &= ~0x800;
            if (Has(emitter->m_flags, 0x1000)) emitter->m_flags |= 0x400;
            else emitter->m_flags &= ~0x400;
            RemoveFollowingParticle(emitter);
        }
    }
    return emitter;
}

static inline void SetAnglesOf(CMachineConnection& connection, const radian3& angles) { connection.m_angles = angles; }

void ConstrainByFormulaConnection(CActor& actor, CMachineConnection& connection, float time) {
    CActor* driven = connection.m_actor.Get();
    CMachinePartFormula& formula = connection.m_formula;
    float timeLeft = formula.Update(time);
    formula.ApplyValue(formula.Value(actor, connection.m_position, connection.m_angles, timeLeft), *driven, connection.m_drivenPosition);
    if (formula.m_kind != 2) {
        connection.m_drivenPosition = driven->m_position;
        connection.m_position = actor.m_position;
        connection.m_angles = actor.m_rotation.Angles();
    }
}

void CActor::GetHotPoint(int number, matrix4& matrix) const {
    SetIdentity(matrix);
    if (number < m_typeInfo->HotPointCount() && number >= 0) {
        const CHotPoint* point = m_typeInfo->HotPoint(number);
        if (point) {
            if (point->m_bone >= 0 && MeshIn(this) && MeshIn(this)->m_kind == 2 && IsUpdated(this)) {
                if (m_geometry) {
                    m_geometry->GetHotPoint(number, matrix);
                    const matrix4& toWorld = ObjectToWorld(this);
                    matrix = MultiplyAffine(toWorld, matrix);
                    matrix.AddTranslate(toWorld.TransformNoTranslate(vector3(0.0f, m_height, 0.0f)));
                }
            } else {
                vector3 position = m_position;
                matrix.AddTranslate(point->m_position);
                if (HasMatrixPart(this, kScaled)) ::Scale(matrix, m_scale);
                if (HasMatrixPart(this, kRotated)) {
                    if (m_rotation.m_isQuaternion) TurnFirst(matrix, m_rotation.m_quaternion);
                    else ::Turn(matrix, m_rotation.Angles());
                }
                if (HasMatrixPart(this, kOriented)) ::Turn(matrix, m_orientation);
                matrix.AddTranslate(position);
            }
        }
    }
}

void CActor::GetCollisionHotPoint(int number, matrix4& matrix) const {
    SetIdentity(matrix);
    if (number < m_typeInfo->HotPointCount() && number >= 0) {
        const CHotPoint* point = m_typeInfo->HotPoint(number);
        if (point) {
            if (point->m_bone >= 0 && MeshIn(this) && MeshIn(this)->m_kind == 2 && IsUpdated(this)) {
                if (m_geometry) {
                    m_geometry->GetCollisionHotPoint(number, matrix);
                    const matrix4& toWorld = ObjectToWorld(this);
                    matrix = MultiplyAffine(toWorld, matrix);
                    matrix.AddTranslate(toWorld.TransformNoTranslate(vector3(0.0f, m_height, 0.0f)));
                }
            } else {
                vector3 position = m_position;
                matrix.AddTranslate(point->m_position);
                if (HasMatrixPart(this, kScaled)) ::Scale(matrix, m_scale);
                if (HasMatrixPart(this, kRotated)) {
                    if (m_rotation.m_isQuaternion) TurnFirst(matrix, m_rotation.m_quaternion);
                    else ::Turn(matrix, m_rotation.m_angles);
                }
                if (HasMatrixPart(this, kOriented)) ::Turn(matrix, m_orientation);
                matrix.AddTranslate(position);
            }
        }
    }
}

// ---- What the type of the actor needs from its class: the numbers of the modes, which the file gives by name

void CActor::CreateModeTableLookup() {
    CActorTypeInfo* type = const_cast<CActorTypeInfo*>(m_typeInfo);
    const CActorModeInfoList* list = ModeHierarchy();
    const CActorModeInfo* info;
    if (!list) info = ModeTable();
    else info = list->m_infos;
    if (info && type && !type->m_modesAreFound) {
        while (info || list) {
            if (!info->m_id) {
                info = 0;
                if (list) {
                    list = list->m_next;
                    if (list) info = list->m_infos;
                }
            } else if (info->HasFlag(1)) {
                ++info;
            } else {
                const CActorModeInfo* next = info + 1;
                if (info->m_name) {
                    VectorOf<CActorTypeInfo::CModeInformation*>& modes = type->m_modes;
                    int isFound = 0;
                    unsigned int count = modes.Count();
                    for (unsigned int i = 0; i < count && !isFound; ++i) {
                        CActorTypeInfo::CModeInformation* mode = modes[i];
                        if (x_stricmp__FPCcT0(mode->m_name, info->m_name) == 0) {
                            if (!mode->m_mode) mode->m_mode = info->m_id;
                            isFound = 1;
                        }
                    }
                    if (!isFound) Print__7CDebugIFiPCce(&lbl_80309C00, 0, "Actor '%s' Mode '%s' was not found\n", type->m_className, info->m_name);
                }
                info = next;
            }
        }
        type->m_modesAreFound = 1;
    }
}

void CActor::CreateAnimationTransitions() {
    CActorTypeInfo* type = const_cast<CActorTypeInfo*>(m_typeInfo);
    const CActorModeInfoList* list = ModeHierarchy();
    const CActorModeInfo* info;
    if (!list) info = ModeTable();
    else info = list->m_infos;
    if (info && type && !type->m_transitionsAreFound) {
        while (info || list) {
            if (!info->m_id) {
                info = 0;
                if (list) {
                    list = list->m_next;
                    if (list) info = list->m_infos;
                }
            } else if (info->HasFlag(1)) {
                ++info;
            } else {
                const CActorModeInfo* next = info + 1;
                if (info->m_name) {
                    VectorOf<CActorTypeInfo::CTransition*>& transitions = type->m_transitions;
                    unsigned int count = transitions.Count();
                    for (unsigned int i = 0; i < count; ++i) {
                        CActorTypeInfo::CTransition* transition = transitions[i];
                        if (x_stricmp__FPCcT0(transition->m_name, info->m_name) == 0) {
                            if (!transition->m_mode) transition->m_mode = info->m_id;
                        }
                        VectorOf<CActorTypeInfo::CTransitionTarget>& targets = transition->m_targets;
                        CActorTypeInfo::CTransitionTarget* end = targets.Last();
                        for (CActorTypeInfo::CTransitionTarget* target = targets.First(); target != end; ++target) {
                            if (x_stricmp__FPCcT0(target->m_name, info->m_name) == 0) {
                                if (!target->m_mode) target->m_mode = info->m_id;
                            }
                        }
                    }
                }
                info = next;
            }
        }
        type->m_transitionsAreFound = 1;
    }
}

void CActor::LoadMorphExpressions() {
    if (m_typeInfo) {
        int count = m_typeInfo->m_morphs.Size();
        if (count && m_geometry && m_geometry->m_mesh) {
            CStreamFileNamesList names(count);
            for (int i = 0; i < count; ++i) StringOf(names.m_names[i].m_morph) = StringOf(m_typeInfo->m_morphs[i]->m_file);
            m_geometry->m_mesh->LoadMorphExpressionStreams(&names);
        }
    }
}

// ---- Machine parts

void CActor::ResetMachineParts() {
    if (m_connections.IsSet() && m_connections->m_channels.HasItems()) {
        CMachineConnection** end = m_connections->m_channels.Last();
        for (CMachineConnection** it = m_connections->m_channels.First(); it != end; ++it) {
            CMachineConnection* connection = *it;
            if (connection->m_formula.m_kind != 2) {
                CActor* driven = connection->m_actor.Get();
                connection->m_drivenPosition = driven->m_position;
                connection->m_position = m_position;
                connection->m_angles = m_rotation.Angles();
            }
        }
    }
}

static inline void Destroy(CMachineConnection* connection) { delete connection; }
static inline int IsFinished(const CMachinePartFormula& formula) { return formula.m_timeLeft < 0.0f; }

void CActor::DriveMachineParts(float time) {
    if (m_connections.IsSet() && m_connections->m_drivenParts.HasItems()) {
        CMachineConnection** it = m_connections->m_drivenParts.First();
        while (it != m_connections->m_drivenParts.Last()) {
            CMachineConnection* connection = *it;
            CActor* driven = connection->m_actor.Get();
            if (!driven) {
                Destroy(*it);
                it = eraseConnection(&m_connections->m_drivenParts, it);
            } else {
                DriveMachinePart(*connection, time), ++it;
            }
        }
    }
    if (m_connections.IsSet() && m_connections->m_channels.HasItems()) {
        CMachineConnection** it = m_connections->m_channels.First();
        while (it != m_connections->m_channels.Last()) {
            CMachineConnection* connection = *it;
            int isDone = 0;
            CActor* driven = connection->m_actor.Get();
            if (!driven) {
                isDone = 1;
            } else {
                ConstrainByFormulaConnection(*this, *connection, time);
                if (IsFinished(connection->m_formula)) isDone = 1;
            }
            if (isDone) {
                Destroy(connection);
                it = eraseConnection(&m_connections->m_channels, it);
            } else {
                ++it;
            }
        }
    }
}

// ---- Animation

static inline int AnimationCount(const CMesh* mesh) { return mesh->m_animations ? mesh->m_animations->m_count : 0; }
static inline int NeedsAnimation(const CActor* actor, int animation, int playMode) {
    int result = 0;
    if (actor->m_geometry) {
        if (!actor->m_geometry->m_isLoaded) {
            result = 1;
        } else {
            CMesh* mesh = actor->m_geometry->m_mesh;
            if (mesh && animation != -1 && animation <= AnimationCount(mesh)
                && (actor->m_restartsAnimations || mesh->GetCurrentAnimation() != animation
                    || (mesh->GetCurrentAnimation() == animation && mesh->GetCurrentAnimationPlayMode() != playMode)
                    || (mesh->GetCurrentAnimation() == animation && mesh->GetAnimReachedEnd())))
                result = 1;
        }
    }
    return result;
}

int CActor::SetAnimation(int animation, float speed, Anim::ePlayMode playMode, CMesh::eBlendType blend, float duration, int, int) {
    int isNew = NeedsAnimation(this, animation, playMode);
    if (isNew) {
        int flags = 0;
        if (HasModeProperty(this, 16)) flags |= 1;
        if (HasModeProperty(this, 32)) flags |= 2;
        if (HasModeProperty(this, 64)) flags |= 4;
        if (HasModeProperty(this, 1)) flags |= 8;
        if (HasModeProperty(this, 2)) flags |= 16;
        if (HasModePropertyOrNone(this, 4)) flags |= 32;
        m_geometry->SetAnimation(CAnimData(animation, playMode, flags, speed, blend, duration, 0));
        m_animationHasEnded = 0;
        m_animationLoops = playMode == 0;
    }
    return isNew;
}

const CAnimationVariation* CActor::AnyModeAnimationFor(int mode) const {
    const CAnimationVariation* result = 0;
    const CActorModeInfo* info = FindModeInfo(this, mode);
    if (info) result = GetModeAnimation(info);
    return result;
}

int CActor::PlayAnyModeAnimation() {
    const CAnimationVariation* animation = 0;
    if (CurrentModeInfo(this)) animation = GetModeAnimation(CurrentModeInfo(this));
    if (animation) {
        CMesh::eBlendType blend;
        int first, second;
        float duration;
        GetTransitionDataBasedOnModeChange(blend, duration, first, second);
        SetAnimation(animation->m_animation, animation->m_speed, animation->m_playMode, blend, duration, first, second);
    }
    return animation ? 1 : 0;
}

// ---- Path

void CActor::SetPath(const CPath* path) {
    if (!path) {
        if (m_specialties.IsSet()) EditSpecialties(this)->m_path = path;
    } else {
        EditSpecialties(this)->m_path = path;
    }
    if (FollowerOf(this)) EditFollower(this)->SetPath(PathOf(path));
}

void CActor::SetPathFollower(CPathFollower* follower) {
    if (!follower) {
        if (m_specialties.IsSet()) Replace(EditSpecialties(this)->m_pathFollower, follower);
    } else {
        Replace(EditSpecialties(this)->m_pathFollower, follower);
    }
    if (FollowerOf(this)) EditFollower(this)->SetPath(PathOf(m_specialties.Get() ? m_specialties->m_path : 0));
}

void CActor::SetupPath(const CPath* path) {
    SetPath(path);
    if (path) {
        if (!FollowerOf(this)) Replace(EditSpecialties(this)->m_pathFollower, static_cast<CPathFollower*>(new CPrecisePathFollower));
        EditFollower(this)->SetPath(PathOf(path));
        EditFollower(this)->Start(*this);
    }
}

// ---- Joystick

void CActor::SetJoystick(const CJoystick& joystick) {
    AddJoystick(this);
    m_joystick->SetNumber(joystick.m_number);
    ReportJoystick(this);
}

void CActor::SetJoysticks() {
    AddJoystick(this);
    m_joystick->SetMultiple();
    ReportJoystick(this);
}

void CActor::SetInUseJoysticks() {
    AddJoystick(this);
    m_joystick->SetInUse();
    ReportJoystick(this);
}

static inline CMesh* MeshOf(const CGeometry* geometry) { return geometry->m_mesh; }  // INFERRED: probably a member
static inline CMesh* FindMesh(const CActor* actor) { return actor->m_geometry ? MeshOf(actor->m_geometry) : 0; }
static inline void TurnToWorld(const CActor* actor, vector3& direction) {
    const matrix4& matrix = ObjectToWorld(actor);
    if (actor->m_matrixParts != CActor::kMoved) Rotate(matrix, direction);
}

void CActor::HandleRootTranslate(const vector3& translation) {
    if (FindMesh(this)) {
        vector3 movement = translation;
        TurnToWorld(this, movement);
        AddTo(m_movement, movement);
    }
}

static inline int Number(const CActorJoystickInfo* joystick) { return joystick->m_joystick.m_number; }
static inline int JoystickNumber(const CActor* actor) { return actor->m_joystick ? Number(actor->m_joystick) : 8; }
static inline int IsStopped(const CGameClock* clock, int player) { return clock->m_stoppedPlayers & (1 << player); }

void CActor::ActivateRumble(float strength, float) {
    if (JoystickNumber(this) <= 7) {
        const CGameClock* clock = _g_Game->m_clock;
        if (!IsStopped(clock, JoystickNumber(this)))
            RumblePlay__13CInputManagerFiiff(JoystickNumber(this), 0, _g_Game->m_clock->m_seconds * _g_Game->m_clock->m_scale * strength);
    }
}

#pragma implementation
#pragma interface




// CActor::dynamic_cast_info__6CActorCFv, slot 1 of the method table. It stays a plain function: the compiler puts the method table into the
// unit that defines the first virtual function, and retail has the table in another place.
extern "C" inline const CActor::dynamic_cast_info_type* dynamic_cast_info__6CActorCFv() {
    return &m_dynamic_cast_info__6CActor;
}

inline int CActor::dynamic_cast_type_is_in_hierarchy(const dynamic_cast_info_type* type, const dynamic_cast_info_type* current) {
    return type == current || (current && dynamic_cast_type_is_in_hierarchy(type, current->m_parent));
}

extern "C" inline const matrix4* Refresh__6CActorCFv(const CActor* self) {
    if (self->m_oldParts) {
        self->RecomputeMatrices(self->m_parent ? self->m_parent->Refresh() : 0);
        self->m_oldParts = 0;
    }
    return &self->m_objectToWorld;
}

// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
extern "C" inline const vector3* GetPosition__6CActorCFv(const CActor* self) {
    return &self->m_position;
}

// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
extern "C" inline const vector3* CurrentVelocity__6CActorCFv(const CActor* self) {
    const vector3* velocity;
    if (self->m_physics) velocity = &self->m_physics->m_velocity;
    else velocity = &CActor::m_ZeroVector;
    return velocity;
}

// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
extern "C" inline CActorHealth* AddHealthInfoIntermediate__6CActorFv(CActor* self) {
    if (!self->m_health.Get()) self->AddHealthInfo();
    return self->m_health.Get();
}

// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
extern "C" inline int HasPublicSettings__6CActorCFUi(const CActor* self, unsigned int settings) {
    return (self->m_settings & settings) ? 1 : 0;
}

inline vector3 CActor::CameraTrackingPosition() {
    return m_position;
}

// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
extern "C" inline const vector3* GetScale__6CActorCFv(const CActor* self) {
    return &self->m_scale;
}

// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
extern "C" inline unsigned char GetIsActive__6CActorCFv(const CActor* self) {
    return self->m_isActive;
}

inline int CActor::ShouldPlaySound(int) const {
    return 1;
}

extern "C" inline CActorAssociates* AddAssociatesIntermediate(CActor* self) {
    if (!self->m_associates.Get()) self->AddAssociates();
    return self->m_associates.Get();
}

// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
extern "C" inline CActorSpecialties* AddSpecialtiesIntermediate__6CActorFv(CActor* self) {
    if (!self->m_specialties.Get()) self->AddSpecialties();
    return self->m_specialties.Get();
}

inline int CActor::JoystickIsActive() const {
    const CActorJoystickInfo* joystick = m_joystick;
    int result = 0;
    if (joystick->m_isActive && !joystick->m_isMultiple) result = !joystick->m_isInUse;
    return result;
}

inline int CActor::JoysticksAreActive() const {
    return m_joystick->m_isActive && m_joystick->m_isMultiple;
}

inline int CActor::InUseJoysticksAreActive() const {
    return m_joystick->m_isActive && m_joystick->m_isInUse;
}

inline int CActor::GroundInfoIsActive() const {
    return m_specialties->m_groundInfo->m_isActive;
}

inline int CActor::LastJoystickId() const {
    if (m_joystick) return m_joystick->m_joystick.m_number;
    return 8;
}

inline void CActor::SetDefaultHistory(unsigned int item) {
    if (!m_specialties.Get()) AddSpecialties();
    SetHistoryItem__12CHistoryItemFUi(m_specialties->m_defaultHistory, item);
}

inline CActor* CActor::Make(const char* name, const char* className, const char* geometryFileName) {
    return new CActor(name, className, geometryFileName);
}

inline void CActor::HandlePortalCrossed(CPortal*, CActor*) {
    int hasAssociates = m_associates.IsSet();
    if (hasAssociates)
        clear__Q25x_stdt4list2Zt8safe_ptr1Z6CActorZQ25x_stdt9allocator1Zt8safe_ptr1Z6CActor(m_associates->m_regions);
}

inline void CActor::HandleImpendingPortalCrossing(CPortal*) {
    EndFollowingParticles();
}

inline CActor* CActor::DrivingMachinePart() const {
    if (m_connections.Get()) return m_connections->m_drivingMachinePart.Get();
    return 0;
}

inline void CActor::LoadGeometry(const char* fileName, int waits) {
    if (!fileName || !*fileName) return;
    UnloadGeometry();
    const char* streamFiles = m_typeInfo ? m_typeInfo->unknown76 : 0;
    SetGeometry(__ct__9CGeometryFP6CActorPCcPC20CStreamFileNamesList(
        CGeometry::operator new(56), this, fileName, streamFiles));
    if (waits)
        while (!ResourcesAreLoaded()) _STDIO_Synchronize();
}

inline void CActor::UnloadGeometry() {
    if (m_geometry) {
        RemoveComplexCollisionGeometry();
        SetGeometry(0);
    }
}

inline int CActor::ResourcesAreLoaded() const {
    if (m_geometry) return m_geometry->m_isLoaded;
    return !*GeometryFileName();
}

inline void CActor::RemoveComplexCollisionGeometry() {
    int hasCollision = m_collision.IsSet();
    if (hasCollision) {
        for (int i = m_collision->m_parts.Size() - 1; i >= 0; --i)
            if (m_collision->m_parts.At(i)->m_info.m_kind == 4) m_collision->RemovePart(i);
        RefreshCollisionGeometry();
        RefreshWorldSphere();
    }
}

inline void CActor::HandleMeshLoaded(CGeometry* geometry) {
    SetGeometry(geometry);
    if (Mesh()) {
        const CBounds* bounds = Bounds();
        if (bounds) Mesh()->SetBounds(&bounds->m_center);
    }
    AddComplexCollisionGeometry();
    if (ActorCanSkipTurningCollisions__FRC6CActor(this)) m_privateSettings |= 4;
    CreateMeshHotPoints();
}

inline void CActor::HandleAnimationsLoaded(CGeometry* geometry) {
    SetGeometry(geometry);
    CreateAnimationTransitions();
    LoadMorphExpressions();
}

inline void CActor::HandleAllResourcesLoaded(CGeometry* geometry) {
    SetGeometry(geometry);
    RemoveGridPlacements();
    RefreshCollisionGeometry();
    RefreshWorldSphere();
    SetGridPlacements();
}

inline void CActor::ForceRefresh() {
    m_oldParts |= kEveryPart;
}



inline void CActor::AttachChild(CActor* child) {
    pushChild(&m_children, child);
    child->m_parent = this;
}

inline void CActor::AttachAdministrativeChild(CActor* child) {
    pushChild(&m_children, child);
    child->m_administrativeParent = this;
}

inline void CActor::DetachChild(CActor* child) {
    eraseChild(&m_children, child, 0);
    child->m_administrativeParent = child->m_parent = 0;
}

inline void CActor::AddChild(CActor* child) {
    if (m_level) m_level->SpawnActor(child, this);
    else {
        pushChild(&m_children, child);
        child->m_parent = this;
    }
}

inline void CActor::RemoveChild(CActor* child) {
    if (m_level) m_level->RemoveActor(child);
    else {
        eraseChild(&m_children, child, 0);
        child->m_administrativeParent = child->m_parent = 0;
    }
}

inline CActor* CActor::GetChild(unsigned int index) const {
    CActorSiblings::iterator it = const_cast<CActorSiblings&>(m_children).begin();
    while (index && it != const_cast<CActorSiblings&>(m_children).end()) {
        it.m_actor = static_cast<CActorSiblingLinks*>(it.m_actor)->m_next;
        --index;
    }
    return it.m_actor;
}

inline void CActor::HandleHey(CActor&, CActor*, const char*, float) {}

inline CMesh* CActor::Mesh() {
    if (m_geometry) return m_geometry->m_mesh;
    return 0;
}

inline const CMesh* CActor::Mesh() const {
    return m_geometry ? m_geometry->m_mesh : 0;
}

inline const void* CActor::Skeleton() const {
    CGeometry* geometry = m_geometry;
    const void* result = 0;
    CMesh* mesh = geometry ? geometry->m_mesh : 0;
    if (mesh && mesh->m_kind == 2) {
        CMesh* current = m_geometry ? m_geometry->m_mesh : 0;
        result = static_cast<CSkeletonMesh*>(current)->m_resource + 80;
    }
    return result;
}

inline CActor* CActor::RootOwner() const {
    const CActor* actor = this;
    while (actor->m_parent) actor = actor->m_parent;
    return const_cast<CActor*>(actor);
}

static inline float clampScale(const float& value, float minimum) {
    return max__H1Zf_5x_stdRCX01T1_RCX01(value, minimum);
}

inline void CActor::SetPosition(float x, float y, float z) {
    m_oldParts |= kMoved;
    m_position.Set(x, y, z);
    SetGridPlacements();
}

inline void CActor::SetPosition(const vector3& position) {
    m_oldParts |= kMoved;
    m_position = position;
    SetGridPlacements();
}

inline vector3 CActor::BasePosition() const {
    vector3 result = m_position;
    result.y += m_height * GetScale()->y;
    return result;
}

inline void CActor::SetRotations(float x, float y, float z) {
    m_rotation.EditAngles().Set(x, y, z);
    m_oldParts |= kRotated;
}

inline void CActor::SetRotations(const radian3& angles) {
    m_rotation.EditAngles() = angles;
    m_oldParts |= kRotated;
}

inline void CActor::SetOrientation(const radian3& angles) {
    m_orientation = angles;
    m_oldParts |= kOriented;
}

inline void CActor::GetUnscaledWorldDirection(vector3& direction) const {
    if (m_oldParts) {
        RecomputeMatrices(m_parent ? m_parent->Refresh() : 0);
        m_oldParts = 0;
    }
    const matrix4& matrix = m_objectToWorld;
    if (m_matrixParts & kScaled) {
        direction.x /= m_scale.x;
        direction.y /= m_scale.y;
        direction.z /= m_scale.z;
    }
    float x = direction.x, y = direction.y, z = direction.z;
    direction.x = matrix.M[0][0] * x + matrix.M[1][0] * y + matrix.M[2][0] * z;
    direction.y = matrix.M[0][1] * x + matrix.M[1][1] * y + matrix.M[2][1] * z;
    direction.z = matrix.M[0][2] * x + matrix.M[1][2] * y + matrix.M[2][2] * z;
}

inline void CActor::GetRotations(radian3* angles) const {
    *angles = m_rotation.Angles();
}

inline void CActor::SetRotation(const quaternion& rotation) {
    m_rotation.Set(rotation);
    m_oldParts |= kRotated;
}

inline void CActor::ResetScale() {
    m_scale.Set(s_constants[38], s_constants[38], s_constants[38]);
    m_oldParts |= kScaled;
    RefreshWorldSphere();
}

inline void CActor::SetScale(float x, float y, float z) {
    m_scale.x = clampScale(x, s_constants[39]);
    m_scale.y = clampScale(y, s_constants[39]);
    m_scale.z = clampScale(z, s_constants[39]);
    m_oldParts |= kScaled;
    RefreshWorldSphere();
}

inline void CActor::SetScale(const vector3& scale) {
    m_scale.x = clampScale(scale.x, s_constants[40]);
    m_scale.y = clampScale(scale.y, s_constants[40]);
    m_scale.z = clampScale(scale.z, s_constants[40]);
    m_oldParts |= kScaled;
    RefreshWorldSphere();
}

static inline int CollidesAlready(const CActor* actor) {
    if (!(actor->m_privateSettings & 32)) return 0;
    return 1;
}

inline void CActor::SetActive(int isActive) {
    int old = m_isActive;
    m_isActive = isActive;
    if (isActive != old) {
        if (isActive) SuppressParticles(0);
        else SuppressParticles(1);
    }
    if (m_timers.IsSet()) {
        if (m_timers.IsNull()) AddTimers();
        m_timers->m_hide = isActive ? s_constants[42] : s_constants[43];
    }
    SetUpdateGridPlacement();
    SetRenderGridPlacement();
}

inline void CActor::SetCollision(float radius, int isSphere) {
    if (!m_collision.Get()) m_collision.Set(new CCollisionGeometry);
    m_collision->Clear();
    if (isSphere) m_collision->AddSpherePart(radius);
    m_collision->m_radius = radius;
    if ((m_collidesWith | m_ignores) && !CollidesAlready(this)) SetCollides(1);
    RefreshWorldSphere();
}

static inline CPlatformBehaviour* PlatformOf(CActor& actor) {
    if (!actor.m_specialties.Get()) return 0;
    return actor.m_specialties->Platform();
}
static inline CBounceBehaviour* BouncerOf(CActor& actor) {
    if (!actor.m_specialties.Get()) return 0;
    return actor.m_specialties->Bouncer();
}
static inline CDamageBehaviour* DamagerOf(CActor& actor) {
    if (!actor.m_specialties.Get()) return 0;
    return actor.m_specialties->Damager();
}
static inline int KeepsParticles(const CActor* actor) {
    if (!(actor->m_privateSettings & CActor::kParticlesAreIndependent)) return 0;
    return 1;
}
static inline float larger(float x, float y) { return x >= y ? x : y; }

inline void CActor::AddUpdateFunction(int priority, UpdateFunction function) {
    UpdateEntry* place = m_updateFunctions.First();
    int isFound = 0;
    for (UpdateEntry* it = place; !isFound && it != m_updateFunctions.Last(); ++it) {
        if (it->m_function == function) isFound = 1;
        else if (priority > it->m_priority) place = it + 1;
    }
    if (!isFound) {
        if (place == m_updateFunctions.Last()) {
            UpdateEntry empty = {0, 0};
            appendUpdate(&m_updateFunctions, empty);
            place = m_updateFunctions.Last() - 1;
        } else {
            UpdateEntry empty = {0, 0};
            place = insertUpdate(&m_updateFunctions, place, empty);
        }
        place->m_function = function;
        place->m_priority = priority;
    }
}

inline void CActor::UpdateHealth(CActor& actor, float time) {
    float& timer = actor.m_health->m_hitStunLeft;
    if (timer > 0.0f) {
        timer -= time;
        if (timer < 0.0f) timer = 0.0f;
    }
}

inline void CActor::UpdateActorMode(CActor& actor, float time) {
    int runs = 0;
    if (actor.m_mode.IsSet() && actor.m_mode->m_isUpdated && actor.GetIsActive()) runs = 1;
    if (runs) actor.UpdateMode(time);
}

inline void CActor::UpdateBehaviours(CActor& actor, float time) {
    actor.SetBehaviours()->Update(time);
}

inline void CActor::UpdatePlatformBehaviour(CActor& actor, float time) {
    CPlatformBehaviour* platform = PlatformOf(actor);
    int sagWasReached = platform->SagWasReached();
    int hasReturned = platform->HasReturned();
    platform->Update(actor, time);
    int changes = 0;
    if (!sagWasReached && platform->SagWasReached()) changes |= 1;
    if (!hasReturned && platform->HasReturned()) changes |= 2;
    if (changes) actor.HandleCause(35, 0, &changes);
}

inline void CActor::UpdateBouncer(CActor& actor, float time) {
    CBounceBehaviour* bouncer = BouncerOf(actor);
    if (bouncer->m_timeLeft > 0.0f) bouncer->m_timeLeft = larger(0.0f, bouncer->m_timeLeft - time);
}

inline void CActor::UpdateDamager(CActor& actor, float time) {
    CDamageBehaviour* damager = DamagerOf(actor);
    if (damager->m_timeLeft > 0.0f) damager->m_timeLeft = larger(0.0f, damager->m_timeLeft - time);
}

inline void CActor::UpdateTimeEvents(CActor& actor, float time) {
    if (actor.m_timeEvents.IsSet()) updateEvents(actor.m_timeEvents.Get(), actor, time);
}

inline void CActor::HandleChangeInUpdateStatus(int isUpdated) {
    if (isUpdated) {
        if (m_sounds.IsSet()) unsuppressSound(m_sounds.Get());
        int change = 1;
        HandleCause(8, 0, &change);
    } else {
        if (m_sounds.IsSet()) m_sounds->SuppressSound(CSounds::kSuppressedByUpdate);
        int change = 2;
        HandleCause(8, 0, &change);
    }
}

inline void CActor::HandleChangeInRenderStatus(int isRendered) {
    int isSuppressed = 0;
    if (!isRendered && !KeepsParticles(this)) isSuppressed = 1;
    SuppressParticles(isSuppressed);
}

static inline int ContactKind(const CActor& actor, int special, int normal) {
    return actor.HasSetting(256) ? special : normal;
}

inline int CActor::DetermineCollisionStatus(const CActor& from, const CActor& to, const CCollision& collision) {
    int result = 0;
    float y = collision.m_contact.m_normal.y;
    float faceY = collision.FaceNormal().y;
    if (y >= s_floorSlope || faceY >= s_floorSlope)
        result = static_cast<unsigned char>(ContactKind(to, 3, 2));
    else if (y >= s_steepSlope || faceY >= s_steepSlope)
        result = static_cast<unsigned char>(ContactKind(to, 12, 8));
    return result;
}

inline int CActor::HandleCollisionFromParticle(CParticle&, const CCollision&) { return 1; }
inline void CActor::HandleEntryIntoRegion(CRegion&) {}
inline void CActor::HandleExitFromRegion(CRegion&) {}

inline void CActor::HandleNudge(unsigned int nudge, float) {
    if (nudge) m_isNudged = 1;
}

inline void CActor::HandleSpawnedParticle(CParticle&, const char*) {}

inline vector3 CActor::ForwardInWorld() const { return UnscaledWorldDirection(m_Forward); }
inline vector3 CActor::BackwardInWorld() const { return UnscaledWorldDirection(m_Backward); }
inline vector3 CActor::RightwardInWorld() const { return UnscaledWorldDirection(m_Rightward); }
inline vector3 CActor::LeftwardInWorld() const { return UnscaledWorldDirection(m_Leftward); }
inline vector3 CActor::UpwardInWorld() const { return UnscaledWorldDirection(m_Upward); }

inline void CActor::HandleExitByActor(CActor& other) {
    if (m_isActive) HandleCause(13, &other, 0);
}

inline int CActor::Move(const vector3& movement, CCollisionSubspace* subspace, int flags) {
    CCollision collision;
    CCollisionResponse response;
    response.m_flags = flags;
    return Move(movement, collision, response, subspace);
}

inline void CActor::ClearShove() {
    vector3* shove = &m_shove;
    shove->x = shove->y = shove->z = lbl_80267C74;
}

inline void CActor::HandleBeingCrushed(CActor*) {}
inline void CActor::HandleCrushingOther(CActor&) {}

inline void CActor::SetRendered(int isRendered) {
    if (isRendered) AddPublicSetting(kIsRendered);
    else RemovePublicSetting(kIsRendered);
    int isIndependent = HasPrivateSetting(kParticlesAreIndependent);
    if (!isIndependent) SuppressParticles(!isRendered);
}

extern "C" inline void __tcf_0_Actor_cpp() {
    __dt__9CAutoSpinFv(NoAutoSpin_12689, 2);
}

// The sphere in the scale of the geometry
static inline float RadiusInActor(const CActor* actor, float radius, const float& one) {
    if (actor->m_matrixParts & CActor::kScaled) radius *= one / actor->m_scale.x;
    return radius;
}

inline int CActor::FindClosestBlockingCollisionFromSphere(CCollision& collision, const vector3& start, const vector3& movement, float radius) const {
    int isFound = 0;
    if (Collides(this) && m_collision.IsSet()) {
        isFound = m_collision->FindClosestBlockingCollisionFromSphere(collision, *this, start, movement, RadiusInActor(this, radius, lbl_80267C78));
        if (isFound) collision.SetSourceAndTargetInfo(0, this, start, movement);
    }
    return isFound;
}

inline int CActor::FindClosestBlockingCollisionFromSphere(CCollision& collision, const vector3& start, const vector3& movement, float radius,
                                                          unsigned int faces) const {
    int isFound = 0;
    if (Collides(this) && m_collision.IsSet()) {
        isFound = m_collision->FindClosestBlockingCollisionFromSphere(collision, *this, start, movement, RadiusInActor(this, radius, lbl_80267C7C), faces);
        if (isFound) collision.SetSourceAndTargetInfo(0, this, start, movement);
    }
    return isFound;
}

inline void CActor::HandleScaleCollisions(const vector3& scale, int isNew, const CActor* ignored) {
    if (Collides(this) && m_collision.IsSet()) m_level->HandleScaleCollisions(*this, scale, isNew, ignored);
}

inline int CActor::ClosestPartWhichIntersectsSphere(vector3& hit, const vector3& center, float radius, unsigned int faces) const {
    int part = -1;
    if (Collides(this) && m_collision.Get()) {
        vector3 local = LocalPosition(center);
        part = m_collision->ClosestPartWhichIntersectsSphere(hit, local, radius / m_scale.x, *this, faces);
    }
    if (part >= 0) hit = WorldPosition(hit);
    return part;
}

inline int CActor::SendMessageTo(CActor* to, int message, const void* first, const void* second) {
    return SendMessageFrom(to, message, first, second);
}

inline int CActor::SendMessageFrom(CActor* to, int message, const void* first, const void* second) {
    int isHandled = 0;
    if (to) isHandled = to->HandleMessage(this, message, first, second);
    return isHandled;
}

inline int CActor::HandleMessage(CActor*, int, const void*, const void*) { return 0; }

inline void CActor::End() {
    EndFollowingParticles();
    if (!m_hasEnded) {
        m_isActive = 0;
        m_hasEnded = 1;
        if (m_level) m_level->EndActor(this);
        RemoveGridPlacements();
    }
}

inline void CActor::SetTimer(float time) {
    if (!m_timers.Get()) AddTimers();
    m_timers->m_time = time;
}

// Both retail functions return immediately.
inline void CActor::HandleTimer() {}
inline void CActor::HandleTimerN(int) {}

inline void CActor::AddLinks() {
    if (!m_links.Get()) m_links.Set(new CLinks);
}

static inline CMesh* MeshOf(const CActor* actor) {
    if (actor->m_geometry) return MeshOf(actor->m_geometry);
    return 0;
}

inline void* CActor::GetCurrentAnimationFile() {
    return MeshOf(this)->GetCurrentAnimationFile();
}

inline float CActor::PreviousAnimationTime() const {
    return m_timeEvents.Get() ? m_timeEvents->m_previousAnimation : lbl_80267C8C;
}
inline float CActor::CurrentAnimationTime() const {
    return m_timeEvents.Get() ? m_timeEvents->m_currentAnimation : lbl_80267C90;
}
inline float CActor::PreviousActorTime() const {
    return m_timeEvents.Get() ? m_timeEvents->m_previousTime : lbl_80267C94;
}
inline float CActor::CurrentActorTime() const {
    return m_timeEvents.Get() ? m_timeEvents->m_currentTime : lbl_80267C98;
}
inline int CActor::ProcessingAnimationTimeLinks() const {
    return m_timeEvents.Get() ? m_timeEvents->m_mode == 2 : 0;
}

inline void CActor::HandleTriggeredLinkEvent(unsigned char, CActor*) {}
inline void CActor::HandleDeath() { HandleCause(22, 0, 0); }

static inline float smaller(float x, float y) { return x <= y ? x : y; }
static inline CActorHealth* HealthOf(const CActor* actor) {
    if (!actor->m_health.Get()) return 0;
    return actor->m_health.Get();
}
static inline float MaximumHealthOf(const CActor* actor) {
    if (actor->m_health.Get()) return actor->m_health->m_maximumHealth;
    float none = lbl_80267C9C;
    float& result = none;
    return result;
}

inline void CActor::GainHealth(float amount, int isLimited, const CCollision*) {
    if (!m_isActive || !HealthOf(this) || !(amount > lbl_80267C9C)) return;
    CActorHealth* health = m_health.Get();
    health->m_health += amount;
    if (isLimited) health->m_health = smaller(health->m_health, MaximumHealthOf(this));
}

inline void CActor::HandleHold() { HandleCause(26, 0, 0); }
inline void CActor::HandleRelease() { HandleCause(37, 0, 0); }

inline int CActor::CanBePickedUp(const CActor& other) const {
    return HasKind(kCanBePickedUp) && other.HasKind(kCanPickUp);
}
inline int CActor::CanPickUp(const CActor& other) const {
    return HasKind(kCanPickUp) && other.HasKind(kCanBePickedUp);
}

inline void CActor::PickUp(CActor& other) {
    other.HandleBeingPickedUp(*this);
    HandlePickUp(other);
}
inline void CActor::HandlePickUp(CActor& other) { HandleCause(34, &other, 0); }
inline void CActor::HandleBeingPickedUp(CActor& other) { HandleCause(33, &other, 0); }
inline void CActor::HandleNotBeingPickedUp(CActor& other) { HandleCause(30, &other, 0); }

inline int CActor::LoadSound(const CSoundInfo& sound, int option) {
    int result = 0;
    if (!SubsystemControl__13DebugSettings[1]) {
        if (!m_sounds.Get()) m_sounds.Set(new CSounds);
        result = LoadSound__7CSoundsFRC10CSoundInfoii(m_sounds.Get(), sound, option, 1);
    }
    return result;
}

inline void CActor::HandlePlayedSound(const CSoundInfo&, int, int count, int isEnabled) {
    if (isEnabled && count > 0) m_privateSettings |= 0x200000;
}

inline const CActorModeInfo* CActor::ModeTable() const {
    return m_typeInfo ? m_typeInfo->m_modeTable : 0;
}
inline const CActorModeInfoList* CActor::ModeHierarchy() const { return 0; }

static inline const char* NameOf(const CActorMode* mode) {
    if (mode->m_info) return mode->m_info->m_name;
    return lbl_80267608;
}

inline void CActor::ResetModeInfo() {
    if (m_mode.IsSet()) m_mode->Reset();
}

inline const char* CActor::ModeName() const {
    const char* name;
    if (m_mode.Get()) name = NameOf(m_mode.Get());
    else name = lbl_80267608;
    return name;
}

inline int CActor::HasAnyModeFlags(int flags) const {
    if (m_mode.Get()) return m_mode->HasFlag(flags);
    return 0;
}

inline void CActor::SetModeUpdated(int isUpdated) {
    CActorMode* mode = m_mode.Get();
    if (!mode) {
        if (isUpdated) return;
        AddActorMode();
        mode = m_mode.Get();
    }
    mode->m_isUpdated = isUpdated;
}

inline void CActor::SetModeIsManaged(int isManaged) {
    CActorMode* mode = m_mode.Get();
    if (!mode) {
        if (isManaged) return;
        AddActorMode();
        mode = m_mode.Get();
    }
    mode->m_isManaged = isManaged;
}

inline void CActor::SetModeTaskList(const ModeTask* tasks) {
    m_mode->m_firstTask = tasks;
    m_mode->m_task = tasks;
}

inline int CActor::SetMode(int id) {
    return SetMode(id, 0);
}

inline int CActor::SetMode(const char* name) {
    return SetMode(name, 0);
}

inline int CActor::SetMode(const char* name, int option) {
    int result = 0;
    if (name) {
        const CActorModeInfo* info = ModeInfo(name);
        if (info) result = SetMode(info->m_id, option);
    }
    return result;
}

inline const CActorModeInfo* CActor::ModeInfo(int id) const {
    const CActorModeInfo* result = 0;
    const CActorModeInfoList* list = ModeHierarchy();
    const CActorModeInfo* info;
    if (!list) info = ModeTable();
    else info = list->m_infos;
    while (!result && (info || list)) {
        if (!info->m_id) {
            info = 0;
            if (list) {
                list = list->m_next;
                if (list) info = list->m_infos;
            }
        } else {
            if (info->m_id == id) result = info;
            ++info;
        }
    }
    if (result && result->HasFlag(1)) result = 0;
    return result;
}

inline const CActorModeInfo* CActor::ModeInfo(const char* name) const {
    const CActorModeInfo* result = 0;
    const CActorModeInfoList* list = ModeHierarchy();
    const CActorModeInfo* info;
    if (!list) info = ModeTable();
    else info = list->m_infos;
    while (!result && (info || list)) {
        if (!info->m_id) {
            info = 0;
            if (list) {
                list = list->m_next;
                if (list) info = list->m_infos;
            }
        } else {
            if (!x_stricmp__FPCcT0(info->m_name, name)) result = info;
            ++info;
        }
    }
    if (result && result->HasFlag(1)) result = 0;
    return result;
}



static inline CCounters* CountersOf(CActor* actor) {
    if (!actor->m_specialties.IsNull()) return actor->m_specialties->Counters();
    return 0;
}
static inline CPlatformBehaviour* PlatformOf(CActor* actor) {
    if (!actor->m_specialties.IsNull()) return actor->m_specialties->Platform();
    return 0;
}
static inline CActor* FirstPassengerOf(CActor* actor) {
    if (!actor->m_associates.IsNull()) return actor->m_associates->FirstPassenger();
    return 0;
}

inline void CActor::HoldCounter(int counter) {
    int isMissing = m_specialties.IsNull();
    CCounters* counters = isMissing ? 0 : m_specialties->Counters();
    if (counters) CountersOf(this)->Hold(counter);
}

inline void CActor::ReleaseCounter(int counter) {
    int isMissing = m_specialties.IsNull();
    CCounters* counters = isMissing ? 0 : m_specialties->Counters();
    if (counters) CountersOf(this)->Release(counter);
}

inline CBehaviour* CActor::AddBehaviour(CBehaviour* behaviour, int starts) {
    if (!behaviour->m_owner) behaviour->m_owner = this;
    addBehaviour(SetBehaviours(), behaviour);
    if (starts) behaviour->Start();
    return behaviour;
}

inline void CActor::SetCarrier(CActor* carrier) {
    CActor* old = m_associates.Get() ? m_associates->m_carrier.Get() : 0;
    if (old != carrier) {
        if (!m_associates.Get()) AddAssociates();
        if (old) {
            m_associates->m_carrier.Link(0);
            old->RemovePassenger(this);
        }
        m_associates->m_carrier.Link(carrier);
        if (carrier) m_associates->m_carrier->AddPassenger(this);
    }
}

inline void CActor::RemoveAllPassengers() {
    for (;;) {
        int isMissing = m_associates.IsNull();
        CActor* first = isMissing ? 0 : m_associates->FirstPassenger();
        if (!first) break;
        RemovePassenger(FirstPassengerOf(this));
    }
}

inline CActor* CActor::CheckForSpecialCarrier() const { return 0; }

inline void CActor::HandleCarrierChange(CActor* from, CActor* to) {
    if (from != to) {
        if (from) from->HandlePassengerDisembarks(this);
        if (to && (to->m_settings & kCarriesPassengers)) to->HandlePassengerEmbarks(this);
    }
}

inline void CActor::HandlePassengerEmbarks(CActor* passenger) {
    if (m_isActive) {
        HandleCause(10, passenger, 0);
        int isMissing = m_specialties.IsNull();
        CPlatformBehaviour* platform = isMissing ? 0 : m_specialties->Platform();
        if (platform) PlatformOf(this)->HandlePassengerEmbarks(*this, passenger);
    }
}

inline void CActor::HandlePassengerDisembarks(CActor* passenger) {
    if (m_isActive) {
        HandleCause(9, passenger, 0);
        int isMissing = m_specialties.IsNull();
        CPlatformBehaviour* platform = isMissing ? 0 : m_specialties->Platform();
        if (platform) PlatformOf(this)->HandlePassengerDisembarks(*this, passenger);
    }
}

inline int CActor::DrivenMachinePartCount() const {
    int count;
    if (m_connections.Get()) count = m_connections->m_drivenParts.Size();
    else count = 0;
    return count;
}

inline CActor* CActor::DrivenMachinePart(int index) const {
    return m_connections->m_drivenParts.At(index)->m_actor.Get();
}

inline void CActor::AddDrivenMachinePart(CMachineConnection* part) {
    if (part) {
        if (!m_connections.Get()) m_connections.Set(new CActorChannelConnections);
        push_back__Q25x_std72vector_P18CMachineConnection_Q25x_std32allocator_P18CMachineConnection__FRCP18CMachineConnection(
            &m_connections->m_drivenParts, part);
    }
}

inline CMachineConnection* CActor::FindMachineConnection(CActor* actor) const {
    CMachineConnection* result = 0;
    if (m_connections.IsSet()) {
        for (CMachineConnection** it = m_connections->m_drivenParts.First();
             !result && it != m_connections->m_drivenParts.Last(); ++it) {
            if ((*it)->m_actor.Get() == actor) result = *it;
        }
    }
    return result;
}

inline int CActor::RemoveDrivenMachinePart(CActor* actor) {
    int isRemoved = 0;
    if (m_connections.IsSet()) {
        CMachineConnection** it = m_connections->m_drivenParts.First();
        while (it != m_connections->m_drivenParts.Last()) {
            if ((*it)->m_actor.Get() == actor) {
                isRemoved = 1;
                delete *it;
                it = eraseConnection(&m_connections->m_drivenParts, it);
            } else {
                ++it;
            }
        }
    }
    return isRemoved;
}

inline int CActor::ChannelConnectionCount() const {
    int count;
    if (m_connections.Get()) count = m_connections->m_channels.Size();
    else count = 0;
    return count;
}

inline CMachineConnection* CActor::ChannelConnection(int index) {
    return m_connections->m_channels.At(index);
}

inline void CActor::RemoveChannelConnection(int index) {
    CMachineConnection** it = m_connections->m_channels.First() + index;
    CMachineConnection* connection = *it;
    CActor* target = connection->m_actor.Get();
    eraseConnection(&m_connections->m_channels, it);
    delete connection;
    if (!HasChannelConnectionThatDrives(target)) target->RemoveChannelDriver(this);
}

inline int CActor::HasChannelConnectionThatDrives(const CActor* actor) const {
    int isFound = 0;
    if (actor && m_connections.IsSet()) {
        for (CMachineConnection** it = m_connections->m_channels.First();
             it != m_connections->m_channels.Last() && !isFound; ++it)
            isFound = (*it)->m_actor.Get() == actor;
    }
    return isFound;
}

inline int CActor::ChannelDriverCount() const {
    int count;
    if (m_connections.Get()) count = m_connections->m_channelDrivers.Size();
    else count = 0;
    return count;
}

inline CActor* CActor::ChannelDriver(int index) const {
    if (m_connections.Get()) return m_connections->m_channelDrivers.m_first[index]();
    return 0;
}

inline void CActor::RemoveChannelDriver(const CActor* driver) {
    if (m_connections.IsSet() && driver) {
        ActorRef* it = findDriver(m_connections->m_channelDrivers.First(), m_connections->m_channelDrivers.Last(), driver);
        if (it != m_connections->m_channelDrivers.Last()) eraseDriver(&m_connections->m_channelDrivers, it);
    }
}

inline char* CActor::Summarize(char* text, int) const { return text; }
inline const char* CActor::IdText() const { return lbl_80267608; }
inline int CActor::ShouldCollideWith(const CActor&) const { return 1; }

inline CActor* CActor::SpawnActor(const char* className, const char* name, const vector3* localOffset, const vector3* worldOffset) {
    vector3 position = m_position;
    if (localOffset) position += WorldDirection(*localOffset);
    if (worldOffset) position += *worldOffset;
    CActor* actor = m_level->SpawnActor(m_specialties.Get() ? m_specialties->m_trackingId : 0, className, name, position, 0);
    HandleSpawnedActor(*actor);
    return actor;
}

inline void CActor::HandleSpawnedActor(CActor& spawner) {
    AddAssociatesIntermediate()->m_spawned.Link(&spawner);
    HandleCause(41, this, 0);
    spawner.HandleBeingSpawned(*this);
}
inline void CActor::HandleBeingSpawned(CActor&) {}

inline void CActor::CreateMeshHotPoints() {
    if (MeshOf(this) && m_typeInfo && m_typeInfo->m_attachPoints) {
        CMesh* mesh = MeshOf(this);
        mesh->SetHotPoints(m_typeInfo->m_attachPoints, m_typeInfo->HotPointCount());
    }
}

inline void CActor::HandleEndOfAnimation() { HandleCause(16, 0, 0); }
inline void CActor::HandleBeingAddedToLevel() {}
inline void CActor::HandleBeingRemovedFromLevel() { RemoveGridPlacements(); }

inline int CActor::CanFacilitateNavigationLink(const CActor& other, const CNavLink& link, int step) const {
    return other.CanCrossNavigationLink(link, step);
}
inline int CActor::CanCrossNavigationLink(const CNavLink&, int) const { return 0; }
inline int CActor::DriveMachinePart(CMachineConnection& connection, float) { return connection.Update(); }

inline int CActor::IsFacing(const vector3& position) const { return LocalPosition(position).z < lbl_80267CA0; }

inline int CActor::IsFacing2D(const vector3& position) const {
    vector3 forward = UnscaledWorldDirection(m_Forward);
    forward.y = lbl_80267CA4;
    return forward.Dot(position - PositionOf(this)) > lbl_80267CA4;
}

inline float CActor::YawTo(const vector3& position) const { return YawTo(position.x, position.z); }
extern "C" inline float YawTo__6CActorCFff(const CActor* self, float x, float z) {
    float yaw = self->WorldYawTo(x, z);
    return x_MinAngleDiff__Fff(yaw, self->m_rotation.Angles().y + OrientationOf(self).y);
}
inline float CActor::YawTo(const CActor& other) const { return YawTo(other.m_position.x, other.m_position.z); }
inline float CActor::WorldYawTo(const vector3& position) const { return WorldYawTo(position.x, position.z); }
inline float CActor::WorldYawTo(float x, float z) const { return x_atan2__Fff(PositionOf(this).x - x, PositionOf(this).z - z); }
inline float CActor::PitchTo(const vector3& position) const {
    return x_MinAngleDiff__Fff(WorldPitchTo(position), m_rotation.Angles().x);
}
inline float CActor::PitchTo(const CActor& other) const {
    return x_MinAngleDiff__Fff(WorldPitchTo(other.m_position), m_rotation.Angles().x);
}
inline float CActor::WorldPitchTo(const vector3& position) const {
    float dx = position.x - PositionOf(this).x;
    float dy = position.y - PositionOf(this).y;
    float dz = position.z - PositionOf(this).z;
    return x_atan2__Fff(dy, x_sqrt__Ff(dx * dx + dz * dz));
}

inline int CActor::SetAnimation(const CAnimationVariation& animation, CMesh::eBlendType blend, float duration, int first, int second) {
    return SetAnimation(animation.m_animation, animation.m_speed, animation.m_playMode, blend, duration, first, second);
}

inline int CActor::PlayMorph(const CMorphExpressionData& morph) {
    int isPlayed = 0;
    if (m_geometry && m_geometry->m_mesh && morph.m_morph >= 0 && morph.m_morph < m_typeInfo->m_morphs.Size()) {
        CMesh* mesh = m_geometry->m_mesh;
        isPlayed = mesh->SetMorphLayerAnimation(morph) != -1 ? 1 : 0;
    }
    return isPlayed;
}

inline int CActor::GetMorphIndex(const char* name) const {
    int index = -1;
    if (m_typeInfo) index = m_typeInfo->GetMorphIndex(name);
    return index;
}

static inline int CurrentModeOf(const CActor* actor) { return actor->m_mode.Get() ? actor->m_mode->m_current : 0; }

inline int CActor::PlayAnyModeAnimationFrom(int mode) {
    const CAnimationVariation* animation = AnyModeAnimationFor(mode);
    if (animation) {
        CMesh::eBlendType blend;
        int first, second;
        float duration;
        GetAnimationTransitionInfo(CurrentModeOf(this), mode, blend, duration, first, second);
        SetAnimation(animation->m_animation, animation->m_speed, animation->m_playMode, blend, duration, first, second);
    }
    return animation ? 1 : 0;
}

inline void CActor::GetAnimationTransitionInfo(int from, int to, CMesh::eBlendType& blend, float& duration, int& first, int& second) const {
    if (m_typeInfo->m_blend.m_isValid) {
        blend = m_typeInfo->m_blend.m_blend;
        duration = m_typeInfo->m_blend.m_duration;
        first = m_typeInfo->m_blend.m_first;
        second = m_typeInfo->m_blend.m_second;
    } else {
        blend = CMesh::kDefaultBlend;
        duration = lbl_80267CA8;
        first = 0;
        second = 0;
    }
    if (m_typeInfo && m_typeInfo->m_transitions.HasItems()) {
        CActorTypeInfo::CTransition** lastTransition = m_typeInfo->m_transitions.Last();
        int isFound = 0;
        for (CActorTypeInfo::CTransition** it = m_typeInfo->m_transitions.First(); it != lastTransition && !isFound; ++it) {
            if ((*it)->m_mode == from) {
                CActorTypeInfo::CTransitionTarget* lastTarget = (*it)->m_targets.Last();
                for (CActorTypeInfo::CTransitionTarget* target = (*it)->m_targets.First(); target != lastTarget && !isFound; ++target) {
                    if (target->m_mode == to) {
                        blend = target->m_blend;
                        duration = target->m_duration;
                        first = target->m_first;
                        second = target->m_second;
                        isFound = 1;
                    }
                }
            }
        }
    }
}

inline void CActor::GetTransitionDataBasedOnModeChange(CMesh::eBlendType& blend, float& duration, int& first, int& second) const {
    int isMissing = m_mode.IsNull();
    GetAnimationTransitionInfo(isMissing ? 0 : m_mode->m_previous, isMissing ? 0 : m_mode->m_current, blend, duration, first, second);
}

inline CActor* CActor::Region(int index) const {
    CActor* result = 0;
    const void* regions = m_associates.Get() ? m_associates->m_regions : 0;
    if (regions) {
        for (RegionIterator it = beginRegions(regions); !result && it != endRegions(regions); ++it) {
            CActor* region = regionActor(it);
            if (region) {
                if (!index) result = region;
                else --index;
            }
        }
    }
    return result;
}

inline void CActor::HandleFingeredActor(CActor* other) { AddAssociatesIntermediate()->m_fingered.Link(other); }

static inline CPathFollower* PathFollowerOf(const CActor* actor) {
    if (!actor->m_specialties.IsNull()) return actor->m_specialties->m_pathFollower;
    return 0;
}

inline int CActor::ArrivalNode() const {
    int isMissing = m_specialties.IsNull();
    CPathFollower* follower = isMissing ? 0 : m_specialties->m_pathFollower;
    if (follower) return PathFollowerOf(this)->m_node;
    return -1;
}
inline int CActor::DepartureNode() const {
    int isMissing = m_specialties.IsNull();
    CPathFollower* follower = isMissing ? 0 : m_specialties->m_pathFollower;
    if (follower) return PathFollowerOf(this)->m_leftNode;
    return -1;
}
inline int CActor::RecentArrivalNode() const {
    int isMissing = m_specialties.IsNull();
    CPathFollower* follower = isMissing ? 0 : m_specialties->m_pathFollower;
    if (follower) return PathFollowerOf(this)->m_nodeNow;
    return -1;
}
inline int CActor::RecentDepartureNode() const {
    int isMissing = m_specialties.IsNull();
    CPathFollower* follower = isMissing ? 0 : m_specialties->m_pathFollower;
    if (follower) return PathFollowerOf(this)->m_leftNodeNow;
    return -1;
}

inline void CActor::AddFollowingParticle(CEmit* emitter) {
    CParticleOwnedByActor particle(emitter);
    appendParticle(&m_followingParticles, particle);
    if (!HasPrivateFlag(0x400000)) {
        m_level->RemoveFromRenderList(*this);
        m_privateSettings |= 0x400000;
    }
}

inline void CActor::RemoveFollowingParticle(CEmit* emitter) {
    ParticleIterator place;
    for (ParticleIterator it = beginParticles(&m_followingParticles); it != endParticles(&m_followingParticles); ++it) {
        if (it.m_node->m_particle.m_emitter == emitter) {
            place = it;
            eraseParticle(&m_followingParticles, place);
            return;
        }
    }
}

// The same function as a virtual function. The place that it erases has a copy constructor, which keeps the two iterators apart on the stack.
inline void CActor::ParticleFollowingRemove(CEmit* emitter) {
    ErasedParticle place;
    for (ParticleIterator it = beginParticles(&m_followingParticles); it != endParticles(&m_followingParticles); ++it) {
        if (it.m_node->m_particle.m_emitter == emitter) {
            place.m_node = it.m_node;
            eraseParticle(&m_followingParticles, place);
            return;
        }
    }
}

inline const CJoystick& CActor::Joystick() const { return m_joystick->m_joystick; }
inline CJoystick& CActor::Joystick() { return m_joystick->m_joystick; }

inline void CActor::SetJoystickNumber(int number) {
    if (!number) {
        ReleaseJoystick();
    } else {
        CJoystick joystick;
        joystick.m_number = number - 1;
        SetJoystick(joystick);
    }
}

inline void CActor::ReleaseJoystick() {
    if (m_joystick) {
        m_joystick->m_isActive = 0;
        CControllerDetails details;
        details.MakeAssignmentDetails(0);
        HandleCause(19, 0, &details);
    }
}

inline void CActor::RestoreJoystick() {
    if (!m_joystick) {
        CJoystick joystick;
        joystick.m_number = 0;
        SetJoystick(joystick);
    } else {
        m_joystick->m_isActive = 1;
        int frame = m_level ? m_level->m_frame : 0;
        m_joystick->m_frame = frame;
        CControllerDetails details;
        details.MakeAssignmentDetails(1);
        HandleCause(19, 0, &details);
    }
}

inline const char* CActor::ChooseActorTypeName(const char* name) {
    if (name && name[0] == '<') {
        LogWarning__5CGameFPCce(_g_Game, "Actor placeholder not recognized: %s", name);
        name = 0;
    }
    return name;
}
inline const char* CActor::ChooseParticleName(const char* name) {
    if (name && name[0] == '<') {
        LogWarning__5CGameFPCce(_g_Game, "Particle placeholder not recognized: %s", name);
        name = 0;
    }
    return name;
}

// ---- Places in the grids of the level, collision and rotation

static inline float TimeLeft(const CActor* actor) { return !actor->m_timers.Get() ? (actor->m_isActive ? 0.0f : -1.0f) : actor->m_timers->m_hide; }

void CActor::SetUpdateGridPlacement() {
    if (m_level && (IsUpdated(this) || TimeLeft(this) > 0.0f) && !m_parent) {
        float distance;
        if (HasPublicSettings(0x80000)) distance = 9.999999e+27f;
        else distance = m_updateDistance;
        AddActor__17CActorUpdateGridsFR6CActorfRPCv(m_level->m_updateGrids, this, distance, m_updatePlace);
    } else if (m_updatePlace) {
        RemoveActor__17CActorUpdateGridsFR6CActorRPCv(m_level->m_updateGrids, this, m_updatePlace);
    }
}

void CActor::SetGridPlacements() {
    PlaceInCollisionGrid(this);
    PlaceInRenderGrid(this);
    SetUpdateGridPlacement();
}

static inline int HasMatrixPartNow(const CActor* actor, int part) { return (actor->m_matrixParts | actor->m_oldParts) & part; }
static inline quaternion RotationOf(const CActor* actor) {
    return actor->m_rotation.m_isQuaternion ? actor->m_rotation.m_quaternion : quaternion(actor->m_rotation.m_angles);
}

quaternion CActor::NetRotation() const {
    quaternion result;
    if (HasMatrixPartNow(this, kRotated)) {
        result = RotationOf(this);
    } else {
        SetIdentity(result);
    }
    if (HasMatrixPartNow(this, kOriented)) {
        quaternion orientation(m_orientation);
        result = orientation * result;
    }
    return result;
}

void CActor::SetCollides(int collides) {
    if (collides != CanCollide(this)) {
        if (collides) {
            AddPublicSetting(kCollides);
            PlaceInCollisionGrid(this);
        } else {
            RemovePublicSetting(kCollides);
        }
    }
}

void CActor::RefreshWorldSphere() {
    if (!m_collision.Get()) {
        m_radius = 0.0f;
    } else {
        m_radius = m_collision->m_radius * m_scale.x;
        RefreshCollisionGrid(this);
    }
}

void CActor::RefreshCollisionGeometry() {
    if (m_collision.IsSet()) {
        m_collision->SetRadius();
        if (HasPrivateFlag(0x100000) && m_typeInfo) {
            const CBounds& bounds = m_typeInfo->m_bounds;
            const vector3& center = bounds.m_center;
            float sizeSquared = (bounds.m_size.x * bounds.m_size.x + bounds.m_size.y * bounds.m_size.y + bounds.m_size.z * bounds.m_size.z) * 0.25f;
            float centerSquared = center.x * center.x + center.y * center.y + center.z * center.z;
            float distance = x_sqrt__Ff(centerSquared);
            float radius = x_sqrt__Ff(sizeSquared) + distance;
            if (radius > m_collision->m_radius) m_collision->m_radius = radius;
        }
        RefreshWorldSphere();
    }
}

void CActor::SetMovementTowards(const vector3& position) {
    if (m_isActive && !IsHeld(this)) {
        if (CanCollide(this)) {
            const vector3& from = m_position;
            vector3& movement = m_movement;
            AddTo(movement, position - from);
        } else {
            MoveTo(this, position);
        }
    }
}

static inline int CanTurn(const CActor* actor) {
    int result = 0;
    if (!IsHeld(actor) && (actor->m_settings & 0x8000)) result = 1;
    return result;
}

void CActor::TurnTo(const radian3& angles) {
    if (m_isActive && CanTurn(this)) {
        if (CanCollide(this)) {
            radian3 change = angles;
            Subtract(change, m_rotation.Angles());
            Turn(0, &change, 0, 1, 0, 0);
        } else {
            ::TurnTo(this, angles);
        }
    }
}

void CActor::TurnTo(const quaternion& rotation) {
    if (m_isActive && CanTurn(this)) {
        if (CanCollide(this)) {
            Turn(&rotation, 0, 0, 1, 0, 0);
        } else {
            m_rotation.Set(rotation);
            m_oldParts |= kRotated;
        }
    }
}

// ---- Parts, type and settings

void CActor::AddTimers() {
    if (!m_timers.Get()) {
        m_timers.Set(new CActorTimers);
        AddUpdate(this, -10, UpdateTimers);
    }
}

void CActor::SetGeometry(CGeometry* geometry) {
    if (m_geometry && m_geometry != geometry) {
        delete m_geometry;
        m_geometry = 0;
    }
    if (geometry && m_geometry != geometry) {
        m_geometry = geometry;
        AddUpdate(this, -6, UpdateGeometry);
    }
}

void CActor::AddActorMode() {
    if (!m_mode.Get()) {
        m_mode.Set(new CActorMode);
        AddUpdate(this, -10, UpdateActorMode);
    }
}

// The actor keeps the names only while they are not the ones of its type.
void CActor::SetActorTypeInfo(const CActorTypeInfo* info) {
    if (m_typeInfo != info) {
        if (m_typeInfo) {
            if (HasPrivateFlag(0x10000)) {
                StringOf(m_className) = StringOf(m_typeInfo->m_className);
                m_privateSettings &= ~0x10000;
            }
            m_typeInfo->RemoveReference();
            m_typeInfo = 0;
        }
        if (info) {
            m_typeInfo = info;
            info->AddReference();
            if (x_stricmp__FPCcT0(StringOf(m_className).c_str(), info->m_className) == 0) {
                m_privateSettings |= 0x10000;
                StringOf(m_className).clear();
                StringOf(m_className).reserve(0);
            }
            if (x_stricmp__FPCcT0(StringOf(m_geometryFileName).c_str(), info->m_geometryName) == 0) {
                m_privateSettings |= 0x20000;
                StringOf(m_geometryFileName).clear();
                StringOf(m_geometryFileName).reserve(0);
            }
        }
    }
}

static inline float MassOf(const CActor* actor) { return actor->m_physics ? actor->m_physics->m_mass : 0.0f; }
static inline const vector3& VelocityOf(const CActor* actor) { return actor->m_physics ? actor->m_physics->m_velocity : CActor::m_ZeroVector; }

void CActor::HandleForceEvent(int event, CActor*, const vector3& force) {
    switch (event) {
    case 0:
        EditVelocity(this) = VelocityOf(this) + force;
        break;
    case 1:
        m_movement += force;
        break;
    case 2:
        if (MassOf(this) > 0.0f) EditVelocity(this) = VelocityOf(this) + force * (1.0f / MassOf(this));
        break;
    }
}

void CActor::AddPublicSetting(PublicSettingType setting) {
    m_settings |= setting;
    if (setting & (kNeverUpdates | 0x80000)) SetUpdateGridPlacement();
    if (setting & kIsRendered) PlaceInRenderGrid(this);
}

void CActor::SetPublicSettings(unsigned int settings) {
    int old = m_settings;
    m_settings = settings;
    if (((old ^ m_settings) & (kNeverUpdates | 0x80000)) != 0) SetUpdateGridPlacement();
    if (((old ^ m_settings) & kIsRendered) != 0) PlaceInRenderGrid(this);
}

void CActor::RemovePublicSetting(PublicSettingType setting) {
    m_settings &= ~setting;
    if (setting & (kNeverUpdates | 0x80000)) SetUpdateGridPlacement();
    if (setting & kIsRendered) PlaceInRenderGrid(this);
}

// Of an inline function in a resource header whose separate copy the original linker removed
extern const char lbl_80267B60[] = "Blocking on an async load for CRC=%x.\n";



inline int CActor::AnimationLoopNumber() const {
    int loops = 0;
    CMesh* mesh = m_geometry ? m_geometry->m_mesh : 0;
    if (mesh) loops = m_animationLoops;
    return loops;
}

static inline const CLinks* TypeLinksOf(const CActor* actor) {
    if (actor->m_typeInfo) return actor->m_typeInfo->m_links;
    return 0;
}

inline int CActor::FindFirstCause(short cause, CLinkCauseIterator& it) const {
    const CLinks* links = m_links.Get();
    const CLinks* typeLinks = TypeLinksOf(this);
    if (!it.Begin(links, cause)) it.Begin(typeLinks, cause);
    return it.IsValid();
}

inline int CActor::FindNextCause(CLinkCauseIterator& it) const {
    if (it.m_current) {
        ++it;
        if (!it.m_current) {
            const CLinks* links = m_links.Get();
            if (it.m_links == links) it.Begin(TypeLinksOf(this), it.m_cause);
        }
    }
    return it.IsValid();
}

inline void CActor::InitializeBoneOverride(int bone, BoneOverride function, void* context, int isActive) const {
    m_geometry->InitializeBoneOverride(bone, function, context, isActive);
}
inline void CActor::DeactivateOverrideBone(int bone) const { m_geometry->DeactivateOverrideBone(bone); }
inline void CActor::ActivateOverrideBone(int bone) const { m_geometry->ActivateOverrideBone(bone); }



static inline int IsRendered(const CActor* actor) {
    int result = 0;
    if (actor->HasSetting(CActor::kIsRendered) && actor->m_isActive) result = 1;
    return result;
}

inline void CActor::RemoveUpdateGridPlacement() {
    if (m_updatePlace) RemoveActor__17CActorUpdateGridsFR6CActorRPCv(m_level->m_updateGrids, this, m_updatePlace);
}

inline void CActor::RemoveRenderGridPlacement() {
    if (m_renderPlace) RemoveActor__17CActorRenderGridsFR6CActorRPCv(m_level->m_renderGrids, this, m_renderPlace);
}

inline void CActor::SetCollisionGridPlacement() {
    if (m_level && m_collision.IsSet())
        AddActor__20CActorCollisionGridsFR6CActorRPCv(m_level->m_collisionGrids, this, m_collisionPlace);
    else if (m_collisionPlace)
        RemoveActor__20CActorCollisionGridsFR6CActorRPCv(m_level->m_collisionGrids, this, m_collisionPlace);
}

inline void CActor::SetRenderOrder(signed char renderOrder) {
    m_renderOrder = renderOrder;
    SetRenderGridPlacement();
}

inline void CActor::SetRenderGridPlacement() {
    if (m_level && IsRendered(this) && !m_parent && !m_administrativeParent)
        AddActor__17CActorRenderGridsFR6CActorRPCv(m_level->m_renderGrids, this, m_renderPlace);
    else if (m_renderPlace)
        RemoveActor__17CActorRenderGridsFR6CActorRPCv(m_level->m_renderGrids, this, m_renderPlace);
}

inline void CActor::RemoveGridPlacements() {
    if (m_collisionPlace)
        RemoveActor__20CActorCollisionGridsFR6CActorRPCv(m_level->m_collisionGrids, this, m_collisionPlace);
    if (m_renderPlace) RemoveActor__17CActorRenderGridsFR6CActorRPCv(m_level->m_renderGrids, this, m_renderPlace);
    if (m_updatePlace) RemoveActor__17CActorUpdateGridsFR6CActorRPCv(m_level->m_updateGrids, this, m_updatePlace);
}

inline void CActor::SetAnimationMultiplier(float multiplier, int) {
    if (m_geometry) m_geometry->SetAnimationMultiplier(multiplier);
}

inline float CActor::AnimationMultiplier() const {
    if (m_geometry) return m_geometry->AnimationMultiplier();
    return lbl_80267CAC;
}

inline int CActor::MaterialIndex(const char* name) const {
    CMesh* mesh = m_geometry ? m_geometry->m_mesh : 0;
    if (!mesh) return -1;
    return mesh->GetLocalMaterialIndexByName(name);
}

inline void CActor::SetMaterialVisibility(int material, float visibility) {
    if (material < 0) return;
    int isNew = 1;
    if (m_drawInfo.IsSet() && m_drawInfo->m_materialChanges) {
        MaterialChange* change = Find__16CMaterialChangesFi(m_drawInfo->m_materialChanges, material);
        if (change) {
            change->m_value = visibility;
            isNew = 0;
        }
    }
    if (isNew) {
        if (!m_drawInfo.Get()) AddDrawInfo();
        MaterialChange change;
        change.m_material = material;
        change.m_value = visibility;
        Add__14CActorDrawInfoFRC15CMaterialChange(m_drawInfo.Get(), change);
    }
}

inline void CActor::SetMaterialPlayAndHoldAtFrame(int material, int frame) {
    if (MeshOf(this)) MeshOf(this)->SetMaterialPlayAndHoldAtFrame(material, frame);
}

inline float CActor::Strength() const { return lbl_80267CB8; }
inline void CActor::SetStrength(float) {}

// INFERRED: that this is a function of its own. With the static object in Color, the compiler writes Color before the others.
static inline const fcolor3& Black() {
    static fcolor3 black(0);
    return black;
}
inline fcolor3 CActor::Color() const {
    return Black();
}
inline void CActor::SetColor(const fcolor3&) {}

inline const CBounds* CActor::Bounds() const {
    const CBounds* result = 0;
    if (m_typeInfo) result = &m_typeInfo->m_bounds;
    return result;
}

inline void CActor::AddTumblingPhysics() {
    int isMissing = m_specialties.IsNull();
    CTumblingPhysics* tumbling = isMissing ? 0 : m_specialties->m_tumblingPhysics.Get();
    if (!tumbling) {
        if (m_specialties.IsNull()) AddSpecialties();
        m_specialties->m_tumblingPhysics.Set(new CTumblingPhysics);
    }
}

inline void CActor::AddPhysics() {
    if (!m_physics) m_physics = new CBasicPhysics;
}
inline void CActor::AddAssociates() {
    if (!m_associates.Get()) m_associates.Set(new CActorAssociates);
}
extern "C" inline void AddSpecialties__6CActorFv(CActor* self) {
    if (!self->m_specialties.Get()) self->m_specialties.Set(new CActorSpecialties);
}
inline void CActor::AddFloatingPhysics() {
    if (!m_floatingPhysics.Get()) m_floatingPhysics.Set(new CFloatingPhysics);
}
inline void CActor::AddDrawInfo() {
    if (!m_drawInfo.Get()) m_drawInfo.Set(new CActorDrawInfo);
}
inline void CActor::AddHealthInfo() {
    if (!m_health.Get()) m_health.Set(new CActorHealth);
}
inline float CActor::Alpha() const { 
    if (m_drawInfo.Get()) return m_drawInfo->m_alpha;
    return lbl_80267CBC;
 }

inline void CActor::SetAlpha(float alpha) {
    if (!m_drawInfo.Get()) {
        if (alpha != lbl_80267CC0) {
            m_drawInfo.Set(new CActorDrawInfo);
            m_drawInfo->m_alpha = alpha;
        }
    } else {
        m_drawInfo->m_alpha = alpha;
    }
}

inline void CActor::SetGravityEffect(float gravity) {
    if (!m_physics) {
        if (gravity != lbl_80267CC4) {
            m_physics = new CBasicPhysics;
            m_physics->m_gravity = gravity;
        }
    } else {
        m_physics->m_gravity = gravity;
    }
}

inline int CActor::IsDamagedByKind(int kind) const {
    int isDamaged = 0;
    if (m_health.IsSet()) {
        int kinds = m_health->m_damageKinds;
        int first = 1;
        if (!kinds || (kinds & (first << kind))) isDamaged = 1;
    }
    return isDamaged;
}

inline void CActor::SetTrackingId(const void* id) {
    if (m_specialties.IsSet()) {
        m_specialties->m_trackingId = id;
    } else if (id) {
        if (m_specialties.IsNull()) AddSpecialties();
        m_specialties->m_trackingId = id;
    }
}

inline void CActor::SetNormalDrawDistance(float distance) {
    m_normalDrawDistance = distance;
    if (m_level && IsRendered(this) && !m_parent && !m_administrativeParent)
        AddActor__17CActorRenderGridsFR6CActorRPCv(m_level->m_renderGrids, this, m_renderPlace);
    else if (m_renderPlace)
        RemoveActor__17CActorRenderGridsFR6CActorRPCv(m_level->m_renderGrids, this, m_renderPlace);
}
inline void CActor::SetMaxDrawDistance(float distance) {
    m_maximumDrawDistance = distance;
    if (m_level && IsRendered(this) && !m_parent && !m_administrativeParent)
        AddActor__17CActorRenderGridsFR6CActorRPCv(m_level->m_renderGrids, this, m_renderPlace);
    else if (m_renderPlace)
        RemoveActor__17CActorRenderGridsFR6CActorRPCv(m_level->m_renderGrids, this, m_renderPlace);
}
// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
inline void CActor::SetUpdateDistance(float distance) {
    m_updateDistance = distance;
    SetUpdateGridPlacement();
}

// A short name is in the actor only when it is not the name of its type.
inline const char* CActor::ClassName() const {
    if (HasPrivateFlag(0x10000)) return m_typeInfo ? m_typeInfo->m_className : lbl_80267608;
    return m_className;
}
inline const char* CActor::GeometryFileName() const {
    if (HasPrivateFlag(0x20000)) return m_typeInfo ? m_typeInfo->m_geometryName : lbl_80267608;
    return m_geometryFileName;
}

inline int CActor::GetInformationAboutSoundToBePlayed(unsigned int& kind, vector3& offset, const CSoundInfo&) const {
    int isFound = 0;
    CGroundInfo* ground = m_specialties.Get() ? m_specialties->m_groundInfo : 0;
    if (ground && ground->m_isValid) {
        offset = ground->TouchPoint() - PositionOf(this);
        kind = ground->m_soundKind;
        isFound = 1;
    }
    return isFound;
}

inline void CActor::UpdateDuringPerformance(float time) { CActor::Update(time); }

inline void CActor::SetNeverUpdates(int never) {
    if (never) m_settings |= kNeverUpdates;
    else m_settings &= ~kNeverUpdates;
    SetUpdateGridPlacement();
}

// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
inline void CActor::DeleteSounds() { m_sounds.Set(0); }

// ---- The static objects. The compiler makes the initializer of the file from them.

const vector3 CActor::m_XAxis(s_one, s_zero, s_zero);
const vector3 CActor::m_YAxis(s_zero, s_one, s_zero);
const vector3 CActor::m_ZAxis(s_zero, s_zero, s_one);
const vector3 CActor::m_Forward(s_zero, s_zero, s_minusOne);
const vector3 CActor::m_Backward(s_zero, s_zero, s_one);
const vector3 CActor::m_Rightward(s_one, s_zero, s_zero);
const vector3 CActor::m_Leftward(s_minusOne, s_zero, s_zero);
const vector3 CActor::m_Upward(s_zero, s_one, s_zero);
const vector3 CActor::m_Downward(s_zero, s_minusOne, s_zero);
const vector3 CActor::m_ZeroVector(s_zero, s_zero, s_zero);
CActor::CTotalCount CActor::m_TotalCount;

const vector3 s_noTurn(s_zero, s_zero, s_zero);
UpdateState s_update;
Cosine s_floorSlope(s_floorAngle);
Cosine s_steepSlope(s_steepAngle);

// The constants of the static objects. The definitions have names of their own (the symbols are the same), because the compiler
// would put the value of a constant that it can see into a second place, after the table below.
extern "C" {
extern const float s_oneValue __asm__("lbl_80267B88") = 1.0f;
extern const float s_zeroValue __asm__("lbl_80267B8C") = 0.0f;
extern const float s_minusOneValue __asm__("lbl_80267B90") = -1.0f;
extern const float s_floorAngleValue __asm__("lbl_80267B94") = 1.0471976f;
extern const float s_steepAngleValue __asm__("lbl_80267B98") = 2.6179938f;
// Read by the copy of the constructor of quaternion that the linker kept (engine_quaternion_spline_trees.cpp)
extern const float lbl_80267B9C = 0.5f;
extern const float lbl_80267BA0 = 0.0f;
}
// The original linker removed functions that nothing calls, but it kept their constants. They stand between the constants of the
// static objects and those of the small functions, which read a few values here.
const float s_constants[] = {
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
    -1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1e30f, 0.0f, 0.0f,
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
    0.0f, 0.0f, 1.0f, 0.0f, 1.0f, 0.0f, 9.999999e27f, 0.0f, 1.0f, 0.01f,
    0.01f, 0.01f, 0.0f, -1.0f, 1e30f, 0.0f, 1e30f,
};
