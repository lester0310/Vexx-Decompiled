#ifndef GAME_SWOOSH_PARTICLES_TYPES_HPP
#define GAME_SWOOSH_PARTICLES_TYPES_HPP
// Types shared by particle_system.cpp, particle_system_memory.cpp and render_particle_table.cpp.
// Class and method names come from the PS2 build's symbols; most member names are guesses from their use.

// The class tables are linked from the retail data section, not emitted here.
#pragma interface

#include "game/x_vector.hpp"

// An inline function whose separate copy is not in the retail game, because the original linker removed unused functions. This linker does not, so
// tools/symfix.py removes the section after compiling. Only particle_system.cpp is built with MATCHING_BUILD here.
#ifdef MATCHING_BUILD
#define STRIPPED_BY_LINKER __attribute__((section(".stripped")))
#else
#define STRIPPED_BY_LINKER
#endif

namespace x_std {
struct string {
    char* data;

    string() : data(m_EmptyData) {}
    ~string() {
        if (data != m_EmptyData)
            Delete();
    }
    void Delete() __asm__("Delete__Q25x_std6stringFv");
    static char* m_EmptyData __asm__("m_EmptyData__Q25x_std6string");
};
}

struct Vector3 {
    float x, y, z;
    Vector3() {}
    Vector3(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}
    void Set(float x_, float y_, float z_) {
        x = x_;
        y = y_;
        z = z_;
    }
    float LengthSquared() const { return x * x + y * y + z * z; }
    float Dot(const Vector3& other) const { return x * other.x + y * other.y + z * other.z; }
    Vector3& operator-=(const Vector3& other) {
        x -= other.x;
        y -= other.y;
        z -= other.z;
        return *this;
    }
};
inline Vector3 operator-(const Vector3& a, const Vector3& b) { return Vector3(a.x - b.x, a.y - b.y, a.z - b.z); }
inline float DistanceSquared(const Vector3& a, const Vector3& b) {
    float x = a.x - b.x;
    float y = a.y - b.y;
    float z = a.z - b.z;
    return x * x + y * y + z * z;
}
struct Vector2 {
    float x, y;
    Vector2() {}
};
struct Vector4 {
    float x, y, z, w;
    Vector4() {}
    void Set(float x_, float y_, float z_, float w_) {
        x = x_;
        y = y_;
        z = z_;
        w = w_;
    }
};
struct Matrix4 {
    float m[4][4];
    Vector3 GetTranslation() const { return Vector3(m[3][0], m[3][1], m[3][2]); }
};

// Members are called through the virtual table by slot.
struct VirtualSlot {
    short adjust;
    short unused;
    void (*function)();
};
struct VirtualTable {
    VirtualSlot slots[20];
};

struct Geometry {
    int words0[13];
    VirtualTable* table;            // 52
};
class CEmit;
class CParticle;
class CParticleSystem;

struct CPartDef {
    int word0;
    const char* name;               // 4
    int priority;                   // 8
    char bytes12[112];
    float maxTime;                  // 124
    char bytes128[116];
    int particleCount;              // 244
    int maxParticles;               // 248: -1 when there is no limit
    char bytes252[40];
    const char* geometryName;       // 292
    char bytes296[88];
    int renderPriority;             // 384
    char bytes388[60];
    Geometry* geometry;             // 448

    int IsSet(int flag) const __asm__("fn_802269FC");
    bool CanSpawn() const { return maxParticles != -1 ? particleCount < maxParticles : true; }
};

// One particle definition of an effect.
struct EffectItem {
    CPartDef* definition;
};
struct EffectItemLink {
    EffectItemLink* next;
    EffectItemLink* previous;
    EffectItem value;               // 8
};
struct EffectItemIterator {
    EffectItemLink* position;
    EffectItem& operator*() const { return position->value; }
};
struct EffectItemList {
    int words[3];
    EffectItemIterator begin() __asm__("effectItemsBegin");
};
struct CEffect {
    int word0;
    int count;                      // 4
    EffectItemList items;           // 8
};
struct CEmitDef {
    const char* name;               // 0
    char bytes4[40];
    float chanceNotToEmit;          // 44
    char bytes48[12];
    CEffect* effect;                // 60
};
class CActor {
public:
    char bytes0[46];
    unsigned char enabled;          // 46

    const Matrix4* Refresh() const __asm__("Refresh__6CActorCFv");
};

