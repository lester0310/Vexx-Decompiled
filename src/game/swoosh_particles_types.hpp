#ifndef GAME_SWOOSH_PARTICLES_TYPES_HPP
#define GAME_SWOOSH_PARTICLES_TYPES_HPP
// Types shared by particle_system.cpp, particle_system_memory.cpp and render_particle_table.cpp.

#include "game/x_vector.hpp"

struct Vector3 {
    float x, y, z;
    Vector3() {}
    Vector3(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}
    float LengthSquared() const { return x * x + y * y + z * z; }
};
inline Vector3 operator-(const Vector3& a, const Vector3& b) { return Vector3(a.x - b.x, a.y - b.y, a.z - b.z); }
struct Vector4 {
    float x, y, z, w;
    Vector4() {}
};
struct Matrix4 {
    Vector4 rows[4];
    Matrix4() {}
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
struct ParticleDefinition {
    char bytes0[4];
    const char* name;               // 4
    int priority;                   // 8
    char bytes12[280];
    const char* geometryName;       // 292
    char bytes296[88];
    int renderPriority;             // 384
    char bytes388[60];
    Geometry* geometry;             // 448
};
struct ParticleActor {
    char bytes0[46];
    unsigned char enabled;          // 46
};
struct EmitDefinition;

struct Particle {
    int word0, word4;
    unsigned int flags;             // 8
    char bytes12[4];
    Vector3 position;               // 16
    char bytes28[40];
    ParticleDefinition* definition; // 68
    int word72;
    Particle* parent;               // 76
    char bytes80[340];
    Particle* previousRoot;         // 420
    Particle* nextRoot;             // 424
    Particle* previousPriority;     // 428
    Particle* nextPriority;         // 432
    Particle* previousRender;       // 436
    Particle* nextRender;           // 440
    char bytes444[8];
    VirtualTable* table;            // 452
    Vector3 GetPosition() const { return position; }
    bool IsSimple() const { return (flags & 1) != 0; }
    bool IsEmitter() const { return (flags & 2) != 0; }
    bool IsDead() const { return (flags & 0x40000000) != 0; }
    bool RemoveFromRender() const { return (flags & 0x800000) != 0; }
};
struct Emitter : Particle {
    char bytes456[32];
    EmitDefinition* emitDefinition; // 488
    char bytes492[44];
};
struct SimpleEmitter : Particle {
    char bytes456[104];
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

struct ParticleSystem;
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
struct ParticleMemory {
    unsigned int guard0;
    ParticleSystem* users[40];      // 4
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
    int words76[8];
    Particle* particle;             // 108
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
    IndexEntry() {}
    IndexEntry(RenderEntry* head_, RenderEntry* tail_) : head(head_), tail(tail_) {}
};
struct ListLink {
    ListLink* next;
    ListLink* previous;
    int value;                      // 8
};
struct ListIterator {
    ListLink* position;
    ~ListIterator() {}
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

struct RenderParticleTable {
    int count;
    x_std::vector<RenderEntry> entries;     // 4
    IntList models;                 // 20
    x_std::vector<IndexEntry> index; // 40
    ParticleSystem* system;         // 56
    SortEntry* sortArray;           // 60
    SortEntry* sortEnd;             // 64
    int sortCount;                  // 68
    float nearest;                  // 72
    float scale;                    // 76
    int firstIndex;                 // 80
    int lastIndex;                  // 84
};

struct ParticleSystem {
    void* effects;                  // 0
    float timeStep;                 // 4
    float time;                     // 8
    float frameTime;                // 12
    float float16;
    int limit;                      // 20
    int word24, word28;
    int count;                      // 32
    int word36;
    int reserved;                   // 40
    int word44, word48;
    float float52;
    int warningAge;                 // 56
    float float60, float64;
    int word68, word72;
    int frameRateCulling;           // 76
    float float80, float84;
    float frameRateScale;           // 88
    int word92, word96, word100;
    void* swooshes;                 // 104
    LoadParticle* loader;           // 108
    RenderParticleTable* renderTable;       // 112
    int word116;
};

#endif
