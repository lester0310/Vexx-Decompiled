#ifndef GAME_ACTOR_PRIVATE_HPP
#define GAME_ACTOR_PRIVATE_HPP
// What Actor.cpp needs besides the shared classes: classes of which it uses only a part, functions of other files, and small functions of CActor in
// the spelling of this file. The class names are from the PS2 build. INFERRED: the names of the small functions.
#include "game/x_std_string.hpp"
#include "game/paired_matrix.hpp"
#include "game/actor.hpp"
#include "game/path_followers.hpp"
#include "game/collision_subspace.hpp"
#include "game/collision_part_kinds.hpp"
#include "game/game_settings.hpp"
#include "game/property_parser.hpp"
#include "game/history_item.hpp"
#include "game/safe_ptr.hpp"
#include "game/actor_accessors.hpp"
#include "game/actor_movement_math.hpp"
#include "game/actor_property_parts.hpp"

extern "C" {
float x_atan2__Fff(float, float);
float x_acos__Ff(float);
}

template <class T> inline T Max(T a, T b) { return a >= b ? a : b; }
struct vector2 {
    float x, y;
    vector2() {}
    vector2(float x_, float y_) : x(x_), y(y_) {}
};

class CRegion : public CActor {
public:
    int ContainsPoint(const vector3& point) const;
    void ApplyTo(CActor& actor, float time, vector3& gravity, float scale);
};
static inline CActorBuffer& ActorsOf(CCollisionSubspace& space) { return space.m_actors; }

struct CMaterialChange {
    int index;
    float value;
};
struct CMaterialChanges {
    int allocator;
    CMaterialChange* first;
    CMaterialChange* last;
    bool empty() const { return last <= first; }
};
struct RegionListIterator {
    void** node;
    bool operator!=(const RegionListIterator& other) const { return node != other.node; }
    void operator++() { node = static_cast<void**>(*node); }
};
extern "C" {
RegionListIterator begin__Q25x_stdt4list2Zt8safe_ptr1Z6CActorZQ25x_stdt9allocator1Zt8safe_ptr1Z6CActor(ActorRefList*, ...);
RegionListIterator SetThickness__4CFogPc(ActorRefList*, ...);  // end; retail has one copy of equal functions
RegionListIterator begin__CQ25x_stdt4list2Zt8safe_ptr1Z6CActorZQ25x_stdt9allocator1Zt8safe_ptr1Z6CActor(const ActorRefList*, ...);
RegionListIterator end__CQ25x_stdt4list2Zt8safe_ptr1Z6CActorZQ25x_stdt9allocator1Zt8safe_ptr1Z6CActor(const ActorRefList*, ...);
CActor* Actor__20CActorList_7CRegion_FRCQ35x_std66list_17safe_ptr_6CActor__Q25x_std30allocator_17safe_ptr_6CActor___8iterator(const RegionListIterator&);
CActor* sym_regionActor(const RegionListIterator&);
void ENG_SetGlobalAlpha__Ff(float);
}
static inline RegionListIterator FirstRegion(ActorRefList& regions) { return begin__Q25x_stdt4list2Zt8safe_ptr1Z6CActorZQ25x_stdt9allocator1Zt8safe_ptr1Z6CActor(&regions); }
static inline RegionListIterator EndOfRegions(ActorRefList& regions) { return SetThickness__4CFogPc(&regions); }
static inline RegionListIterator FirstRegion(const ActorRefList& regions) { return begin__CQ25x_stdt4list2Zt8safe_ptr1Z6CActorZQ25x_stdt9allocator1Zt8safe_ptr1Z6CActor(&regions); }
static inline RegionListIterator EndOfRegions(const ActorRefList& regions) { return end__CQ25x_stdt4list2Zt8safe_ptr1Z6CActorZQ25x_stdt9allocator1Zt8safe_ptr1Z6CActor(&regions); }

class CControllers {
public:
    int IsActive(int player) const { return m_active & (1 << player); }

