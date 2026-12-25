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
class CActorTree;
class CCalculator;
class CCamera;
class CCollision;
class CCollisionOctree;
class CCollisionSubspace;
class CGeneralClock;
class CLevel;
class CLightManager;
class CMicrophone;
class CNavData;
class CParticleContainer;
class CPaths;
class CPortalManager;
class CPreCacheManager;
class CSounds;
class CTextFileParser;
struct CLevelTuning;
struct matrix4;

// A vector of the game. The files use their own templates for the functions of it.
template <class T>
struct CLevelList {
    int allocator;
    T* first;
    T* last;
    T* limit;
    int size() const { return last - first; }
    T& operator[](unsigned int index) const { return first[index]; }
};

// The part that comes from the level file
struct CLevelProperties {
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
    float unknown100, unknown104;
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
    CLevelList<void*> m_actorMakers;                        // 12
    void* m_collisionGrids;                                 // 28: CActorCollisionGrids
    void* m_updateGrids;                                    // 32: CActorUpdateGrids
    void* m_renderGrids;                                    // 36: CActorRenderGrids
    void* m_propTree;                                       // 40
    const char* m_name;                                     // 44: an x_std::string, the file name
    int m_id;                                               // 48: HashedId of the name
    CLevelProperties m_properties;                          // 52
    const char* m_entrance;                                 // 168: an x_std::string
    CActorTree* m_actors;                                   // 172
    CLevelList<void*> m_props;                              // 176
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
    void* m_performances;                                   // 404: CPerformanceGroups
    CActor* m_worldActor;                                   // 408: its geometry is the scene
    const CCollisionOctree* m_worldOctree;                  // 412
    CActor* m_deity;                                        // 416: CDeity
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
    void* m_visibility;                                     // 476
    CSounds* m_sounds;                                      // 480
    void* m_fragments;                                      // 484: CLevelFragments
    CPreCacheManager* m_preCache;                           // 488
    CParticleContainer* m_particles;                        // 492
    void* m_postEffects;                                    // 496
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
    CLevelList<void*> m_expensiveTasks;                     // 828: the entries are larger than a pointer
    unsigned char unknown844, unknown845, unknown846, unknown847;
    unsigned char m_hasOwnCamera;                           // 848
    unsigned char m_isStandby;                              // 849
    unsigned char unknown850;
    unsigned char m_isStandbyPending;                       // 851
    unsigned char m_wasJustMovedOffStandby;                 // 852
    unsigned char unknown853, unknown854;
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

    void SpawnActor(CActor* actor, CActor* parent);
    CActor* SpawnActor(const void* trackingId, const char* className, const char* name, const vector3& position, CActor* parent);
    int AddActor(CActor* actor, CActor* parent);
    void RemoveActor(CActor* actor);
    void EndActor(CActor* actor);
    int PlayerCount() const;
    CActor* Player(int number) const;
    CActor* Camera(int number) const;
    CMicrophone* Microphone(int number) const;
    void SetAllowsOthersToUpdate(int allows);
    void SetUpdated(int isUpdated);
    void EndRender(CCamera* camera);
    void RemoveCamera(void* camera);
    int GetCurrentCameraMatrix(matrix4* matrix) __asm__("CLevel_GetCurrentCameraMatrix");
    int Flags() const;                  // m_properties.m_flags
    void SetClockFractionOfDay(float fraction);
    int FindClosestBlockingCollisionFromSphere(CCollision& collision, const CActor* ignored, int kinds, const vector3& start, const vector3& movement, float radius) const;
    int FindClosestBlockingCollisionFromSphere(CCollision& collision, const CCollisionSubspace& subspace, const CActor* ignored, int kinds, const vector3& start,
                                               const vector3& movement, float radius) const;
    int FindClosestBlockingCollisionFromSphere(CCollision& collision, const CActor* ignored, int kinds, const vector3& start, const vector3& movement, float radius,
                                               unsigned int parts) const;
};

#endif