// What a new particle or emitter is made from.
struct SpawnParticleVars {
    int words0[4];
    ~SpawnParticleVars() {}
};
struct CSpawnParticle {
    CPartDef* definition;           // 0
    CEmitDef* emitDefinition;       // 4
    CEmit* parent;                  // 8
    int word12;
    float time;                     // 16
    char bytes20[76];
    int isEmitter;                  // 96
    char bytes100[40];
    int startNow;                   // 140
    SpawnParticleVars vars;         // 144

    CSpawnParticle() __asm__("fn_8012BD28");
};

struct SpawnQueue {
    CSpawnParticle items[16];
};

class CParticle {
public:
    int word0, word4;
    unsigned int flags;             // 8
    char bytes12[4];
    Vector3 position;               // 16
    char bytes28[40];
    CPartDef* definition;           // 68
    int word72;
    CEmit* parent;                  // 76
    int word80;
    int emitIndex;                  // 84
    float emitIndexRatio;           // 88
    char bytes92[18];
    unsigned short depth;           // 110: number of parents
    char bytes112[152];
    float effectiveTime;            // 264: negative until it is computed
    char bytes268[152];
    CParticle* previousRoot;        // 420
    CParticle* nextRoot;            // 424
    CParticle* previousPriority;    // 428
    CParticle* nextPriority;        // 432
    CParticle* previousRender;      // 436
    CParticle* nextRender;          // 440
    char bytes444[8];
    // 452: virtual table

    CParticle();
    virtual ~CParticle();
    virtual void Virtual16();
    virtual void Virtual24();
    virtual void Virtual32();
    virtual void Virtual40();
    virtual void Virtual48();
    virtual void Virtual56();
    virtual void Virtual64();
    virtual void Render();
    virtual void Advance(float time);
    virtual void Remove();
    virtual void Delete();
    virtual void CheckRemove();
    virtual void Spawn(const CSpawnParticle& spawn);
    virtual void Virtual120();
    virtual void Virtual128();
    virtual CActor* GetActorFromRoot() const;

    void UpdateEffectiveTime() __asm__("UpdateEffectiveTime__9CParticleFv");
    int CountSiblings() const __asm__("CountSiblings__9CParticleCFv");

    float GetEffectiveTime() {
        if (effectiveTime < 0.0f)
            UpdateEffectiveTime();
        return effectiveTime;
    }
    float GetMaxTime() const { return definition->maxTime; }
    float GetTimeToDeath() {
        float maxTime = definition->maxTime;
        return maxTime - GetEffectiveTime();
    }
    float GetTimeRatio() {
        float maxTime = definition->maxTime;
        if (maxTime == 0.0f)
            return 0.0f;
        return GetEffectiveTime() / maxTime;
    }
    Vector3 GetPosition() const { return position; }
    bool IsSet(unsigned int mask) const {
        bool set = true;
        if (!(flags & mask))
            set = false;
        return set;
    }
    bool IsEmitter() const { return IsSet(1); }
    bool IsSimpleEmitter() const { return IsSet(2); }
    bool IsAlive() const { return IsSet(0x40000000); }
    bool IsProtected() const { return IsSet(0x400000); }
    bool IsLeavingRender() const { return IsSet(0x800000); }
    CParticle* PreviousPriority() const { return previousPriority; }
    CParticle* NextRender() const { return nextRender; }
    void LinkPriorityAfter(CParticle& previous) {
        previous.nextPriority = this;
        previousPriority = &previous;
    }
    void LinkRenderAfter(CParticle& previous) {
        previous.nextRender = this;
        previousRender = &previous;
    }
    void RemoveFromRender() {
        if (nextRender)
            nextRender->previousRender = previousRender;
        if (previousRender)
            previousRender->nextRender = nextRender;
        nextRender = 0;
        previousRender = 0;
    }
};
class CEmit : public CParticle {
public:
    char bytes456[32];
    CEmitDef* emitDefinition;       // 488
    char bytes492[16];
    int particleCount;              // 508
    char bytes512[24];

    CEmit();
    void DelayEmission(float time) __asm__("fn_8008DC20");
};
class CEmitSimple : public CEmit {
public:
    char bytes536[24];

    CEmitSimple();
    int KillForPriority(int keepOne) __asm__("fn_8012B40C");
};