    char unknown0[8];
    int m_active;          // 8: a bit for each player
    int m_stoppedPlayers;  // 12: the same
    float m_seconds;       // 16
    int unknown20;
    float m_scale;         // 24
};
struct CGameData {
    char unknown0[132];
    float m_timeStep;           // 132
    char unknown136[20];
    CGameSettings* m_settings;  // 156
    char unknown160[24];
    int m_renderFlags;          // 184
    float m_alpha;              // 188
    char unknown192[20];
    CControllers* m_controllers; // 212
    char unknown216[44];
};
class CGame : public CGameData {
public:
#define SLOT(n) virtual void Slot##n();
    SLOT(1) SLOT(2) SLOT(3) SLOT(4) SLOT(5) SLOT(6) SLOT(7) SLOT(8) SLOT(9) SLOT(10) SLOT(11) SLOT(12) SLOT(13)
    virtual int ShadowMaterial(int) const;       // 14
    virtual CGeometry* ShadowMesh(int) const;    // 15
    void SetAlpha(float value) {
        m_alpha = value;
        ENG_SetGlobalAlpha__Ff(m_alpha);
    }
    void LogWarning(const char* format, ...);
    void SetGlobalRenderFlags(unsigned int flags);
};
struct CMaterialManagerData { char unknown0[12620]; };
class CMaterialManager : public CMaterialManagerData {
public:
    SLOT(1) SLOT(2) SLOT(3) SLOT(4) SLOT(5) SLOT(6) SLOT(7) SLOT(8) SLOT(9)
    virtual void ActivateMaterial(int material, int stage, float time, const CAnimTimer* timer);  // 10
#undef SLOT
};
extern CGame* _g_Game;
extern CMaterialManager* _g_pMaterialManager;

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
    CLinkCauseIterator() : m_links(0), m_current(0) {}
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

float x_MinAngleDiff__Fff(float, float);
int ActorCanSkipTurningCollisions__FRC6CActor(const CActor&);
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
    void Start(CActor& actor) {
        m_gravityStep.SetAll(0.0f);
        m_start = actor.m_position;
        m_isPushed = HasPrivate(actor, 0x4000);
    }

    vector3 m_start;        // 0: the position before the update
    vector3 m_gravityStep;  // 12: the last change of the position by gravity
    int m_isPushed;         // 24
    vector3 m_push;         // 28: the direction
    float m_pushLength;     // 40
};
extern const radian3 s_noTurn __asm__("ZeroRotations");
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

extern "C" {
void Zero__6sphereFv(vector3* center);  // a sphere: the position and the radius of an actor
CMachineConnection** sym_pop_back_connection(MachineConnections* connections);
}

