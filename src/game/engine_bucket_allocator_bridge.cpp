// Vexx (GJXP51) - bucket allocator and container members
// Range: 0x8024F878 - 0x80250488
#include "game/x_vector.hpp"
#include "game/x_list.hpp"
#include "game/x_text.hpp"

struct Pair { int first, second; };
struct Item40 { int words[10]; };

// Weak pointer to an actor, linked into the list at the start of that actor.
struct ActorLink {
    ActorLink* previous;
    ActorLink* next;
    void* target;
    ~ActorLink() {
        if (target) {
            ActorLink* before = previous;
            ActorLink* after = next;
            before->next = after;
            after->previous = before;
        }
    }
    bool operator==(const ActorLink& other) const { return target == other.target; }
};

class CMemoryBucket;
class CSmallBlockAllocator { public: void* block; };
struct BucketPool {
    int word0;
    unsigned int count;             // 4
    int word8;
    CMemoryBucket** buckets;        // 12
    CSmallBlockAllocator* small;    // 16
};

extern "C" {
void ShowIntro__13CMemoryBucketFiPFPCc_v(int, void (*)(const char*));
void CMemoryBucket_ShowStats(CMemoryBucket*, int, void (*)(const char*));
void __dt__20CSmallBlockAllocator(CSmallBlockAllocator*, int);
void x_free__FPv(void*);
void __dt__13CMemoryBucketFv(CMemoryBucket*, int);
void __dt__4CFogFv(void*, int);
void __dt__6CActorFv(void*, int);
extern char __vt__6CDeity[];
void __dt__10CLinkCauseFv(char*, int);
void __dl__19CGameClassAllocatorPv(void*);
void __dt__16CLinkConditionalFv(char*, int);
void __dt__10CLinkEventFv(char*, int);
void __dt__9CMaterialFv(char*, int);
void __dt__8CNavLinkFv(char*, int);
void __builtin_delete(void*);

void ShowStats__44TMemoryBucketPool_23CVexxPoolAllocatorIndex_CFiPFPCc_v(const BucketPool* self, int details, void (*print)(const char*)) {
    if (self->count == 0)
        return;
    ShowIntro__13CMemoryBucketFiPFPCc_v(0, print);
    for (unsigned int i = 0; i < self->count; ++i)
        CMemoryBucket_ShowStats(self->buckets[i], 0, print);
    if (details) {
        ShowIntro__13CMemoryBucketFiPFPCc_v(1, print);
        for (unsigned int i = 0; i < self->count; ++i)
            CMemoryBucket_ShowStats(self->buckets[i], 1, print);
    }
}

void __dt__44TMemoryBucketPool_23CVexxPoolAllocatorIndex_Fv(BucketPool* self, int flags) {
    if (self->small) {
        void* block = self->small->block;
        __dt__20CSmallBlockAllocator(self->small, 3);
        self->small = 0;
        if (block)
            x_free__FPv(block);
    }
    for (unsigned int i = 0; i < self->count; ++i) {
        if (self->buckets[i])
            __dt__13CMemoryBucketFv(self->buckets[i], 3);
        self->buckets[i] = 0;
    }
    if (self->buckets)
        delete[] reinterpret_cast<char*>(self->buckets);
    self->buckets = 0;
    if (flags & 1)
        __builtin_delete(self);
}

// Name INFERRED (not recovered): describes what the code does.
void __dt__10CVexxDeityFv(char* self, int flags) {
    *reinterpret_cast<char**>(self + 608) = __vt__6CDeity;
    __dt__4CFogFv(self + 664, 2);
    textAt(self, 660).Free();
    textAt(self, 648).Free();
    textAt(self, 644).Free();
    __dt__6CActorFv(self, flags);
}

bool empty__Q25x_std60list_P13CScreenSprite_Q25x_std27allocator_CFv(const x_std::list<int>* self) { return self->count == 0; }

int* front__Q25x_std60list_P13CScreenSprite_Q25x_std27allocator_P13CScreenSprite__Fv(x_std::list<int>* self) { return &*self->begin(); }

void pop_front__Q25x_std60list_P13CScreenSprite_Q25x_std27allocator_P13CScreenSprite__Fv(x_std::list<int>* self) { self->pop_front(); }

// Name from the official library, identified by use; not in the PS2 symbols.
Pair* copy_PCQ29CPowerBar5CGain_PQ29CPowerBar5CGain___5x_stdFPCQ29CPowerBar5CGainPCQ29CPowerBar5CGainPQ29CPowerBar5CGain(const Pair* first, const Pair* last, Pair* to) {
    while (first != last) {
        *to = *first;
        ++first;
        ++to;
    }
    return to;
}

// Name from the official library, identified by use; not in the PS2 symbols.
Pair* copy_backward_PCQ29CPowerBar5CGain_PQ29CPowerBar5CGain___5x_stdFPCQ29CPowerBar5CGainPCQ29CPowerBar5CGainPQ29CPowerBar5CGain(const Pair* first, const Pair* last, Pair* to) {
    while (first != last)
        *--to = *--last;
    return to;
}

// Name INFERRED (not recovered): describes what the code does.
void __dt__15CHitByVexxCauseFv(char* self, int flags) {
    __dt__10CLinkCauseFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

// Name INFERRED (not recovered): describes what the code does.
void __dt__19CHitByCreatureCauseFv(char* self, int flags) {
    __dt__10CLinkCauseFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

// Name INFERRED (not recovered): describes what the code does.
void __dt__23CVexxCountdownLinkCauseFv(char* self, int flags) {
    textAt(self, 20).Free();
    __dt__10CLinkCauseFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

// Name INFERRED (not recovered): describes what the code does.
void __dt__29CVexxMessageStateChangedCauseFv(char* self, int flags) {
    __dt__10CLinkCauseFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

// Name INFERRED (not recovered): describes what the code does.
void __dt__19CVexxKilledCreatureFv(char* self, int flags) {
    __dt__10CLinkCauseFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

// Name INFERRED (not recovered): describes what the code does.
void __dt__31CVexxSpecialCaseLinkConditionalFv(char* self, int flags) {
    __dt__16CLinkConditionalFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

// Name INFERRED (not recovered): describes what the code does.
void Reduce__22CActorList_9CCreature_Fv(x_std::list<ActorLink>* self) {
    for (x_std::list<ActorLink>::iterator it = self->begin(); it != self->end();) {
        if ((*it).target == 0)
            it = self->erase(it);
        else
            ++it;
    }
}

// Name INFERRED (not recovered): describes what the code does.
void __dt__33CLinkEventToApplyJinxAttackDamageFv(char* self, int flags) {
    __dt__10CLinkEventFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

// Name INFERRED (not recovered): describes what the code does.
void __dt__28CLinkEventToApplyJinxImpulseFv(char* self, int flags) {
    __dt__10CLinkEventFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

// Name INFERRED (not recovered): describes what the code does.
void __dt__30CLinkEventToDisplayJinxMessageFv(char* self, int flags) {
    textAt(self, 44).Free();
    __dt__10CLinkEventFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

// Name INFERRED (not recovered): describes what the code does.
void __dt__33CLinkEventToLockoutJinxAirControlFv(char* self, int flags) {
    __dt__10CLinkEventFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

// Name INFERRED (not recovered): describes what the code does.
void __dt__26CJinxNotificationLinkEventFv(char* self, int flags) {
    __dt__10CLinkEventFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

// Name INFERRED (not recovered): describes what the code does.
void __dt__21CSpecialCaseLinkEventFv(char* self, int flags) {
    __dt__10CLinkEventFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

// Name INFERRED (not recovered): describes what the code does.
void __dt__19CVexxTimerLinkEventFv(char* self, int flags) {
    __dt__10CLinkEventFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

// Name INFERRED (not recovered): describes what the code does.
void __dt__24CVexxConstraintLinkEventFv(char* self, int flags) {
    __dt__10CLinkEventFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

// Name INFERRED (not recovered): describes what the code does.
void __dt__22CVexxFeaturesLinkEventFv(char* self, int flags) {
    __dt__10CLinkEventFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

// Name INFERRED (not recovered): describes what the code does.
void __dt__23CVexxCountdownLinkEventFv(char* self, int flags) {
    textAt(self, 80).Free();
    textAt(self, 60).Free();
    __dt__10CLinkEventFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

// Name INFERRED (not recovered): describes what the code does.
void __dt__21CRespawnGameLinkEventFv(char* self, int flags) {
    textAt(self, 52).Free();
    textAt(self, 48).Free();
    __dt__10CLinkEventFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

// Name INFERRED (not recovered): describes what the code does.
void __dt__13CHudLinkEventFv(char* self, int flags) {
    textAt(self, 48).Free();
    __dt__10CLinkEventFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

// Name INFERRED (not recovered): describes what the code does.
void __dt__23CLinkEventXBOXDashboardFv(char* self, int flags) {
    __dt__10CLinkEventFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

// Name INFERRED (not recovered): describes what the code does.
void __dt__28CSpawnOnLevelReloadLinkEventFv(char* self, int flags) {
    textAt(self, 44).Free();
    __dt__10CLinkEventFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

// Name INFERRED (not recovered): describes what the code does.
void __dt__28CLinkEventToCheckSavedHeartsFv(char* self, int flags) {
    __dt__10CLinkEventFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

// Name INFERRED (not recovered): describes what the code does.
void __dt__17CCommandLinkEventFv(char* self, int flags) {
    textAt(self, 48).Free();
    __dt__10CLinkEventFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

// Name INFERRED (not recovered): describes what the code does.
void __dt__15CVexxLevelEventFv(char* self, int flags) {
    __dt__10CLinkEventFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

// Name INFERRED (not recovered): describes what the code does.
void __dt__13CGameMaterialFv(char* self, int flags) {
    __dt__9CMaterialFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

void __dt__12CGameNavLinkFv(char* self, int flags) {
    __dt__8CNavLinkFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

void clear__Q25x_std80vector_23CPlayerAttackDamageInfo_Q25x_std36allocator_23CPlayerAttackDamageInfo__Fv(x_std::vector<Item40>* self) { self->clear(); }
}