// Marks the used slots of a buffer. `highest` is the last slot in use, or -1.
struct SlotBits {
    int* first;
    int* last;
    int highest;
    int Highest() const { return highest; }
    void Shrink() {
        if (highest == -1)
            return;
        int* word = first + (highest >> 5);
        while (*word == 0 && word >= first)
            --word;
        if (word < first) {
            highest = -1;
        } else {
            unsigned int mask = 0x80000000;
            int bit = 31;
            while (!(*word & mask)) {
                mask >>= 1;
                --bit;
            }
            highest = (reinterpret_cast<char*>(word) - reinterpret_cast<char*>(first)) * 8 + bit;
        }
    }
    void Set(int slot, int count) {
        if (slot > highest)
            highest = slot;
        int* word = first + (slot >> 5);
        int mask = 1 << (slot & 31);
        do {
            if (mask == 0) {
                mask = 1;
                ++word;
            }
            *word |= mask;
            mask <<= 1;
        } while (--count > 0);
    }
    void Clear(int slot, int count) {
        int* word = first + (slot >> 5);
        int mask = 1 << (slot & 31);
        do {
            if (mask == 0) {
                mask = 1;
                ++word;
            }
            *word &= ~mask;
            mask <<= 1;
        } while (--count > 0);
    }
};

struct ParticleBuffer {
    char bytes[456];
};
struct EmitterBuffer {
    char bytes[560];
};
struct SimpleBuffer {
    char bytes[632];
};
struct TrailBuffer {
    char bytes[192];
};

// CParticleSystemMemory: particles grow from the bottom of the buffer, emitters from the top.
class CParticleSystemMemory {
public:
    unsigned int guard0;
    CParticleSystem* users[40];      // 4
    int userCount;                  // 164
    int ownsBuffer;                 // 168
    int bufferSize;                 // 172
    int allowHeap;                  // 176
    int particlesFree;              // 180
    int emittersFree;               // 184
    int size;                       // 188
    char* buffer;                   // 192
    char* bottom;                   // 196
    char* top;                      // 200
    char* bottom2;                  // 204
    char* top2;                     // 208
    SlotBits low;                   // 212
    SlotBits high;                  // 224
    SlotBits low2;                  // 236
    SlotBits high2;                 // 248
    int counts260;
    int particleCount;              // 264
    int emitterCount;               // 268
    int simpleEmitterCount;         // 272
    int counts276, counts280, counts284;
    unsigned int guard288;

    CParticleSystemMemory();
    ~CParticleSystemMemory();
    CParticle* NewParticle(int useTop) __asm__("NewEmitterSimple__21CParticleSystemMemoryFv");
    CEmit* NewEmitter() __asm__("fn_800A3CE4");
    CEmitSimple* NewEmitterSimple() __asm__("NewEmitter__21CParticleSystemMemoryFv");
    void Delete(CParticle* particle) __asm__("fn_800A42B4");
    void Delete(CEmit* emitter) __asm__("fn_800A4420");
    void Delete(CEmitSimple* emitter) __asm__("fn_800A48FC");
    char* GetBuffer() __asm__("fn_800A4660");
    int AddUser(CParticleSystem* system) __asm__("fn_800A4734");
    void RemoveUser(CParticleSystem* system) __asm__("fn_800A4824");
    bool IsActive() const { return buffer != 0; }
    void LowEnd(void*& end) {
        int slot = low.Highest();
        if (slot == -1)
            end = bottom;
        else
            end = reinterpret_cast<ParticleBuffer*>(bottom) + slot + 1;
    }
    EmitterBuffer* TopAt(int count) { return reinterpret_cast<EmitterBuffer*>(top) - count; }
    void HighStart(void*& start) {
        int slot = high.Highest();
        if (slot == -1)
            start = top;
        else
            start = TopAt(slot + 1);
    }
    int LowSlot(void* place) {
        return static_cast<unsigned int>(static_cast<char*>(place) - bottom) / sizeof(ParticleBuffer);
    }
    int HighSlot(void* place) {
        return static_cast<unsigned int>(top - static_cast<char*>(place)) / sizeof(EmitterBuffer) - 1;
    }
};

// One sprite or model of a frame, sorted by depth and texture before it is drawn.
struct RenderEntry {
    RenderEntry* next;
    int word4;
    Matrix4 matrix;                 // 8
    union {
        unsigned int color;         // 72
        unsigned char rgba[4];
    };
    Vector2 corners[4];             // 76
    CParticle* particle;             // 108
    int flags;                      // 112
    int word116;
    int BlendMode() const { return flags & 7; }
    bool IsModel() const { return (flags & 16) != 0; }
};
struct SortEntry {
    RenderEntry* entry;
    float distance;
};
struct IndexEntry {
    RenderEntry* head;
    RenderEntry* tail;
};
struct ListLink {
    ListLink* next;
    ListLink* previous;
    int value;                      // 8
};
struct ListIterator {
    ListLink* position;
    int operator*() const { return position->value; }
    ListIterator& operator++() {
        position = position->next;
        return *this;
    }
    bool operator!=(const ListIterator& other) const {
        bool different = true;
        if (position == other.position)
            different = false;
        return different;
    }
};
struct IntList {
    int words[5];
};
struct LoadParticle {
    char bytes0[140];
    x_std::vector<void*> textures;  // 140
    int geometries;                 // 156
};

