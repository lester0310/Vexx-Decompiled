// Vexx (GJXP51) - effect
// INFERRED: the file name, from the class.
// Range: 0x8012A6E8 - 0x8012AEDC (2036 bytes, 4 functions). Built with -mps-float. Owns .rodata 0x8026F698-0x8026F744.

#include "game/emit_def.hpp"

extern "C" {
extern void __t8safe_ptr1Z6CActor(void*);
extern void link__t8safe_ptr1Z6CActorP6CActor(void*, int);
extern void safe_safe_ptr_actor_dtor(void*, int);
}

extern "C" {
void clear__Q25x_std54list_11CEffectItem_Q25x_std24allocator_11CEffectItem__Fv(CEffectItemList*);  // clear
// Strings of the inline functions in x_debug.hpp, not used in this build
extern const char lbl_8026F698[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_8026F6C4[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_8026F6E0[] = "Filename not saved in release builds.";
extern const char lbl_8026F708[] = "_simpleadd";  // is added to the name of an emitter that uses simple particles
}

typedef float PairedFloat __attribute__((mode(PS)));

extern "C" {
    extern void spawn_vars_init(void*) __asm__("Clear__18CSpawnParticleVarsFv");
    extern void Clear__14CSpawnParticleFf(void*, float);
}

struct SpawnActorPtr {
    int words[3];
    SpawnActorPtr() {
        __t8safe_ptr1Z6CActor(this);
    }
    ~SpawnActorPtr() {
        safe_safe_ptr_actor_dtor(this, 2);
    }
    SpawnActorPtr& operator=(const SpawnActorPtr& other) __asm__("__as__t8safe_ptr1Z6CActorRCt8safe_ptr1Z6CActor");
    void Clear() {
        link__t8safe_ptr1Z6CActorP6CActor(this, 0);
    }
};

struct SpawnVars {
    int field0;
    int field4;
    SpawnActorPtr actor;
    int field14;
    int field18;
    int field1C;
    SpawnVars() {}
    void Clear() {
        field0 = 0;
        field4 = 0;
        actor.Clear();
        field18 = 0;
        field1C = 0;
    }
};

struct SpawnMatrix {
    union {
        float m[4][4];
        PairedFloat ps[8];
    };
    SpawnMatrix() {}
    SpawnMatrix(PairedFloat p0, PairedFloat p1, PairedFloat p2, PairedFloat p3, PairedFloat p4, PairedFloat p5, PairedFloat p6, PairedFloat p7) {
        ps[0] = p0;
        ps[1] = p1;
        ps[2] = p2;
        ps[3] = p3;
        ps[4] = p4;
        ps[5] = p5;
        ps[6] = p6;
        ps[7] = p7;
    }
};

static inline SpawnMatrix MulAffine(const SpawnMatrix& a, const SpawnMatrix& b) {
    return SpawnMatrix(
    __builtin_ps_madds0(a.ps[4], b.ps[1], __builtin_ps_madds1(a.ps[2], b.ps[0], __builtin_ps_muls0(a.ps[0], b.ps[0]))),
    __builtin_ps_madds0(a.ps[5], b.ps[1], __builtin_ps_madds1(a.ps[3], b.ps[0], __builtin_ps_muls0(a.ps[1], b.ps[0]))),
    __builtin_ps_madds0(a.ps[4], b.ps[3], __builtin_ps_madds1(a.ps[2], b.ps[2], __builtin_ps_muls0(a.ps[0], b.ps[2]))),
    __builtin_ps_madds0(a.ps[5], b.ps[3], __builtin_ps_madds1(a.ps[3], b.ps[2], __builtin_ps_muls0(a.ps[1], b.ps[2]))),
    __builtin_ps_madds0(a.ps[4], b.ps[5], __builtin_ps_madds1(a.ps[2], b.ps[4], __builtin_ps_muls0(a.ps[0], b.ps[4]))),
    __builtin_ps_madds0(a.ps[5], b.ps[5], __builtin_ps_madds1(a.ps[3], b.ps[4], __builtin_ps_muls0(a.ps[1], b.ps[4]))),
    __builtin_ps_madds0(a.ps[4], b.ps[7], __builtin_ps_madds1(a.ps[2], b.ps[6], __builtin_ps_madds0(a.ps[0], b.ps[6], a.ps[6]))),
    __builtin_ps_madds0(a.ps[5], b.ps[7], __builtin_ps_madds1(a.ps[3], b.ps[6], __builtin_ps_madds0(a.ps[1], b.ps[6], a.ps[7]))));
}

// The parts of CParticle and CEmit that this file uses
class SpawnedParticle {
public:
    int HasFlag(unsigned int mask) const { return (flags & mask) ? 1 : 0; }

    char unknown0[8];
    unsigned int flags;    // 8
    char unknown12[176];
    int gameSpecificData;  // 188
    char unknown192[260];
    // 452: the method table
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Advance(float time);
};
class SpawnedEmitter : public SpawnedParticle {
public:
    char unknown456[56];
    float cullRadius;      // 512
};

struct SpawnSystem {
    void* effects;
    float time;
};

struct SpawnParams {
    int hash;
    CEmitDef* def;
    SpawnedParticle* parent;
    SpawnSystem* system;
    float time;
    float field14;
    unsigned int count;
    int hasMatrix;
    SpawnMatrix matrix;
    int field60;
    int field64;
    int field68;
    SpawnVars vars;
    int field8C;
    SpawnParams() {
        spawn_vars_init(&vars);
        Clear__14CSpawnParticleFf(this, 0.0f);
    }
    float Time() const {
        return time;
    }
    void SetHasMatrix(int v) {
        hasMatrix = v;
    }
    void SetField60(int v) {
        field60 = v;
    }
    void SetField8C(int v) {
        field8C = v;
    }
    void SetField14(float v) {
        field14 = v;
    }
};

struct SpawnItem {
    int hash;
    CEmitDef* def;
    int hasMatrix;
    int padC;
    SpawnMatrix matrix;
};

struct SpawnNode {
    SpawnNode* next;
    SpawnNode* prev;
    SpawnItem item;
};

struct SpawnIter {
    SpawnNode* node;
    SpawnIter() {}
    int operator==(const SpawnIter& o) const { return node == o.node; }
    int operator!=(const SpawnIter& o) const { return (node != o.node) ? 1 : 0; }
    SpawnIter& operator++() { node = node->next; return *this; }
    SpawnItem& operator*() const { return node->item; }
};

extern "C" {
    extern SpawnIter spawn_items_begin(void*, ...) __asm__("safe_list_effect_item_begin");
    extern SpawnIter spawn_items_end(void*, ...) __asm__("end__Q25x_std54list_11CEffectItem_Q25x_std24allocator_11CEffectItem__Fv");
    extern int IsSet__8CPartDefCFi(void*, int);
    extern int IsSet__8CEmitDefCFi(void*, unsigned int);
    extern CEffect* find_effect(void*, CStringHash) __asm__("FindEffect__10CEffectSysF11CStringHash");
    extern SpawnedParticle* spawn_particle(SpawnSystem*, const SpawnParams&) __asm__("Spawn__15CParticleSystemFRC14CSpawnParticle");

// 0x8012A6E8 (1784 bytes): CEffect::Spawn — spawn one particle per effect item.
// The first one becomes the root (it takes the caller's parent, matrix and vars);
// the others are parented to it. Returns the root, or 0.
SpawnedParticle* Spawn__7CEffectFP15CParticleSystemfiRC7matrix4P9CParticleUiPC18CSpawnParticleVars(CEffect* self, SpawnSystem* system, float time, int hasMatrix, const SpawnMatrix& matrix, SpawnedParticle* parent, unsigned int count, const SpawnVars* vars) {
    SpawnParams root;
    int index = 0;
    int isFirst = 1;
    SpawnedParticle* result = 0;
    SpawnIter it; for (it = spawn_items_begin(&self->items); it != spawn_items_end(&self->items); ++it) {
        SpawnItem& item = *it;
        SpawnParams spawn;
        if (isFirst) {
            spawn.parent = parent;
            spawn.count = count;
            if (vars != 0) {
                spawn.vars = *vars;
            } else {
                spawn.vars.Clear();
            }
            spawn.SetHasMatrix(1);
            if (hasMatrix) {
                if (item.hasMatrix) {
                    spawn.matrix = MulAffine(matrix, item.matrix);
                } else {
                    spawn.matrix = matrix;
                }
            } else if (item.hasMatrix) {
                spawn.matrix = item.matrix;
            } else {
                spawn.SetHasMatrix(0);
            }
            if (self->itemCount > 1) spawn.SetField60(1);
        } else {
            spawn.parent = result;
            spawn.count = index;
            spawn.vars.field1C = result->gameSpecificData;
            if (item.hasMatrix) {
                spawn.SetHasMatrix(1);
                spawn.matrix = item.matrix;
            } else {
                spawn.SetHasMatrix(0);
            }
        }
        if (time < 0.0f) {
            spawn.time = system->time;
        } else {
            spawn.time = time;
        }
        spawn.hash = item.hash;
        spawn.def = item.def;
        spawn.system = system;
        spawn.field68 = IsSet__8CPartDefCFi((void*)item.hash, 1);
        spawn.SetField8C(0);
        if (spawn.def != 0) {
            spawn.field14 = spawn.def->firstDelay;
            if (spawn.def->effect == 0) {
                CStringHash name = spawn.def->effectName;
                CStringHash simpleName = spawn.def->simpleEffectName;
                if (IsSet__8CEmitDefCFi(spawn.def, 2)) {
                    CEmitDef* def = spawn.def;
                    def->effect = find_effect(system->effects, simpleName);
                } else {
                    CEmitDef* def = spawn.def;
                    def->effect = find_effect(system->effects, name);
                }
            }
        } else {
            spawn.SetField14(0.0f);
        }
        SpawnedParticle* particle = spawn_particle(system, spawn);
        if (particle == 0) break;
        if (isFirst) {
            result = particle;
            isFirst = 0;
            root = spawn;
        } else {
            index++;
        }
    }
    if (result != 0) {
        result->Advance(root.Time());
        if (result->HasFlag(1)) static_cast<SpawnedEmitter*>(result)->cullRadius = self->cullRadius;
    }
    return result;
}
}

// 0x8012ADE0 (72 bytes)
CEffect::CEffect() : name(0) { Clear(); }

// 0x8012AE28 (60 bytes)
void CEffect::AddEffectItem(const CEffectItem& item) {
    items.push_back(item);
    itemCount++;
}

// String of the inline functions that wait for a resource; not used in this build
extern "C" const char lbl_8026F718[] = "Blocking on an async load for CRC=%x.\n";

// 0x8012AE64 (120 bytes)
void CEffect::Clear() {
    itemCount = 0;
    clear__Q25x_std54list_11CEffectItem_Q25x_std24allocator_11CEffectItem__Fv(&items);
    name = x_std::string();
    cullRadius = 0.0f;
}