// The parts of the classes that this file uses
class CPaths {
public:
    CPath* PathWithId(int id) const;
};
class CPendingLinkEvents : public VectorOf<void*> {
public:
    ~CPendingLinkEvents();
    void Update(float time, CLevel& level, CActor* actor);
};
class CRechargingLinkCauses : public VectorOf<int> {
public:
    ~CRechargingLinkCauses();
    void Update(float time);
};
// What a geometry file has. Geometry.cpp has all of it.
class CGeometryResources {
public:
    CMeshResource* m_mesh;
    CCollisionOctree* m_collision;  // 4
};
class CGeometryResourceManager {
public:
    char unknown0[72];
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual CGeometryResources* Resource(int number);  // 4
};
// Parts of the actor
static inline unsigned int CountOf(const CActorSiblings& children) { return children.m_count; }
static inline CActor* FirstOf(const CActorSiblings& children) { return children.m_count ? children.m_first : 0; }
static inline CActor* NextSibling(const CActor& actor) { return static_cast<const CActorSiblingLinks&>(actor).m_next; }
static inline CActorTimers& EditTimers(CActor& actor) {
    if (actor.m_timers.IsNull()) actor.AddTimers();
    return *actor.m_timers;
}
// CActor::SetActive, where it is expanded
static inline void MakeActive(CActor& actor, int active) {
    int old = actor.m_isActive;
    actor.m_isActive = active;
    if (active != old) {
        if (active)
            actor.SuppressParticles(0);
        else
            actor.SuppressParticles(1);
    }
    if (actor.m_timers.IsSet()) EditTimers(actor).m_hide = !active ? -1.0f : 0.0f;
    actor.SetUpdateGridPlacement();
    actor.SetRenderGridPlacement();
}
static inline const CActorModeInfo* ModeInfoOf(const CActor& actor) { return actor.m_mode.Get() ? actor.m_mode->m_info : 0; }
static inline void RunAnimationLinks(CActor& actor, float from, float to) {
    CMesh* mesh = MeshOf(actor);
    actor.m_timeEvents->UpdateAnimationEvents(actor, mesh->GetCurrentAnimation(), from, to);
}
static inline int Falls(const CActor& actor) { return (actor.m_settings & 4) && (!MeshOf(actor) || !ModeHasFlag(actor, 2)); }
static inline int HasLoadedGeometry(const CActor& actor) { return actor.m_geometry ? actor.m_geometry->m_isLoaded : actor.GeometryFileName()[0] == 0; }
static inline int PathIdentifier(const CActor& actor) { return actor.m_specialties.IsNull() ? 0 : actor.m_specialties->m_pathId; }
static inline CGeometryResources* ResourcesOf(const CGeometry& geometry) { return geometry.m_file.m_manager->Resource(geometry.m_file.m_number); }
static inline void RemoveFollower(CActorSpecialties& parts) {
    delete parts.m_pathFollower;
    parts.m_pathFollower = 0;
}
static inline CCollisionGeometry* CollisionOf(const CActor& actor) { return actor.m_collision.Get(); }
static inline vector3& EditForce(CAngularPhysics& physics) { return physics.m_force; }
static inline int IsKind(const CActorMotion& motion, int kind) { return (motion.m_kind & kind) ? 1 : 0; }
static inline void Accelerate(CBasicPhysics& physics, float time) {
    physics.m_velocity.x += physics.m_force.x * time * physics.m_inverseMass;
    physics.m_velocity.y += physics.m_force.y * time * physics.m_inverseMass;
    physics.m_velocity.z += physics.m_force.z * time * physics.m_inverseMass;
    physics.m_lastForce = physics.m_force;
    physics.m_force.SetAll(0.0f);
}
static inline int IsReady(const CBounceBehaviour& bouncer) { return bouncer.m_timeLeft <= 0.0f; }
static inline int Targets(const CBounceBehaviour& bouncer, int kinds) { return (kinds & bouncer.m_targetKinds) ? 1 : 0; }
static inline int Sags(const CPlatformBehaviour& platform) { return platform.m_sag.m_type ? 1 : 0; }
static inline int TipsAroundX(const CPlatformBehaviour& platform) { return platform.m_tipX.m_type ? 1 : 0; }
static inline int TipsAroundZ(const CPlatformBehaviour& platform) { return platform.m_tipZ.m_type ? 1 : 0; }
static inline int Tips(const CPlatformBehaviour& platform) { return TipsAroundX(platform) || TipsAroundZ(platform); }
static inline float TipX(const CPlatformBehaviour& platform) { return platform.m_tipX.m_position; }
static inline float TipZ(const CPlatformBehaviour& platform) { return platform.m_tipZ.m_position; }

// The movement of a collision goes on while it is blocked
static inline void SetBlocked(CCollisionResponse& response, int isBlocked) { response.m_isBlocked = isBlocked; }
static inline int HasVelocity(const CCollisionResponse& response) { return response.m_hasVelocity; }
static inline const vector3& VelocityOf(const CCollisionResponse& response) { return response.m_velocity; }
static inline void UseTry(CCollisionResponse& response) {
    if (response.m_isBlocked) {
        response.m_hasVelocity = 0;
        response.m_isBlocked = --response.m_mode > 0;
    }
}
static inline float StrideOf(const CGroundStepper& stepper) {
    const float usual = 0.5f;
    // INFERRED: a value that nothing reads. The registers of retail show one more test of the height here that left no instructions. The name and
    // the statement are guesses; a port can drop it.
    float stride = stepper.m_height;
    if (stride == 0.0f) stride = usual;
    if (stepper.m_height == 0.0f) return usual;
    return stepper.m_height;
}

// Parts of the actor. INFERRED: the names.
static inline bool IsEmpty(const CActorSiblings& children) { return children.m_count == 0; }
static inline CMesh* DirectMesh(const CActor& actor) { return actor.m_geometry ? actor.m_geometry->m_mesh : 0; }

