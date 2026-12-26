// CParticleSystem: spawns, sorts, culls and draws the particles of a level (0x800A12AC - 0x800A35FC).
// INFERRED: the file name, from the class.
#pragma implementation "particle_system.hpp"
#include "game/swoosh_particles_types.hpp"

// The inline functions belong to this file: normal globals in .text after the others, not linkonce copies.
#pragma implementation
#pragma interface

float x_tan(float angle);
float x_frand(float low, float high);
int x_rand();
void __builtin_delete(void* memory) __asm__("__builtin_delete");

// The counters of the frame. The other members are not used here.
struct ParticleCounters {
    int words0[6];
    int advances;                   // 24
};
extern ParticleCounters g_Counters __asm__("ParticleSystems__18DebugEventCounters");

// Constants that no function here reads: they belong to the inline functions in x_debug.hpp and to functions that the
// original linker removed. The same holds for the other unused lbl_ constants below.
// The linker of the original removed a function here but kept its constant, the double at 0x80265908. So this file owns .rodata only up to it, and
// ParticleSystemMemory.cpp has that one and the 0.0 after it, which is read here through its label.
extern const float lbl_80265910; // 0.0
extern const char lbl_80265680[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_802656AC[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_802656C8[] = "Filename not saved in release builds.";
extern const int lbl_802656F0 = 10000;
extern const float lbl_802656F4[] = {0.8f, 0.95f, 1.0f};
extern const int lbl_80265700 = 50;
extern const float lbl_80265704[] = {60.0f, -9.8f};

CParticleSystem::CParticleSystem() {
    effects = 0;
    count = 0;
    reserved = 0;
    warningPriority = 1;
    speed = 1.0f;
    memory = 0;
    SetMemory(&ownMemory);
}

CParticleSystem::~CParticleSystem() {
    if (effects)
        KillAll();
    SetMemory(&ownMemory);
    __builtin_delete(ownMemory.GetBuffer());
}

void CParticleSystem::Initialise(CEffectSys* effects_, CSwooshSystem* swooshes_, LoadParticle* loader_,
                                 CRenderParticleTable* table, CLevel* level_, float value, unsigned int worldCount,
                                 unsigned int count_) {
    swooshes = swooshes_;
    effects = effects_;
    loader = loader_;
    renderTable = table;
    table->system = this;
    level = level_;
    roots = 0;
    maxParticles = count_;
    maxWorldParticles = worldCount;
    killed = 0;
    delayed = 0;
    count = 0;
    float60 = value;
    reserved = 0;
    float52 = 1.0f;
    maxDepth = 50;
    gravity = -9.8f;
    int i;
    for (i = 0; i < PRIORITIES; ++i) {
        particleTails[i].LinkPriorityAfter(particleHeads[i]);
        emitterTails[i].LinkPriorityAfter(emitterHeads[i]);
    }
    for (i = 0; i < PRIORITIES; ++i) {
        renderTails[i].LinkRenderAfter(renderHeads[i]);
    }
    collisionPoint.Set(0.0f, 0.0f, 0.0f);
    renderArgument92 = -1;
    renderArgument96 = 0;
    renderArgument100 = 0;
    word17172 = 0;
    SetCullingMode(CULL_SIDES_NEAR, 0.0f, 0.0f, 0.0f, 0.0f);
    word68 = 1;
    word72 = 1;
    frameRateCulling = 1;
    cullDistance = 0.0f;
    minAlpha = 0.0f;
    frameRateScale = 1.0f;
    SpawnPrioritySetDeclineRange(0, 1.0f, 1.0f);
    SpawnPrioritySetDeclineRange(1, 0.9f, 0.95f);
    SpawnPrioritySetDeclineRange(2, 0.85f, 0.95f);
    SpawnPrioritySetDeclineRange(3, 0.8f, 0.95f);
    SpawnPrioritySetDeclineRange(4, 0.75f, 0.95f);
    frameRateCulling = 0;
}

inline void CParticleSystem::SpawnPrioritySetDeclineRange(int priority, float start, float end) {
    declineStartShare[priority] = start;
    declineEndShare[priority] = end;
    SpawnPrioritySetDeclineRange(priority, static_cast<int>(start * static_cast<float>(maxParticles)),
                                 static_cast<int>(end * static_cast<float>(maxParticles)));
}

inline int CParticleSystem::CheckPriorityBlockSpawning(int priority, int wanted) {
    int start = declineStart[priority];
    int total = count + reserved + wanted;
    if (start < static_cast<int>(maxParticles) && total > start) {
        int over = total - start;
        if (declineRange[priority] == 0)
            return 1;
        if (x_rand() % declineRange[priority] <= over)
            return 1;
    }
    return 0;
}

// Uses a shared memory, or its own when `shared` is 0.
// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
inline void CParticleSystem::SetMemory(CParticleSystemMemory* shared) {
    if (count + reserved > 0)
        KillAll();
    if (!shared) {
        if (memory != &ownMemory) {
            if (memory)
                memory->RemoveUser(this);
            memory = &ownMemory;
            ownMemory.AddUser(this);
        }
    } else {
        if (memory)
            memory->RemoveUser(this);
        memory = shared;
        shared->AddUser(this);
    }
}

inline void CParticleSystem::KillAll() {
    for (CParticle* particle = roots; particle;) {
        CParticle* current = particle;
        particle = particle->nextRoot;
        current->Remove();
    }
    roots = 0;
}

void CParticleSystem::Advance() {
    CParticle* particle = 0;
    CParticle* dead = 0;
    ++g_Counters.advances;
    word2768 = 0;
    killed = 0;
    delayed = 0;
    for (particle = roots; particle;) {
        CActor* actor = particle->GetActorFromRoot();
        if (!actor || actor->enabled) {
            if (particle->IsAlive())
                particle->Advance(timeStep);
            else
                dead = particle;
        } else {
            static_cast<CEmit*>(particle)->DelayEmission(timeStep);
            ++delayed;
        }
        particle = particle->nextRoot;
        if (dead) {
            dead->Remove();
            dead = 0;
        }
    }
}

extern const char lbl_80265730[] = "%8x";
extern const char lbl_80265734[] = "";

static inline void LogWarning(const char* text, const CPartDef* definition) {
    if (!definition)
        _g_Game->LogWarning("%s", text);
    else
        _g_Game->LogWarning("%s  PartDef: %d.", text, definition->name);
}

static inline void LogWarning(const char* text, const CEmitDef* definition) {
    if (!definition)
        _g_Game->LogWarning("%s", text);
    else
        _g_Game->LogWarning("%s  EmitDef: %d.", text, definition->name);
}

CParticle* CParticleSystem::Spawn(const CSpawnParticle& spawn) {
    bool isOverLimit = false;
    if (!spawn.definition->CanSpawn())
        return 0;
    if (spawn.parent && spawn.parent->depth >= maxDepth) {
        LogWarning("Attempted to spawn a particle below maximum tree depth.  Probably recursive spawn.",
                   spawn.definition);
        return 0;
    }
    if (spawn.emitDefinition && spawn.emitDefinition->chanceNotToEmit > 0.0f &&
        x_frand(0.0f, 1.0f) <= spawn.emitDefinition->chanceNotToEmit) {
        if (spawn.definition->priority < warningPriority)
            LogWarning("Emitter had chance to not emit so spawning was prevented.", spawn.emitDefinition);
        return 0;
    }
    CParticle* particle;
    if (!spawn.parent || spawn.isEmitter || spawn.emitDefinition) {
        if (spawn.emitDefinition && spawn.emitDefinition->effect->count == 1 &&
            (*spawn.emitDefinition->effect->items.begin()).definition->IsSet(0x1000000)) {
            if (CheckPriorityBlockSpawning(spawn.definition->priority, 1)) {
                if (spawn.definition->priority < warningPriority)
                    LogWarning("Particle not spawned due to priority.", spawn.emitDefinition);
                return 0;
            }
            particle = memory->NewEmitterSimple();
            if (!particle && spawn.definition->priority != NO_KILL_PRIORITY) {
                KillForPriority(spawn.definition->priority, KILL_EMITTERS, 1);
                particle = memory->NewEmitterSimple();
            }
            if (IsFull()) {
                if (spawn.definition->priority != NO_KILL_PRIORITY) {
                    if (!KillForPriority(spawn.definition->priority, KILL_ANY, 1) && particle &&
                        spawn.definition->priority != 0) {
                        memory->Delete(static_cast<CEmitSimple*>(particle));
                        particle = 0;
                    }
                } else if (particle) {
                    memory->Delete(static_cast<CEmitSimple*>(particle));
                    particle = 0;
                }
            }
        } else {
            if (CheckPriorityBlockSpawning(spawn.definition->priority, 1)) {
                if (spawn.definition->priority < warningPriority)
                    LogWarning("Particle not spawned due to priority.", spawn.emitDefinition);
                return 0;
            }
            particle = memory->NewEmitter();
            if (!particle && spawn.definition->priority != NO_KILL_PRIORITY) {
                KillForPriority(spawn.definition->priority, KILL_EMITTERS, 1);
                particle = memory->NewEmitter();
            }
            if (IsFull()) {
                if (spawn.definition->priority != NO_KILL_PRIORITY) {
                    if (!KillForPriority(spawn.definition->priority, KILL_ANY, 1) && particle &&
                        spawn.definition->priority != 0) {
                        memory->Delete(static_cast<CEmit*>(particle));
                        particle = 0;
                    }
                } else if (particle) {
                    memory->Delete(static_cast<CEmit*>(particle));
                    particle = 0;
                }
            }
        }
    } else {
        if (CheckPriorityBlockSpawning(spawn.definition->priority, 1)) {
            if (spawn.definition->priority < warningPriority)
                LogWarning("Particle not spawned due to priority.", spawn.emitDefinition);
            return 0;
        }
        particle = memory->NewParticle(spawn.definition->priority == 0);
        if (!particle && spawn.definition->priority != NO_KILL_PRIORITY) {
            if (spawn.definition->priority == 0)
                KillForPriority(0, KILL_ALL_PARTICLES, 1);
            else
                KillForPriority(spawn.definition->priority, KILL_PARTICLES, 1);
            particle = memory->NewParticle(spawn.definition->priority == 0);
        }
        if (IsFull()) {
            if (spawn.definition->priority != NO_KILL_PRIORITY) {
                if (!KillForPriority(spawn.definition->priority, KILL_ANY, 1) && particle &&
                    spawn.definition->priority != 0) {
                    memory->Delete(particle);
                    particle = 0;
                }
            } else if (particle) {
                memory->Delete(particle);
                particle = 0;
            }
        }
    }
    if (!particle) {
        if (spawn.definition && spawn.definition->priority < warningPriority) {
            if (isOverLimit)
                LogWarning("Particle not spawned due to limits.", spawn.definition);
            else
                LogWarning("Particle not spawned due to memory.", spawn.definition);
        }
        return 0;
    }
    particle->Spawn(spawn);
    AddToRootList(particle);
    AddToPriorityList(particle);
    AddToRenderList(particle);
    if (spawn.startNow)
        particle->Advance(spawn.time);
    return particle;
}

inline void CParticleSystem::AddToRootList(CParticle* particle) {
    if (particle->parent)
        return;
    if (roots)
        roots->previousRoot = particle;
    particle->nextRoot = roots;
    roots = particle;
}

inline void CParticleSystem::AddToPriorityList(CParticle* particle) {
    CParticle* head;
    if (particle->IsSimpleEmitter())
        head = &particleHeads[(*static_cast<CEmitSimple*>(particle)->emitDefinition->effect->items.begin())
                                  .definition->priority];
    else if (particle->IsEmitter())
        head = &emitterHeads[particle->definition->priority];
    else
        head = &particleHeads[particle->definition->priority];
    particle->nextPriority = head->nextPriority;
    head->nextPriority->previousPriority = particle;
    particle->previousPriority = head;
    head->nextPriority = particle;
    ++count;
}

inline void CParticleSystem::AddToRenderList(CParticle* particle) {
    if (particle->definition->IsSet(0x800) && !(particle->IsEmitter() && particle->IsSimpleEmitter()))
        return;
    CParticle* head = &renderHeads[particle->definition->renderPriority];
    particle->nextRender = head->nextRender;
    head->nextRender->previousRender = particle;
    particle->previousRender = head;
    head->nextRender = particle;
}

inline int CParticleSystem::ParticlesIn2ndRenderStage() {
    return renderHeads[4].nextRender != &renderTails[4];
}

int CParticleSystem::KillForPriority(int priority, int type, int wanted) {
    int first = type == KILL_EMITTERS;
    int i = PRIORITIES - 1;
    int found = 0;
    int end = type == KILL_PARTICLES ? 1 : 2;
    for (; i > priority && found < wanted; --i) {
        for (int list = first; list < end; ++list) {
            CParticle* particle;
            CParticle* head;
            if (list) {
                particle = &emitterTails[i];
                head = &emitterHeads[i];
            } else {
                particle = &particleTails[i];
                head = &particleHeads[i];
            }
            while (particle->PreviousPriority() != head && found < wanted) {
                while (particle->PreviousPriority() != head && !particle->PreviousPriority()->parent)
                    particle = particle->PreviousPriority();
                if (particle->PreviousPriority() == head)
                    break;
                CParticle* item = particle->PreviousPriority();
                if (!item->IsSimpleEmitter()) {
                    if (!item->IsProtected()) {
                        item->Remove();
                        ++found;
                    } else {
                        particle = item;
                    }
                } else if (!static_cast<CEmitSimple*>(item)->particleCount || type > KILL_PARTICLES) {
                    particle = item;
                } else if (!static_cast<CEmitSimple*>(item)->KillForPriority(type != KILL_ANY)) {
                    particle = particle->PreviousPriority();
                } else {
                    ++found;
                }
            }
        }
    }
    killed += found;
    return found;
}

inline void CParticleSystem::RemoveListOne(CParticle* particle) {
    particle->previousPriority->nextPriority = particle->nextPriority;
    particle->nextPriority->previousPriority = particle->previousPriority;
    particle->previousPriority = 0;
    particle->nextPriority = 0;
    --count;
    if (particle->previousRender) {
        particle->previousRender->nextRender = particle->nextRender;
        particle->nextRender->previousRender = particle->previousRender;
        particle->nextRender = 0;
        particle->previousRender = 0;
    }
    if (roots == particle)
        roots = particle->nextRoot;
}

inline void CParticleSystem::SetCullingMode(CullMode mode, float x, float y, float nearZ, float farZ) {
    cullMode = mode;
    cullX = x;
    cullY = y;
    cullNear = nearZ;
    cullFar = farZ;
    planeCount = 0;
}

void CParticleSystem::GetLeftRightCullPlanes(float extra, Vector4& left, Vector4& right) {
    vector3 origin(0.0f, 0.0f, 0.0f);
    view* camera = ViewOf(level);
    float angle;
    camera->GetXFOV(angle);
    angle += extra;
    angle *= 0.5f;
    angle = x_tan(angle);
    vector3 leftSide;
    leftSide.x = -1.0f;
    leftSide.y = 0.0f;
    leftSide.z = angle;
    vector3 rightSide;
    rightSide.x = 1.0f;
    rightSide.y = 0.0f;
    rightSide.z = angle;
    camera->ConvertPoint(view::V_WORLD, leftSide, view::V_CAMERA, leftSide);
    camera->ConvertPoint(view::V_WORLD, rightSide, view::V_CAMERA, rightSide);
    camera->ConvertPoint(view::V_WORLD, origin, view::V_CAMERA, origin);
    leftSide -= origin;
    rightSide -= origin;
    left.Set(leftSide.x, leftSide.y, leftSide.z,
             -(leftSide.x * origin.x + leftSide.y * origin.y + leftSide.z * origin.z));
    right.Set(rightSide.x, rightSide.y, rightSide.z,
              -(rightSide.x * origin.x + rightSide.y * origin.y + rightSide.z * origin.z));
}

void CParticleSystem::GetTopBottomCullPlanes(float extra, Vector4& top, Vector4& bottom) {
    vector3 origin(0.0f, 0.0f, 0.0f);
    view* camera = ViewOf(level);
    float angle;
    camera->GetYFOV(angle);
    angle += extra;
    angle *= 0.5f;
    angle = x_tan(angle);
    vector3 topSide;
    topSide.x = 0.0f;
    topSide.y = -1.0f;
    topSide.z = angle;
    vector3 bottomSide;
    bottomSide.x = 0.0f;
    bottomSide.y = 1.0f;
    bottomSide.z = angle;
    camera->ConvertPoint(view::V_WORLD, topSide, view::V_CAMERA, topSide);
    camera->ConvertPoint(view::V_WORLD, bottomSide, view::V_CAMERA, bottomSide);
    camera->ConvertPoint(view::V_WORLD, origin, view::V_CAMERA, origin);
    topSide -= origin;
    bottomSide -= origin;
    top.Set(topSide.x, topSide.y, topSide.z, -(topSide.x * origin.x + topSide.y * origin.y + topSide.z * origin.z));
    bottom.Set(bottomSide.x, bottomSide.y, bottomSide.z,
               -(bottomSide.x * origin.x + bottomSide.y * origin.y + bottomSide.z * origin.z));
}

void CParticleSystem::GetNearCullPlane(float extra, Vector4& plane) {
    vector3 origin(0.0f, 0.0f, 0.0f);
    vector3 farPoint(0.0f, 0.0f, 0.0f);
    vector3 nearPoint(0.0f, 0.0f, 0.0f);
    view* camera = ViewOf(level);
    vector3 normal;
    normal.x = 0.0f;
    normal.y = 0.0f;
    normal.z = 1.0f;
    camera->GetZLimits(nearPoint.z, farPoint.z);
    nearPoint.z += extra;
    camera->ConvertPoint(view::V_WORLD, normal, view::V_CAMERA, normal);
    camera->ConvertPoint(view::V_WORLD, origin, view::V_CAMERA, origin);
    camera->ConvertPoint(view::V_WORLD, nearPoint, view::V_CAMERA, nearPoint);
    normal -= origin;
    plane.Set(normal.x, normal.y, normal.z, -normal.Dot(nearPoint));
}

void CParticleSystem::GetFarCullPlane(float extra, Vector4& plane) {
    vector3 origin(0.0f, 0.0f, 0.0f);
    vector3 farPoint(0.0f, 0.0f, 0.0f);
    vector3 nearPoint(0.0f, 0.0f, 0.0f);
    view* camera = ViewOf(level);
    vector3 normal;
    normal.x = 0.0f;
    normal.y = 0.0f;
    normal.z = -1.0f;
    camera->GetZLimits(nearPoint.z, farPoint.z);
    farPoint.z += extra;
    camera->ConvertPoint(view::V_WORLD, normal, view::V_CAMERA, normal);
    camera->ConvertPoint(view::V_WORLD, origin, view::V_CAMERA, origin);
    camera->ConvertPoint(view::V_WORLD, farPoint, view::V_CAMERA, farPoint);
    normal -= origin;
    plane.Set(normal.x, normal.y, normal.z, -normal.Dot(farPoint));
}

void CParticleSystem::SetCullingPlaneToCurrentCamera() {
    planeCount = 0;
    if (!level->m_renderCamera)
        return;
    cullDistance = 0.0f;
    switch (cullMode) {
    case CULL_CAMERA_PLANE: {
        Matrix4 matrix;
        ViewOf(level)->GetMatrix(&matrix);
        vector3 position;
        ViewOf(level)->GetPosition(position);
        vector3 normal(matrix.m[2][0], matrix.m[2][1], matrix.m[2][2]);
        planes[0].x = normal.x;
        planes[0].y = normal.y;
        planes[0].z = normal.z;
        planes[0].w = -(normal.x * position.x) - normal.y * position.y - normal.z * position.z;
        planeCount = 1;
        break;
    }
    case CULL_NEAR:
        GetNearCullPlane(cullNear, planes[0]);
        cullDistance = DetermineFrameRateCullDistance();
        planeCount = 1;
        break;
    case CULL_LEFT_RIGHT:
        GetLeftRightCullPlanes(cullX, planes[0], planes[1]);
        planeCount = 2;
        break;
    case CULL_TOP_BOTTOM:
        GetTopBottomCullPlanes(cullY, planes[0], planes[1]);
        planeCount = 2;
        break;
    case CULL_SIDES:
        GetLeftRightCullPlanes(cullX, planes[0], planes[1]);
        GetTopBottomCullPlanes(cullY, planes[2], planes[3]);
        planeCount = 4;
        break;
    case CULL_SIDES_FAR:
        GetLeftRightCullPlanes(cullX, planes[0], planes[1]);
        GetTopBottomCullPlanes(cullY, planes[2], planes[3]);
        GetFarCullPlane(cullFar, planes[4]);
        planeCount = 5;
        break;
    case CULL_SIDES_NEAR:
        GetNearCullPlane(cullNear, planes[0]);
        cullDistance = DetermineFrameRateCullDistance();
        GetLeftRightCullPlanes(cullX, planes[1], planes[2]);
        GetTopBottomCullPlanes(cullY, planes[3], planes[4]);
        planeCount = 5;
        break;
    case CULL_ALL:
        cullDistance = DetermineFrameRateCullDistance();
        GetNearCullPlane(cullNear, planes[0]);
        GetLeftRightCullPlanes(cullX, planes[1], planes[2]);
        GetTopBottomCullPlanes(cullY, planes[3], planes[4]);
        GetFarCullPlane(cullFar, planes[5]);
        planeCount = 6;
        break;
    }
}

inline float CParticleSystem::DetermineFrameRateCullDistance() { return lbl_80265910; }

// Draws and spawns fewer particles when the last frame was slow.
void CParticleSystem::UpdateFrameRateCulling() {
    float late = time - frameTime;
    if (late > 0.2f) {
        minAlpha = 0.2f;
        frameRateScale = 0.2f;
    } else if (late > 0.1f) {
        minAlpha = 0.15f;
        frameRateScale = 0.4f;
    } else if (late > 0.6666f) {
        minAlpha = 0.1f;
        frameRateScale = 0.6f;
    } else if (late > 0.5f) {
        minAlpha = 0.05f;
        frameRateScale = 0.8f;
    } else {
        minAlpha = 0.0f;
        frameRateScale = 1.0f;
    }
    float endScale = (frameRateScale + 1.0f) * 0.5f;
    if (!frameRateCulling) {
        frameRateScale = 1.0f;
        endScale = 1.0f;
    }
    for (int i = 0; i < PRIORITIES; ++i) {
        if (declineStartShare[i] < 100.0f) {
            float most = static_cast<float>(maxParticles);
            SpawnPrioritySetDeclineRange(i, static_cast<int>(declineStartShare[i] * frameRateScale * most),
                                         static_cast<int>(declineEndShare[i] * endScale * most));
        }
    }
}

void CParticleSystem::Render(Matrix4& matrix, int stage) {
    int end = 0;
    int i = 0;
    word24 = 0;
    renderTable->system = this;
    camera = matrix;
    if (stage == 1) {
        word2772 = 0;
        word2776 = 0;
        word2780 = 0;
    }
    SetCullingPlaneToCurrentCamera();
    UpdateFrameRateCulling();
    if (stage == 1) {
        i = 0;
        end = 4;
    } else if (stage == 2) {
        i = 4;
        end = 5;
    }
    for (; i < end; ++i) {
        renderTable->Clear();
        CParticle* particle = renderHeads[i].NextRender();
        CParticle* tail = &renderTails[i];
        while (particle != tail) {
            particle->Render();
            CParticle* drawn = particle;
            particle = particle->nextRender;
            if (drawn->IsLeavingRender())
                drawn->RemoveFromRender();
        }
        if (i == 2)
            SortParticleRenderTable(3);
        RenderOneTable();
        renderTable->sortEnd = renderTable->sortArray;
    }
}

extern "C" void RenderParticleTable__FR20CRenderParticleTableiiP8x_bitmap(CRenderParticleTable* table, int, int, int);

inline void CParticleSystem::RenderOneTable() {
    RenderParticleTable__FR20CRenderParticleTableiiP8x_bitmap(renderTable, renderArgument92, renderArgument96, renderArgument100);
    renderTable->Render3DParticles();
}

inline void CParticleSystem::SortParticleRenderTable(int method) {
    vector3 position;
    position = camera.GetTranslation();
    if (renderTable->count)
        renderTable->SortParticleRenderTable(position, method);
}

// String of the inline functions that wait for a resource.
extern const char lbl_802658D8[] = "Blocking on an async load for CRC=%x.\n";
