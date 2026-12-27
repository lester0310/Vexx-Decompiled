#ifndef GAME_ACTOR_HPP
#define GAME_ACTOR_HPP

// CActor: everything in a level that has a place - creatures, items, platforms, regions, the player.
//
// Evidence. Method names, parameters and the class names of the parts: the symbols of the PS2 build. Order of the virtual
// functions: the method table of the retail game. Offsets: the functions of the class, and 238 earlier versions of this class in
// the sources, compared through the debug output of the compiler. Return types and member names: what the functions do with them; "property"
// marks a name from the property table of ParseProperty. A member unknownN (N is its byte offset) and a function fn_XXXXXXXX
// have no evidence for a name yet.
//
// The compiler spells these names in its own way; tools/sym_fixups.json pairs them with the retail symbols
// (tools/names/pair_methods.py writes the pairs). An __asm__ name does not work here: the assembler stops without a message
// when a method with such a name is defined.
#include "game/actor_components.hpp"
#include "game/owned_string.hpp"

class CAnimationLinksList;
class CBehaviour;
class CCollisionSubspace;
class CDamageInfo;
class CInventory;
class CLevel;
class CLinkCauseIterator;
class CMorphExpressionData;
class CNavLink;
class CParticle;
class CPath;
class CPortal;
class CRegion;
class CSoundInfo;
class CTextFileParser;
struct fcolor3;

// The lists that hold an actor
struct CActorLinkPair {
    CActor* m_next;
    CActor* m_previous;
};
struct CActorsInSameOctreeNodeLinks : CActorLinkPair {};
struct CActorsInSameZoneLinks : CActorLinkPair {};
struct CActorsInSameRenderGridLinks : CActorLinkPair {};
struct CActorSiblingLinks : CActorLinkPair {};

// The head of the list of the ActorRefs to an actor
struct ActorRefTarget {
    ActorRefTarget() : m_firstRef(this), m_lastRef(this) {}
    ~ActorRefTarget();

    void* m_firstRef;
    void* m_lastRef;
};

