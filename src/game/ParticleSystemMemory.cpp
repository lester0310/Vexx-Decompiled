// CParticleSystemMemory: the shared buffer that particles and emitters are taken from (0x800A35FC - 0x800A49EC).
// INFERRED: the file name, from the class.
#include "game/swoosh_particles_types.hpp"

extern "C" {
void* __nw__FUi(unsigned int size);
void* __nwa__FUi(unsigned int size);
void __builtin_delete(void* memory);
void* __ct__9CParticleFv(void* self);
void* __ct__5CEmitFv(void* self);
void* __ct__11CEmitSimpleFv(void* self);
void __dl__19CGameClassAllocatorPv(void* memory);
void __dt_t8safe_ptr1Z6CActor(void* self, int flags);
void* ShapeData__5CEmitFv(void* self);
void __dt__9CParticleFv(void* self, int flags);
void __dt__11CEmitSimpleFv(void* self, int flags);
void* UpdateHighestBitUsed__24CParticleSystemMemoryMapFi(CParticleSystemMemory* self);
extern const float lbl_80265A24;
extern char _5CEmit_virtual_table[];

void ClearMemoryMap__24CParticleSystemMemoryMapFv(SlotBits* self);
int FindBuffer__24CParticleSystemMemoryMapFi(int* first, int* last);

inline void setMemoryMap(SlotBits* map, char* memory, int count) {
    int words = count / 32;
    map->first = reinterpret_cast<int*>(memory);
    map->last = reinterpret_cast<int*>(memory) + words;
    ClearMemoryMap__24CParticleSystemMemoryMapFv(map);
}

// Constants that no function here reads: they belong to the inline functions in x_debug.hpp and to debug functions
// that the original linker removed (they printed the memory map). The same holds for the ones after SetMemoryBuffer__21CParticleSystemMemoryFPcif.
// The last two constants of ParticleSystem.cpp. They are here because the compiler puts them in front of others in that file.
extern const double lbl_80265908 = 4503599627370496.0;  // converts a whole number; nothing reads it
extern const float lbl_80265910 = 0.0f;                 // read by CParticleSystem::DetermineFrameRateCullDistance
// The constants of this file begin here. The attribute gives the retail address, a multiple of 8; a port can drop it.
extern const char lbl_80265918[] __attribute__((aligned(8))) = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_80265944[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_80265960[] = "Filename not saved in release builds.";
extern const char lbl_80265988[] = "%d:%s\n";

// SetMemoryBuffer
// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
void SetMemoryBuffer__21CParticleSystemMemoryFPcif(CParticleSystemMemory* self, char* buffer, int size, float share) {
    int room = size - 8;
    share *= static_cast<float>(room);
    int bytes = static_cast<int>(share);
    if (bytes & 3)
        bytes += 4 - bytes % 4;
    self->size = size;
    self->top = buffer + (room + 4);
    self->buffer = buffer;
    self->bottom2 = buffer + 4;
    self->top2 = self->top - bytes;
    self->bottom = self->top2;
    int simpleSlots = static_cast<unsigned int>(self->top2 - self->bottom2) / 632;
    simpleSlots = (simpleSlots + 31) / 32 * 32;
    setMemoryMap(&self->low2, self->bottom2, simpleSlots);
    self->bottom2 += simpleSlots / 8;
    int trailsSlots = static_cast<unsigned int>(self->top2 - self->bottom2) / 192;
    trailsSlots = (trailsSlots + 31) / 32 * 32;
    self->top2 -= trailsSlots / 8;
    setMemoryMap(&self->high2, self->top2, trailsSlots);
    int particlesSlots = static_cast<unsigned int>(self->top - self->bottom) / 456;
    particlesSlots = (particlesSlots + 31) / 32 * 32;
    setMemoryMap(&self->low, self->bottom, particlesSlots);
    self->bottom += particlesSlots / 8;
    int emittersSlots = static_cast<unsigned int>(self->top - self->bottom) / 560;
    emittersSlots = (emittersSlots + 31) / 32 * 32;
    self->top -= emittersSlots / 8;
    SlotBits* high = &self->high;
    setMemoryMap(high, self->top, emittersSlots);
    self->guard0 = 0xBEEFCACE;
    self->guard288 = 0xBEEFCACE;
    *reinterpret_cast<unsigned int*>(self->buffer) = 0xBEEFCACE;
    *high->last = 0xBEEFCACE;
}

extern const double lbl_80265998 = 4503599627370496.0;
extern const float lbl_802659A0 = 58.0f;
extern const char lbl_802659A4[] = "Particle memory map: ";
extern const char lbl_802659BC[] = "Emitter memory map : ";
extern const char lbl_802659D4[] = "MemoryGraph      : %s\n";
extern const char lbl_802659EC[] = "\n";
extern const double lbl_802659F0 = 4503599627370496.0;
extern const float lbl_802659F8 = 100.0f;
extern const char lbl_802659FC[] = "Blocking on an async load for CRC=%x.\n";

// NewBuffer
void* NewBuffer__21CParticleSystemMemoryFi(CParticleSystemMemory* self) {
    if (!self->IsActive() || !self->particlesFree)
        return 0;
    SlotBits& low = self->low;
    int slot = FindBuffer__24CParticleSystemMemoryMapFi(low.first, low.last);
    if (slot < 0)
        return 0;
    if (slot > low.highest) {
        void* end = reinterpret_cast<ParticleBuffer*>(self->bottom) + slot + 1;
        void* limit;
        self->HighStart(limit);
        if (end > limit) {
            self->high.Shrink();
            self->HighStart(limit);
            if (end > limit)
                return 0;
        }
    }
    self->low.Set(slot, 1);
    ++self->particleCount;
    return reinterpret_cast<ParticleBuffer*>(self->bottom) + slot;
}

void* NewParticle__21CParticleSystemMemoryFi(CParticleSystemMemory* self, int useTop) {
    if (!self->IsActive() || !self->particlesFree)
        return 0;
    void* memory;
    SlotBits& low = self->low;
    int slot = FindBuffer__24CParticleSystemMemoryMapFi(low.first, low.last);
    if (slot < 0) {
        if (self->allowHeap)
            return __ct__9CParticleFv(__nw__FUi(456));
        self->particlesFree = 0;
        return 0;
    }
    if (slot > low.highest) {
        void* end = reinterpret_cast<ParticleBuffer*>(self->bottom) + slot + 1;
        void* limit;
        self->HighStart(limit);
        if (end > limit) {
            self->high.Shrink();
            self->HighStart(limit);
            if (end > limit) {
                if (useTop) {
                    memory = UpdateHighestBitUsed__24CParticleSystemMemoryMapFi(self);
                    if (memory) {
                        ++self->emitterCount;
                        __ct__9CParticleFv(operator new(456, static_cast<x_std_PlacementNewDummy*>(memory)));
                    }
                    return memory;
                }
                if (self->allowHeap)
                    return __ct__9CParticleFv(__nw__FUi(456));
                return 0;
            }
        }
    }
    self->low.Set(slot, 1);
    memory = reinterpret_cast<ParticleBuffer*>(self->bottom) + slot;
    ++self->particleCount;
    __ct__9CParticleFv(operator new(456, static_cast<x_std_PlacementNewDummy*>(memory)));
    return memory;
}

inline void* newTopBuffer(CParticleSystemMemory* self) {
    if (!self->IsActive())
        return 0;
    SlotBits& high = self->high;
    int slot = FindBuffer__24CParticleSystemMemoryMapFi(high.first, high.last);
    if (slot < 0)
        return 0;
    if (slot > high.highest) {
        void* end;
        self->LowEnd(end);
        void* limit = self->TopAt(slot + 1);
        if (end > limit) {
            self->low.Shrink();
            self->LowEnd(end);
            if (end > limit)
                return 0;
        }
    }
    self->high.Set(slot, 1);
    return self->TopAt(slot + 1);
}

// NewEmitter
void* NewEmitter__21CParticleSystemMemoryFv(CParticleSystemMemory* self) {
    if (!self->IsActive() || !self->emittersFree)
        return 0;
    void* memory = newTopBuffer(self);
    if (!memory) {
        if (self->allowHeap)
            return __ct__5CEmitFv(__nw__FUi(536));
        self->emittersFree = 0;
        return 0;
    }
    ++self->emitterCount;
    __ct__5CEmitFv(operator new(536, static_cast<x_std_PlacementNewDummy*>(memory)));
    return memory;
}

void* NewEmitterSimple__21CParticleSystemMemoryFv(CParticleSystemMemory* self) {
    if (!self->IsActive() || !self->emittersFree)
        return 0;
    void* memory = newTopBuffer(self);
    if (!memory) {
        if (self->allowHeap)
            return __ct__11CEmitSimpleFv(__nw__FUi(560));
        self->emittersFree = 0;
        return 0;
    }
    ++self->simpleEmitterCount;
    __ct__11CEmitSimpleFv(operator new(560, static_cast<x_std_PlacementNewDummy*>(memory)));
    return memory;
}

// DeleteBuffer
void DeleteBuffer__21CParticleSystemMemoryFPUci(CParticleSystemMemory* self, void* buffer) {
    self->particlesFree = 1;
    self->emittersFree = 1;
    if (buffer < self->bottom || buffer > self->top) {
        __builtin_delete(buffer);
        return;
    }
    int slot = self->LowSlot(buffer);
    if (slot > self->low.highest) {
        self->high.Clear(self->HighSlot(buffer), 1);
        --self->emitterCount;
    } else {
        self->low.Clear(slot, 1);
        --self->particleCount;
    }
}

// Delete(CParticle*)
void Delete__21CParticleSystemMemoryFP9CParticle(CParticleSystemMemory* self, CParticle* particle) {
    self->particlesFree = 1;
    self->emittersFree = 1;
    if (static_cast<void*>(particle) < self->bottom || static_cast<void*>(particle) > self->top) {
        delete particle;
        return;
    }
    __dt__9CParticleFv(particle, 2);
    int slot = self->LowSlot(particle);
    if (slot > self->low.highest) {
        self->high.Clear(self->HighSlot(particle), 1);
        --self->emitterCount;
    } else {
        self->low.Clear(slot, 1);
        --self->particleCount;
    }
}

// Delete(CEmit*)
void Delete__21CParticleSystemMemoryFP5CEmit(CParticleSystemMemory* self, CParticle* particle) {
    self->particlesFree = 1;
    self->emittersFree = 1;
    if (static_cast<void*>(particle) < self->bottom || static_cast<void*>(particle) > self->top) {
        delete particle;
        return;
    }
    *reinterpret_cast<const char**>(reinterpret_cast<char*>(particle) + 452) = _5CEmit_virtual_table;
    __dl__19CGameClassAllocatorPv(ShapeData__5CEmitFv(particle));
    __dt_t8safe_ptr1Z6CActor(reinterpret_cast<char*>(particle) + 464, 2);
    __dt__9CParticleFv(particle, 2);
    self->high.Clear(self->HighSlot(particle), 1);
    --self->emitterCount;
}

// ClearMemoryMap
void ClearMemoryMap__24CParticleSystemMemoryMapFv(SlotBits* self) {
    for (int* word = self->first; word < self->last; ++word)
        *word = 0;
    self->highest = -1;
}

int FindBuffer__24CParticleSystemMemoryMapFi(int* first, int* last) {
    int* word = first;
    while (*word == -1 && word < last)
        ++word;
    if (word >= last)
        return -1;
    int bits = *word;
    int mask = 1;
    int bit = 0;
    while (bits & mask) {
        mask <<= 1;
        ++bit;
    }
    return (reinterpret_cast<char*>(word) - reinterpret_cast<char*>(first)) * 8 + bit;
}

CParticleSystemMemory* __ct__21CParticleSystemMemoryFv(CParticleSystemMemory* self) {
    self->allowHeap = 0;
    self->ownsBuffer = 0;
    self->bufferSize = 0;
    self->userCount = 0;
    self->particlesFree = 1;
    self->emittersFree = 1;
    self->size = 0;
    self->buffer = 0;
    self->bottom = 0;
    self->top = 0;
    self->bottom2 = 0;
    self->top2 = 0;
    self->counts260 = 0;
    self->particleCount = 0;
    self->emitterCount = 0;
    self->simpleEmitterCount = 0;
    self->counts276 = 0;
    self->counts280 = 0;
    self->counts284 = 0;
    return self;
}

void __dt__21CParticleSystemMemoryFv(CParticleSystemMemory* self, int flags) {
    if (flags & 1)
        __builtin_delete(self);
}

char* GetBuffer__21CParticleSystemMemoryFv(CParticleSystemMemory* self) { return self->buffer; }

// GetMemoryBufferRequirement
int GetMemoryBufferRequirement__21CParticleSystemMemoryFiiii(int particles, int emitters, int simple, int trails) {
    unsigned int low = particles * 456 + emitters * 560;
    unsigned int high = simple * 632 + trails * 192;
    int particleBits = low / 456;
    int emitterBits = low / 560;
    int simpleBits = high / 632;
    int trailBits = high / 192;
    return low + high + ((particleBits + 31) >> 5) * 4 + ((emitterBits + 31) >> 5) * 4 +
           ((simpleBits + 31) >> 5) * 4 + ((trailBits + 31) >> 5) * 4 + 8;
}

// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
void SetBufferSize__21CParticleSystemMemoryFi(CParticleSystemMemory* self, int size) {
    if (size > 0) {
        self->bufferSize = size;
        self->ownsBuffer = 1;
    } else {
        self->ownsBuffer = 0;
        self->bufferSize = 0;
    }
}

// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
int AddUser__21CParticleSystemMemoryFP15CParticleSystem(CParticleSystemMemory* self, CParticleSystem* system) {
    int first = 0;
    int found = 0;
    int i;
    for (i = 0; i < self->userCount; ++i) {
        if (self->users[i] == system)
            found = 1;
    }
    if (!found) {
        if (self->userCount > 39)
            return 0;
        self->users[i] = system;
        ++self->userCount;
        if (self->userCount == 1)
            first = 1;
    }
    if (first & self->ownsBuffer) {
        char* buffer = static_cast<char*>(__nwa__FUi((self->bufferSize + 3) & ~3));
        if (!buffer)
            return 0;
        SetMemoryBuffer__21CParticleSystemMemoryFPcif(self, buffer, (self->bufferSize + 3) & ~3, lbl_80265A24);
    }
    return 1;
}

// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
void RemoveUser__21CParticleSystemMemoryFP15CParticleSystem(CParticleSystemMemory* self, CParticleSystem* system) {
    int last = 0;
    int found = 0;
    int i;
    for (i = 0; i < self->userCount; ++i) {
        if (self->users[i] == system) {
            found = 1;
            break;
        }
    }
    if (found) {
        for (; i < self->userCount; ++i)
            self->users[i] = self->users[i + 1];
        --self->userCount;
        if (self->userCount == 0)
            last = 1;
    }
    if (last) {
        char* buffer = self->buffer;
        self->buffer = 0;
        __builtin_delete(buffer);
    }
}

// Delete(CEmitSimple*)
void Delete__21CParticleSystemMemoryFP11CEmitSimple(CParticleSystemMemory* self, CParticle* particle) {
    self->emittersFree = 1;
    if (static_cast<void*>(particle) < self->bottom || static_cast<void*>(particle) > self->top) {
        delete particle;
        return;
    }
    __dt__11CEmitSimpleFv(particle, 2);
    self->high.Clear(self->HighSlot(particle), 1);
    --self->simpleEmitterCount;
}
}

// Defined last, where retail has it. AddUser__21CParticleSystemMemoryFP15CParticleSystem reads it.
extern const float lbl_80265A24 = 1.0f;
