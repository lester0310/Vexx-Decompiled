#include "game/stl_containers.hpp"

extern "C" {
void Print__7CDebugIFiPCce(int, const char*, ...) {}

x_std::vector<int>* __ct__Q25x_std46vector_P6CLevel_Q25x_std19allocator_P6CLevel__FRCQ25x_std19allocator_P6CLevel_(x_std::vector<int>* self) { return self->init(); }

x_std::vector<int>* fn_8022286C(x_std::vector<int>* self) { return self->init(); }

void fn_80222894(x_std::vector<FlaggedName>* self, int flags) {
    fn_802222A4(self);
    x_std::deallocate(self->first);
    if (flags & 1)
        __builtin_delete(self);
}

x_std::vector<int>* fn_80222900(x_std::vector<int>* self) { return self->init(); }

void fn_80222928(x_std::vector<LinkRecord>* self, int flags) {
    fn_80222320(self, 0, self->size());
    x_std::deallocate(self->first);
    if (flags & 1)
        __builtin_delete(self);
}

void fn_0x802229A8(x_std::vector<int>* self) { self->pop_back(); }

void push_back__Q25x_std46vector_P6CLevel_Q25x_std19allocator_P6CLevel__FRCP6CLevel(x_std::vector<int>* self, const int& value) {
    if (self->capacity <= self->last)
        reserve__Q25x_std46vector_P6CLevel_Q25x_std19allocator_P6CLevel__FUi(self, self->size() + 1);
    self->append(value);
}

int* fn_80222A28(x_std::vector<int>* self, int* position) { return self->erase(position); }

int* fn_80222ABC(int* first, int* last, const int& value) {
    for (; first != last; ++first) {
        if (*first == value)
            break;
    }
    return first;
}

const float& max__H1Zf_5x_stdRCX01T1_RCX01(const float& a, const float& b) { return b > a ? b : a; }

ActorLink* __rf__17safe_ptrCFv(const ActorLink* self) { return self->target; }

LinkRecord* fn_80222B18(x_std::vector<LinkRecord>* self, LinkRecord* position) {
    fn_80222320(self, position - self->first, 1);
    return position;
}

void pop_back__Q25x_std76vector_Q25CGame13CPendingLevel_Q25x_std34allocator_Q25CGame13CPendingLevel__Fv(x_std::vector<FlaggedName>* self) { self->pop_back(); }

void push_back__Q25x_std76vector_Q25CGame13CPendingLevel_Q25x_std34allocator_Q25CGame13CPendingLevel__FRCQ25CGame13CPendingLevel(x_std::vector<FlaggedName>* self, const FlaggedName& value) {
    if (self->capacity <= self->last)
        fn_80222530(self, self->size() + 1);
    self->append(value);
}

void fn_80222C20(int* first, int* last, const int& value) {
    for (; first != last; ++first)
        *first = value;
}

void fn_80222C40(x_std::list<Owned<NameObject> >* self) { self->clear(); }

void fn_80222D0C(x_std::vector<ResourceEntry>* self) { self->clear(); }

void fn_0x80222D50(x_std::vector<Item16>* self) { self->clear(); }

void fn_80222D88(x_std::vector<ResourceEntry>* self, unsigned int count) { self->reserve(count); }

ListHeader* fn_80222ED8(ListHeader* self) { return self->init(); }

void fn_80222F10(x_std::list<int >* self, int flags) {
    self->clear();
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

ListHeader* fn_80222FB8(ListHeader* self) { return self->init(); }

void fn_80222FF0(x_std::list<Owned<NameObject> >* self, int flags) {
    fn_80222C40(self);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

x_std::vector<int>* fn_80223030(x_std::vector<int>* self) { return self->init(); }

void fn_80223058(x_std::vector<ResourceEntry>* self, int flags) {
    fn_80222D0C(self);
    x_std::deallocate(self->first);
    if (flags & 1)
        __builtin_delete(self);
}

int CGame__PreviousLevelName(const int* self) { return self[4]; }

x_std::list<int>::iterator fn_802230CC(x_std::list<int>* self) { return self->begin(); }

unsigned int fn_0x802230DC(const x_std::list<int>* self) { return self->count; }

int* fn_802230E4(x_std::list<int>* self) { return &*self->begin(); }

void fn_0x802230F0(x_std::vector<Item16>* self, int flags) {
    fn_0x80222D50(self);
    x_std::deallocate(self->first);
    if (flags & 1)
        __builtin_delete(self);
}

x_std::list<int>::iterator fn_0x8022315C(x_std::list<int>* self) { return self->begin(); }

x_std::list<int >::iterator erase__Q25x_std48list_9CTreeFile_Q25x_std21allocator_9CTreeFile__FQ35x_std48list_9CTreeFile_Q25x_std21allocator_9CTreeFile__8iterator(x_std::list<int >* self, x_std::list<int >::iterator position) {
    return self->eraseLink(position.position);
}

x_std::list<int>::iterator fn_0x802231F8(x_std::list<int>* self) { return self->end(); }

ResourceEntry* fn_0x80223204(x_std::vector<ResourceEntry>* self, ResourceEntry* position) { return self->erase(position); }

void UNREF__FRCi() {}
}
