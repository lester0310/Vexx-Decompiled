// Separate copies of the members of x_std::vector and of a few x_std algorithms (0x80225804-0x802260E8).
#include "game/stl_containers.hpp"
#include "game/x_list.hpp"

namespace {
typedef x_std::vector<int> Vector;  // the elements are pointers or numbers of 4 bytes
}

// Assignment of a plain pointer to a weak pointer.
static inline void Assign(ActorLink& link, ActorLink* actor) {
    link.Unlink();
    link.target = actor;
    link.Link();
}

// Weak pointer to a region, as the list of regions keeps it.
struct RegionPointer {
    RegionPointer* next;
    RegionPointer* previous;
    const void* target;
    operator const void*() const { return target; }
};
typedef x_std::list<RegionPointer> RegionList;

template <class T, class V> static inline T* Find(T* first, T* last, const V& value) {
    for (; first != last && !(*first == value); ++first) {}
    return first;
}
template <class T> static inline void Swap(T& a, T& b) {
    T old = a;
    a = b;
    b = old;
}

extern "C" {
void erase__Q25x_std68vector_Q26CLevel9CTaskInfo_Q25x_std30allocator_Q26CLevel9CTaskInfo__FUiUi(x_std::vector<ActorRecord>* self, unsigned int index, unsigned int count);
void reserve__Q25x_std58vector_P11CMicrophone_Q25x_std25allocator_P11CMicrophone__FUi(Vector* self, unsigned int count);
void reserve__Q25x_std44vector_P5CProp_Q25x_std18allocator_P5CProp__FUi(Vector* self, unsigned int count);
void reserve__Q25x_std46vector_P6CActor_Q25x_std19allocator_P6CActor__FUi(Vector* self, unsigned int count);
void insert__Q25x_std46vector_P6CActor_Q25x_std19allocator_P6CActor__FUiUiRCP6CActor(Vector* self, unsigned int index, unsigned int count, const int& value);

Vector* __ct__Q25x_std68vector_Q26CLevel9CMenuInfo_Q25x_std30allocator_Q26CLevel9CMenuInfo__FRCQ25x_std30allocator_Q26CLevel9CMenuInfo_(Vector* self) { return self->init(); }

Vector* __ct__Q25x_std44vector_P5CProp_Q25x_std18allocator_P5CProp__FRCQ25x_std18allocator_P5CProp_(Vector* self) { return self->init(); }

Vector* __ct__Q25x_std72vector_Q26CLevel10CActorInfo_Q25x_std32allocator_Q26CLevel10CActorInfo__FRCQ25x_std32allocator_Q26CLevel10CActorInfo_(Vector* self) { return self->init(); }

void clear__Q25x_std72vector_Q26CLevel10CActorInfo_Q25x_std32allocator_Q26CLevel10CActorInfo__Fv(Vector* self) { self->clear(); }

Vector* ConstructCameras(Vector* self) { return self->init(); }

void clear__Q25x_std48vector_P7CCamera_Q25x_std20allocator_P7CCamera__Fv(Vector* self) { self->clear(); }

Vector* __ct__Q25x_std58vector_P11CMicrophone_Q25x_std25allocator_P11CMicrophone__FRCQ25x_std25allocator_P11CMicrophone_(Vector* self) { return self->init(); }

void clear__Q25x_std58vector_P11CMicrophone_Q25x_std25allocator_P11CMicrophone__Fv(Vector* self) { self->clear(); }

Vector* __ct__Q25x_std46vector_P6CActor_Q25x_std19allocator_P6CActor__FRCQ25x_std19allocator_P6CActor_(Vector* self) { return self->init(); }

void clear__Q25x_std46vector_P6CActor_Q25x_std19allocator_P6CActor__Fv(Vector* self) { self->clear(); }

void clear__Q25x_std46vector_P6CLevel_Q25x_std19allocator_P6CLevel__Fv(Vector* self) { self->clear(); }

Vector* ConstructUnsigned(Vector* self) { return self->init(); }

Vector* __ct__Q25x_std68vector_Q26CLevel9CTaskInfo_Q25x_std30allocator_Q26CLevel9CTaskInfo__FRCQ25x_std30allocator_Q26CLevel9CTaskInfo_(Vector* self) { return self->init(); }

void __dt__Q25x_std68vector_Q26CLevel9CTaskInfo_Q25x_std30allocator_Q26CLevel9CTaskInfo__Fv(x_std::vector<ActorRecord>* self, int flags) {
    erase__Q25x_std68vector_Q26CLevel9CTaskInfo_Q25x_std30allocator_Q26CLevel9CTaskInfo__FUiUi(self, 0, self->size());
    x_std::deallocate(self->first);
    if (flags & 1)
        __builtin_delete(self);
}

void pop_back__Q25x_std68vector_Q26CLevel9CTaskInfo_Q25x_std30allocator_Q26CLevel9CTaskInfo__Fv(x_std::vector<ActorRecord>* self) { self->pop_back(); }

void SwapVectors(Vector* self, Vector* other) {
    Swap(self->first, other->first);
    Swap(self->last, other->last);
    Swap(self->capacity, other->capacity);
}

// Name from the official library, identified by use; not in the PS2 symbols.
void fill_P17safe_ptr_6CActor__P6CActor___5x_stdFP17safe_ptr_6CActor_P17safe_ptr_6CActor_RCP6CActor(ActorLink* first, ActorLink* last, ActorLink* const& value) {
    for (; first != last; ++first)
        Assign(*first, value);
}

void PopBackProp(Vector* self) { self->pop_back(); }

int* EraseCamera(Vector* self, int* position) { return self->erase(position); }

// Name from the official library, identified by use; not in the PS2 symbols.
int* find_PP11CMicrophone_P11CMicrophone___5x_stdFPP11CMicrophonePP11CMicrophoneRCP11CMicrophone(int* first, int* last, const int& value) { return Find(first, last, value); }

void push_back__Q25x_std58vector_P11CMicrophone_Q25x_std25allocator_P11CMicrophone__FRCP11CMicrophone(Vector* self, const int& value) {
    if (self->capacity <= self->last)
        reserve__Q25x_std58vector_P11CMicrophone_Q25x_std25allocator_P11CMicrophone__FUi(self, self->size() + 1);
    self->append(value);
}

int* EraseMicrophone(Vector* self, int* position) { return self->erase(position); }

void PushBackProp(Vector* self, const int& value) {
    if (self->capacity <= self->last)
        reserve__Q25x_std44vector_P5CProp_Q25x_std18allocator_P5CProp__FUi(self, self->size() + 1);
    self->append(value);
}

const int& max_i___5x_stdFRCiRCi(const int& a, const int& b) { return a < b ? b : a; }

void PushBackActor(Vector* self, const int& value) {
    if (self->capacity <= self->last)
        reserve__Q25x_std46vector_P6CActor_Q25x_std19allocator_P6CActor__FUi(self, self->size() + 1);
    self->append(value);
}

int* FindActor(int* first, int* last, const int& value) { return Find(first, last, value); }

int* erase__Q25x_std46vector_P6CActor_Q25x_std19allocator_P6CActor__FPP6CActor(Vector* self, int* position) { return self->erase(position); }

int* FindCamera(int* first, int* last, const int& value) { return Find(first, last, value); }

int* FindMicrophone(int* first, int* last, const int& value) { return Find(first, last, value); }

int* insert__Q25x_std46vector_P6CActor_Q25x_std19allocator_P6CActor__FPP6CActorRCP6CActor(Vector* self, int* position, const int& value) {
    int index = position - self->first;
    insert__Q25x_std46vector_P6CActor_Q25x_std19allocator_P6CActor__FUiUiRCP6CActor(self, index, 1, value);
    return self->first + index;
}

void PopBackMenu(Vector* self) { self->pop_back(); }

void fill_Pf_f___5x_stdFPfPfRCf(float* first, float* last, const float& value) {
    for (; first != last; ++first)
        *first = value;
}

// CActorList<CRegion>::Has
bool Has__20CActorList_7CRegion_FPC7CRegion(RegionList* self, const void* region) {
    bool found = false;
    if (region) {
        for (RegionList::iterator it = self->begin(); !found && it != self->end(); ++it)
            found = *it == region;
    }
    return found;
}

ActorRecord* erase__Q25x_std68vector_Q26CLevel9CTaskInfo_Q25x_std30allocator_Q26CLevel9CTaskInfo__FPQ26CLevel9CTaskInfo(x_std::vector<ActorRecord>* self, ActorRecord* position) {
    erase__Q25x_std68vector_Q26CLevel9CTaskInfo_Q25x_std30allocator_Q26CLevel9CTaskInfo__FUiUi(self, position - self->first, 1);
    return position;
}
}