// Actor.cpp writes the method table. The second line keeps it from writing copies of the small functions in the class too.
#pragma interface "actor_class"
class CActor : public ActorRefTarget,                // 0
               public CActorsInSameOctreeNodeLinks,  // 8
               public CActorsInSameZoneLinks,        // 16
               public CActorsInSameRenderGridLinks,  // 24
               public CActorSiblingLinks {           // 32
#pragma interface
public:
    typedef void (*UpdateFunction)(CActor& actor, float time);
    typedef int (*ModeTask)(CActor& actor);
    struct UpdateEntry {
        int m_priority;
        UpdateFunction m_function;
    };
    // An x_std::vector and an x_std::list. The library has their functions. INFERRED: the names.
    struct UpdateFunctions : VectorOf<UpdateEntry> {
        struct Allocator {
            Allocator() {}
        };
        UpdateFunctions(const Allocator& allocator = Allocator());
        ~UpdateFunctions();
    };
    struct FollowingParticles {
        struct Allocator {
            Allocator() {}
        };
        FollowingParticles(const Allocator& allocator = Allocator());
        ~FollowingParticles();

        int m_words[5];
    };
    struct dynamic_cast_info_type {
        const dynamic_cast_info_type* m_parent;
    };
    enum ParticleRelationshipType { kDefaultRelationship };

    // The kinds that a function of the class names. The others are plain numbers in the code.
    enum Kind {
        kCanPickUp = 8,        // CanPickUp
        kCanBePickedUp = 512   // CanBePickedUp
    };
    // The settings that a function of the class names. The others are plain numbers in the code.
    enum PublicSettingType {
        kCarriesPassengers = 1024, // HandleCarrierChange
        kIsRendered = 64,          // SetRendered
        kCollides = 128,           // SetCollides
        kNeverUpdates = 16384      // SetNeverUpdates
    };
    // INFERRED: the name. When the actor is hidden, its particles stay (SetRendered, HandleChangeInRenderStatus).
    enum PrivateSetting { kParticlesAreIndependent = 4096 };
    // INFERRED: the names, from the functions that set them
    enum MatrixPart { kScaled = 1, kRotated = 2, kOriented = 4, kMoved = 8, kEveryPart = 15 };

    // The virtual functions, in the order of the method table. The number is the slot.
    virtual const dynamic_cast_info_type* dynamic_cast_info() const;                                   // 1
    virtual void Update(float time);                                                             // 2
    virtual void UpdateMode(float time);                                                         // 3
    virtual void HandleRootTranslate(const vector3& translation);                                // 4
    virtual void Render();                                                                       // 5
    virtual const matrix4& RenderMatrix(matrix4& matrix) const;                                  // 6
    virtual void MoveAlongPath(float time);                                                      // 7
    virtual int ArrivalNode() const;                                                             // 8
    virtual int DepartureNode() const;                                                           // 9
    virtual int RecentArrivalNode() const;                                                       // 10
    virtual int RecentDepartureNode() const;                                                     // 11
    virtual void HandleEndOfAnimation();                                                         // 12
    virtual void HandleCause(short cause, CActor* other, const void* data);                      // 13
    virtual void HandleTriggeredLinkEvent(unsigned char event, CActor* other);                   // 14
    virtual void HandleFingeredActor(CActor* other);                                             // 15
    virtual void HandleChangeInUpdateStatus(int isUpdated);                                      // 16
    virtual void HandleChangeInRenderStatus(int isRendered);                                     // 17
    virtual const char* ChooseActorTypeName(const char* name);                                   // 18
    virtual const char* ChooseParticleName(const char* name);                                    // 19
    virtual void HandleCarrierChange(CActor* from, CActor* to);                                  // 20
    virtual int ShouldBeCarriedBy(const CActor& other, const CCollision& collision) const;       // 21
    virtual CActor* CheckForSpecialCarrier() const;                                              // 22
    virtual void HandlePassengerEmbarks(CActor* passenger);                                      // 23
    virtual void HandlePassengerDisembarks(CActor* passenger);                                   // 24
    virtual void SetPath(const CPath* path);                                                     // 25
    virtual void SetPathFollower(CPathFollower* follower);                                       // 26
    virtual void SetupPath(const CPath* path);                                                   // 27
    virtual int CanFacilitateNavigationLink(const CActor& other, const CNavLink& link, int step) const;  // 28
    virtual int CanCrossNavigationLink(const CNavLink& link, int step) const;                    // 29
    virtual int ShouldCollideWith(const CActor& other) const;                                    // 30
    virtual void HandleBeingCrushed(CActor* other);                                              // 31
    virtual void HandleCrushingOther(CActor& other);                                             // 32
    virtual void HandleCollisionToActor(CActor& other, CCollision& collision, CCollisionResponse& response);  // 33
    virtual int HandleCollisionFromActor(CActor& other, const CCollision& collision);            // 34
    virtual int HandleCollisionFromParticle(CParticle& particle, const CCollision& collision);   // 35
    virtual void HandleEntryIntoRegion(CRegion& region);                                         // 36
    virtual void HandleExitFromRegion(CRegion& region);                                          // 37
    virtual void HandleEntryByActor(CActor& other);                                              // 38
    virtual void HandleExitByActor(CActor& other);                                               // 39
    virtual int HandleFailedStep(int tries, const CCollision& collision, vector3& movement);     // 40
    virtual void HandleNudge(unsigned int nudge, float time);                                    // 41
    virtual void HandleSpawnedParticle(CParticle& particle, const char* name);                                                                  // 42
    virtual void HandleHey(CActor& caller, CActor* other, const char* message, float range);     // 43
    virtual float BounceBack(CActor& other, const CCollision& collision);                        // 44
    virtual void LoadGeometry(const char* fileName, int waits);                                  // 45
    virtual int ParseProperty(CTextFileParser& parser);                                          // 46
    virtual void HandleBeingAddedToLevel();                                                      // 47
    virtual void HandleBeingRemovedFromLevel();                                                  // 48
    virtual void Setup();                                                                        // 49
    virtual void Begin();                                                                        // 50
    virtual void HandleMeshLoaded(CGeometry* geometry);                                          // 51
    virtual void HandleAnimationsLoaded(CGeometry* geometry);                                    // 52
    virtual void HandleAllResourcesLoaded(CGeometry* geometry);                                  // 53
    virtual int HandleMessage(CActor* from, int message, const void* first, const void* second); // 54
    virtual void End();                                                                          // 55
    virtual void HandleTimer();                                                                  // 56
    virtual void HandleTimerN(int number);                                                       // 57
    virtual void GainHealth(float amount, int isLimited, const CCollision* collision);           // 58
    virtual void HandleDamage(CDamageInfo& damage, int option);                                  // 59
    virtual void HandleDeath();                                                                  // 60
    virtual float Strength() const;                                                              // 61
    virtual void SetStrength(float strength);                                                    // 62
    virtual fcolor3 Color() const;                                                               // 63
    virtual void SetColor(const fcolor3& color);                                                 // 64
    virtual void TurnOn();                                                                       // 65
    virtual void Reset();                                                                        // 66
    virtual void TurnOff();                                                                      // 67
    virtual int CanBePickedUp(const CActor& other) const;                                        // 68
    virtual int CanPickUp(const CActor& other) const;                                            // 69
    virtual void PickUp(CActor& other);                                                          // 70
    virtual void HandlePickUp(CActor& other);                                                    // 71
    virtual void HandleBeingPickedUp(CActor& other);                                             // 72
    virtual void HandleNotBeingPickedUp(CActor& other);                                          // 73
    virtual const CActorModeInfo* ModeTable() const;                                             // 74
    virtual const CActorModeInfoList* ModeHierarchy() const;                                     // 75
    virtual int SetMode(int id);                                                                 // 76
    virtual int SetMode(const char* name);                                                       // 77
    virtual int SetMode(int id, int option);                                                     // 78
    virtual int SetMode(const char* name, int option);                                           // 79
    virtual void HandleModeChange(const char* previousName);                                     // 80
    virtual void GetAnimationTransitionInfo(int from, int to, CMesh::eBlendType& blend, float& duration, int& first, int& second) const;  // 81
    virtual int ShouldPlaySound(int sound) const;                                                             // 82
    virtual void HandlePlayedSound(const CSoundInfo& sound, int, int count, int isEnabled);      // 83
    virtual int GetInformationAboutSoundToBePlayed(unsigned int& kind, vector3& offset, const CSoundInfo& sound) const;  // 84
    virtual int PlayAnyModeAnimation();                                                          // 85
    virtual void ParticleFollowingRemove(CEmit* emitter);                                        // 86
    virtual void HandleSpawnedActor(CActor& spawner);                                            // 87
    virtual void HandleBeingSpawned(CActor& spawned);                                            // 88
    virtual void HandleForceEvent(int event, CActor* other, const vector3& force);               // 89
    virtual CActor* RootOwner() const;                                                           // 90
    virtual ~CActor();                                                                           // 91
    virtual vector3 CameraTrackingPosition();                                                     // 92: CameraTrackingPosition__6CActorFv; the PS2 name of the override in CPlayerObject
    virtual void HandlePortalCrossed(CPortal* portal, CActor* other);                            // 93
    virtual void HandleImpendingPortalCrossing(CPortal* portal);                                 // 94
    virtual char* Summarize(char* text, int size) const;                                         // 95
    virtual void UpdateDuringPerformance(float time);                                            // 96
    virtual void RecomputeMatrices(const matrix4* parent) const;                                 // 97

    CActor();
    CActor(const char* name, const char* className, const char* geometryFileName);
    void Initialize();
    void ReduceMemory();  // INFERRED: the name
    void SetupUpdateFunctions();

    // Place, rotation and scale
    vector3 WorldPosition(const vector3& position) const;
    vector3 UnscaledWorldPosition(const vector3& position) const;
    vector3 UnscaledWorldDirection(const vector3& direction) const;
    void GetUnscaledWorldDirection(vector3& direction) const;
    vector3 UnscaledLocalDirection(const vector3& direction) const;
    vector3 WorldDirection(const vector3& direction) const;
    vector3 LocalPosition(const vector3& position) const;
    vector3 LocalDirection(const vector3& direction) const;
    void GetWorldPosition(vector3& position) const;
    void SetObjectToWorld(const matrix4& matrix);
    vector3 UnscaledLocalPosition(const vector3& position) const;
    vector3 XAxisInWorld() const;
    vector3 YAxisInWorld() const;
    vector3 ZAxisInWorld() const;
    const matrix4* Refresh() const;
    void ForceRefresh();
    void SetPosition(float x, float y, float z);
    void SetPosition(const vector3& position);
    vector3 BasePosition() const;
    void SetRotations(float x, float y, float z);
    void SetRotations(const radian3& angles);
    void SetOrientation(const radian3& angles);  // INFERRED: the name
    void SetRotation(const quaternion& rotation);  // INFERRED: the name
    void GetRotations(radian3* angles) const;
    void ResetScale();
    void SetScale(float x, float y, float z);
    void SetScale(const vector3& scale);
    const vector3* GetPosition() const;
    const vector3* CurrentVelocity() const;
    const vector3* GetScale() const;
    vector3 ForwardInWorld() const;
    vector3 BackwardInWorld() const;
    vector3 RightwardInWorld() const;
    vector3 LeftwardInWorld() const;
    vector3 UpwardInWorld() const;
    int IsFacing(const vector3& position) const;
    int IsFacing2D(const vector3& position) const;
    float YawTo(const vector3& position) const;
    float YawTo(float x, float z) const;
    float YawTo(const CActor& other) const;
    float WorldYawTo(const vector3& position) const;
    float WorldYawTo(float x, float z) const;
    float PitchTo(const vector3& position) const;
    float PitchTo(const CActor& other) const;
    float WorldPitchTo(const vector3& position) const;

    // Settings and state
    void SetActive(int isActive);
    int HasPublicSettings(unsigned int settings) const;
    unsigned char GetIsActive() const;
    void AddPublicSetting(PublicSettingType setting);
    void RemovePublicSetting(PublicSettingType setting);
    void SetRendered(int isRendered);
    void SetNeverUpdates(int never);
    void SuppressParticles(int isSuppressed);
    static int dynamic_cast_type_is_in_hierarchy(const dynamic_cast_info_type* type, const dynamic_cast_info_type* current);
    const char* ClassName() const;
    const char* GeometryFileName() const;

    void SetPublicSettings(unsigned int settings);

    // Movement and collision
    int FindPartCollisionToActor(CCollision& collision, int part, int solid, int withoutSolid, const CActor& other, const vector3& movement) const;
    int FindClosestBlockingPartCollisionToActor(CCollision& collision, const CActor& other, const vector3& movement) const;
    int Turn(const quaternion* rotation, const radian3* angles, CCollisionSubspace* subspace, int, CCollision* collision, int*);
    void TurnTo(const radian3& angles);
    void TurnTo(const quaternion& rotation);
    void SetMovementTowards(const vector3& position);
    quaternion NetRotation() const;
    void Fall();
    int Move(const vector3& movement, CCollision& collision, CCollisionResponse& response, CCollisionSubspace* subspace);
    int Move(const vector3& movement, CCollisionSubspace* subspace, int flags);
    void Move(CCollisionSubspace& subspace);
    void MoveWithStepping(CCollisionSubspace& subspace);
    void MoveWithoutStepping(CCollisionSubspace& subspace);
    int Scale(const vector3& scale, int flags, CCollision* result);
    void GetShoved(const vector3& movement, CActor* source, const vector3* normal);
    void CheckRegions(CCollisionSubspace& subspace);
    void CheckForSpecialRegionConsiderations(const vector3& start, const CActor* const* first, const CActor* const* last);
    static float Nudge(CActor& actor, CActor& other, const CCollision& collision, int flag);
    // What a collision with a spinning object did. INFERRED: the names.
    struct SpinResult {
        int unknown0, unknown4;
        int m_isImmovable;  // 8: the actor that hit
    };
    static SpinResult ResolveCollisionToSpinningObject(CActor& actor, CActor& other, const vector3& position, const vector3& normal, int flag);
    static SpinResult ResolveCollisionFromSpinningObject(CActor& actor, CActor& other, const vector3& position, const vector3& normal, int flag);
    void ClearShove();
    void SetCollision(float radius, int isSphere);
    void SetCollides(int collides);
    void RefreshWorldSphere();
    void RefreshCollisionGeometry();
    void AddComplexCollisionGeometry();
    void RemoveComplexCollisionGeometry();
    int DetermineCollisionStatus(const CActor& from, const CActor& to, const CCollision& collision);
    int GroundInfoIsActive() const;
    void UseGroundInfo(int uses);
    void UseStep(int uses);
    int FindClosestBlockingCollisionFromSphere(CCollision& collision, const vector3& start, const vector3& movement, float radius) const;
    int FindClosestBlockingCollisionFromSphere(CCollision& collision, const vector3& start, const vector3& movement, float radius,
                                               unsigned int faces) const;
    int ClosestPartWhichIntersectsSphere(vector3& hit, const vector3& center, float radius, unsigned int faces) const;
    void HandleScaleCollisions(const vector3& scale, int isNew, const CActor* ignored);

    // The grids of the level
    void SetGridPlacements();
    void SetUpdateGridPlacement();
    void SetRenderGridPlacement();
    void RemoveRenderGridPlacement();
    void RemoveUpdateGridPlacement();
    void SetCollisionGridPlacement();
    void SetRenderOrder(signed char renderOrder);
    void RemoveGridPlacements();  // removes the actor from every grid

    // The functions that Update calls, for the parts that the actor has
    void AddUpdateFunction(int priority, UpdateFunction function);
    static void UpdateBasicPhysics(CActor& actor, float time);
    static void ApplyPlatformSag(CActor& actor, float time);
    static void UpdateHealth(CActor& actor, float time);
    static void UpdateActorMode(CActor& actor, float time);
    static void UpdateBehaviours(CActor& actor, float time);
    static void UpdatePlatformBehaviour(CActor& actor, float time);
    static void UpdateBouncer(CActor& actor, float time);
    static void UpdateDamager(CActor& actor, float time);
    static void UpdateTimeEvents(CActor& actor, float time);  // INFERRED: the name
    static void UpdateHeldPhysics(CActor& actor, float time);
    static void UpdateTimers(CActor& actor, float time);
    static void UpdateJoystick(CActor& actor, float time);
    static void UpdateGeometry(CActor& actor, float time);

    // Parts
    void AddTimers();
    void AddPhysics();
    void AddLinks();
    void AddAssociates();
    void AddSpecialties();
    void AddFloatingPhysics();
    void AddTumblingPhysics();
    void AddDrawInfo();
    void AddHealthInfo();
    void AddActorMode();
    CActorHealth* AddHealthInfoIntermediate();
    CActorAssociates* AddAssociatesIntermediate();  // m_associates, added if it is missing
    CActorSpecialties* AddSpecialtiesIntermediate();
    void SetDefaultHistory(unsigned int item);  // INFERRED: the name
    void SetGravityEffect(float gravity);
    int IsDamagedByKind(int kind) const;
    void SetTrackingId(const void* id);
    void SetNormalDrawDistance(float distance);
    void SetMaxDrawDistance(float distance);
    void SetUpdateDistance(float distance);  // INFERRED: the name
    void RenderShadow(float distance);
    float Alpha() const;
    void RenderChildren();
    void UpdateChildren(float time);
    void SetAlpha(float alpha);
    void SetTimer(float time);
    void SetHideTime(float time);
    void UpdateHideTime(float time);
    void HandleHold();  // sends the event 26 (Hold)
    void HandleRelease();
    void Hold(float time);
    void Release();
    void SetHealth(float health, int isLimited, int isReported);
    int LoadSound(const CSoundInfo& sound, int option);
    void DeleteSounds();

    // Geometry and animation
    static CActor* Make(const char* name, const char* className, const char* geometryFileName);
    void UnloadGeometry();
    int ResourcesAreLoaded() const;
    void SetGeometry(CGeometry* geometry);
    void SetActorTypeInfo(const CActorTypeInfo* info);
    const CBounds* Bounds() const;
    void CreateMeshHotPoints();
    void CreateAnimationTransitions();
    void LoadMorphExpressions();
    void SetAnimationMultiplier(float multiplier, int = 0);  // INFERRED: the name. The callers pass 1, the function ignores it
    float AnimationMultiplier() const;
    int MaterialIndex(const char* name) const;
    void SetMaterialVisibility(int material, float visibility);
    void SetMaterialPlayAndHoldAtFrame(int material, int frame);
    int PlayAnyModeAnimationFrom(int mode);
    int SetAnimation(int animation, float speed, Anim::ePlayMode playMode, CMesh::eBlendType blend, float duration, int first, int second);
    int SetAnimation(const CAnimationVariation& animation, CMesh::eBlendType blend, float duration, int first, int second);
    const CAnimationVariation* AnyModeAnimationFor(int mode) const;
    void SetAnimationLinksList(CAnimationLinksList* links);
    void GetHotPoint(int number, matrix4& matrix) const;
    void GetCollisionHotPoint(int number, matrix4& matrix) const;
    void GetTransitionDataBasedOnModeChange(CMesh::eBlendType& blend, float& duration, int& first, int& second) const;
    int PlayMorph(const CMorphExpressionData& morph);
    int GetMorphIndex(const char* name) const;
    int AnimationLoopNumber() const;
    void InitializeBoneOverride(int bone, BoneOverride function, void* context, int isActive) const;
    void DeactivateOverrideBone(int bone) const;
    void ActivateOverrideBone(int bone) const;
    CMesh* Mesh();
    const CMesh* Mesh() const;
    const void* Skeleton() const;
    void* GetCurrentAnimationFile();
    float PreviousAnimationTime() const;
    float CurrentAnimationTime() const;
    float PreviousActorTime() const;
    float CurrentActorTime() const;
    int ProcessingAnimationTimeLinks() const;

    // Modes
    void ResetModeInfo();
    const char* ModeName() const;
    int HasAnyModeFlags(int flags) const;
    void SetModeUpdated(int isUpdated);
    void SetModeIsManaged(int isManaged);
    void SetModeTaskList(const ModeTask* tasks);
    void SetModeFromInfo(const CActorModeInfo* info);
    const CAnimationVariation* GetModeAnimation(const CActorModeInfo* info) const;
    void CreateModeTableLookup();
    const char* ModeName(int id) const;
    const CActorModeInfo* ModeInfo(int id) const;
    const CActorModeInfo* ModeInfo(const char* name) const;

    // Parents, children and passengers
    void AttachChild(CActor* child);
    void AttachAdministrativeChild(CActor* child);
    void DetachChild(CActor* child);
    void AddChild(CActor* child);
    void RemoveChild(CActor* child);
    CActor* GetChild(unsigned int index) const;
    void SetCarrier(CActor* carrier);
    void AddPassenger(CActor* passenger);
    void RemovePassenger(CActor* passenger);
    void RemoveAllPassengers();
    CBehaviours* SetBehaviours();
    CBehaviour* AddBehaviour(CBehaviour* behaviour, int starts);
    void SetInventory(CInventory* inventory);
    void AddCounters(int count);
    void AddToCounter(int counter, int amount);
    void SetCounter(int counter, int value);
    void ToggleCounter(int counter);
    void HoldCounter(int counter);
    void ReleaseCounter(int counter);

    // Machines
    CActor* DrivingMachinePart() const;
    int DrivenMachinePartCount() const;
    CActor* DrivenMachinePart(int index) const;
    void SetDrivingMachinePart(CActor* part);
    void AddDrivenMachinePart(CMachineConnection* part);
    void AddChannelConnection(CMachineConnection* connection);
    void ResetMachineParts();
    void DriveMachineParts(float time);
    CMachineConnection* FindMachineConnection(CActor* actor) const;
    int RemoveDrivenMachinePart(CActor* actor);
    int ChannelConnectionCount() const;
    CMachineConnection* ChannelConnection(int index);
    void RemoveChannelConnection(int index);
    int HasChannelConnectionThatDrives(const CActor* actor) const;
    int ChannelDriverCount() const;
    CActor* ChannelDriver(int index) const;
    void RemoveChannelDriver(const CActor* driver);
    int DriveMachinePart(CMachineConnection& connection, float time);

    // Messages and links
    int SendMessageTo(CActor* to, int message, const void* first, const void* second);
    int SendMessageFrom(CActor* to, int message, const void* first, const void* second);
    void TakeLinksFrom(CActor& other);
    int FindFirstCause(short cause, CLinkCauseIterator& it) const;
    int FindNextCause(CLinkCauseIterator& it) const;
    const char* IdText() const;

    // Joystick
    const CJoystick& Joystick() const;
    CJoystick& Joystick();
    void ReleaseJoystick();
    void RestoreJoystick();
    void SetJoystick(const CJoystick& joystick);
    void SetJoysticks();
    void SetInUseJoysticks();
    void SetJoystickNumber(int number);
    void ActivateRumble(float strength, float);
    int JoystickIsActive() const;
    int JoysticksAreActive() const;
    int InUseJoysticksAreActive() const;
    int LastJoystickId() const;

    CActor* Region(int index) const;
    void AddFollowingParticle(CEmit* emitter);
    void RemoveFollowingParticle(CEmit* emitter);
    void EndFollowingParticles();
    CEmit* SpawnParticle(const char* name, ParticleRelationshipType relationship, int follows, int endsWithMode, int hasOffset, int isInActorSpace,
                         const vector3& position, const radian3& angles, int hotPoint, unsigned int data);
    CActor* SpawnActor(const char* className, const char* name, const vector3* localOffset, const vector3* worldOffset);

    // Tests that the functions of the class share. INFERRED: the names. The compiled code tells the spellings apart: a test
    // that ends in 1 or 0 is not the same as a plain comparison.
    int HasKind(unsigned int kind) const {
        if (!(m_kinds & kind)) return 0;
        return 1;
    }
    int HasSetting(unsigned int setting) const {
        if (!(m_settings & setting)) return 0;
        return 1;
    }
    int HasPrivateSetting(unsigned int setting) const { return (m_privateSettings & setting) ? 1 : 0; }
    int HasPrivateFlag(unsigned int setting) const {
        if (!(m_privateSettings & setting)) return 0;
        return 1;
    }
    int HasSpecialties() const { return m_specialties.IsSet(); }


    static const vector3 m_XAxis, m_YAxis, m_ZAxis;
    static const vector3 m_Forward, m_Backward, m_Rightward, m_Leftward, m_Upward, m_Downward;
    static const vector3 m_ZeroVector;
    // The number of actors. INFERRED: the name of the class.
    struct CTotalCount {
        CTotalCount() {
            m_count = 0;
            m_highest = 0;
        }

        int m_count;
        int m_highest;
    };
    static CTotalCount m_TotalCount;

    // 40
    unsigned char m_renderOrder;         // 40: a change moves the actor in the render grid
    signed char m_updateOrder;           // 41: CScreenShake sets -128
    unsigned short m_updateIndex;        // 42
    unsigned short m_renderIndex;        // 44
    unsigned char m_isActive;            // 46: SetActive
    char unknown47;
    unsigned char m_hasEnded;            // 48: End
    unsigned char m_isOn;                // 49: TurnOn
    mutable unsigned char m_oldParts;    // 50: MatrixPart; what changed since the matrices were computed
    char unknown51;
    unsigned int m_kinds;                // 52: Kind
    unsigned int unknown56;              // 56: property "a_fl", a set of flags
    int unknown60;
    unsigned int m_settings;             // 64: PublicSettingType
    unsigned int m_privateSettings;      // 68
    vector3 m_position;                  // 72
    float m_radius;                      // 84: SetCollision, RefreshWorldSphere
    CLevel* m_level;                     // 88
    float m_updateDistance;              // 92: property "au_d"
    float m_normalDrawDistance;          // 96: property "a_ndd"
    float m_maximumDrawDistance;         // 100: property "a_mdd"
    unsigned char unknown104;
    unsigned char unknown105;
    mutable unsigned char m_matrixParts; // 106: MatrixPart; the parts that are not the default
    unsigned char m_gridNumber;          // 107
    unsigned char m_animationHasEnded;   // 108
    unsigned char m_restartsAnimations;  // 109: an animation that already plays starts again. INFERRED: the name
    unsigned char m_isNudged;            // 110: HandleNudge
    unsigned char unknown111;
    unsigned char unknown112;
    unsigned char m_particlesAreSuppressed;  // 113: SuppressParticles
    unsigned char m_rotationIsRelative;  // 114: property "RelRot"
    unsigned char unknown115;
    OwnedString m_name;                  // 116: property "Name"
    OwnedString m_className;             // 120: ClassName
    CActor* m_parent;                    // 124
    CActor* m_administrativeParent;      // 128: AttachAdministrativeChild
    CActorSiblings m_children;           // 132
    CGeometry* m_geometry;               // 144
    vector3 m_scale;                     // 148: property "Scale"
    OwnedString m_geometryFileName;      // 160: GeometryFileName
    OwnedPtr<CCollisionGeometry> m_collision;  // 164
    vector3 m_startPosition;             // 168
    radian3 m_startAngles;               // 180
    float m_height;                      // 192
    vector3 m_lastPosition;              // 196
    vector3 m_lastVelocity;              // 208
    vector3 unknown220;
    radian3 m_orientation;               // 232: turned after the rotation
    mutable CSchizoRotation m_rotation;  // 244: property "QRot"
    CBasicPhysics* m_physics;            // 276: AddPhysics
    OwnedPtr<CFloatingPhysics> m_floatingPhysics;  // 280: AddFloatingPhysics
    vector3 m_movement;                  // 284: for the next update
    vector3 m_shove;                     // 296: ClearShove
    CLinkedRef m_shovedBy;               // 308
    OwnedPtr<CAngularPhysics> m_angularPhysics;    // 320
    OwnedPtr<CActorMode> m_mode;         // 324
    // The alignment gives the class its size of 616 bytes (Make): 4 bytes after the method table are never used.
    mutable matrix4 m_objectToWorld __attribute__((aligned(8)));  // 328: SetObjectToWorld
    mutable matrix4 m_worldToObject;     // 392
    CActor* m_nextOfSameName;            // 456
    CActor* m_nextOfSameClass;           // 460
    float unknown464;
    int m_id;                            // 468: property "Id"
    OwnedPtr<CLinks> m_links;            // 472: AddLinks
    CPendingLinkEvents* m_pendingLinkEvents;        // 476
    CRechargingLinkCauses* m_rechargingLinkCauses;  // 480
    OwnedPtr<CActorDrawInfo> m_drawInfo; // 484: AddDrawInfo
    CActorUpdateInfo m_updateInfo;       // 488
    OwnedPtr<CActorMotion> m_motion;     // 500
    OwnedPtr<CSounds> m_sounds;          // 504: LoadSound
    const CActorTypeInfo* m_typeInfo;    // 508: SetActorTypeInfo
    OwnedPtr<CActorHealth> m_health;     // 512: AddHealthInfo
    OwnedPtr<CActorTimers> m_timers;     // 516: AddTimers
    OwnedPtr<CActorAssociates> m_associates;    // 520: AddAssociates
    OwnedPtr<CActorSpecialties> m_specialties;  // 524: AddSpecialties
    int m_animationLoops;                // 528: AnimationLoopNumber
    OwnedPtr<CActorChannelConnections> m_connections;  // 532
    OwnedPtr<CTimeEvents> m_timeEvents;  // 536
    unsigned int m_collidesWith;         // 540: the kinds of other actors; property "Collides"
    unsigned int m_onlyTouches;          // 544: property "Touches"; gets events from these kinds, but is not stopped
    unsigned int m_ignores;              // 548: property "Ignores"
    CActorJoystickInfo* m_joystick;      // 552
    const void* m_collisionPlace;        // 556: SetCollisionGridPlacement
    const void* m_renderPlace;           // 560: SetRenderGridPlacement
    const void* m_updatePlace;           // 564: SetUpdateGridPlacement
    int unknown568;
    UpdateFunctions m_updateFunctions;   // 572: AddUpdateFunction
    FollowingParticles m_followingParticles;  // 588: AddFollowingParticle
    // 608: table of virtual functions
};

