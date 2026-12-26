// Vexx (GJXP51) - separate copies of the container members of the Yabu bosses: actors with a number
// Range: 0x80254848 - 0x80254F64. The Yabu files (0x801B7874 and later) are the first that call them.
#include "game/stl_containers.hpp"
#include "game/x_list.hpp"
#include "game/engine_runtime_tail_types.hpp"

extern "C" {
// 0.0f: constants of Yabu.cpp, which has the first callers. The first and the last (0x80282CE4 and 0x80282CF8) belong to functions of this file.
extern const float lbl_80282CE4[6];

float* AddActorFloat(ActorFloatList* self, ActorLink* actor) {
    float* info = 0;
    if (actor) {
        const float info0 = lbl_80282CE4[0];
        Append(self, ActorFloatList::Item(ActorLink(actor), info0));
        info = &self->back().info;
    }
    return info;
}

void reserve__Q25x_std96vector_Q25x_std23pair_P6CActor_P6CActor__Q25x_std44allocator_Q25x_std23pair_P6CActor_P6CActor___FUi(PairVector* self, unsigned int count) { self->reserve(count); }

void assign__Q25x_std96vector_Q25x_std23pair_P6CActor_P6CActor__Q25x_std44allocator_Q25x_std23pair_P6CActor_P6CActor___FUiRCQ25x_std23pair_P6CActor_P6CActor_(PairVector* self, unsigned int count, const PairVector::Item& value) {
    self->clear();
    reserve__Q25x_std96vector_Q25x_std23pair_P6CActor_P6CActor__Q25x_std44allocator_Q25x_std23pair_P6CActor_P6CActor___FUi(self, count);
    for (; count != 0; --count) {
        if (self->capacity <= self->last)
            reserve__Q25x_std96vector_Q25x_std23pair_P6CActor_P6CActor__Q25x_std44allocator_Q25x_std23pair_P6CActor_P6CActor___FUi(self, self->size() + 1);
        self->append(value);
    }
}

void __dt__Q25x_std96vector_Q25x_std23pair_P6CActor_P6CActor__Q25x_std44allocator_Q25x_std23pair_P6CActor_P6CActor___Fv(PairVector* self, int flags) {
    self->clear();
    x_std::deallocate(self->first);
    if (flags & 1)
        __builtin_delete(self);
}

// Name INFERRED (not recovered): describes what the code does.
void Reset__13CRandomPeriodFv(RandomTimer* self) {
    self->left = self->base + x_frand(-self->spread, self->spread);
    const float least = lbl_80282CE4[5];
    self->left = x_std::max(self->left, least);
    self->elapsed = lbl_80282CE4[5];
}

ListHeader* __ct__Q25x_std102list_Q25x_std27pair_17safe_ptr_6CActor__f__Q25x_std48allocator_Q25x_std27pair_17safe_ptr_6CActor__f___FRCQ25x_std48allocator_Q25x_std27pair_17safe_ptr_6CActor__f__(ListHeader* self) { return self->init(); }

ActorFloatList::iterator BeginActorFloats(ActorFloatList* self) { return self->begin(); }

ActorFloatList::iterator EndActorFloats(ActorFloatList* self) { return self->end(); }

ActorLink* GetActorOfFloat(const ActorFloatList::iterator& position) { return (*position).actor.target; }

LinkList::iterator erase__Q25x_std102list_Q25x_std27pair_17safe_ptr_6CActor__f__Q25x_std48allocator_Q25x_std27pair_17safe_ptr_6CActor__f___FQ35x_std102list_Q25x_std27pair_17safe_ptr_6CActor__f__Q25x_std48allocator_Q25x_std27pair_17safe_ptr_6CActor__f___8iterator(LinkList* self, const LinkList::iterator& position) { return self->erase(position); }

float* GetActorFloat(const ActorFloatList::iterator& position) { return &(*position).info; }

unsigned int CountActorFloats(const ActorFloatList* self) { return self->count; }

FloatPair* make_pair_f_f___5x_stdFRCfRCf(FloatPair* self, const float& a, const float& b) { return new (reinterpret_cast<InPlace*>(self)) FloatPair(a, b); }

PairVector* __ct__Q25x_std96vector_Q25x_std23pair_P6CActor_P6CActor__Q25x_std44allocator_Q25x_std23pair_P6CActor_P6CActor___FUiRCQ25x_std23pair_P6CActor_P6CActor_RCQ25x_std44allocator_Q25x_std23pair_P6CActor_P6CActor__(PairVector* self, unsigned int count, const PairVector::Item& value) {
    self->init();
    assign__Q25x_std96vector_Q25x_std23pair_P6CActor_P6CActor__Q25x_std44allocator_Q25x_std23pair_P6CActor_P6CActor___FUiRCQ25x_std23pair_P6CActor_P6CActor_(self, count, value);
    return self;
}

// Name from the official library, identified by use; not in the PS2 symbols.
IntPair* find_PQ25x_std23pair_P6CActor_P6CActor__Q25x_std23pair_P6CActor_P6CActor____5x_stdFPQ25x_std23pair_P6CActor_P6CActor_PQ25x_std23pair_P6CActor_P6CActor_RCQ25x_std23pair_P6CActor_P6CActor_(IntPair* first, IntPair* last, const IntPair& value) { return Find(first, last, value); }

bool empty__Q25x_std102list_Q25x_std27pair_17safe_ptr_6CActor__f__Q25x_std48allocator_Q25x_std27pair_17safe_ptr_6CActor__f___CFv(const LinkList* self) { return self->count == 0; }

void __dt__Q25x_std102list_Q25x_std27pair_17safe_ptr_6CActor__f__Q25x_std48allocator_Q25x_std27pair_17safe_ptr_6CActor__f___Fv(LinkList* self, int flags) {
    self->clear();
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}
}
