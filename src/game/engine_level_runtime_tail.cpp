// Separate copies of container members, and a few behaviours between them (0x80251E30-0x80256F3C).
#include "game/stl_containers.hpp"
#include "game/x_list.hpp"
#include "game/engine_runtime_tail_types.hpp"

extern "C" {
extern char lbl_802B61D8[];
extern char lbl_802B6500[];
extern char lbl_802B6C30[];
extern char lbl_802B6C78[];
extern char lbl_802B6CC0[];
extern char lbl_802B6FE8[];
extern char lbl_802B76C0[];
extern char lbl_802B8968[];
extern char lbl_802B92C8[];
extern char lbl_802CE2F0[];
extern char lbl_802CE920[];
extern char lbl_802CFEC8[];
extern char lbl_802D04F8[];
extern char lbl_802D2320[];

void fn_80251E30(PairVector* self, const PairVector::Item& value) {
    if (self->capacity <= self->last)
        fn_8025142C(self, self->size() + 1);
    self->append(value);
}

void fn_80251EA8(LinkedVector* self, unsigned int index, unsigned int count) { self->erase(index, count); }

void fn_80251FCC(LinkedVector* self, unsigned int count) { self->reserve(count); }

x_std::vector<int>* fn_80252150(IntVector* self) { return self->init(); }

void fn_80252178(LinkedVector* self) { fn_80251EA8(self, 0, self->size()); }

void fn_802521B8(LinkedVector* self, int flags) {
    fn_80251EA8(self, 0, self->size());
    x_std::deallocate(self->first);
    if (flags & 1)
        __builtin_delete(self);
}

void fn_80252244(IntVector* self, int flags) {
    self->clear();
    x_std::deallocate(self->first);
    if (flags & 1)
        __builtin_delete(self);
}

void fn_802522E0(IntVector* self, unsigned int count) { self->reserve(count); }

void fn_80252404(IntVector* self, unsigned int count, const IntVector::Item& value) {
    self->clear();
    fn_802522E0(self, count);
    for (; count != 0; --count) {
        if (self->capacity <= self->last)
            fn_802522E0(self, self->size() + 1);
        self->append(value);
    }
}

}
TimedValue::TimedValue(int v, float t) : value(v), time(t), elapsed(0.0f), state(0) {}
extern "C" {

void fn_802524F0(ItemVector* self, const ItemVector::Item& value) {
    if (self->capacity <= self->last)
        fn_8024EAC8(self, self->size() + 1);
    self->append(value);
}

IntVector* fn_80252578(IntVector* self, unsigned int count, const IntVector::Item& value) {
    self->init();
    fn_80252404(self, count, value);
    return self;
}

x_std::vector<int>* fn_802525C0(IntVector* self) { return self->init(); }

DeleteObject fn_802525E8(DeletableObject** first, DeletableObject** last, DeleteObject action) {
    for (; first != last; ++first)
        action(*first);
    return action;
}

void fn_80252660(ItemVector* self, int flags) {
    fn_8024EC04(self);
    x_std::deallocate(self->first);
    if (flags & 1)
        __builtin_delete(self);
}

void fn_802526CC(int* first, int* last, const int& value) { Fill(first, last, value); }

void fn_802526EC(NumberListVector* self, unsigned int index, unsigned int count) { self->erase(index, count); }

void fn_802527DC(NumberListVector* self, unsigned int count) { self->reserve(count); }

x_std::vector<int>* fn_80252968(IntVector* self) { return self->init(); }

void fn_80252990(NumberListVector* self, const NumberListVector::Item& value) {
    if (self->capacity <= self->last)
        fn_802527DC(self, self->size() + 1);
    self->append(value);
}

void fn_80252A60(NumberListVector* self, int flags) {
    fn_802526EC(self, 0, self->size());
    x_std::deallocate(self->first);
    if (flags & 1)
        __builtin_delete(self);
}

void fn_80252AEC(WaitingActor* self) {
    fn_801F068C(self);
    StateOwner* state = static_cast<StateOwner*>(__nw__FUi(sizeof(StateOwner)));
    state->table = lbl_802B6C78;
    fn_8019B83C(self, 0, state);
}

void fn_80252B3C(TableActor* self, int flags) {
    self->table = lbl_802B61D8;
    fn_801F065C(self, flags);
}

int fn_80252B6C() { return 1; }

void fn_80252B74(WaitingActor* self) { fn_8019B8A0(self, *self->pending); }

void fn_80252B9C(WaitingActor* self) {
    fn_801F068C(self);
    StateOwner* state = static_cast<StateOwner*>(__nw__FUi(sizeof(StateOwner)));
    state->table = lbl_802B6C30;
    fn_8019B83C(self, 0, state);
}

void fn_80252BEC(TableActor* self, int flags) {
    self->table = lbl_802B6500;
    fn_801F065C(self, flags);
}

int fn_80252C1C() { return 1; }

void fn_80252C24(WaitingActor* self) { fn_8019B8A0(self, *self->pending); }

void fn_80252C4C(StateTable* self, int flags) {
    self->table = lbl_802B6C30;
    fn_801F0870(self, flags);
}

void fn_80252C7C() {}

int fn_80252C80(void*, StageActor* actor) {
    if (actor->level->player->word708) {
        fn_801936B4(actor->held, 0);
        actor->V55();
        actor->held = 0;
    }
    return 0;
}

void fn_80252CEC() {}

void fn_80252CF0(StateTable* self, int flags) {
    self->table = lbl_802B6C78;
    fn_801F0870(self, flags);
}

void fn_80252D20(void*, StageActor* actor) {
    StageActor* held = actor->held;
    AddPublicSetting__6CActorFQ26CActor17PublicSettingType(held, 8192);
    if (x_strcmp__FPCcT0("MinigameShadowVexx", held->name) == 0)
        SetPosition__6CActorFRC7vector3(actor, held->spot->position);
    else
        SetPosition__6CActorFRC7vector3(actor, held->origin);
    StageActor* player = actor->level->player;
    if (player->V99(held))
        player->V106(held);
    fn_801936B4(held, actor);
}

// Is the held actor gone, or replaced by the player?
static inline bool IsFinished(StageActor* held, StageActor* player) {
    if (held->word2124) {
        if (!held->IsDead() && held == player->actor672) {
            if (held != player->actor856)
                held->Associate()->V55();
            fn_800CB864(held, 1, 1, 0.0f);
        }
        bool done = false;
        if (fn_8019EA50(player))
            done = held == player->actor856;
        return done;
    }
    if (held->ModeId() != 30)
        held->V76(30);
    return false;
}

int fn_80252DE4(void*, StageActor* actor) {
    StageActor* held = actor->held;
    StageActor* player = actor->level->player;
    held->GetPhysics()->velocity.x = 0.0f;
    held->GetPhysics()->velocity.z = 0.0f;
    if (IsFinished(held, player)) {
        fn_801936B4(actor->held, 0);
        actor->V55();
        actor->held = 0;
    }
    return 0;
}

void fn_80252FA0() {}

void fn_80252FA4(WaitingActor* self) {
    fn_801F068C(self);
    StateOwner* state = static_cast<StateOwner*>(__nw__FUi(sizeof(StateOwner)));
    state->table = lbl_802B6FE8;
    fn_8019B83C(self, 0, state);
}

void fn_80252FF4(TableActor* self, int flags) {
    self->table = lbl_802B6CC0;
    fn_801F065C(self, flags);
}

int fn_80253024() { return 1; }

void fn_8025302C(WaitingActor* self) { fn_8019B8A0(self, *self->pending); }

void fn_80253054(StateTable* self, int flags) {
    self->table = lbl_802B6FE8;
    fn_801F0870(self, flags);
}

void fn_80253084(void*, StageActor* actor) {
    StageActor* held = actor->held;
    AddPublicSetting__6CActorFQ26CActor17PublicSettingType(held, 8192);
    bool placed = held->spot != 0;
    if (placed) {
        StageActor* player = actor->level->player;
        int number = held->number;
        player->replaced[number] = fn_80198314(held);
        SetActive__6CActorFi(fn_80198314(held), 0);
    }
    fn_801936B4(held, actor);
}

int fn_80253114(void*, StageActor* actor) {
    StageActor* held = actor->held;
    held->GetPhysics()->velocity.x = 0.0f;
    held->GetPhysics()->velocity.z = 0.0f;
    if (held->ModeId() != 30)
        held->V76(30);
    if (held->word2124) {
        fn_801936B4(actor->held, 0);
        actor->V55();
        StageActor* released = actor->held;
        StageActor* player = actor->level->player;
        int number = released->number;
        RemovePublicSetting__6CActorFQ26CActor17PublicSettingType(released, 8192);
        if (player->replaced[number]) {
            fn_801936B4(released, player->replaced[number]);
            SetActive__6CActorFi(fn_80198314(released), 1);
            player->replaced[number] = 0;
        }
        actor->held = 0;
    }
    return 0;
}

void fn_80253244() {}

void fn_80253248(int* first, int* last, const int& value) { Fill(first, last, value); }

void fn_80253268(RouteActor* self, int flags) {
    self->table = lbl_802B76C0;
    fn_0x8022445C(self->route, 2);
    __dt__6CActorFv(self, flags);
}

void fn_802532B8(int* first, int* last) { Reverse(first, last); }

void fn_802532F8(int* first, int* last) {
    for (unsigned int count = last - first; count > 1; ++first) {
        --count;
        int* other = first + x_rand2(0, count);
        Swap(*first, *other);
    }
}

void ReserveMessages(IntVector* self, unsigned int count) { self->reserve(count); }

int* fn_80253484(IntVector* self, int* position) { return self->erase(position); }

int* fn_80253518(int* first, int* last, const int& value) { return Find(first, last, value); }

void PopBackMessage(IntVector* self) { self->pop_back(); }

x_std::vector<int>* ConstructMessages(IntVector* self) { return self->init(); }

void PushBackMessage(IntVector* self, const IntVector::Item& value) {
    if (self->capacity <= self->last)
        ReserveMessages(self, self->size() + 1);
    self->append(value);
}

void fn_802535F4(TableActor* self, int flags) {
    self->table = lbl_802B8968;
    fn_80208A4C(self, flags);
}

void fn_80253624(TableActor* self, int flags) {
    self->table = lbl_802B8968;
    fn_80208A4C(self, flags);
}

void fn_80253654(TableActor* self, int flags) {
    self->table = lbl_802B8968;
    fn_80208A4C(self, flags);
}

void fn_80253684(TableActor* self, int flags) {
    self->table = lbl_802B8968;
    fn_80208A4C(self, flags);
}

void fn_802536B4(TableActor* self, int flags) {
    self->table = lbl_802B8968;
    fn_80208A4C(self, flags);
}

void fn_802536E4(TableActor* self, int flags) {
    self->table = lbl_802B8968;
    fn_80208A4C(self, flags);
}

void fn_80253714(TableActor* self, int flags) {
    self->table = lbl_802B92C8;
    fn_80208A4C(self, flags);
}

void fn_80253744(x_std::vector<Item16>* self) { self->clear(); }

void fn_8025377C(x_std::vector<Item16>* self, unsigned int index, unsigned int count, const Item16& value) { self->insert(index, count, value); }

void fn_80253B9C(x_std::vector<Item16>* self, unsigned int count, const Item16& value) {
    unsigned int length = self->size();
    if (count == 0)
        fn_80253744(self);
    else if (count > length)
        fn_8025377C(self, length, count - length, value);
    else if (count < length)
        self->erase(count, length - count);
}

void fn_80253C18(Controls* self, Bindable* object) {
    self->stopped = 0;
    if (object) {
        int i;
        for (i = 0; !self->stopped && i < self->count; ++i) {
            const Binding& binding = self->bindings[i];
            BindingState& state = self->states.State(i);
            if (binding.flag)
                object->*binding.flag = state.down;
            if (binding.level)
                object->*binding.level = state.value;
        }
        for (i = 0; !self->stopped && i < self->count; ++i) {
            BindingState& state = self->states.State(i);
            const Binding& binding = self->bindings[i];
            if (state.down) {
                if (state.changed) {
                    if (binding.onPress)
                        (object->*binding.onPress)(state.time, state.value);
                } else {
                    if (binding.onHold)
                        (object->*binding.onHold)(state.time, state.value);
                }
            } else {
                if (state.changed) {
                    if (binding.onRelease)
                        (object->*binding.onRelease)(state.time);
                } else {
                    if (binding.onIdle)
                        (object->*binding.onIdle)(state.time);
                }
            }
        }
    }
    self->stopped = 0;
}

// INFERRED name.
static inline bool UsesAxis(const Binding& binding) {
    bool uses = true;
    if (binding.axis == kNoAxis)
        uses = false;
    return uses;
}

void fn_80253ECC(Controls* self, Bindable* object, float seconds) {
    int held = self->pad.Held();
    int pressed = self->pad.Pressed();
    int available = self->pad.Available();
    for (int i = 0; i < self->count; ++i) {
        const Binding& binding = self->bindings[i];
        BindingState& state = self->states.State(i);
        int wasDown = state.down;
        int hadChanged = state.changed;
        bool usesAxis = UsesAxis(binding);
        float level = usesAxis ? self->pad.Axis(binding.axis) : 0.0f;
        int down = 0;
        int buttons = binding.buttons & held;
        if (buttons == binding.buttons && (buttons == 0 || state.down || (buttons & pressed))
            && (binding.required & available) == binding.required && (!usesAxis || level != 0.0f))
            down = 1;
        state.down = down;
        state.changed = down != wasDown;
        if (down && state.changed)
            state.time = 0.0f;
        else if (!down && hadChanged)
            state.time = 0.0f;
        else
            state.time += seconds;
        state.value = 0.0f;
        if (state.down) {
            int left = binding.valueButtons;
            for (int bit = 0; left && bit < 24; ++bit) {
                int button = 1 << bit;
                if (left & button) {
                    state.value += self->pad.Pressure(button);
                    left &= ~button;
                }
            }
            if (binding.valueAxis != kNoAxis)
                state.value += self->pad.Axis(binding.valueAxis);
        }
    }
    if (object)
        fn_80253C18(self, object);
}

void fn_80254108(ItemVector* self, int flags) {
    fn_80253744(self);
    x_std::deallocate(self->first);
    if (flags & 1)
        __builtin_delete(self);
}

Controls* fn_80254174(Controls* self) { return new (reinterpret_cast<InPlace*>(self)) Controls; }

void fn_802541C4(Controls* self, const Binding* bindings, int count) {
    self->oldBindings = self->bindings;
    self->oldCount = self->count;
    self->bindings = bindings;
    if (bindings)
        self->count = count;
    else
        self->count = 0;
    EmptyState empty;
    fn_80253B9C(&self->states, self->count, empty);
    for (int i = 0; i < self->count; ++i) {
        BindingState& state = self->states.State(i);
        state.down = 0;
        state.changed = 0;
        state.time = 0.0f;
        state.value = 0.0f;
    }
    self->stopped = 1;
}

PlaceInfo* fn_80254298(ActorPlaceList* self, ActorLink* actor) {
    PlaceInfo* info = 0;
    if (actor) {
        self->push_back(ActorPlaceList::Item(ActorLink(actor), PlaceInfo()));
        info = &self->back().info;
    }
    return info;
}

bool fn_8025442C(LinkList* self, const ActorLink* actor) {
    bool found = false;
    for (LinkList::iterator it = self->begin(); !found && it != self->end(); ++it) {
        if ((*it).target == actor) {
            found = true;
            self->erase(it);
        }
    }
    return found;
}

void fn_80254518(LinkList* self) {
    for (LinkList::iterator it = self->begin(); it != self->end();) {
        if (!(*it).target)
            it = self->erase(it);
        else
            ++it;
    }
}

unsigned int CountMiniGameActors(const ActorFloatList* self) { return self->count; }

ActorFloatList::iterator fn_802545F8(ActorFloatList* self) { return self->begin(); }

ActorFloatList::iterator fn_80254608(ActorFloatList* self) { return self->end(); }

ActorLink* fn_80254614(const ActorFloatList::iterator& position) { return (*position).actor.target; }

float* GetMiniGameInfo(const ActorFloatList::iterator& position) { return &(*position).info; }

void fn_8025462C(LinkList* self) { self->clear(); }

void fn_802546E0(LinkList* self, int flags) {
    self->clear();
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

ListHeader* fn_802547A8(ListHeader* self) { return self->init(); }

bool fn_802547E0(TargetList* self, const void* actor) {
    bool found = false;
    if (actor) {
        for (TargetList::iterator it = self->begin(); !found && it != self->end(); ++it)
            found = *it == actor;
    }
    return found;
}

float* AddActorFloat(ActorFloatList* self, ActorLink* actor) {
    float* info = 0;
    if (actor) {
        self->push_back(ActorFloatList::Item(ActorLink(actor), float()));
        info = &self->back().info;
    }
    return info;
}

void fn_802549C0(PairVector* self, unsigned int count) { self->reserve(count); }

void fn_80254AEC(PairVector* self, unsigned int count, const PairVector::Item& value) {
    self->clear();
    fn_802549C0(self, count);
    for (; count != 0; --count) {
        if (self->capacity <= self->last)
            fn_802549C0(self, self->size() + 1);
        self->append(value);
    }
}

void fn_80254BBC(PairVector* self, int flags) {
    self->clear();
    x_std::deallocate(self->first);
    if (flags & 1)
        __builtin_delete(self);
}

void fn_80254C58(RandomTimer* self) {
    self->left = self->base + x_frand(-self->spread, self->spread);
    self->left = x_std::max(self->left, 0.0f);
    self->elapsed = 0.0f;
}

ListHeader* fn_80254CC8(ListHeader* self) { return self->init(); }

ActorFloatList::iterator BeginActorFloats(ActorFloatList* self) { return self->begin(); }

ActorFloatList::iterator EndActorFloats(ActorFloatList* self) { return self->end(); }

ActorLink* GetActorOfFloat(const ActorFloatList::iterator& position) { return (*position).actor.target; }

LinkList::iterator fn_80254D28(LinkList* self, const LinkList::iterator& position) { return self->erase(position); }

float* GetActorFloat(const ActorFloatList::iterator& position) { return &(*position).info; }

unsigned int CountActorFloats(const ActorFloatList* self) { return self->count; }

FloatPair* fn_80254DE8(FloatPair* self, const float& a, const float& b) { return new (reinterpret_cast<InPlace*>(self)) FloatPair(a, b); }

PairVector* fn_80254E00(PairVector* self, unsigned int count, const PairVector::Item& value) {
    self->init();
    fn_80254AEC(self, count, value);
    return self;
}

IntPair* fn_80254E48(IntPair* first, IntPair* last, const IntPair& value) { return Find(first, last, value); }

bool fn_80254E8C(const LinkList* self) { return self->count == 0; }

void fn_80254E9C(LinkList* self, int flags) {
    self->clear();
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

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

void fn_80255B38(IntVector* self, const IntVector::Item& value) {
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
    fn_800F413C(self->part80, 2);
    fn_800FBBE4(self, flags);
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

void fn_80255F98(NumberList* self, const int& value) { self->push_back(value); }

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

void fn_8025660C(void* self) { fn_800FB4DC(self); }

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

void fn_80256C4C(VectorVector* self, const VectorVector::Item& value) {
    if (self->capacity <= self->last)
        fn_80256644(self, self->size() + 1);
    self->append(value);
}

void fn_80256CD8(FloatVector* self, const FloatVector::Item& value) {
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