#include "game/level.hpp"

// A list of actors that belongs to the level
struct ActorList {
    int words[5];
};
class CJinxedLevel : public CLevel {
public:
    char unknown864[16];
    ActorList m_blastBugs;   // 880
    ActorList m_chasers;     // 900: INFERRED
    ActorList m_targets;     // 920: INFERRED
    CActor* m_referee;       // 940: CMiniGameReferee
    char unknown944[16];
    ActorRef m_administrator;  // 960: hears when the bars of the screen come and go

    CJinxedLevel(const char* name);
};

// The layout, checked by the compiler
#define ACTOR_OFFSET(member, offset) \
    typedef char CActor_##member##_is_at_##offset[(unsigned int)&reinterpret_cast<CActor*>(0)->member == offset ? 1 : -1]
#ifdef TARGET_GC
typedef char CActor_has_616_bytes[sizeof(CActor) == 616 ? 1 : -1];
ACTOR_OFFSET(m_renderOrder, 40);
ACTOR_OFFSET(m_position, 72);
ACTOR_OFFSET(m_name, 116);
ACTOR_OFFSET(m_children, 132);
ACTOR_OFFSET(m_collision, 164);
ACTOR_OFFSET(m_rotation, 244);
ACTOR_OFFSET(m_mode, 324);
ACTOR_OFFSET(m_links, 472);
ACTOR_OFFSET(m_typeInfo, 508);
ACTOR_OFFSET(m_specialties, 524);
ACTOR_OFFSET(m_joystick, 552);
ACTOR_OFFSET(m_followingParticles, 588);
typedef char CJinxedLevel_m_referee_is_at_940[(unsigned int)&reinterpret_cast<CJinxedLevel*>(0)->m_referee == 940 ? 1 : -1];
#endif
#undef ACTOR_OFFSET

#endif
