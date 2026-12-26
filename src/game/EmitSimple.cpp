// Vexx (GJXP51) - emit_simple
// INFERRED: the file name, from the class.
// Address: 0x8012B0B4 - 0x8012BD28, 13 functions.

extern "C" {
// Cross-unit helper stubs called by the wrappers below. They are defined (as
// blr stubs) in other units; declaring them here with the signatures the call
// sites need lets the fog unit reference them. Link resolves them across TUs.
// safe_remove_particle_references is renamed to the retail symbol
// CParticle::RemoveParticleReferences by tools/symfix.py (the literal :: name
// is not a valid C identifier).

void safe_remove_particle_references(void*);
void Delete__21CParticleSystemMemoryFP11CEmitSimple(void*, void*);
}

// Minimal CParticle view for Delete__11CEmitSimpleFv: RemoveParticleReferences is defined
// in scene_effects_swoosh_runtime_suite as CParticle::RemoveParticleReferences;
// the safe_ name is renamed to the retail symbol by tools/symfix.py. The
// [0x48] field holds a pointer whose [+0x4440] word is the particle array.
class CParticle {
public:
    void* pad00;
    void* pad04;
    void* pad08;
    void* pad0C;
    void* pad10;
    void* pad14;
    void* pad18;
    void* pad1C;
    void* pad20;
    void* pad24;
    void* pad28;
    void* pad2C;
    void* pad30;
    void* pad34;
    void* pad38;
    void* pad3C;
    void* pad40;
    void* pad44;
    void* ptr48;              // 0x48: pointer read by Delete__11CEmitSimpleFv
    void* array0;             // 0x50
    char pad54[4368];         // 0x50..0x110F
    void* particleArray;      // 0x1110 placeholder (accessed via raw offset)
};

