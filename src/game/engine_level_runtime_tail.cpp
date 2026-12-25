// Vexx (GJXP51) - separate copies of container members that enemies, the HUD, the water and the follow camera use, and a few behaviours
// Range: 0x80254F64 - 0x80256F3C
#include "game/stl_containers.hpp"
#include "game/x_list.hpp"
#include "game/engine_runtime_tail_types.hpp"

extern "C" {
extern char lbl_802CE2F0[];
extern char lbl_802CE920[];
extern char lbl_802CFEC8[];
extern char lbl_802D04F8[];
extern char lbl_802D2320[];

IntPair* fn_80254F64(PairVector* self, IntPair* position) { return self->erase(position); }

bool fn_80255000(LinkList* self, const ActorLink* actor) {
    bool found = false;
    for (LinkList::iterator it = self->begin(); !found && it != self->end(); ++it) {
        if ((*it).target == actor) {
            found = true;
            self->erase(it);
        }
    }
    return found;
}

void fn_802550EC(LinkList* self, ActorLink* actor) {
    if (actor)
        self->push_back(ActorLink(actor));
}

bool fn_802551F8(LinkList* self, const ActorLink* actor) {
    bool found = false;
    for (LinkList::iterator it = self->begin(); !found && it != self->end(); ++it) {
        if ((*it).target == actor) {
            found = true;
            self->erase(it);
        }
    }
    return found;
}

void fn_802552E4(LinkList* self, ActorLink* actor) {
    if (actor)
        self->push_back(ActorLink(actor));
}

void fn_802553F0(int* first, int* last, const int& value) { Fill(first, last, value); }

void fn_80255410(int* first, int* last, const int& value) { Fill(first, last, value); }

void fn_80255430(TableActor* self, int flags) {
    self->table = lbl_802CE2F0;
    __dt__6CActorFv(self, flags);
}

void fn_80255460(LinkList* self) {
    for (LinkList::iterator it = self->begin(); it != self->end();) {
        if (!(*it).target)
            it = self->erase(it);
        else
            ++it;
    }
}

void fn_80255538(LinkList* self, ActorLink* actor) {
    if (actor)
        self->push_back(ActorLink(actor));
}

bool fn_80255644(LinkList* self, const ActorLink* actor) {
    bool found = false;
    for (LinkList::iterator it = self->begin(); !found && it != self->end(); ++it) {
        if ((*it).target == actor) {
            found = true;
            self->erase(it);
        }
    }
    return found;
}

}
NamedGroups::~NamedGroups() { table = lbl_802CE920; }
extern "C" {

bool fn_802557C0(TargetList* self, const void* actor) {
    bool found = false;
    if (actor) {
        for (TargetList::iterator it = self->begin(); !found && it != self->end(); ++it)
            found = *it == actor;
    }
    return found;
}

void fn_80255828(TableActor* self, int flags) {
    self->table = lbl_802CFEC8;
    __dt__6CActorFv(self, flags);
}

void fn_80255858(TableActor* self, int flags) {
    self->table = lbl_802D04F8;
    __dt__6CActorFv(self, flags);
}

void fn_80255888(IntVector* self, unsigned int count) { self->reserve(count); }

void fn_802559AC(IntVector* self, int flags) {
    self->clear();
    x_std::deallocate(self->first);
    if (flags & 1)
        __builtin_delete(self);
}

int* fn_80255A48(IntVector* self, int* position) { return self->erase(position); }

int* fn_80255ADC(int* first, int* last, const int& value) { return Find(first, last, value); }

x_std::vector<int>* fn_80255B10(IntVector* self) { return self->init(); }

void push_back__Q25x_std70vector_P17CCountdownDisplay_Q25x_std31allocator_P17CCountdownDisplay__FRCP17CCountdownDisplay(IntVector* self, const IntVector::Item& value) {
    if (self->capacity <= self->last)
        fn_80255888(self, self->size() + 1);
    self->append(value);
}

void PrintNothing(void*, ...) {}

void fn_80255BF4(IntVector* self, unsigned int count, const IntVector::Item& value) {
    self->clear();
    fn_0x80229814(self, count);
    for (; count != 0; --count) {
        if (self->capacity <= self->last)
            fn_0x80229814(self, self->size() + 1);
        self->append(value);
    }
}

IntVector* fn_80255CBC(IntVector* self, unsigned int count, const IntVector::Item& value) {
    self->init();
    fn_80255BF4(self, count, value);
    return self;
}

VectorGroup* fn_80255D04(VectorGroup* self) { return new (reinterpret_cast<InPlace*>(self)) VectorGroup; }

void fn_80255D44(OwnerPart* self, int flags) {
    self->table = lbl_802D2320;
    delete self->owned;
    self->owned = 0;
    fn_0x8022A05C(self->part100, 2);
    __dt__Q24Anim9CSkeletonFv(self->part80, 2);
    __dt__13CMeshResourceFv(self, flags);
}

void fn_80255DD0(void* self) { fn_800F3E3C(self); }

void fn_80255DF0(char* first, char* last, const int& value) {
    for (; first != last; ++first)
        *first = value;
}

ActorFloatList::iterator fn_80255E10(ActorFloatList* self) { return self->begin(); }

ActorFloatList::iterator fn_80255E20(ActorFloatList* self) { return self->end(); }

NumberList::iterator fn_80255E2C(NumberList* self, const NumberList::iterator& position) { return self->erase(position); }

ListHeader* fn_80255EB8(ListHeader* self) { return self->init(); }

void fn_80255EF0(NumberList* self, int flags) {
    self->clear();
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

void push_back__Q25x_std60list_P13CScreenSprite_Q25x_std27allocator_P13CScreenSprite__FRCP13CScreenSprite(NumberList* self, const int& value) { self->push_back(value); }

void fn_80256028(IntVector* self, int flags) {
    self->clear();
    x_std::deallocate(self->first);
    if (flags & 1)
        __builtin_delete(self);
}

void fn_802560C4(IntVector* self, unsigned int index, unsigned int count, const int& value) { self->insert(index, count, value); }

void fn_8025640C(IntVector* self, unsigned int count, int value) {
    unsigned int length = self->size();
    if (count == 0)
        self->clear();
    else if (count > length)
        fn_802560C4(self, length, count - length, value);
    else if (count < length)
        self->erase(count, length - count);
}

void fn_802564B0(IntVector* self, unsigned int count) { self->reserve(count); }

x_std::vector<int>* fn_802565D4(IntVector* self) { return self->init(); }

void fn_802565FC(IntVector* self) { self->pop_back(); }

void fn_8025660C(void* self) { __dt__5CMeshFv(self); }

const unsigned char& fn_8025662C(const unsigned char& a, const unsigned char& b) { return a < b ? b : a; }

void fn_80256644(VectorVector* self, unsigned int count) { self->reserve(count); }

void fn_80256784(FloatVector* self, unsigned int count) { self->reserve(count); }

void fn_802568A8(ActorFollowList* self, const ActorFollowList::Item& value) { self->push_back(value); }

FollowInfo* fn_802569C0(ActorFollowList* self, ActorLink* actor) {
    FollowInfo* info = 0;
    if (actor) {
        fn_802568A8(self, ActorFollowList::Item(ActorLink(actor), FollowInfo()));
        info = &self->back().info;
    }
    return info;
}

unsigned int CountFollowed(const ActorFloatList* self) { return self->count; }

ListHeader* fn_80256B34(ListHeader* self) { return self->init(); }

ActorFloatList::iterator fn_80256B6C(ActorFloatList* self) { return self->begin(); }

ActorFloatList::iterator fn_80256B7C(ActorFloatList* self) { return self->end(); }

ActorLink* fn_80256B88(const ActorFloatList::iterator& position) { return (*position).actor.target; }

float* GetFollowInfo(const ActorFloatList::iterator& position) { return &(*position).info; }

LinkList::iterator fn_80256BA0(LinkList* self, const LinkList::iterator& position) { return self->erase(position); }

void push_back__Q25x_std46vector_7vector3_Q25x_std19allocator_7vector3__FRC7vector3(VectorVector* self, const VectorVector::Item& value) {
    if (self->capacity <= self->last)
        fn_80256644(self, self->size() + 1);
    self->append(value);
}

void push_back__Q25x_std32vector_f_Q25x_std12allocator_f__FRCf(FloatVector* self, const FloatVector::Item& value) {
    if (self->capacity <= self->last)
        fn_80256784(self, self->size() + 1);
    self->append(value);
}

void fn_80256D48(LinkList* self, int flags) {
    self->clear();
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

float* fn_80256E10(ActorFloatList* self, const ActorLink* actor) {
    float* info = 0;
    if (actor) {
        for (ActorFloatList::iterator it = self->begin(); !info && it != self->end(); ++it) {
            if ((*it).actor.target == actor)
                info = &(*it).info;
        }
    }
    return info;
}

bool fn_80256E74(TargetList* self, const void* actor) {
    bool found = false;
    if (actor) {
        for (TargetList::iterator it = self->begin(); !found && it != self->end(); ++it)
            found = *it == actor;
    }
    return found;
}

void fn_80256EDC(TwoLinks* self, int flags) {
    self->second.Unlink();
    self->first.Unlink();
    fn_8021917C(self, flags);
}
}
