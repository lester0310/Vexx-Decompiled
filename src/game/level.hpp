#ifndef GAME_LEVEL_HPP
#define GAME_LEVEL_HPP
// CLevel: a loaded level with its actors, cameras, sounds and portals (864 bytes).
//
// Class and function names are from the PS2 build. INFERRED: the names of the fields come from what the code does with them; a member called
// unknownN (N is its byte offset) has no evidence for a name yet.
// The file that includes this needs a complete vector3 first. The files have their own forms of that class.

// The method table (0x802A83C0) is linked from the retail data section, not emitted here.
#pragma interface

#include "game/fog.hpp"

class CActor;
struct CActorGrids;
class CActorTree;
class CCalculator;
class CCamera;
class CCollision;
class CCollisionOctree;
class CCollisionSubspace;
class CDeity;
class CGeneralClock;
class CLevel;
class CLevelFragments;
struct CLevelPostEffects;
class CLightManager;
class CMicrophone;
class CNavData;
class CParticle;
class CParticleContainer;
class CPaths;
class CPerformanceGroups;
class CPortalManager;
class CPreCacheManager;
class CProp;
class CPropTree;
template <class T> class CQuickVector;
class CRegion;
class CSimpleTask;
class CSounds;
class CTextFileParser;
class CVisibility;
struct CExpensiveTask;
struct CLevelTuning;
struct matrix4;

// A vector of the game. The files use their own templates for the functions of it that are not inline.
template <class T>
struct CLevelList {
    int allocator;
    T* first;
    T* last;
    T* capacity;
    int Size() const { return last - first; }
    unsigned int Count() const { return last - first; }
    bool IsEmpty() const { return last <= first; }
    T& operator[](int index) const { return first[index]; }
    T* Begin() const { return first; }
    T* End() const { return last; }
    T& Front() const { return *first; }
    T& Back() const { return *(last - 1); }
    unsigned int Reserved() const { return capacity - first; }
};
typedef CActor* (*ActorMaker)();

// The part that comes from the level file
struct CLevelProperties {
    CLevelProperties();
    int ParseProperty(CTextFileParser& parser);

    vector3 m_gravity;                  // 0
    float m_friction;                   // 12
    float m_elasticity;                 // 16
    int m_flags;                        // 20
    int m_state;                        // 24
    const char* unknown28;              // 28: an x_std::string
    const char* unknown32;              // 32: an x_std::string
    int unknown36, unknown40;
    const char* m_performanceIndex;     // 44: an x_std::string, the file name for CPerformanceGroups::LoadIndex
    CFog m_fog;                         // 48
    float unknown100, unknown104;           // 100: properties "c_a" and "c_b"
    int m_particleLimit;                // 108
    int m_swooshLimit;                  // 112
};

// An x_std::safe_ptr<CActor>: becomes 0 when the actor is deleted
struct CLevelActorPointer {
    int words[3];
};

