// Vexx (GJXP51) - effect
// INFERRED: the file name, from the class.
// Address: 0x8012A6E8 - 0x8012AEDC, 4 functions.

extern "C" {
extern int m_EmptyData__Q25x_std6string;
extern void Delete__Q25x_std6stringFv(void*);
extern void __t8safe_ptr1Z6CActor(void*);
extern void link__t8safe_ptr1Z6CActorP6CActor(void*, int);
extern void safe_safe_ptr_actor_dtor(void*, int);
}

typedef float PairedFloat __attribute__((mode(PS)));

extern "C" {
    extern void spawn_vars_init(void*) __asm__("fn_80226AA8");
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

struct SpawnName {
    int value;
};

struct SpawnEmitDef {
    char pad0[28];
    float field1C;
    char pad20[20];
    SpawnName effectName;
    SpawnName altEffectName;
    void* effect;
    void SetEffect(void* e) {
        effect = e;
    }
};

struct SpawnedParticle {
    char pad0[8];
    unsigned int flags;
    char padC[176];
    int fieldBC;
    char padC0[260];
    char* vtable;
    char pad1C8[56];
    float field200;
    int HasFlag(unsigned int mask) const {
        return (flags & mask) ? 1 : 0;
    }
};

struct SpawnSystem {
    void* effects;
    float time;
};

struct SpawnParams {
    int hash;
    SpawnEmitDef* def;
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
    SpawnEmitDef* def;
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

struct SpawnEffect {
    int field0;
    unsigned int itemCount;
    char items[20];
    float field1C;
};

struct SpawnPlayCall {
    short delta;
    short pad;
    void (*fn)(void*, float);
};

extern "C" {
    extern SpawnIter spawn_items_begin(void*, ...) __asm__("safe_list_effect_item_begin");
    extern SpawnIter spawn_items_end(void*, ...) __asm__("end__Q25x_std54list_11CEffectItem_Q25x_std24allocator_11CEffectItem__Fv");
    extern int fn_802269FC(void*, int);
    extern int fn_80234880(void*, unsigned int);
    extern void* find_effect(void*, SpawnName) __asm__("FindEffect__10CEffectSysF11CStringHash");
    extern SpawnedParticle* spawn_particle(SpawnSystem*, const SpawnParams&) __asm__("Spawn__15CParticleSystemFRC14CSpawnParticle");

// 0x8012A6E8 (1784 bytes): CEffect::Spawn — spawn one particle per effect item.
// The first one becomes the root (it takes the caller's parent, matrix and vars);
// the others are parented to it. Returns the root, or 0.
SpawnedParticle* Spawn__7CEffectFP15CParticleSystemfiRC7matrix4P9CParticleUiPC18CSpawnParticleVars(SpawnEffect* self, SpawnSystem* system, float time, int hasMatrix, const SpawnMatrix& matrix, SpawnedParticle* parent, unsigned int count, const SpawnVars* vars) {
    SpawnParams root;
    int index = 0;
    int isFirst = 1;
    SpawnedParticle* result = 0;
    SpawnIter it; for (it = spawn_items_begin(self->items); it != spawn_items_end(self->items); ++it) {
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
            spawn.vars.field1C = result->fieldBC;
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
        spawn.field68 = fn_802269FC((void*)item.hash, 1);
        spawn.SetField8C(0);
        if (spawn.def != 0) {
            spawn.field14 = spawn.def->field1C;
            if (spawn.def->effect == 0) {
                SpawnName name = spawn.def->effectName;
                SpawnName altName = spawn.def->altEffectName;
                if (fn_80234880(spawn.def, 2)) {
                    SpawnEmitDef* def = spawn.def;
                    def->effect = find_effect(system->effects, altName);
                } else {
                    SpawnEmitDef* def = spawn.def;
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
        SpawnPlayCall* call = (SpawnPlayCall*)(result->vtable + 80);
        call->fn((char*)result + call->delta, root.Time());
        if (result->HasFlag(1)) result->field200 = self->field1C;
    }
    return result;
}
extern void* __ct__Q25x_std54list_11CEffectItem_Q25x_std24allocator_11CEffectItem__FRCQ25x_std24allocator_11CEffectItem_(void*, void*);
extern void Clear__7CEffectFv(void*);

// 0x8012ADE0 (72 bytes): __ct__7CEffectFv — CEffect ctor: zero self[0], init
// the list at self+8 via __ct__Q25x_std54list_11CEffectItem_Q25x_std24allocator_11CEffectItem__FRCQ25x_std24allocator_11CEffectItem_ (stack slot at r1+8 passed as the
// allocator ref), then Clear__7CEffectFv(self); returns self.
void* __ct__7CEffectFv(void* self) {
    ((int*)self)[0] = 0;
    char a;
    __ct__Q25x_std54list_11CEffectItem_Q25x_std24allocator_11CEffectItem__FRCQ25x_std24allocator_11CEffectItem_((char*)self + 8, &a);
    Clear__7CEffectFv(self);
    return self;
}
extern void push_back__Q25x_std54list_11CEffectItem_Q25x_std24allocator_11CEffectItem__FRC11CEffectItem(void*, void*);

// 0x8012AE28 (60 bytes): AddEffectItem — CEffect::AddEffectItem(const
// CEffectItem&): push_back into the list at self+8 via the x_std
// instantiation push_back__Q25x_std54list_11CEffectItem_Q25x_std24allocator_11CEffectItem__FRC11CEffectItem (list<CEffectItem>::push_back), then increment
// the effect's item count at self[1].
void AddEffectItem__7CEffectFRC11CEffectItem(void* self, void* item) {
    push_back__Q25x_std54list_11CEffectItem_Q25x_std24allocator_11CEffectItem__FRC11CEffectItem((char*)self + 8, item);
    ((unsigned int*)self)[1] = ((unsigned int*)self)[1] + 1;
}
extern void fn_802491D0(void*);
extern void __as__11CStringHashFRCQ25x_std6string(void*, void*);
extern float lbl_8026F740;

// 0x8012AE64 (120 bytes): Clear__7CEffectFv — zero +4, clear the string at
// +8, assign m_EmptyData into a stack temp and delete it if it changed,
// then set the float at +28 from lbl_8026F740.
void Clear__7CEffectFv(void* self) {
    char* s = (char*)self;
    *(int*)(s + 4) = 0;
    fn_802491D0(s + 8);
    int tmp = m_EmptyData__Q25x_std6string;
    __as__11CStringHashFRCQ25x_std6string(self, &tmp);
    if (tmp != m_EmptyData__Q25x_std6string) {
        Delete__Q25x_std6stringFv(&tmp);
    }
    *(float*)(s + 28) = lbl_8026F740;
}
}
