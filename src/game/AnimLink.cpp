// Vexx (GJXP51) - random_pick_anim_link
// INFERRED: the file name, from the class.
// Address: 0x8013031C - 0x80130958, 14 functions.

extern "C" {
extern void* __nw__FUi(unsigned int);
extern void __builtin_delete(void*);
extern int x_rand__Fv();

struct PickVector {
    void* alloc;
    void** first;
    void** last;

    unsigned int size() const { return (unsigned int)(last - first); }
    void*& operator[](unsigned int i) { return first[i]; }
};

struct RandomPick {
    int mode; // 0: fixed index, 1: random, 2: cycle
    unsigned int index;
    int field8;
    PickVector items;
};

// Random number in [0, 1].
static inline float RandomUnit() {
    const float scale = 1.0f / 32767.0f;
    return (float)x_rand__Fv() * scale;
}

// 0x8013031C (336 bytes): GetNext__9CAnimLinkFv — select element from vector at self+0xc
// according to mode at self+0 (0=fixed, 1=random, 2=sequential wrap).
void* GetNext__9CAnimLinkFv(void* self) {
    RandomPick* s = (RandomPick*)self;
    void* result = 0;
    if (s->mode == 0) {
        result = s->items[s->index];
    } else if (s->mode == 1) {
        PickVector& v = s->items;
        if (v.last > v.first) {
            s->index = (int)(RandomUnit() * (float)v.size()) % v.size();
            result = v[s->index];
        }
    } else if (s->mode == 2) {
        PickVector& v = s->items;
        result = v[s->index];
        if (v.last > v.first) {
            s->index = (s->index + 1) % v.size();
        } else {
            s->index = 0;
        }
    }
    return result;
}
// 0x8013046C (28 bytes): __ct__14CAnimLinkTokenFv — self-return keeps the destination
// pseudo live so ProDG emits retail's mr r11,r3 base copy; stores go through
// r11 in retail order [4] (__vt__14CAnimLinkToken) then [0].
extern const char __vt__14CAnimLinkToken[];

void* __ct__14CAnimLinkTokenFv(void* self) {
    char* base = (char*)self;
    *(void**)(base + 4) = (void*)__vt__14CAnimLinkToken;
    *(int*)base = 0;
    return self;
}
extern void __dt__9CAnimLinkFv(void*, int);

// 0x80130488 (92 bytes): __dt__14CAnimLinkTokenFv — install __vt__14CAnimLinkToken at +4,
// release the link at +0 via __dt__9CAnimLinkFv(link, 3), then delete self
// when flag & 1.
void __dt__14CAnimLinkTokenFv(void* self, unsigned int flag) {
    *(void**)((char*)self + 4) = (void*)__vt__14CAnimLinkToken;
    void* link = *(void**)self;
    if (link != 0) {
        __dt__9CAnimLinkFv(link, 3);
    }
    if (flag & 1) {
        __builtin_delete(self);
    }
}

// 0x801304E4 (12 bytes): Init__14CAnimLinkTokenFv — li r0, 0; stw r0, 0(r3)
void Init__14CAnimLinkTokenFv(void* self) {
    *(int*)self = 0;
}
extern void* __ct__9CAnimLinkFv(void*);
extern int AddLink__9CAnimLinkFP14CAnimLinkTokenUi(void*, void*, int);

// 0x801304F0 (88 bytes): AddLink__14CAnimLinkTokenFP14CAnimLinkToken — lazily allocate/construct the
// object at self[0] (28 bytes, __ct__9CAnimLinkFv), then AddLink__9CAnimLinkFP14CAnimLinkTokenUi(obj,
// arg, 100).
void AddLink__14CAnimLinkTokenFP14CAnimLinkToken(void* self, void* arg) {
    if (*(void**)self == 0) {
        *(void**)self = __ct__9CAnimLinkFv(__nw__FUi(28));
    }
    AddLink__9CAnimLinkFP14CAnimLinkTokenUi(*(void**)self, arg, 100);
}

// 0x80130548 (68 bytes): CancelLink__14CAnimLinkTokenFv — when the link at self[0] is non-null,
// release it via __dt__9CAnimLinkFv(link, 3) (which deletes it), then zero self[0].
// The loaded link doubles as the compare value and the call's first argument
// (retail: lwz r3,0(r31); cmpwi r3,0; bl with r3 still holding the link).
void CancelLink__14CAnimLinkTokenFv(void* self) {
    void* link = *(void**)self;
    if (link != 0) {
        __dt__9CAnimLinkFv(link, 3);
    }
    *(void**)self = 0;
}
extern void* __ct__Q25x_std64vector_P14CAnimLinkToken_Q25x_std28allocator_P14CAnimLinkToken__FRCQ25x_std28allocator_P14CAnimLinkToken_(void*, void*);

struct AnimLink {
    int field0;
    int field4;
    int field8;
    int list[4];
};

// 0x8013058C (72 bytes): __ct__9CAnimLinkFv — CAnimLink ctor (suggested name): zero
// self[0], self[4] and self[8], then construct the container at self+12 with
// __ct__Q25x_std64vector_P14CAnimLinkToken_Q25x_std28allocator_P14CAnimLinkToken__FRCQ25x_std28allocator_P14CAnimLinkToken_ (a constructor, so it returns its object); returns self.
void* __ct__9CAnimLinkFv(void* self) {
    AnimLink* link = (AnimLink*)self;
    char allocator;
    link->field0 = 0;
    link->field4 = 0;
    link->field8 = 0;
    __ct__Q25x_std64vector_P14CAnimLinkToken_Q25x_std28allocator_P14CAnimLinkToken__FRCQ25x_std28allocator_P14CAnimLinkToken_(link->list, &allocator);
    return self;
}
extern void __dt__Q25x_std64vector_P14CAnimLinkToken_Q25x_std28allocator_P14CAnimLinkToken__Fv(void*, int);
extern void RemoveLinks__9CAnimLinkFv(void*);

// 0x801305D4 (76 bytes): __dt__9CAnimLinkFv — CAnimLink dtor (suggested name):
// RemoveLinks__9CAnimLinkFv(self), release the container at self+12 via __dt__Q25x_std64vector_P14CAnimLinkToken_Q25x_std28allocator_P14CAnimLinkToken__Fv(self+12,
// 2), then delete self when the low bit of the flag argument is set.
void __dt__9CAnimLinkFv(void* self, int flags) {
    RemoveLinks__9CAnimLinkFv(self);
    __dt__Q25x_std64vector_P14CAnimLinkToken_Q25x_std28allocator_P14CAnimLinkToken__Fv((char*)self + 12, 2);
    if (flags & 1) {
        __builtin_delete(self);
    }
}
extern void ClearCircularLinks__9CAnimLinkFv(void*);
extern void pop_back__Q25x_std64vector_P14CAnimLinkToken_Q25x_std28allocator_P14CAnimLinkToken__Fv(void*);

struct VecHdr {
    int dummy;
    void*** start;
    void*** end;

    void*** Begin() const { return start; }
    void*** End() const { return end; }
};

struct GraphNodeHeader {
    int pad[3];
    VecHdr edges;
};

// 0x80130620 (148 bytes): RemoveLinks__9CAnimLinkFv — if bit 1 of self[8] is set call
// ClearCircularLinks__9CAnimLinkFv, then virtual-delete and pop every item in vector at self+12.
void RemoveLinks__9CAnimLinkFv(void* self) {
    if (*(int*)((char*)self + 8) & 2) {
        ClearCircularLinks__9CAnimLinkFv(self);
    }
    while (((GraphNodeHeader*)self)->edges.End() > ((GraphNodeHeader*)self)->edges.Begin()) {
        void*** end = ((GraphNodeHeader*)self)->edges.End();
        char* item = (char*)end[-1];
        if (item != 0) {
            char* vt = *(char**)(item + 4);
            short delta = *(short*)(vt + 8);
            void (*fn)(void*, int) = *(void (**)(void*, int))(vt + 12);
            fn(item + delta, 3);
        }
        pop_back__Q25x_std64vector_P14CAnimLinkToken_Q25x_std28allocator_P14CAnimLinkToken__Fv(&((GraphNodeHeader*)self)->edges);
    }
}
extern void CheckForCircularLinks__9CAnimLinkFv(void*);
extern void push_back__Q25x_std64vector_P14CAnimLinkToken_Q25x_std28allocator_P14CAnimLinkToken__FRCP14CAnimLinkToken(void*, void*);

// 0x801306B4 (92 bytes): AddLink__9CAnimLinkFP14CAnimLinkTokenUi — when arg is non-null, insert it
// into the vector at self+12 via push_back__Q25x_std64vector_P14CAnimLinkToken_Q25x_std28allocator_P14CAnimLinkToken__FRCP14CAnimLinkToken, then CheckForCircularLinks__9CAnimLinkFv and
// return (end - start) >> 2.
int AddLink__9CAnimLinkFP14CAnimLinkTokenUi(void* self, void* arg, int count) {
    void* tmp = arg;
    if (arg != 0) {
        push_back__Q25x_std64vector_P14CAnimLinkToken_Q25x_std28allocator_P14CAnimLinkToken__FRCP14CAnimLinkToken((char*)self + 12, &tmp);
    }
    CheckForCircularLinks__9CAnimLinkFv(self);
    char* base = (char*)self + 12;
    return (*(int*)(base + 8) - *(int*)(base + 4)) >> 2;
}
extern int FindLink__9CAnimLinkFPC9CAnimLink(void*, void*);

// 0x80130710 (128 bytes): CheckForCircularLinks__9CAnimLinkFv — clear bit 1 at +8, scan the
// word vector at +12; set bit 1 and stop at the first entry whose
// field 0 is self or for which FindLink__9CAnimLinkFPC9CAnimLink returns non-zero.
void CheckForCircularLinks__9CAnimLinkFv(void* self) {
    *(int*)((char*)self + 8) &= ~2;
    VecHdr* vec = &((GraphNodeHeader*)self)->edges;
    void*** p = vec->Begin();
    while (p != ((GraphNodeHeader*)self)->edges.End()) {
        void** entry = *p;
        void* node = *entry;
        if (node == self || FindLink__9CAnimLinkFPC9CAnimLink(node, self) != 0) {
            *(int*)((char*)self + 8) |= 2;
            break;
        }
        p++;
    }
}
extern void BreakLink__9CAnimLinkFPC9CAnimLink(void*, void*);

// 0x80130790 (128 bytes): ClearCircularLinks__9CAnimLinkFv — walk the word vector at +12,
// zeroing entries whose field 0 is self and calling BreakLink__9CAnimLinkFPC9CAnimLink on
// the rest, then clear bit 1 at +8.
void ClearCircularLinks__9CAnimLinkFv(void* self) {
    VecHdr* vec = &((GraphNodeHeader*)self)->edges;
    void*** p = vec->Begin();
    while (p != ((GraphNodeHeader*)self)->edges.End()) {
        void** entry = *p;
        void* node = *entry;
        if (node == self) {
            *entry = 0;
        } else {
            BreakLink__9CAnimLinkFPC9CAnimLink(node, self);
        }
        p++;
    }
    *(int*)((char*)self + 8) &= ~2;
}

// 0x80130810 (176 bytes): FindLink__9CAnimLinkFPC9CAnimLink — recursive reachability test for target
// guarded by visited bit 0 in self[8].
int FindLink__9CAnimLinkFPC9CAnimLink(void* self, void* target) {
    unsigned int flags = *(unsigned int*)((char*)self + 8);
    int result = 0;
    if (flags & 1) {
        return target == self;
    }
    *(unsigned int*)((char*)self + 8) = flags | 1;
    if (target == self) {
        result = 1;
    } else {
        VecHdr* vec = &((GraphNodeHeader*)self)->edges;
        void*** it = vec->Begin();
        if (it != ((GraphNodeHeader*)self)->edges.End()) {
            do {
                void** entry = *it++;
                result = FindLink__9CAnimLinkFPC9CAnimLink(*entry, target);
                if (result != 0) {
                    break;
                }
            } while (it != ((GraphNodeHeader*)self)->edges.End());
        }
    }
    *(unsigned int*)((char*)self + 8) &= ~1u;
    return result;
}

// 0x801308C0 (152 bytes): BreakLink__9CAnimLinkFPC9CAnimLink — recursive unlink of target from graph
// nodes guarded by visited bit 0 in self[8].
void BreakLink__9CAnimLinkFPC9CAnimLink(void* self, void* target) {
    unsigned int flags = *(unsigned int*)((char*)self + 8);
    if ((flags & 1) == 0) {
        *(unsigned int*)((char*)self + 8) = flags | 1;
        VecHdr* vec = &((GraphNodeHeader*)target)->edges;
        void*** it = vec->Begin();
        while (it != ((GraphNodeHeader*)target)->edges.End()) {
            void** entry = *it;
            if (*entry == target) {
                *entry = 0;
            } else {
                BreakLink__9CAnimLinkFPC9CAnimLink(*entry, target);
            }
            it++;
        }
        *(unsigned int*)((char*)self + 8) &= ~1u;
    }
}
}
