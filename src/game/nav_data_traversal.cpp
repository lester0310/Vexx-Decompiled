// Vexx (GJXP51) - container members and one named-object destructor
// Range: 0x8022AF04 - 0x8022B8E0
#include "game/x_vector.hpp"
#include "game/x_text.hpp"

struct Pair { int first, second; };

struct NamedObject {
    int word0;
    Text name;                      // 4
    int word8, word12;
    const void* table;              // 16
};

struct ObjectCount {
    int count;
    void Release() { --count; }
};

extern "C" {
extern const void* const __vt__10CLinkCause[];
extern ObjectCount m_TotalCount__10CLinkCause;
void insert__Q25x_std44vector_P5CLink_Q25x_std18allocator_P5CLink__FUiUiRCP5CLink(x_std::vector<int>*, unsigned int, unsigned int, const int&);
void reserve__Q25x_std66vector_16CRechargingCause_Q25x_std29allocator_16CRechargingCause__FUi(x_std::vector<Pair>*, unsigned int);
void reserve__Q25x_std44vector_P5CLink_Q25x_std18allocator_P5CLink__FUi(x_std::vector<int>*, unsigned int);
void __dl__19CGameClassAllocatorPv(void*);
void __builtin_delete(void*);
void reserve__Q25x_std68vector_P16CLinkConditional_Q25x_std30allocator_P16CLinkConditional__FUi(x_std::vector<int>*, unsigned int);
void reserve__Q25x_std66vector_P15CLinkEventState_Q25x_std29allocator_P15CLinkEventState__FUi(x_std::vector<int>*, unsigned int);
void reserve__Q25x_std56vector_P10CLinkEvent_Q25x_std24allocator_P10CLinkEvent__FUi(x_std::vector<int>*, unsigned int);

x_std::vector<int>* __ct__Q25x_std66vector_16CRechargingCause_Q25x_std29allocator_16CRechargingCause__FRCQ25x_std29allocator_16CRechargingCause_(x_std::vector<int>* self) { return self->init(); }

void push_back__Q25x_std66vector_16CRechargingCause_Q25x_std29allocator_16CRechargingCause__FRC16CRechargingCause(x_std::vector<Pair>* self, const Pair& value) {
    if (self->capacity <= self->last)
        reserve__Q25x_std66vector_16CRechargingCause_Q25x_std29allocator_16CRechargingCause__FUi(self, self->size() + 1);
    self->append(value);
}

x_std::vector<int>* __ct__Q25x_std44vector_P5CLink_Q25x_std18allocator_P5CLink__FRCQ25x_std18allocator_P5CLink_(x_std::vector<int>* self) { return self->init(); }

// 0x8022AFCC: insert one value before a position
int* insert__Q25x_std44vector_P5CLink_Q25x_std18allocator_P5CLink__FPP5CLinkRCP5CLink(x_std::vector<int>* self, int* position, const int& value) {
    unsigned int index = position - self->first;
    insert__Q25x_std44vector_P5CLink_Q25x_std18allocator_P5CLink__FUiUiRCP5CLink(self, index, 1, value);
    return self->first + index;
}

void push_back__Q25x_std44vector_P5CLink_Q25x_std18allocator_P5CLink__FRCP5CLink(x_std::vector<int>* self, const int& value) {
    if (self->capacity <= self->last)
        reserve__Q25x_std44vector_P5CLink_Q25x_std18allocator_P5CLink__FUi(self, self->size() + 1);
    self->append(value);
}

// 0x8022B08C: destructor of a counted, named object
// Name INFERRED (not recovered): describes what the code does.
void __dt__16CSimpleLinkCauseFv(NamedObject* self, int flags) {
    self->table = __vt__10CLinkCause;
    m_TotalCount__10CLinkCause.Release();
    self->name.Free();
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

// Name INFERRED (not recovered): describes what the code does.
int ConditionIsTrue__16CSimpleLinkCauseCFPC6CActorPC6CActorPCv() { return 1; }

Pair* erase__Q25x_std66vector_16CRechargingCause_Q25x_std29allocator_16CRechargingCause__FP16CRechargingCause(x_std::vector<Pair>* self, Pair* position) { return self->erase(position); }

void __dt__Q25x_std68vector_P16CLinkConditional_Q25x_std30allocator_P16CLinkConditional__Fv(x_std::vector<int>* self, int flags) {
    self->destroy();
    if (flags & 1)
        __builtin_delete(self);
}

void reserve__Q25x_std68vector_P16CLinkConditional_Q25x_std30allocator_P16CLinkConditional__FUi(x_std::vector<int>* self, unsigned int count) { self->reserve(count); }

x_std::vector<int>* __ct__Q25x_std68vector_P16CLinkConditional_Q25x_std30allocator_P16CLinkConditional__FRCQ25x_std30allocator_P16CLinkConditional_(x_std::vector<int>* self) { return self->init(); }

void pop_back__Q25x_std68vector_P16CLinkConditional_Q25x_std30allocator_P16CLinkConditional__Fv(x_std::vector<int>* self) { self->pop_back(); }

void push_back__Q25x_std68vector_P16CLinkConditional_Q25x_std30allocator_P16CLinkConditional__FRCP16CLinkConditional(x_std::vector<int>* self, const int& value) {
    if (self->capacity <= self->last)
        reserve__Q25x_std68vector_P16CLinkConditional_Q25x_std30allocator_P16CLinkConditional__FUi(self, self->size() + 1);
    self->append(value);
}

void __dt__Q25x_std56vector_P10CLinkEvent_Q25x_std24allocator_P10CLinkEvent__Fv(x_std::vector<int>* self, int flags) {
    self->destroy();
    if (flags & 1)
        __builtin_delete(self);
}

void __dt__Q25x_std66vector_P15CLinkEventState_Q25x_std29allocator_P15CLinkEventState__Fv(x_std::vector<int>* self, int flags) {
    self->destroy();
    if (flags & 1)
        __builtin_delete(self);
}

void reserve__Q25x_std66vector_P15CLinkEventState_Q25x_std29allocator_P15CLinkEventState__FUi(x_std::vector<int>* self, unsigned int count) { self->reserve(count); }

x_std::vector<int>* __ct__Q25x_std66vector_P15CLinkEventState_Q25x_std29allocator_P15CLinkEventState__FRCQ25x_std29allocator_P15CLinkEventState_(x_std::vector<int>* self) { return self->init(); }

void push_back__Q25x_std66vector_P15CLinkEventState_Q25x_std29allocator_P15CLinkEventState__FRCP15CLinkEventState(x_std::vector<int>* self, const int& value) {
    if (self->capacity <= self->last)
        reserve__Q25x_std66vector_P15CLinkEventState_Q25x_std29allocator_P15CLinkEventState__FUi(self, self->size() + 1);
    self->append(value);
}

int* erase__Q25x_std56vector_P10CLinkEvent_Q25x_std24allocator_P10CLinkEvent__FPP10CLinkEvent(x_std::vector<int>* self, int* position) { return self->erase(position); }

x_std::vector<int>* __ct__Q25x_std56vector_P10CLinkEvent_Q25x_std24allocator_P10CLinkEvent__FRCQ25x_std24allocator_P10CLinkEvent_(x_std::vector<int>* self) { return self->init(); }

void pop_back__Q25x_std56vector_P10CLinkEvent_Q25x_std24allocator_P10CLinkEvent__Fv(x_std::vector<int>* self) { self->pop_back(); }

int* erase__Q25x_std66vector_P15CLinkEventState_Q25x_std29allocator_P15CLinkEventState__FPP15CLinkEventState(x_std::vector<int>* self, int* position) { return self->erase(position); }

void pop_back__Q25x_std66vector_P15CLinkEventState_Q25x_std29allocator_P15CLinkEventState__Fv(x_std::vector<int>* self) { self->pop_back(); }

void push_back__Q25x_std56vector_P10CLinkEvent_Q25x_std24allocator_P10CLinkEvent__FRCP10CLinkEvent(x_std::vector<int>* self, const int& value) {
    if (self->capacity <= self->last)
        reserve__Q25x_std56vector_P10CLinkEvent_Q25x_std24allocator_P10CLinkEvent__FUi(self, self->size() + 1);
    self->append(value);
}
}
