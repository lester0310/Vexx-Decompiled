// Vexx (GJXP51) - resource table entries and handles
#include "game/resource_table.hpp"
#include "game/x_text.hpp"


extern "C" {
void reserve__Q25x_std34vector_Pv_Q25x_std13allocator_Pv__FUi(x_std::vector<int>*, unsigned int);
void reserve__Q25x_std60vector_Q25x_std6string_Q25x_std26allocator_Q25x_std6string__FUi(x_std::vector<NameText>*, unsigned int);
void fn_0x80229814(x_std::vector<int>*, unsigned int);
void fn_80228B6C(x_std::vector<HandleA>*, unsigned int);
void fn_80228CAC(x_std::vector<HandleB>*, unsigned int);
void fn_802291C0(x_std::vector<HandleC>*, unsigned int);
void fn_802296D4(x_std::vector<HandleD>*, unsigned int);
void erase__Q25x_std86vector_26TResourceHandle_8x_bitmap__Q25x_std39allocator_26TResourceHandle_8x_bitmap___FUiUi(x_std::vector<HandleA>*, unsigned int, unsigned int);
void erase__Q25x_std108vector_37TResourceHandle_18CGeometryResources__Q25x_std50allocator_37TResourceHandle_18CGeometryResources___FUiUi(x_std::vector<HandleB>*, unsigned int, unsigned int);
void erase__Q25x_std116vector_41TResourceHandle_Q24Anim15CSkeletonStream__Q25x_std54allocator_41TResourceHandle_Q24Anim15CSkeletonStream___FUiUi(x_std::vector<HandleC>*, unsigned int, unsigned int);
void fn_0x80223F20(x_std::vector<HandleD>*, unsigned int, unsigned int);
void clear__Q25x_std60vector_Q25x_std6string_Q25x_std26allocator_Q25x_std6string__Fv(x_std::vector<Pair>*);
void* fn_80138710(unsigned int, const char*, int);
void __dt__8CPosTypeFv(void*);
void fn_80227E2C(NamedListsVector*);
void __ct__Q25x_std60vector_Q25x_std6string_Q25x_std26allocator_Q25x_std6string__FRCQ25x_std60vector_Q25x_std6string_Q25x_std26allocator_Q25x_std6string__(NamedLists*, const NamedLists&);
void fn_0x802235C0(void*, int);
void fn_0x8022A26C(x_std::vector<Pair>*, int);
void __builtin_delete(void*);

DEFINE_RESOURCE_TYPE(HandleD, fn_80229300, fn_802294E4, fn_80229600)

void fn_802296D4(x_std::vector<HandleD>* self, unsigned int count) { self->reserve(count); }

void fn_0x80229814(x_std::vector<int>* self, unsigned int count) { self->reserve(count); }

void reserve__Q25x_std60vector_Q25x_std6string_Q25x_std26allocator_Q25x_std6string__FUi(x_std::vector<NameText>* self, unsigned int count) { self->reserve(count); }

void fn_0x80229A78(NamedListsVector* self, unsigned int count) { self->reserve(count); }

// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
int size__Q25x_std6stringCFv(int** self) { return (*self)[-2]; }

void fn_0x80229BAC(ResourceTable* self, unsigned int index) { self->Release(index); }

void fn_80229C24(ResourceTable* self, unsigned int index) { self->AddReference(index); }

void fn_0x80229C78(x_std::vector<HandleA>* self, int flags) {
    erase__Q25x_std86vector_26TResourceHandle_8x_bitmap__Q25x_std39allocator_26TResourceHandle_8x_bitmap___FUiUi(self, 0, self->size());
    x_std::deallocate(self->first);
    if (flags & 1)
        __builtin_delete(self);
}

void fn_0x80229CF8(ResourceTable* self, unsigned int index) { self->Release(index); }

void fn_80229D70(ResourceTable* self, unsigned int index) { self->AddReference(index); }

void fn_0x80229DC4(x_std::vector<HandleB>* self, int flags) {
    erase__Q25x_std108vector_37TResourceHandle_18CGeometryResources__Q25x_std50allocator_37TResourceHandle_18CGeometryResources___FUiUi(self, 0, self->size());
    x_std::deallocate(self->first);
    if (flags & 1)
        __builtin_delete(self);
}

void fn_0x80229E44(ResourceTable* self, unsigned int index) { self->Release(index); }

void fn_80229EBC(ResourceTable* self, unsigned int index) { self->AddReference(index); }

void fn_0x80229F10(x_std::vector<HandleC>* self, int flags) {
    erase__Q25x_std116vector_41TResourceHandle_Q24Anim15CSkeletonStream__Q25x_std54allocator_41TResourceHandle_Q24Anim15CSkeletonStream___FUiUi(self, 0, self->size());
    x_std::deallocate(self->first);
    if (flags & 1)
        __builtin_delete(self);
}

void fn_0x80229F90(ResourceTable* self, unsigned int index) { self->Release(index); }

void fn_8022A008(ResourceTable* self, unsigned int index) { self->AddReference(index); }

void fn_0x8022A05C(x_std::vector<HandleD>* self, int flags) {
    fn_0x80223F20(self, 0, self->size());
    x_std::deallocate(self->first);
    if (flags & 1)
        __builtin_delete(self);
}

void fn_8022A0DC(NamedListsVector* self, int flags) {
    fn_80227E2C(self);
    if (self->first)
        __dt__8CPosTypeFv(self->first);
    if (flags & 1)
        __builtin_delete(self);
}

void fn_0x8022A12C(x_std::vector<int>* self) { self->pop_back(); }

x_std::vector<int>* fn_8022A13C(x_std::vector<int>* self) { return self->init(); }

void fn_0x8022A164(NamedListsVector* self) { self->pop_back(); }

ResourceEntry* GetResourceEntry__38TResourceManagerCFUi(const ResourceTable* self, unsigned int index) { return &self->entries.first[index]; }

ResourceEntry* GetResourceEntry__42TResourceManagerCFUi(const ResourceTable* self, unsigned int index) { return &self->entries.first[index]; }

ResourceEntry* GetResourceEntry__27TResourceManagerCFUi(const ResourceTable* self, unsigned int index) { return &self->entries.first[index]; }

void push_back__Q25x_std34vector_Pv_Q25x_std13allocator_Pv__FRCPv(x_std::vector<int>* self, const int& value) {
    if (self->capacity <= self->last)
        reserve__Q25x_std34vector_Pv_Q25x_std13allocator_Pv__FUi(self, self->size() + 1);
    self->append(value);
}

void fn_0x8022A26C(x_std::vector<Pair>* self, int flags) {
    clear__Q25x_std60vector_Q25x_std6string_Q25x_std26allocator_Q25x_std6string__Fv(self);
    x_std::deallocate(self->first);
    if (flags & 1)
        __builtin_delete(self);
}

x_std::vector<int>* fn_0x8022A2D8(x_std::vector<int>* self) { return self->init(); }

void push_back__Q25x_std102vector_Q216CPreCacheManager14t_PreCacheItem_Q25x_std47allocator_Q216CPreCacheManager14t_PreCacheItem__FRCQ216CPreCacheManager14t_PreCacheItem(NamedListsVector* self, const NamedLists& value) {
    if (self->capacity <= self->last)
        fn_0x80229A78(self, self->size() + 1);
    self->append(value);
}

void push_back__Q25x_std60vector_Q25x_std6string_Q25x_std26allocator_Q25x_std6string__FRCQ25x_std6string(x_std::vector<NameText>* self, const NameText& value) {
    if (self->capacity <= self->last)
        reserve__Q25x_std60vector_Q25x_std6string_Q25x_std26allocator_Q25x_std6string__FUi(self, self->size() + 1);
    self->append(value);
}

void push_back__Q25x_std32vector_i_Q25x_std12allocator_i__FRCi(x_std::vector<int>* self, const int& value) {
    if (self->capacity <= self->last)
        fn_0x80229814(self, self->size() + 1);
    self->append(value);
}

x_std::vector<int>* fn_0x8022A45C(x_std::vector<int>* self) { return self->init(); }

x_std::vector<int>* fn_0x8022A484(x_std::vector<int>* self) { return self->init(); }

x_std::vector<int>* fn_0x8022A4AC(x_std::vector<int>* self) { return self->init(); }

x_std::vector<int>* fn_0x8022A4D4(x_std::vector<int>* self) { return self->init(); }

x_std::vector<int>* fn_0x8022A4FC(x_std::vector<int>* self) { return self->init(); }

void fn_0x8022A524(x_std::vector<HandleA>* self) { self->pop_back(); }

void fn_0x8022A558(x_std::vector<HandleB>* self) { self->pop_back(); }

void fn_0x8022A58C(x_std::vector<HandleC>* self) { self->pop_back(); }

void fn_0x8022A5C0(x_std::vector<HandleD>* self) { self->pop_back(); }

void fn_0x8022A5F4(x_std::vector<int>* self) { self->pop_back(); }

void push_back__Q25x_std86vector_26TResourceHandle_8x_bitmap__Q25x_std39allocator_26TResourceHandle_8x_bitmap___FRC26TResourceHandle_8x_bitmap_(x_std::vector<HandleA>* self, const HandleA& value) {
    if (self->capacity <= self->last)
        fn_80228B6C(self, self->size() + 1);
    self->append(value);
}

void push_back__Q25x_std108vector_37TResourceHandle_18CGeometryResources__Q25x_std50allocator_37TResourceHandle_18CGeometryResources___FRC37TResourceHandle_18CGeometryResources_(x_std::vector<HandleB>* self, const HandleB& value) {
    if (self->capacity <= self->last)
        fn_80228CAC(self, self->size() + 1);
    self->append(value);
}

void push_back__Q25x_std116vector_41TResourceHandle_Q24Anim15CSkeletonStream__Q25x_std54allocator_41TResourceHandle_Q24Anim15CSkeletonStream___FRC41TResourceHandle_Q24Anim15CSkeletonStream_(x_std::vector<HandleC>* self, const HandleC& value) {
    if (self->capacity <= self->last)
        fn_802291C0(self, self->size() + 1);
    self->append(value);
}

void push_back__Q25x_std112vector_39TResourceHandle_Q25Morph12CMorphStream__Q25x_std52allocator_39TResourceHandle_Q25Morph12CMorphStream___FRC39TResourceHandle_Q25Morph12CMorphStream_(x_std::vector<HandleD>* self, const HandleD& value) {
    if (self->capacity <= self->last)
        fn_802296D4(self, self->size() + 1);
    self->append(value);
}

void fn_0x8022A824(x_std::vector<int>* self, int flags) {
    self->destroy();
    if (flags & 1)
        __builtin_delete(self);
}

void fn_8022A8C0(x_std::vector<Pair>* self, int flags) {
    self->destroy();
    if (flags & 1)
        __builtin_delete(self);
}

void fn_8022A95C(x_std::vector<Pair>* self, unsigned int count) { self->reserve(count); }

void fn_0x8022AA88(x_std::vector<int>* self, unsigned int index, unsigned int count, const int& value) {
    self->insert(index, count, value);
}

void fn_0x8022ADD0(x_std::vector<int>* self, unsigned int count) { self->reserve(count); }

void fn_0x8022AEF4(x_std::vector<int>* self) { self->pop_back(); }
}