static inline CMachineConnection** First(const MachineConnections& parts) { return parts.m_first; }
static inline CMachineConnection** Last(const MachineConnections& parts) { return parts.m_last; }
template <class T> static inline bool Has(const OwnedPtr<T>& part) { return part.Get() != 0; }
static inline bool IsShown(const CActor& actor) { return HasPublic(actor, 64) && actor.m_isActive; }
static inline void SetRotation(CActor& actor, const quaternion& q) {
    actor.m_rotation.Set(q);
    actor.m_oldParts |= CActor::kRotated;
}
static inline CSchizoRotation& EditRotation(CActor& actor) {
    actor.m_oldParts |= CActor::kRotated;
    return actor.m_rotation;
}
static inline void SetRotation(CActor& actor, const radian3& a) {
    actor.m_rotation.EditAngles() = a;
    actor.m_oldParts |= CActor::kRotated;
}
static inline void AddRotation(CActor& actor, const radian3& a) {
    if (actor.m_rotation.m_isQuaternion) {
        Assign(EditRotation(actor), quaternion(a) * EditQuaternion(EditRotation(actor)));
    } else {
        radian3& angles = EditRotation(actor).m_angles;
        angles.x += a.x;
        angles.y += a.y;
        angles.z += a.z;
    }
}
static inline const vector3& ScaleOf(const CActor& actor) { return actor.m_scale; }
static inline void ScaleTo(CActor& actor, float x, float y, float z) {
    actor.m_scale.x = x_std::max(x, 0.01f);
    actor.m_scale.y = x_std::max(y, 0.01f);
    actor.m_scale.z = x_std::max(z, 0.01f);
    actor.m_oldParts |= CActor::kScaled;
    actor.RefreshWorldSphere();
}
static inline CActorSpecialties* EditSpecialties(CActor& actor) {
    if (actor.m_specialties.IsNull()) actor.AddSpecialties();
    return actor.m_specialties;
}
static inline vector3* EditSpinPeriods(CActorSpecialties& parts) {
    if (!parts.m_spinPeriods) parts.AddSpinPeriods();
    return parts.m_spinPeriods;
}
static inline CGroundStepper* FindStepper(const CActor& actor) {
    if (!actor.m_specialties.IsNull()) return actor.m_specialties->Stepper();
    return 0;
}
static inline CPathFollower* FindPathFollower(const CActor& actor) {
    if (!actor.m_specialties.IsNull()) return actor.m_specialties->m_pathFollower;
    return 0;
}
static inline CGroundStepper* DirectStepper(const CActor& actor) { return actor.m_specialties.Get() ? actor.m_specialties->m_stepper : 0; }
static inline CGroundInfo* FindGround(const CActor& actor) {
    if (!actor.m_specialties.IsNull()) return actor.m_specialties->GroundInfo();
    return 0;
}
static inline CActorShadow* ShadowOf(const CActorSpecialties& parts) { return parts.m_shadow; }
static inline CActorKeySequence* KeysOf(const CActorSpecialties& parts) { return parts.m_keySequence; }
static inline CInterest* InterestOf(const CActorSpecialties& parts) { return parts.m_interest; }
static inline CActorShadow* NestedShadow(const CActor& actor) { return !actor.m_specialties.IsNull() ? ShadowOf(*actor.m_specialties) : 0; }
static inline CPlatformBehaviour* NestedPlatform(const CActor& actor) { return !actor.m_specialties.IsNull() ? actor.m_specialties->Platform() : 0; }
static inline CDamageBehaviour* FindDamager(const CActor& actor) { return !actor.m_specialties.IsNull() ? actor.m_specialties->Damager() : 0; }
static inline CActorKeySequence* CheckedKeySequence(const CActor& actor) { return actor.m_specialties.IsNull() ? 0 : actor.m_specialties->m_keySequence; }
static inline CActorKeySequence* NestedKeySequence(const CActor& actor) { return !actor.m_specialties.IsNull() ? KeysOf(*actor.m_specialties) : 0; }
static inline CInterest* CheckedInterest(const CActor& actor) { return actor.m_specialties.IsNull() ? 0 : actor.m_specialties->m_interest; }
static inline CInterest* NestedInterest(const CActor& actor) { return !actor.m_specialties.IsNull() ? InterestOf(*actor.m_specialties) : 0; }
static inline CActorShadow* ShadowOf(const CActor& actor) {
    CActorShadow* shadow = 0;
    if (actor.m_specialties.Get()) shadow = actor.m_specialties->m_shadow;
    return shadow;
}
static inline const ActorRefList* RegionsOf(const CActor& actor) { return actor.m_associates.Get() ? &actor.m_associates->m_regions : 0; }
// The step data, if the actor can climb steps now.
static inline CGroundStepper* ActiveStepper(const CActor& actor) {
    if (DirectStepper(actor) && (!MeshOf(actor) || !ModeHasFlag(actor, 2)) && CheckedStepper(actor)->m_isUsed
        && (!(CheckedGroundInfo(actor) && HasPrivate(actor, 8)) || (CheckedGroundInfo(actor)->unknown68 <= 1 && !(Velocity(actor).y >= 2.0f))))
        return DirectStepper(actor);
    return 0;
}
template <class T> static inline void Replace(T*& place, T* part) {
    delete place;
    place = part;
}

#endif