extern "C" {
extern void __dl__19CGameClassAllocatorPv(void*);
extern void safe_safe_ptr_actor_dtor(void*, int);
    extern int fn_802269FC(void*, int);
extern void fn_80236174(void*, int, int);
extern char _11CEmitSimple_virtual_table[];
extern char _5CEmit_virtual_table[];
extern void safe_list_effect_item_begin(void*, void*, ...);
extern void KillSimpleParticle(void*, void*, void*, void*);
extern void Delete__21CParticleSystemMemoryFP15CSimpleParticlei(void*, void*);
extern int fn_8008D96C(int*);
extern void __dt__9CParticleFv(void*, int);

struct SimpleParticleHeader {
    unsigned int pad[2];
    unsigned int flags;

    int IsActive() const {
        int active = 1;
        if ((flags & 0x40000000u) == 0) {
            active = 0;
        }
        return active;
    }
};

// 0x8012B0B4 (284 bytes): __dt__11CEmitSimpleFv — CEmitSimple dtor: kill active
// particles in all chunks, free chunks via Delete__21CParticleSystemMemoryFP15CSimpleParticlei, teardown CEmit base.
void __dt__11CEmitSimpleFv(void* self, int flags) {
    char* s = (char*)self;
    *(void**)(s + 452) = _11CEmitSimple_virtual_table;
    char* eff = *(char**)(s + 488);
    if (eff != 0) {
        char* it;
        safe_list_effect_item_begin(&it, *(char**)(eff + 60) + 8);
        void* item = *(void**)(it + 8);
        while (*(char**)(s + 540) != 0) {
            char* chunk = *(char**)(s + 540);
            char* end = chunk + 416;
            char* cur = chunk + 8;
            while (cur != end) {
                if (((SimpleParticleHeader*)cur)->IsActive()) {
                    KillSimpleParticle(self, cur, item, *(void**)(s + 540));
                }
                cur += 68;
            }
            char* head = *(char**)(s + 540);
            *(void**)(s + 540) = *(void**)head;
            Delete__21CParticleSystemMemoryFP15CSimpleParticlei(self, head);
            *(int*)(s + 536) = *(int*)(s + 536) - 1;
        }
    }
    *(void**)(s + 452) = _5CEmit_virtual_table;
    void* allocation = (void*)fn_8008D96C((int*)self);
    __dl__19CGameClassAllocatorPv(allocation);
    safe_safe_ptr_actor_dtor(s + 464, 2);
    __dt__9CParticleFv(self, flags);
}
extern void ConsiderPossibleOldestParticle__8CPartDefFP9CParticlef(void*, void*, float);

// 0x8012B1D0 (292 bytes): DePro_UpdateDebugAndProfileInfo__11CEmitSimpleFv — update counters, count active
// particles across 6-slot chunks at self+0x21c, and invoke virtual +0x28 on
// child emitters linked via +0x208/+0x1a8.
void DePro_UpdateDebugAndProfileInfo__11CEmitSimpleFv(void* self) {
    char* s = (char*)self;
    void* it;
    char* eff = *(char**)(s + 0x1e8);
    safe_list_effect_item_begin(&it, *(char**)(eff + 0x3c) + 8);
    char* item = *(char**)((char*)it + 8);
    ConsiderPossibleOldestParticle__8CPartDefFP9CParticlef(*(void**)(s + 0x44), self, *(float*)(*(char**)(s + 0x48) + 4) - *(float*)(s + 0xc));
    (*(int*)(*(char**)(s + 0x44) + 0xe8))++;
    (*(int*)(*(char**)(s + 0x48) + 0xae0))++;
    (*(int*)(*(char**)(s + 0x1e8) + 0x28))++;
    for (char* chunk = *(char**)(s + 0x21c); chunk != 0; chunk = *(char**)chunk) {
        char* p = chunk + 8;
        char* end = chunk + 0x1a0;
        while (p != end) {
            if (((SimpleParticleHeader*)p)->IsActive()) {
                (*(int*)(item + 0xe8))++;
            }
            p += 0x44;
        }
    }
    for (char* child = *(char**)(s + 0x208); child != 0; child = *(char**)(child + 0x1a8)) {
        char* vt = *(char**)(child + 0x1c4);
        ((void (*)(void*))(*(void**)(vt + 0x2c)))(child + *(short*)(vt + 0x28));
    }
}
extern void Spawn__5CEmitFRC14CSpawnParticle(void*, void*);
extern float Evaluate__23CParticleFormulaHandlerFPCcPi(const char*, int*);
extern const float lbl_8026F940;
extern const float lbl_8026F944;
extern const float lbl_8026F948;
extern const float lbl_8026F94C;

// 0x8012B2F4 (280 bytes): Spawn__11CEmitSimpleFRC14CSpawnParticle
void Spawn__11CEmitSimpleFRC14CSpawnParticle(void* self, void* spawn) {
    char* s = (char*)self;
    Spawn__5CEmitFRC14CSpawnParticle(self, spawn);
    void* it;
    char* eff = *(char**)(s + 0x1e8);
    safe_list_effect_item_begin(&it, *(char**)(eff + 0x3c) + 8);
    char* item = *(char**)((char*)it + 8);
    fn_80236174(*(void**)(s + 0x1e8), 0x40, 1);
    *(int*)(s + 0x218) = 0;
    *(int*)(s + 0x21c) = 0;
    if (fn_802269FC(item, 0x40) != 0) {
        *(float*)(s + 0x224) = *(float*)(*(char**)(s + 0x48) + 0x40);
    } else {
        *(float*)(s + 0x224) = lbl_8026F940;
    }
    *(float*)(s + 0x224) *= *(float*)(item + 0x110);
    *(float*)(s + 0x224) *= *(float*)(item + 0x104);
    const char* formula = *(const char**)(item + 0x1fc);
    if (formula[0] == 0) {
        *(float*)(s + 0x228) = lbl_8026F944;
    } else {
        int dummy;
        float val = Evaluate__23CParticleFormulaHandlerFPCcPi(formula, &dummy);
        *(float*)(s + 0x228) = val;
        if (val < lbl_8026F948) {
            *(float*)(s + 0x228) = lbl_8026F948;
        } else if (val > lbl_8026F944) {
            *(float*)(s + 0x228) = lbl_8026F944;
        }
    }
    *(float*)(s + 0x228) *= lbl_8026F94C;
    *(float*)(s + 0x220) = *(float*)(s + 0xc);
}
extern int x_rand__Fv();
extern void* NewBuffer__21CParticleSystemMemoryFi(void*);
extern int KillForPriority__15CParticleSystemFiii(void*, int, int, int);
extern void* __nw__FUiP23x_std_PlacementNewDummy(unsigned int, void*);
extern void __ct__15CSimpleParticleFv(void*);

// 0x8012B40C (340 bytes): fn_8012B40C — CEmitSimple::FreeRandom: either unlink
// and free a random chunk (when flag != 0) or kill a random active particle.
int fn_8012B40C(void* self, int freeChunk) {
    char* s = (char*)self;
    char* it;
    char* eff = *(char**)(s + 488);
    safe_list_effect_item_begin(&it, *(char**)(eff + 60) + 8);
    void* item = *(void**)(it + 8);
    if (*(void**)(s + 540) != 0) {
        char* cur;
        if (freeChunk != 0) {
            int r = x_rand__Fv() % *(int*)(s + 536);
            char* chunk;
            if (r == 0) {
                chunk = *(char**)(s + 540);
                *(void**)(s + 540) = *(void**)chunk;
            } else {
                cur = *(char**)(s + 540);
                char* prev = 0;
                while (r > 0) {
                    prev = cur;
                    cur = *(char**)cur;
                    r--;
                }
                chunk = cur;
                *(void**)prev = *(void**)chunk;
            }
            Delete__21CParticleSystemMemoryFP15CSimpleParticlei(self, chunk);
            *(int*)(s + 536) = *(int*)(s + 536) - 1;
        } else {
            int target = x_rand__Fv() % *(int*)(s + 508);
            cur = *(char**)(s + 540);
            while (cur != 0) {
                char* particle = cur + 8;
                char* end = cur + 416;
                while (particle != end) {
                    if (((SimpleParticleHeader*)particle)->IsActive()) {
                        if (target == 0) {
                            KillSimpleParticle(self, particle, item, cur);
                            return 1;
                        }
                        target--;
                    }
                    particle += 68;
                }
                cur = *(char**)cur;
            }
        }
    }
    return 0;
}

// 0x8012B560 (328 bytes): fn_8012B560 — CEmitSimple::AllocParticle: allocate a
// new 6-slot chunk if full, then return first inactive slot and increment count.
void* fn_8012B560(void* self, int priority) {
    char* s = (char*)self;
    if (*(int*)(s + 508) == *(int*)(s + 536) * 6) {
        char* result;
        char* pool = *(char**)(*(char**)(s + 72) + 17472);
        char* chunk = (char*)NewBuffer__21CParticleSystemMemoryFi(pool);
        if (chunk == 0) {
            if (priority != 4 && KillForPriority__15CParticleSystemFiii(*(void**)(s + 72), priority, 1, 1) != 0) {
                NewBuffer__21CParticleSystemMemoryFi(*(void**)(*(char**)(s + 72) + 17472));
            }
            result = 0;
        } else {
            *(int*)(chunk + 4) = 0;
            char* cur = chunk + 8;
            char* end = chunk + 416;
            while (cur < end) {
                void* p = __nw__FUiP23x_std_PlacementNewDummy(68, cur);
                __ct__15CSimpleParticleFv(p);
                cur += 68;
            }
            result = chunk;
        }
        if (result == 0) {
            return 0;
        }
        *(void**)result = *(void**)(s + 540);
        *(void**)(s + 540) = result;
        *(int*)(s + 536) = *(int*)(s + 536) + 1;
    }
    char* chunk = *(char**)(s + 540);
    int cnt;
    for (; chunk != 0; chunk = *(char**)chunk) {
        cnt = *(int*)(chunk + 4);
        if (cnt != 6) {
            break;
        }
    }
    if (chunk == 0) {
        return 0;
    }
    char* slot = chunk + 8;
    while (((SimpleParticleHeader*)slot)->IsActive()) {
        slot += 68;
    }
    *(int*)(chunk + 4) = *(int*)(chunk + 4) + 1;
    return slot;
}
extern float x_frand__Fff(float, float);
extern int CheckPriorityBlockSpawning__15CParticleSystemFii(void*, int, int);
extern void fn_80249334(void*, void*, void*, float, void*, void*);
extern const float lbl_8026F950;
extern const float lbl_8026F954;

// 0x8012B6A8 (288 bytes): EmitOne__11CEmitSimpleFfiR7matrix4 — probabilistic particle emit check,
// priority budget check, allocate particle via fn_8012B560, and initialize via fn_80249334.
int EmitOne__11CEmitSimpleFfiR7matrix4(void* self, void* a2, void* a3, float dt) {
    char* s = (char*)self;
    void* it[1];
    char* eff = *(char**)(s + 0x1e8);
    safe_list_effect_item_begin(it, *(char**)(eff + 0x3c) + 8);
    char* item = *(char**)((char*)it[0] + 8);
    if (*(float*)(*(char**)(s + 0x1e8) + 0x30) > lbl_8026F950) {
        if (x_frand__Fff(lbl_8026F950, lbl_8026F954) > *(float*)(*(char**)(s + 0x1e8) + 0x30)) {
            return 1;
        }
    }
    if (CheckPriorityBlockSpawning__15CParticleSystemFii(*(void**)(s + 0x48), *(int*)(item + 8), 1) != 0) {
        return 1;
    }
    char* mgr = *(char**)(s + 0x48);
    if (*(int*)(mgr + 0x20) + *(int*)(mgr + 0x28) >= *(int*)(mgr + 0x14)) {
        int prio = *(int*)(item + 8);
        if (prio != 4) {
            if (KillForPriority__15CParticleSystemFiii(mgr, prio, 0, 1) == 0) {
                return 1;
            }
        }
    }
    void* p = fn_8012B560(self, *(int*)(item + 8));
    if (p == 0) {
        return 0;
    }
    fn_80249334(self, p, item, dt, a2, a3);
    return 1;
}
extern void Advance__5CEmitFf(void*, float);
extern void fn_80249F18(void*, void*, void*, float, void*);
extern void __dt__15CSimpleParticleFv(void*, int);
extern void DeleteBuffer__21CParticleSystemMemoryFPUci(void*, void*);

// 0x8012B7C8 (404 bytes): Advance__11CEmitSimpleFf — CEmitSimple::Update(float time).
void Advance__11CEmitSimpleFf(void* self, float time) {
    char* s = (char*)self;
    char* it[1];
    char* eff = *(char**)(s + 0x1E8);
    safe_list_effect_item_begin(it, *(char**)(eff + 0x3C) + 8);
    char* item = *(char**)(it[0] + 8);
    Advance__5CEmitFf(self, time);
    char* first = *(char**)(s + 0x21C);
    if (first != 0) {
        char* chunk = first;
        char* prev = 0;
        char* toFree = 0;
        do {
            char* cur = chunk + 8;
            char* end = chunk + 0x1A0;
            while (cur != end) {
                if (((SimpleParticleHeader*)cur)->IsActive()) {
                    if (fn_802269FC(item, 4) != 0 && (time - *(float*)(cur + 0xC)) > *(float*)(item + 0x7C)) {
                        KillSimpleParticle(self, cur, item, chunk);
                    } else {
                        fn_80249F18(self, cur, item, time, chunk);
                    }
                }
                cur += 0x44;
            }
            if (*(int*)(chunk + 4) == 0) {
                toFree = chunk;
            } else {
                prev = chunk;
            }
            chunk = *(char**)chunk;
            if (toFree != 0) {
                if (prev != 0) {
                    *(char**)prev = chunk;
                } else {
                    *(char**)(s + 0x21C) = chunk;
                }
                char* p = toFree + 8;
                char* pend = toFree + 0x1A0;
                while (p < pend) {
                    __dt__15CSimpleParticleFv(p, 2);
                    p += 0x44;
                }
                DeleteBuffer__21CParticleSystemMemoryFPUci(*(void**)(*(char**)(s + 0x48) + 0x4440), toFree);
                toFree = 0;
                *(int*)(s + 0x218) = *(int*)(s + 0x218) - 1;
            }
        } while (chunk != 0);
        *(float*)(s + 0x220) = time;
    }
}
extern void Render__9CParticleFv(void*);
extern void safe_attach_entry(void*, int, int);

struct SimpleRenderEntry {
    char pad[108];
    void* emitter;
    unsigned int flags;
    int value;
};

struct SimpleRenderEntries {
    int pad;
    SimpleRenderEntry* begin;
    SimpleRenderEntry* end;
    SimpleRenderEntry& At(int i) { return begin[i]; }
};

struct SimpleRenderIndices {
    int pad[36];
    int* data;
    int& At(int i) { return data[i]; }
};

// 0x8012B95C (328 bytes): CEmitSimple::Render — attach emitter entry to
// CRenderParticleTable if visible and non-empty. Retail :: name via safe-name
// wrapper + sym_fixups rename.
void safe_cemit_simple_render(void* self) {
    char* s = (char*)self;
    char* it;
    char* eff = *(char**)(s + 488);
    safe_list_effect_item_begin(&it, *(char**)(eff + 60) + 8);
    char* item = *(char**)(it + 8);
    char* table = *(char**)(*(char**)(s + 72) + 112);
    Render__9CParticleFv(self);
    int hidden = 1;
    if ((*(unsigned int*)(s + 8) & 0x00010000u) == 0) {
        hidden = 0;
    }
    if (!hidden && *(void**)(s + 540) != 0 && *(int*)(s + 508) != 0) {
        SimpleRenderEntries* vec = (SimpleRenderEntries*)(table + 4);
        unsigned int cap = vec->end - vec->begin;
        if ((unsigned int)(*(int*)table + 2) < cap) {
            vec->At(*(int*)table).flags = 8;
            int idx = (*(int*)table)++;
            SimpleRenderEntry& entry = vec->At(idx);
            entry.flags |= *(unsigned int*)(item + 368);
            char* it2;
            char* eff2 = *(char**)(s + 488);
            safe_list_effect_item_begin(&it2, *(char**)(eff2 + 60) + 8);
            char* item2 = *(char**)(it2 + 8);
            char* mgr = *(char**)(*(char**)(s + 72) + 108);
            *(int*)(item2 + 444) = ((SimpleRenderIndices*)mgr)->At(*(int*)(item2 + 592));
            safe_attach_entry(table, idx, *(int*)(item + 592));
            entry.emitter = self;
        }
    }
}
extern void __ct__5CEmitFv(void*);

// 0x8012BAA4 (84 bytes): __ct__11CEmitSimpleFv — base ctor, install the
// vtable at +452, zero +536/+540, set bit 1 at +8; return self.
void* __ct__11CEmitSimpleFv(void* self) {
    __ct__5CEmitFv(self);
    *(void**)((char*)self + 452) = _11CEmitSimple_virtual_table;
    *(int*)((char*)self + 540) = 0;
    *(int*)((char*)self + 536) = 0;
    *(int*)((char*)self + 8) |= 2;
    return self;
}

// 0x8012BAF8 (60 bytes): Delete__11CEmitSimpleFv — remove particle references, then call
// Delete__21CParticleSystemMemoryFP11CEmitSimple with the [0x44] particle-array pointer and self. Mirrors the
// matched Delete__5CEmitFv shape in scene_effects_swoosh_runtime_suite.
void Delete__11CEmitSimpleFv(void* self) {
    safe_remove_particle_references(self);
    void* p48 = ((CParticle*)self)->ptr48;
    Delete__21CParticleSystemMemoryFP11CEmitSimple(*(void**)((char*)p48 + 0x4440), self);
}

// 0x8012BB34 (232 bytes): fn_8012BB34 — count active particles (bit 0x40000000
// in 68-byte slots of 416-byte chunks at +540), add to *outCount, recurse over
// child emitters at +520 via virtual call (+452 -> +64/+68).
void fn_8012BB34(void* self, int* outCount, void* a3, void* a4, int* outEmitters) {
    (*outEmitters)++;
    int count = 0;
    char* chunk = *(char**)((char*)self + 540);
    while (chunk != 0) {
        char* cur = chunk + 8;
        char* end = cur + 6 * 68;
        while (cur != end) {
            if (((SimpleParticleHeader*)cur)->IsActive()) {
                count++;
            }
            cur += 68;
        }
        chunk = *(char**)chunk;
    }
    *outCount += count;
    char* child = *(char**)((char*)self + 520);
    while (child != 0) {
        char* vt = *(char**)(child + 452);
        short d = *(short*)(vt + 64);
        void (*fn)(void*, int*, void*, void*, int*) =
            *(void (**)(void*, int*, void*, void*, int*))(vt + 68);
        fn(child + d, outCount, a3, a4, outEmitters);
        child = *(char**)(child + 424);
    }
}

// 0x8012BC1C (100 bytes): Delete__21CParticleSystemMemoryFP15CSimpleParticlei — walk 68-byte records from arr+8
// to arr+416 calling __dt__15CSimpleParticleFv(p, 2), then call DeleteBuffer__21CParticleSystemMemoryFPUci through
// the object at self+72's field at +17472 with arr.
void Delete__21CParticleSystemMemoryFP15CSimpleParticlei(void* self, void* arr) {
    char* p = (char*)arr + 8;
    char* end = (char*)arr + 416;
    while (p < end) {
        __dt__15CSimpleParticleFv(p, 2);
        p += 68;
    }
    DeleteBuffer__21CParticleSystemMemoryFPUci(*(void**)((char*)*(void**)((char*)self + 72) + 17472), arr);
}
extern void fn_801F84D4(void*, void*);
extern void fn_8024A4C4(void*, void*, void*);
extern void fn_801F84D8();

// 0x8012BC80 (168 bytes): RenderSimples__11CEmitSimpleFv — render particle chunks at self[540]:
// begin effect item list, call fn_801F84D4, iterate 68-byte items in each
// 416-byte chunk via fn_8024A4C4, finish with fn_801F84D8.
void RenderSimples__11CEmitSimpleFv(void* self) {
    char* it;
    char* p = *(char**)((char*)self + 488);
    safe_list_effect_item_begin(&it, *(char**)(p + 60) + 8);
    char* item = *(char**)(it + 8);
    if (*(void**)((char*)self + 540) != 0) {
        fn_801F84D4(*(void**)(item + 368), *(void**)(item + 444));
        char* chunk = *(char**)((char*)self + 540);
        while (chunk != 0) {
            char* cur = chunk + 8;
            char* end = chunk + 416;
            while (cur != end) {
                fn_8024A4C4(self, cur, item);
                cur += 68;
            }
            chunk = *(char**)chunk;
        }
        fn_801F84D8();
    }
}
}