class CRenderParticleTable {
public:
    int count;
    x_std::vector<RenderEntry> entries;     // 4
    IntList models;                 // 20
    x_std::vector<IndexEntry> index; // 40
    CParticleSystem* system;         // 56
    SortEntry* sortArray;           // 60
    SortEntry* sortEnd;             // 64
    int sortCount;                  // 68
    float nearest;                  // 72
    float scale;                    // 76
    int firstIndex;                 // 80
    int lastIndex;                  // 84
    unsigned int SortedCount() const {
        return static_cast<unsigned int>(reinterpret_cast<char*>(sortEnd) - reinterpret_cast<char*>(sortArray)) /
               sizeof(SortEntry);
    }
    void Clear() __asm__("fn_800A49EC");
    void Render3DParticles() __asm__("fn_800A5220");
    void SortParticleRenderTable(const Vector3& view, int method) __asm__("fn_800A5728");
};

// The parts of the level and camera that are used here.
class view {
public:
    enum system { V_WORLD, V_CAMERA };
    void ConvertPoint(system destination, Vector3& result, system source, const Vector3& point)
        __asm__("ConvertPoint__4viewQ24view6systemR7vector3T1RC7vector3");
    void GetXFOV(float& angle) const __asm__("GetXFOV__C4viewRf");
    void GetYFOV(float& angle) const __asm__("GetYFOV__C4viewRf");
    void GetZLimits(float& nearZ, float& farZ) const __asm__("GetZLimits__C4viewRfT1");
    void GetMatrix(Matrix4* matrix) const __asm__("GetMatrix__C4viewP7matrix4");
    void GetPosition(Vector3& position) const __asm__("GetPosition__C4viewR7vector3");
};
#define VIRTUAL_10(n)                                                                                                  \
    virtual void Virtual##n##0();                                                                                      \
    virtual void Virtual##n##1();                                                                                      \
    virtual void Virtual##n##2();                                                                                      \
    virtual void Virtual##n##3();                                                                                      \
    virtual void Virtual##n##4();                                                                                      \
    virtual void Virtual##n##5();                                                                                      \
    virtual void Virtual##n##6();                                                                                      \
    virtual void Virtual##n##7();                                                                                      \
    virtual void Virtual##n##8();                                                                                      \
    virtual void Virtual##n##9();
class CCamera {
public:
    char bytes0[50];
    unsigned char isMatrixOld;      // 50
    char bytes51[73];
    CActor* parent;                 // 124
    char bytes128[480];
    // 608: virtual table

    VIRTUAL_10(0)
    VIRTUAL_10(1)
    VIRTUAL_10(2)
    VIRTUAL_10(3)
    VIRTUAL_10(4)
    VIRTUAL_10(5)
    VIRTUAL_10(6)
    VIRTUAL_10(7)
    VIRTUAL_10(8)
    virtual void Virtual90();
    virtual void Virtual91();
    virtual void Virtual92();
    virtual void Virtual93();
    virtual void Virtual94();
    virtual void Virtual95();
    virtual void UpdateMatrix(const Matrix4* parentMatrix);
};
class CLevelCamera : public CCamera {
public:
    int word612;
    view m_View;                    // 616

    // The view, with a current matrix
    view* View() {
        if (isMatrixOld) {
            UpdateMatrix(parent ? parent->Refresh() : 0);
            isMatrixOld = 0;
        }
        return &m_View;
    }
};
class CLevel {
public:
    char bytes0[364];
    CLevelCamera* camera;           // 364
    view* View() { return camera->View(); }
};
class CGame {
public:
    char bytes0[184];
    unsigned int renderFlags;       // 184
    float alpha;                    // 188
    unsigned int color;             // 192
    void LogWarning(const char* format, ...) __asm__("LogWarning__5CGameFPCce");
};
extern CGame* _g_Game;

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
    Vector3 collisionPoint;         // 17032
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
    void Advance();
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
    float MaxParticles() const STRIPPED_BY_LINKER;
    void RenderOneTable();
    void SortParticleRenderTable(int method);

    void SpawnPrioritySetDeclineRange(int priority, int start, int end) {
        declineStart[priority] = start;
        declineRange[priority] = end - start;
    }
    bool IsFull() const { return count + reserved >= static_cast<int>(maxParticles); }
};

#endif
