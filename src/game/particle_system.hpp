#ifndef GAME_PARTICLE_SYSTEM_HPP
#define GAME_PARTICLE_SYSTEM_HPP
// CParticleSystem: the lists of all particles and emitters of a level. ParticleSystem.cpp writes the class table.
// swoosh_particles_types.hpp includes this after CParticle, CParticleSystemMemory and CGame.
#pragma interface

class CEffectSys;
class CSwooshSystem;

class CParticleSystem {
public:
    enum { PRIORITIES = 5, NO_KILL_PRIORITY = 4 };
    // Which sides of the view cull particles.
    enum CullMode {
        CULL_CAMERA_PLANE = 1,
        CULL_NEAR,
        CULL_LEFT_RIGHT,
        CULL_TOP_BOTTOM,
        CULL_SIDES,
        CULL_SIDES_FAR,
        CULL_SIDES_NEAR,
        CULL_ALL
    };
    // Which particles KillForPriority can remove.
    enum KillType { KILL_ANY, KILL_PARTICLES, KILL_ALL_PARTICLES, KILL_EMITTERS };

    CEffectSys* effects;            // 0
    float timeStep;                 // 4
    float time;                     // 8
    float frameTime;                // 12
    float speed;                    // 16
    unsigned int maxParticles;      // 20
    int word24;                     // 24
    unsigned int maxWorldParticles; // 28
    int count;                      // 32
    int word36;
    int reserved;                   // 40
    int killed;                     // 44
    int delayed;                    // 48
    float float52;
    unsigned int maxDepth;          // 56
    float float60;
    float gravity;                  // 64
    int word68, word72;
    int frameRateCulling;           // 76
    float cullDistance;             // 80
    float minAlpha;                 // 84
    float frameRateScale;           // 88
    int renderArgument92, renderArgument96, renderArgument100;
    CSwooshSystem* swooshes;        // 104
    LoadParticle* loader;           // 108
    CRenderParticleTable* renderTable;      // 112
    int word116;
    SpawnQueue pending;             // 120
    char bytes2680[16];
    CLevel* level;                  // 2696
    int word2700;
    Matrix4 camera;                 // 2704
    int word2768, word2772, word2776, word2780;
    char bytes2784[488];
    // A list per priority: particles and emitters, with a first and a last item that are never drawn.
    CParticle particleHeads[PRIORITIES];        // 3272
    CParticle emitterHeads[PRIORITIES];         // 5552
    CParticle particleTails[PRIORITIES];        // 7832
    CParticle emitterTails[PRIORITIES];         // 10112
    int declineStart[PRIORITIES];   // 12392: from this many particles on, some spawns are refused
    int declineRange[PRIORITIES];   // 12412
    float declineStartShare[PRIORITIES];        // 12432: the same as shares of maxParticles
    float declineEndShare[PRIORITIES];          // 12452
    CParticle renderHeads[PRIORITIES];          // 12472
    CParticle renderTails[PRIORITIES];          // 14752
    vector3 collisionPoint;         // 17032
    int warningPriority;            // 17044: only refused spawns below this priority are reported
    CParticle* roots;               // 17048
    Vector4 planes[6];              // 17052
    int planeCount;                 // 17148
    int cullMode;                   // 17152
    float cullX;                    // 17156
    float cullY;                    // 17160
    float cullNear;                 // 17164
    float cullFar;                  // 17168
    int word17172;
    x_std::string name;             // 17176
    CParticleSystemMemory ownMemory;        // 17180
    CParticleSystemMemory* memory;  // 17472
    char bytes17476[12];
    // 17488: virtual table

    CParticleSystem();
    virtual ~CParticleSystem();
    void Initialise(CEffectSys* effects, CSwooshSystem* swooshes, LoadParticle* loader, CRenderParticleTable* table,
                    CLevel* level, float value, unsigned int worldCount, unsigned int count);
    virtual void Advance();
    CParticle* Spawn(const CSpawnParticle& spawn);
    int KillForPriority(int priority, int type, int wanted);
    void GetLeftRightCullPlanes(float extra, Vector4& left, Vector4& right);
    void GetTopBottomCullPlanes(float extra, Vector4& top, Vector4& bottom);
    void GetNearCullPlane(float extra, Vector4& plane);
    void GetFarCullPlane(float extra, Vector4& plane);
    void SetCullingPlaneToCurrentCamera();
    void UpdateFrameRateCulling();
    void Render(Matrix4& matrix, int stage);
    void SpawnPrioritySetDeclineRange(int priority, float start, float end);
    int CheckPriorityBlockSpawning(int priority, int wanted);
    void SetMemory(CParticleSystemMemory* shared);
    void KillAll();
    void AddToRootList(CParticle* particle);
    void AddToPriorityList(CParticle* particle);
    void AddToRenderList(CParticle* particle);
    int ParticlesIn2ndRenderStage();
    void RemoveListOne(CParticle* particle);
    void SetCullingMode(CullMode mode, float x, float y, float nearZ, float farZ);
    float DetermineFrameRateCullDistance();
    void RenderOneTable();
    void SortParticleRenderTable(int method);

    void SpawnPrioritySetDeclineRange(int priority, int start, int end);
    bool IsFull() const;
};

// Retail has no separate copies of these functions
#pragma interface "particle_system_inlines"
inline void CParticleSystem::SpawnPrioritySetDeclineRange(int priority, int start, int end) {
    declineStart[priority] = start;
    declineRange[priority] = end - start;
}
inline bool CParticleSystem::IsFull() const { return count + reserved >= static_cast<int>(maxParticles); }
#pragma interface

#endif