class CLevel {
public:
    float m_timeWarp, m_timeWarpDuration, m_timeWarpRamp;   // 0
    CLevelList<ActorMaker> m_actorMakers;                   // 12
    CActorGrids* m_collisionGrids;                           // 28: CActorCollisionGrids
    CActorGrids* m_updateGrids;                              // 32: CActorUpdateGrids
    CActorGrids* m_renderGrids;                              // 36: CActorRenderGrids
    CPropTree* m_propTree;                                  // 40
    const char* m_name;                                     // 44: an x_std::string, the file name
    int m_id;                                               // 48: HashedId of the name
    CLevelProperties m_properties;                          // 52
    const char* m_entrance;                                 // 168: an x_std::string
    CActorTree* m_actors;                                   // 172
    CLevelList<CProp*> m_props;                            // 176
    CLevelList<CActor*> m_actorsByNumber;                   // 192
    CPaths* m_paths;                                        // 208
    CLevelList<CCamera*> m_cameras;                         // 212
    CLevelList<CMicrophone*> m_microphones;                 // 228
    CLevelList<CActor*> m_endingActors;                     // 244
    CNavData* m_navData;                                    // 260
    CLevelList<CActor*> m_firstActors;                      // 264: UpdateFirstActors
    CLevelList<CActor*> m_lastActors;                       // 280: UpdateLastActors
    CLevelList<CActor*> m_updatedActors;                    // 296: in the last frame
    CLevelList<CActor*> m_updatingActors;                   // 312
    CLevelList<CActor*> m_renderedActors;                   // 328
    CLevelList<CActor*> m_renderingActors;                  // 344
    int unknown360;
    CCamera* m_renderCamera;                                // 364: the camera that renders now
    CCamera* m_lastRenderCamera;                            // 368: stays set after rendering
    int unknown372;
    CLevelList<CActor*> m_players;                          // 376
    unsigned int m_frame;                                   // 392: counts the updates
    float m_time;                                           // 396: the sum of the updates
    float m_updateTime;                                     // 400
    CPerformanceGroups* m_performances;                     // 404
    CActor* m_worldActor;                                   // 408: its geometry is the scene
    const CCollisionOctree* m_worldOctree;                  // 412
    CDeity* m_deity;                                        // 416
    CGeneralClock* m_clock;                                 // 420
    CCalculator* m_calculator;                              // 424: the values that events and machines share
    float m_clockRate;                                      // 428
    float m_opacity;                                        // 432
    const CCollision* m_collision;                          // 436: that is handled now
    int m_collisionTest;                                    // 440: counts them
    CActor* m_screenProxy;                                  // 444
    CLevelList<CLevel*> m_childLevels;                      // 448
    CLightManager* m_lightManager;                          // 464
    CPortalManager* m_portalManager;                        // 468
    CLevelTuning* m_tuning;                                 // 472: values that machines set
    CVisibility* m_visibility;                              // 476
    CSounds* m_sounds;                                      // 480
    CLevelFragments* m_fragments;                           // 484
    CPreCacheManager* m_preCache;                           // 488
    CParticleContainer* m_particles;                        // 492
    CLevelPostEffects* m_postEffects;                       // 496
    int m_fragmentNumber;                                   // 500
    CActor* m_fragment;                                     // 504
    CLevelActorPointer m_focus[9];                          // 508: the widget with the focus, for all and for each controller
    CLevelActorPointer m_previousFocus[8];                  // 616
    CLevelActorPointer m_fingeredActors[6];                 // 712
    int m_loadState;                                        // 784
    CLevelList<CActor*> m_timedActors;                      // 788: they want clock events
    CLevelList<int> m_standbyChildren;                      // 804
    int m_parentId;                                         // 820
    int unknown824;
    CLevelList<CExpensiveTask> m_expensiveTasks;            // 828
    unsigned char m_isUpdated;                              // 844: the names of these come from the functions that set them
    unsigned char m_isReloadPending;                        // 845
    unsigned char m_allowsOthersToUpdate;                   // 846
    unsigned char m_isDead;                                 // 847
    unsigned char m_isPortalTarget;                         // 848
    unsigned char m_isStandby;                              // 849
    unsigned char m_isStandbyPending;                       // 850
    unsigned char m_isRendered;                             // 851
    unsigned char m_wasJustMovedOffStandby;                 // 852
    unsigned char unknown853;
    unsigned char m_wasJustLoaded;                          // 854
    unsigned char m_hasNoParticles;                         // 855
    unsigned char m_areParticlesEnabled;                    // 856
    unsigned char m_areParticlesInitialized;                // 857
    unsigned char unknown858, unknown859;
    // 860: the virtual functions, in the order of the method table

    CLevel(const char* name);
    virtual void Reload(int load);                                               // 1: the PS2 name has no argument
    virtual ~CLevel();                                                      // 2
    virtual void Setup();                                                   // 3
    virtual void InitializeParticleSystem();                                // 4
    virtual void EnableParticleSystem();                                    // 5
    virtual void Update(float time);                                        // 6
    virtual void PrepareForPlayerEntry(int isEntering);                     // 7
    virtual void fn_80052638(CActor* portal, const char* targetFileName);   // 8: a portal starts to open; not in the PS2 build
    virtual void Render();                                                  // 9
    virtual void Render(CCamera* camera);                                   // 10
    virtual void RenderOverlays(CCamera* camera);                           // 11
    virtual void HandleEndOfVideoStream();                                  // 12
    virtual void Print(const char* text, int x, int y) const;               // 13: empty
    virtual int ParseProperty(CTextFileParser& parser);                     // 14

