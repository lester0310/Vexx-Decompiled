#include "game/stl_containers.hpp"

extern "C" {
void Print__7CDebugIFiPCce(int, const char*, ...) {}

x_std::vector<int>* __ct__Q25x_std46vector_P6CLevel_Q25x_std19allocator_P6CLevel__FRCQ25x_std19allocator_P6CLevel_(x_std::vector<int>* self) { return self->init(); }

x_std::vector<int>* __ct__Q25x_std76vector_Q25CGame13CPendingLevel_Q25x_std34allocator_Q25CGame13CPendingLevel__FRCQ25x_std34allocator_Q25CGame13CPendingLevel_(x_std::vector<int>* self) { return self->init(); }

void __dt__Q25x_std76vector_Q25CGame13CPendingLevel_Q25x_std34allocator_Q25CGame13CPendingLevel__Fv(x_std::vector<FlaggedName>* self, int flags) {
    clear__Q25x_std76vector_Q25CGame13CPendingLevel_Q25x_std34allocator_Q25CGame13CPendingLevel__Fv(self);
    x_std::deallocate(self->first);
    if (flags & 1)
        __builtin_delete(self);
}

x_std::vector<int>* __ct__Q25x_std96vector_Q25CGame23CActorAwaitingLevelLoad_Q25x_std44allocator_Q25CGame23CActorAwaitingLevelLoad__FRCQ25x_std44allocator_Q25CGame23CActorAwaitingLevelLoad_(x_std::vector<int>* self) { return self->init(); }

void __dt__Q25x_std96vector_Q25CGame23CActorAwaitingLevelLoad_Q25x_std44allocator_Q25CGame23CActorAwaitingLevelLoad__Fv(x_std::vector<LinkRecord>* self, int flags) {
    erase__Q25x_std96vector_Q25CGame23CActorAwaitingLevelLoad_Q25x_std44allocator_Q25CGame23CActorAwaitingLevelLoad__FUiUi(self, 0, self->size());
    x_std::deallocate(self->first);
    if (flags & 1)
        __builtin_delete(self);
}

void pop_back__Q25x_std46vector_P6CLevel_Q25x_std19allocator_P6CLevel__Fv(x_std::vector<int>* self) { self->pop_back(); }

void push_back__Q25x_std46vector_P6CLevel_Q25x_std19allocator_P6CLevel__FRCP6CLevel(x_std::vector<int>* self, const int& value) {
    if (self->capacity <= self->last)
        reserve__Q25x_std46vector_P6CLevel_Q25x_std19allocator_P6CLevel__FUi(self, self->size() + 1);
    self->append(value);
}

int* erase__Q25x_std46vector_P6CLevel_Q25x_std19allocator_P6CLevel__FPP6CLevel(x_std::vector<int>* self, int* position) { return self->erase(position); }

// Name from the official library, identified by use; not in the PS2 symbols.
int* find_PP6CLevel_P6CLevel___5x_stdFPP6CLevelPP6CLevelRCP6CLevel(int* first, int* last, const int& value) {
    for (; first != last; ++first) {
        if (*first == value)
            break;
    }
    return first;
}

const float& max__H1Zf_5x_stdRCX01T1_RCX01(const float& a, const float& b) { return b > a ? b : a; }

ActorLink* __rf__17safe_ptrCFv(const ActorLink* self) { return self->target; }

LinkRecord* erase__Q25x_std96vector_Q25CGame23CActorAwaitingLevelLoad_Q25x_std44allocator_Q25CGame23CActorAwaitingLevelLoad__FPQ25CGame23CActorAwaitingLevelLoad(x_std::vector<LinkRecord>* self, LinkRecord* position) {
    erase__Q25x_std96vector_Q25CGame23CActorAwaitingLevelLoad_Q25x_std44allocator_Q25CGame23CActorAwaitingLevelLoad__FUiUi(self, position - self->first, 1);
    return position;
}

void pop_back__Q25x_std76vector_Q25CGame13CPendingLevel_Q25x_std34allocator_Q25CGame13CPendingLevel__Fv(x_std::vector<FlaggedName>* self) { self->pop_back(); }

void push_back__Q25x_std76vector_Q25CGame13CPendingLevel_Q25x_std34allocator_Q25CGame13CPendingLevel__FRCQ25CGame13CPendingLevel(x_std::vector<FlaggedName>* self, const FlaggedName& value) {
    if (self->capacity <= self->last)
        reserve__Q25x_std76vector_Q25CGame13CPendingLevel_Q25x_std34allocator_Q25CGame13CPendingLevel__FUi(self, self->size() + 1);
    self->append(value);
}

// Name from the official library, identified by use; not in the PS2 symbols.
void fill_Pi_i___5x_stdFPiPiRCi(int* first, int* last, const int& value) {
    for (; first != last; ++first)
        *first = value;
}

void clear__Q25x_std44list_7TF_FILE_Q25x_std19allocator_7TF_FILE__Fv(x_std::list<Owned<NameObject> >* self) { self->clear(); }

void clear__Q25x_std66vector_16CLookAheadBuffer_Q25x_std29allocator_16CLookAheadBuffer__Fv(x_std::vector<ResourceEntry>* self) { self->clear(); }

void clear__Q25x_std54vector_10CFileEntry_Q25x_std23allocator_10CFileEntry__Fv(x_std::vector<Item16>* self) { self->clear(); }

void reserve__Q25x_std66vector_16CLookAheadBuffer_Q25x_std29allocator_16CLookAheadBuffer__FUi(x_std::vector<ResourceEntry>* self, unsigned int count) { self->reserve(count); }

ListHeader* __ct__Q25x_std48list_9CTreeFile_Q25x_std21allocator_9CTreeFile__FRCQ25x_std21allocator_9CTreeFile_(ListHeader* self) { return self->init(); }

void __dt__Q25x_std48list_9CTreeFile_Q25x_std21allocator_9CTreeFile__Fv(x_std::list<int >* self, int flags) {
    self->clear();
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

ListHeader* __ct__Q25x_std44list_7TF_FILE_Q25x_std19allocator_7TF_FILE__FRCQ25x_std19allocator_7TF_FILE_(ListHeader* self) { return self->init(); }

void __dt__Q25x_std44list_7TF_FILE_Q25x_std19allocator_7TF_FILE__Fv(x_std::list<Owned<NameObject> >* self, int flags) {
    clear__Q25x_std44list_7TF_FILE_Q25x_std19allocator_7TF_FILE__Fv(self);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

x_std::vector<int>* __ct__Q25x_std66vector_16CLookAheadBuffer_Q25x_std29allocator_16CLookAheadBuffer__FRCQ25x_std29allocator_16CLookAheadBuffer_(x_std::vector<int>* self) { return self->init(); }

void __dt__Q25x_std66vector_16CLookAheadBuffer_Q25x_std29allocator_16CLookAheadBuffer__Fv(x_std::vector<ResourceEntry>* self, int flags) {
    clear__Q25x_std66vector_16CLookAheadBuffer_Q25x_std29allocator_16CLookAheadBuffer__Fv(self);
    x_std::deallocate(self->first);
    if (flags & 1)
        __builtin_delete(self);
}

int size__Q25x_std44list_7TF_FILE_Q25x_std19allocator_7TF_FILE__CFv(const int* self) { return self[4]; }

x_std::list<int>::iterator begin__Q25x_std44list_7TF_FILE_Q25x_std19allocator_7TF_FILE__Fv(x_std::list<int>* self) { return self->begin(); }

unsigned int size__Q25x_std48list_9CTreeFile_Q25x_std21allocator_9CTreeFile__CFv(const x_std::list<int>* self) { return self->count; }

// Name from the official library, identified by use; not in the PS2 symbols.
int* front__Q25x_std48list_9CTreeFile_Q25x_std21allocator_9CTreeFile__Fv(x_std::list<int>* self) { return &*self->begin(); }

void __dt__Q25x_std54vector_10CFileEntry_Q25x_std23allocator_10CFileEntry__Fv(x_std::vector<Item16>* self, int flags) {
    clear__Q25x_std54vector_10CFileEntry_Q25x_std23allocator_10CFileEntry__Fv(self);
    x_std::deallocate(self->first);
    if (flags & 1)
        __builtin_delete(self);
}

x_std::list<int>::iterator begin__Q25x_std48list_9CTreeFile_Q25x_std21allocator_9CTreeFile__Fv(x_std::list<int>* self) { return self->begin(); }

x_std::list<int >::iterator erase__Q25x_std48list_9CTreeFile_Q25x_std21allocator_9CTreeFile__FQ35x_std48list_9CTreeFile_Q25x_std21allocator_9CTreeFile__8iterator(x_std::list<int >* self, x_std::list<int >::iterator position) {
    return self->eraseLink(position.position);
}

x_std::list<int>::iterator end__Q25x_std48list_9CTreeFile_Q25x_std21allocator_9CTreeFile__Fv(x_std::list<int>* self) { return self->end(); }

ResourceEntry* erase__Q25x_std66vector_16CLookAheadBuffer_Q25x_std29allocator_16CLookAheadBuffer__FP16CLookAheadBuffer(x_std::vector<ResourceEntry>* self, ResourceEntry* position) { return self->erase(position); }

void UNREF__FRCi() {}
}
