// Vexx (GJXP51) - separate copies of container members that enemies, the HUD, the water and the follow camera use, and a few behaviours
// Range: 0x80254F64 - 0x80256F3C
#include "game/stl_containers.hpp"
#include "game/x_list.hpp"
#include "game/engine_runtime_tail_types.hpp"

struct NameString {
    char* data;
    ~NameString() {
        if (data != m_EmptyData__Q25x_std6string)
            Delete__Q25x_std6stringFv(this);
    }
};
struct NamedGroup {
    NameString name;
    char unknown4[12];
    char members[24];               // 16: list of actors
    ~NamedGroup() { DestroyActorList(members, 0); }
};
class CActor {
public:
    char unknown0[608];
    void* table;                    // 608
    ~CActor();
};
struct NamedGroups : CActor {
    int word612;
    NamedGroup groups[1];           // 616
    ~NamedGroups();
};

extern "C" {
extern char __vt__11CAttachment[];
extern char __vt__10CGenerator[];
extern char __vt__9CWindShip[];
extern char __vt__6CWings[];
extern char __vt__24CDynamicMeshResourceBase[];

IntPair* erase__Q25x_std96vector_Q25x_std23pair_P6CActor_P6CActor__Q25x_std44allocator_Q25x_std23pair_P6CActor_P6CActor___FPQ25x_std23pair_P6CActor_P6CActor_(PairVector* self, IntPair* position) { return self->erase(position); }

bool Erase__22CActorList_9CBlastBug_FPC9CBlastBug(LinkList* self, const ActorLink* actor) {
    bool found = false;
    for (LinkList::iterator it = self->begin(); !found && it != self->end(); ++it) {
        if ((*it).target == actor) {
            found = true;
            self->erase(it);
        }
    }
    return found;
}

void Add__22CActorList_9CBlastBug_FP9CBlastBug(LinkList* self, ActorLink* actor) {
    if (actor)
        self->push_back(ActorLink(actor));
}

bool Erase__22CActorList_9CCreature_FPC9CCreature(LinkList* self, const ActorLink* actor) {
    bool found = false;
    for (LinkList::iterator it = self->begin(); !found && it != self->end(); ++it) {
        if ((*it).target == actor) {
            found = true;
            self->erase(it);
        }
    }
    return found;
}

void Add__22CActorList_9CCreature_FP9CCreature(LinkList* self, ActorLink* actor) {
    if (actor)
        self->push_back(ActorLink(actor));
}

void fill_Pi_Q28CNavData21_enum_577Creature_cpp___5x_stdFPiPiRCQ28CNavData21_enum_577Creature_cpp(int* first, int* last, const int& value) { Fill(first, last, value); }

void fill_Pi_Q28CNavData16_enum_570Rex_cpp___5x_stdFPiPiRCQ28CNavData16_enum_570Rex_cpp(int* first, int* last, const int& value) { Fill(first, last, value); }

// Name INFERRED (not recovered): describes what the code does.
void __dt__11CAttachmentFv(TableActor* self, int flags) {
    self->table = __vt__11CAttachment;
    __dt__6CActorFv(self, flags);
}

void Reduce__19CActorList_6CActor_Fv(LinkList* self) {
    for (LinkList::iterator it = self->begin(); it != self->end();) {
        if (!(*it).target)
            it = self->erase(it);
        else
            ++it;
    }
}

void Add__19CActorList_6CActor_FP6CActor(LinkList* self, ActorLink* actor) {
    if (actor)
        self->push_back(ActorLink(actor));
}

bool Erase__19CActorList_6CActor_FPC6CActor(LinkList* self, const ActorLink* actor) {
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
// Name INFERRED (not recovered): describes what the code does.
NamedGroups::~NamedGroups() { table = __vt__10CGenerator; }
extern "C" {

bool Has__19CActorList_6CActor_FPC6CActor(TargetList* self, const void* actor) {
    bool found = false;
    if (actor) {
        for (TargetList::iterator it = self->begin(); !found && it != self->end(); ++it)
            found = *it == actor;
    }
    return found;
}

// Name INFERRED (not recovered): describes what the code does.
void __dt__9CWindShipFv(TableActor* self, int flags) {
    self->table = __vt__9CWindShip;
    __dt__6CActorFv(self, flags);
}

// Name INFERRED (not recovered): describes what the code does.
void __dt__6CWingsFv(TableActor* self, int flags) {
    self->table = __vt__6CWings;
    __dt__6CActorFv(self, flags);
}

void reserve__Q25x_std70vector_P17CCountdownDisplay_Q25x_std31allocator_P17CCountdownDisplay__FUi(IntVector* self, unsigned int count) { self->reserve(count); }

void __dt__Q25x_std70vector_P17CCountdownDisplay_Q25x_std31allocator_P17CCountdownDisplay__Fv(IntVector* self, int flags) {
    self->clear();
    x_std::deallocate(self->first);
    if (flags & 1)
        __builtin_delete(self);
}

int* erase__Q25x_std70vector_P17CCountdownDisplay_Q25x_std31allocator_P17CCountdownDisplay__FPP17CCountdownDisplay(IntVector* self, int* position) { return self->erase(position); }

int* find_PP17CCountdownDisplay_P17CCountdownDisplay___5x_stdFPP17CCountdownDisplayPP17CCountdownDisplayRCP17CCountdownDisplay(int* first, int* last, const int& value) { return Find(first, last, value); }

x_std::vector<int>* __ct__Q25x_std70vector_P17CCountdownDisplay_Q25x_std31allocator_P17CCountdownDisplay__FRCQ25x_std31allocator_P17CCountdownDisplay_(IntVector* self) { return self->init(); }

void push_back__Q25x_std70vector_P17CCountdownDisplay_Q25x_std31allocator_P17CCountdownDisplay__FRCP17CCountdownDisplay(IntVector* self, const IntVector::Item& value) {
    if (self->capacity <= self->last)
        reserve__Q25x_std70vector_P17CCountdownDisplay_Q25x_std31allocator_P17CCountdownDisplay__FUi(self, self->size() + 1);
    self->append(value);
}

void PrintNothing(void*, ...) {}

// Name from the official library, identified by use; not in the PS2 symbols.
void assign__Q25x_std32vector_i_Q25x_std12allocator_i__FUiRCi(IntVector* self, unsigned int count, const IntVector::Item& value) {
    self->clear();
    reserve__Q25x_std32vector_i_Q25x_std12allocator_i__FUi(self, count);
    for (; count != 0; --count) {
        if (self->capacity <= self->last)
            reserve__Q25x_std32vector_i_Q25x_std12allocator_i__FUi(self, self->size() + 1);
        self->append(value);
    }
}

// Name from the official library, identified by use; not in the PS2 symbols.
IntVector* __ct__Q25x_std32vector_i_Q25x_std12allocator_i__FUiRCiRCQ25x_std12allocator_i_(IntVector* self, unsigned int count, const IntVector::Item& value) {
    self->init();
    assign__Q25x_std32vector_i_Q25x_std12allocator_i__FUiRCi(self, count, value);
    return self;
}

VectorGroup* __ct__Q219CStaticMeshResource9GeomGroupFv(VectorGroup* self) { return new (reinterpret_cast<InPlace*>(self)) VectorGroup; }

void __dt__24CDynamicMeshResourceBaseFv(OwnerPart* self, int flags) {
    self->table = __vt__24CDynamicMeshResourceBase;
    delete self->owned;
    self->owned = 0;
    __dt__Q25x_std112vector_39TResourceHandle_Q25Morph12CMorphStream__Q25x_std52allocator_39TResourceHandle_Q25Morph12CMorphStream___Fv(self->part100, 2);
    __dt__Q24Anim9CSkeletonFv(self->part80, 2);
    __dt__13CMeshResourceFv(self, flags);
}

void __dt__16CPS2AlphaManagerFv(void* self) { __dt__13CAlphaManagerFv(self); }

// Name from the official library, identified by use; not in the PS2 symbols.
void fill_Pc_i___5x_stdFPcPcRCi(char* first, char* last, const int& value) {
    for (; first != last; ++first)
        *first = value;
}

ActorFloatList::iterator begin__Q25x_std60list_P13CScreenSprite_Q25x_std27allocator_P13CScreenSprite__Fv(ActorFloatList* self) { return self->begin(); }

ActorFloatList::iterator end__Q25x_std60list_P13CScreenSprite_Q25x_std27allocator_P13CScreenSprite__Fv(ActorFloatList* self) { return self->end(); }

NumberList::iterator erase__Q25x_std60list_P13CScreenSprite_Q25x_std27allocator_P13CScreenSprite__FQ35x_std60list_P13CScreenSprite_Q25x_std27allocator_P13CScreenSprite__8iterator(NumberList* self, const NumberList::iterator& position) { return self->erase(position); }

ListHeader* __ct__Q25x_std60list_P13CScreenSprite_Q25x_std27allocator_P13CScreenSprite__FRCQ25x_std27allocator_P13CScreenSprite_(ListHeader* self) { return self->init(); }

void __dt__Q25x_std60list_P13CScreenSprite_Q25x_std27allocator_P13CScreenSprite__Fv(NumberList* self, int flags) {
    self->clear();
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

void push_back__Q25x_std60list_P13CScreenSprite_Q25x_std27allocator_P13CScreenSprite__FRCP13CScreenSprite(NumberList* self, const int& value) { self->push_back(value); }

void __dt__Q25x_std106vector_PQ217CSimpleAnimations14CAnimationInfo_Q25x_std49allocator_PQ217CSimpleAnimations14CAnimationInfo__Fv(IntVector* self, int flags) {
    self->clear();
    x_std::deallocate(self->first);
    if (flags & 1)
        __builtin_delete(self);
}

void insert__Q25x_std106vector_PQ217CSimpleAnimations14CAnimationInfo_Q25x_std49allocator_PQ217CSimpleAnimations14CAnimationInfo__FUiUiRCPQ217CSimpleAnimations14CAnimationInfo(IntVector* self, unsigned int index, unsigned int count, const int& value) { self->insert(index, count, value); }

void resize__Q25x_std106vector_PQ217CSimpleAnimations14CAnimationInfo_Q25x_std49allocator_PQ217CSimpleAnimations14CAnimationInfo__FUiPQ217CSimpleAnimations14CAnimationInfo(IntVector* self, unsigned int count, int value) {
    unsigned int length = self->size();
    if (count == 0)
        self->clear();
    else if (count > length)
        insert__Q25x_std106vector_PQ217CSimpleAnimations14CAnimationInfo_Q25x_std49allocator_PQ217CSimpleAnimations14CAnimationInfo__FUiUiRCPQ217CSimpleAnimations14CAnimationInfo(self, length, count - length, value);
    else if (count < length)
        self->erase(count, length - count);
}

void reserve__Q25x_std106vector_PQ217CSimpleAnimations14CAnimationInfo_Q25x_std49allocator_PQ217CSimpleAnimations14CAnimationInfo__FUi(IntVector* self, unsigned int count) { self->reserve(count); }

x_std::vector<int>* __ct__Q25x_std106vector_PQ217CSimpleAnimations14CAnimationInfo_Q25x_std49allocator_PQ217CSimpleAnimations14CAnimationInfo__FRCQ25x_std49allocator_PQ217CSimpleAnimations14CAnimationInfo_(IntVector* self) { return self->init(); }

void pop_back__Q25x_std106vector_PQ217CSimpleAnimations14CAnimationInfo_Q25x_std49allocator_PQ217CSimpleAnimations14CAnimationInfo__Fv(IntVector* self) { self->pop_back(); }

// Name INFERRED (not recovered): describes what the code does.
void __dt__15CStaticMeshBaseFv(void* self) { __dt__5CMeshFv(self); }

const unsigned char& max_Uc___5x_stdFRCUcRCUc(const unsigned char& a, const unsigned char& b) { return a < b ? b : a; }

void reserve__Q25x_std46vector_7vector3_Q25x_std19allocator_7vector3__FUi(VectorVector* self, unsigned int count) { self->reserve(count); }

void reserve__Q25x_std32vector_f_Q25x_std12allocator_f__FUi(FloatVector* self, unsigned int count) { self->reserve(count); }

void push_back__Q25x_std196list_Q25x_std74pair_17safe_ptr_6CActor__Q225CFreeFollowCameraBehavior17ActorToFollowInfo__Q25x_std95allocator_Q25x_std74pair_17safe_ptr_6CActor__Q225CFreeFollowCameraBehavior17ActorToFollowInfo___FRCQ25x_std74pair_17safe_ptr_6CActor__Q225CFreeFollowCameraBehavior17ActorToFollowInfo_(ActorFollowList* self, const ActorFollowList::Item& value) { self->push_back(value); }

FollowInfo* Add__72CActorInfoList_6CActor_Q225CFreeFollowCameraBehavior17ActorToFollowInfo_FP6CActor(ActorFollowList* self, ActorLink* actor) {
    FollowInfo* info = 0;
    if (actor) {
        push_back__Q25x_std196list_Q25x_std74pair_17safe_ptr_6CActor__Q225CFreeFollowCameraBehavior17ActorToFollowInfo__Q25x_std95allocator_Q25x_std74pair_17safe_ptr_6CActor__Q225CFreeFollowCameraBehavior17ActorToFollowInfo___FRCQ25x_std74pair_17safe_ptr_6CActor__Q225CFreeFollowCameraBehavior17ActorToFollowInfo_(self, ActorFollowList::Item(ActorLink(actor), FollowInfo()));
        info = &self->back().info;
    }
    return info;
}

unsigned int CountFollowed(const ActorFloatList* self) { return self->count; }

ListHeader* __ct__Q25x_std196list_Q25x_std74pair_17safe_ptr_6CActor__Q225CFreeFollowCameraBehavior17ActorToFollowInfo__Q25x_std95allocator_Q25x_std74pair_17safe_ptr_6CActor__Q225CFreeFollowCameraBehavior17ActorToFollowInfo___FRCQ25x_std95allocator_Q25x_std74pair_17safe_ptr_6CActor__Q225CFreeFollowCameraBehavior17ActorToFollowInfo__(ListHeader* self) { return self->init(); }

ActorFloatList::iterator begin__Q25x_std196list_Q25x_std74pair_17safe_ptr_6CActor__Q225CFreeFollowCameraBehavior17ActorToFollowInfo__Q25x_std95allocator_Q25x_std74pair_17safe_ptr_6CActor__Q225CFreeFollowCameraBehavior17ActorToFollowInfo___Fv(ActorFloatList* self) { return self->begin(); }

ActorFloatList::iterator end__Q25x_std196list_Q25x_std74pair_17safe_ptr_6CActor__Q225CFreeFollowCameraBehavior17ActorToFollowInfo__Q25x_std95allocator_Q25x_std74pair_17safe_ptr_6CActor__Q225CFreeFollowCameraBehavior17ActorToFollowInfo___Fv(ActorFloatList* self) { return self->end(); }

ActorLink* Actor__72CActorInfoList_6CActor_Q225CFreeFollowCameraBehavior17ActorToFollowInfo_FRCQ35x_std196list_Q25x_std74pair_17safe_ptr_6CActor__Q225CFreeFollowCameraBehavior17ActorToFollowInfo__Q25x_std95allocator_Q25x_std74pair_17safe_ptr_6CActor__Q225CFreeFollowCameraBehavior17ActorToFollowInfo___8iterator(const ActorFloatList::iterator& position) { return (*position).actor.target; }

float* GetFollowInfo(const ActorFloatList::iterator& position) { return &(*position).info; }

LinkList::iterator erase__Q25x_std196list_Q25x_std74pair_17safe_ptr_6CActor__Q225CFreeFollowCameraBehavior17ActorToFollowInfo__Q25x_std95allocator_Q25x_std74pair_17safe_ptr_6CActor__Q225CFreeFollowCameraBehavior17ActorToFollowInfo___FQ35x_std196list_Q25x_std74pair_17safe_ptr_6CActor__Q225CFreeFollowCameraBehavior17ActorToFollowInfo__Q25x_std95allocator_Q25x_std74pair_17safe_ptr_6CActor__Q225CFreeFollowCameraBehavior17ActorToFollowInfo___8iterator(LinkList* self, const LinkList::iterator& position) { return self->erase(position); }

void push_back__Q25x_std46vector_7vector3_Q25x_std19allocator_7vector3__FRC7vector3(VectorVector* self, const VectorVector::Item& value) {
    if (self->capacity <= self->last)
        reserve__Q25x_std46vector_7vector3_Q25x_std19allocator_7vector3__FUi(self, self->size() + 1);
    self->append(value);
}

void push_back__Q25x_std32vector_f_Q25x_std12allocator_f__FRCf(FloatVector* self, const FloatVector::Item& value) {
    if (self->capacity <= self->last)
        reserve__Q25x_std32vector_f_Q25x_std12allocator_f__FUi(self, self->size() + 1);
    self->append(value);
}

void __dt__Q25x_std196list_Q25x_std74pair_17safe_ptr_6CActor__Q225CFreeFollowCameraBehavior17ActorToFollowInfo__Q25x_std95allocator_Q25x_std74pair_17safe_ptr_6CActor__Q225CFreeFollowCameraBehavior17ActorToFollowInfo___Fv(LinkList* self, int flags) {
    self->clear();
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

float* Info__72CActorInfoList_6CActor_Q225CFreeFollowCameraBehavior17ActorToFollowInfo_FPC6CActor(ActorFloatList* self, const ActorLink* actor) {
    float* info = 0;
    if (actor) {
        for (ActorFloatList::iterator it = self->begin(); !info && it != self->end(); ++it) {
            if ((*it).actor.target == actor)
                info = &(*it).info;
        }
    }
    return info;
}

bool Has__72CActorInfoList_6CActor_Q225CFreeFollowCameraBehavior17ActorToFollowInfo_FPC6CActor(TargetList* self, const void* actor) {
    bool found = false;
    if (actor) {
        for (TargetList::iterator it = self->begin(); !found && it != self->end(); ++it)
            found = *it == actor;
    }
    return found;
}

// Name INFERRED (not recovered): describes what the code does.
void __dt__18CCollisionTestTaskFv(TwoLinks* self, int flags) {
    self->second.Unlink();
    self->first.Unlink();
    __dt__11CSimpleTaskFv(self, flags);
}
}