    static const vector3& XAxis();
    static const vector3& YAxis();
    static const vector3& ZAxis();

    int SpawnActor(CActor* actor, CActor* parent);
    CActor* SpawnActor(const void* trackingId, const char* className, const char* name, const vector3& position, CActor* parent);
    int AddActor(CActor* actor, CActor* parent);
    void RemoveActor(CActor* actor);
    void EndActor(CActor* actor);
    void RemoveFromRenderList(CActor& actor);
    void HandleScaleCollisions(CActor& actor, const vector3& scale, int isNew, const CActor* ignored);
    int PlayerCount() const;
    CActor* Player(int number) const;
    int CameraCount() const;
    CActor* Camera(int number) const;
    CMicrophone* Microphone(int number) const;
    int MicrophoneCount() const;
    void SetAllowsOthersToUpdate(int allows);
    void SetUpdated(int isUpdated);
    void EndRender(CCamera* camera);
    void RemoveCamera(void* camera);
    void SetCamera(void* camera);
    void SetClock(CGeneralClock* clock);
    void SetPendingStandby(int isPending);
    void SetState(int state);           // m_properties.m_state. INFERRED: the name
    void SetIsPortalTarget(int isTarget);
    void SetDead(int isDead) __asm__("CLevel_SetDead");
    void SetPendingReload(int isPending) __asm__("CLevel_SetPendingReload");
    void SetRendered(int isRendered) __asm__("CLevel_SetRendered");
    void AddChild(const char* level);
    void SetFocus(CActor* actor, int isReported);
    void SetFocus(int controller, CActor* actor, int isReported);
    void SetFingeredActor(int number, CActor* actor);
    void SetHandlerForEndOfVideoStream();
    void SuppressSounds(int isSuppressed);
    void TriggerClockEvents(const struct CGeneralClockTime* before);
    void PlayPerformanceGroup(const char* name);
    void StopPerformanceGroup(const char* name);
    void ActivateTimeWarp(float duration, float change, float offset);
    void ActivateScreenShake(float time, unsigned int kind, unsigned int directions, float magnitude, float edgeMagnitude, float radius,
                             const vector3& position, float frequency, float inTime, float outTime);
    void ActivateScreenFlash(float red, float green, float blue, float alpha, float time, float inTime, float outTime, float radius,
                             const vector3& position, const CCamera* camera);
    void ActivateRumble(const CActor* source, float intensity, float time, float radius, float edgeFactor) __asm__("ActivateRumble__6CLevelFffffP6CActor");
    void ActivateRumble(float intensity, float time, float radius, float edgeFactor, const vector3& position);
    void ActivateRumble(int player, float intensity, float time) __asm__("fn_80051CC4");
    void DamageActors(const CActor* source, const float& damage, const int& types, int skipsSource, int skipsTarget, int kind, const CActor* only);
    void DamageActorsWithinRadiusOfActor(const CActor* source, const float& radius, const float& damage, const float& edgeDamage, const int& types,
                                         int skipsSource, int skipsTarget, int hotPoint, int kind, const CActor* only);
    void DamageActorsWithinRadiusOfParticle(const CParticle* source, const float& radius, const float& damage, const float& edgeDamage,
                                            const int& types, int skipsSource, int skipsTarget, int kind, const CActor* only);
    int GetCurrentCameraMatrix(matrix4* matrix) __asm__("CLevel_GetCurrentCameraMatrix");
    int FindRegions(CQuickVector<CRegion*>& regions, const vector3& position, const CCollisionSubspace* subspace, const CActor* actor) const;
    void AddExpensiveTask(CSimpleTask* task, int priority, CActor* actor);
    int Flags() const;                  // m_properties.m_flags
    void SetClockFractionOfDay(float fraction);
    int FindClosestBlockingCollisionFromSphere(CCollision& collision, const CActor* ignored, int kinds, const vector3& start, const vector3& movement, float radius) const;
    int FindClosestBlockingCollisionFromSphere(CCollision& collision, const CCollisionSubspace& subspace, const CActor* ignored, int kinds, const vector3& start,
                                               const vector3& movement, float radius) const;
    int FindClosestBlockingCollisionFromSphere(CCollision& collision, const CActor* ignored, int kinds, const vector3& start, const vector3& movement, float radius,
                                               unsigned int parts) const;
};

#endif
