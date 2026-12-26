// Vexx (GJXP51) - resource table entries and handles
#include "game/resource_table.hpp"
#include "game/x_text.hpp"


extern "C" {
void reserve__Q25x_std34vector_Pv_Q25x_std13allocator_Pv__FUi(x_std::vector<int>*, unsigned int);
void reserve__Q25x_std60vector_Q25x_std6string_Q25x_std26allocator_Q25x_std6string__FUi(x_std::vector<NameText>*, unsigned int);
void reserve__Q25x_std32vector_i_Q25x_std12allocator_i__FUi(x_std::vector<int>*, unsigned int);
void reserve__Q25x_std86vector_26TResourceHandle_8x_bitmap__Q25x_std39allocator_26TResourceHandle_8x_bitmap___FUi(x_std::vector<HandleA>*, unsigned int);
void reserve__Q25x_std108vector_37TResourceHandle_18CGeometryResources__Q25x_std50allocator_37TResourceHandle_18CGeometryResources___FUi(x_std::vector<HandleB>*, unsigned int);
void reserve__Q25x_std116vector_41TResourceHandle_Q24Anim15CSkeletonStream__Q25x_std54allocator_41TResourceHandle_Q24Anim15CSkeletonStream___FUi(x_std::vector<HandleC>*, unsigned int);
void reserve__Q25x_std112vector_39TResourceHandle_Q25Morph12CMorphStream__Q25x_std52allocator_39TResourceHandle_Q25Morph12CMorphStream___FUi(x_std::vector<HandleD>*, unsigned int);
void erase__Q25x_std86vector_26TResourceHandle_8x_bitmap__Q25x_std39allocator_26TResourceHandle_8x_bitmap___FUiUi(x_std::vector<HandleA>*, unsigned int, unsigned int);
void erase__Q25x_std108vector_37TResourceHandle_18CGeometryResources__Q25x_std50allocator_37TResourceHandle_18CGeometryResources___FUiUi(x_std::vector<HandleB>*, unsigned int, unsigned int);
void erase__Q25x_std116vector_41TResourceHandle_Q24Anim15CSkeletonStream__Q25x_std54allocator_41TResourceHandle_Q24Anim15CSkeletonStream___FUiUi(x_std::vector<HandleC>*, unsigned int, unsigned int);
void erase__Q25x_std112vector_39TResourceHandle_Q25Morph12CMorphStream__Q25x_std52allocator_39TResourceHandle_Q25Morph12CMorphStream___FUiUi(x_std::vector<HandleD>*, unsigned int, unsigned int);
void clear__Q25x_std60vector_Q25x_std6string_Q25x_std26allocator_Q25x_std6string__Fv(x_std::vector<Pair>*);
void* x_fn_malloc_top__FiPCci(unsigned int, const char*, int);
void x_free__FPv(void*);
void clear__Q25x_std62vector_14CPreCacheEntry_Q25x_std27allocator_14CPreCacheEntry__Fv(NamedListsVector*);
void __ct__Q25x_std60vector_Q25x_std6string_Q25x_std26allocator_Q25x_std6string__FRCQ25x_std60vector_Q25x_std6string_Q25x_std26allocator_Q25x_std6string__(NamedLists*, const NamedLists&);
void __dt__Q25x_std32vector_i_Q25x_std12allocator_i__Fv(void*, int);
void __dt__Q25x_std60vector_Q25x_std6string_Q25x_std26allocator_Q25x_std6string__Fv(x_std::vector<Pair>*, int);
void __builtin_delete(void*);

// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
DEFINE_RESOURCE_TYPE(HandleD, ReserveResource__40TResourceManager_Q25Morph12CMorphStream_FPCc, LoadFile__40TResourceManager_Q25Morph12CMorphStream_FUiPCc, LoadResource__40TResourceManager_Q25Morph12CMorphStream_FPCc)

void reserve__Q25x_std112vector_39TResourceHandle_Q25Morph12CMorphStream__Q25x_std52allocator_39TResourceHandle_Q25Morph12CMorphStream___FUi(x_std::vector<HandleD>* self, unsigned int count) { self->reserve(count); }

void reserve__Q25x_std32vector_i_Q25x_std12allocator_i__FUi(x_std::vector<int>* self, unsigned int count) { self->reserve(count); }

void reserve__Q25x_std60vector_Q25x_std6string_Q25x_std26allocator_Q25x_std6string__FUi(x_std::vector<NameText>* self, unsigned int count) { self->reserve(count); }

void construct_up__Q25x_std102vector_Q216CPreCacheManager14t_PreCacheItem_Q25x_std47allocator_Q216CPreCacheManager14t_PreCacheItem__FPQ216CPreCacheManager14t_PreCacheItemPQ216CPreCacheManager14t_PreCacheItemPCQ216CPreCacheManager14t_PreCacheItem(NamedListsVector* self, unsigned int count) { self->reserve(count); }

// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
int size__Q25x_std6stringCFv(int** self) { return (*self)[-2]; }

void DelReference__27TResourceManager_8x_bitmap_FUi(ResourceTable* self, unsigned int index) { self->Release(index); }

void AddReference__27TResourceManager_8x_bitmap_FUi(ResourceTable* self, unsigned int index) { self->AddReference(index); }

void __dt__Q25x_std86vector_26TResourceHandle_8x_bitmap__Q25x_std39allocator_26TResourceHandle_8x_bitmap___Fv(x_std::vector<HandleA>* self, int flags) {
    erase__Q25x_std86vector_26TResourceHandle_8x_bitmap__Q25x_std39allocator_26TResourceHandle_8x_bitmap___FUiUi(self, 0, self->size());
    x_std::deallocate(self->first);
    if (flags & 1)
        __builtin_delete(self);
}

void DelReference__38TResourceManager_18CGeometryResources_FUi(ResourceTable* self, unsigned int index) { self->Release(index); }

void AddReference__38TResourceManager_18CGeometryResources_FUi(ResourceTable* self, unsigned int index) { self->AddReference(index); }

void __dt__Q25x_std108vector_37TResourceHandle_18CGeometryResources__Q25x_std50allocator_37TResourceHandle_18CGeometryResources___Fv(x_std::vector<HandleB>* self, int flags) {
    erase__Q25x_std108vector_37TResourceHandle_18CGeometryResources__Q25x_std50allocator_37TResourceHandle_18CGeometryResources___FUiUi(self, 0, self->size());
    x_std::deallocate(self->first);
    if (flags & 1)
        __builtin_delete(self);
}

void DelReference__42TResourceManager_Q24Anim15CSkeletonStream_FUi(ResourceTable* self, unsigned int index) { self->Release(index); }

void AddReference__42TResourceManager_Q24Anim15CSkeletonStream_FUi(ResourceTable* self, unsigned int index) { self->AddReference(index); }

void __dt__Q25x_std116vector_41TResourceHandle_Q24Anim15CSkeletonStream__Q25x_std54allocator_41TResourceHandle_Q24Anim15CSkeletonStream___Fv(x_std::vector<HandleC>* self, int flags) {
    erase__Q25x_std116vector_41TResourceHandle_Q24Anim15CSkeletonStream__Q25x_std54allocator_41TResourceHandle_Q24Anim15CSkeletonStream___FUiUi(self, 0, self->size());
    x_std::deallocate(self->first);
    if (flags & 1)
        __builtin_delete(self);
}

void DelReference__40TResourceManager_Q25Morph12CMorphStream_FUi(ResourceTable* self, unsigned int index) { self->Release(index); }

void AddReference__40TResourceManager_Q25Morph12CMorphStream_FUi(ResourceTable* self, unsigned int index) { self->AddReference(index); }

void __dt__Q25x_std112vector_39TResourceHandle_Q25Morph12CMorphStream__Q25x_std52allocator_39TResourceHandle_Q25Morph12CMorphStream___Fv(x_std::vector<HandleD>* self, int flags) {
    erase__Q25x_std112vector_39TResourceHandle_Q25Morph12CMorphStream__Q25x_std52allocator_39TResourceHandle_Q25Morph12CMorphStream___FUiUi(self, 0, self->size());
    x_std::deallocate(self->first);
    if (flags & 1)
        __builtin_delete(self);
}

// Name from the official library, identified by use; not in the PS2 symbols.
void __dt__Q25x_std62vector_14CPreCacheEntry_Q25x_std27allocator_14CPreCacheEntry__Fv(NamedListsVector* self, int flags) {
    clear__Q25x_std62vector_14CPreCacheEntry_Q25x_std27allocator_14CPreCacheEntry__Fv(self);
    if (self->first)
        x_free__FPv(self->first);
    if (flags & 1)
        __builtin_delete(self);
}

void pop_back__Q25x_std34vector_Ui_Q25x_std13allocator_Ui__Fv(x_std::vector<int>* self) { self->pop_back(); }

// Name from the official library, identified by use; not in the PS2 symbols.
x_std::vector<int>* __ct__Q25x_std62vector_14CPreCacheEntry_Q25x_std27allocator_14CPreCacheEntry__FRCQ25x_std27allocator_14CPreCacheEntry_(x_std::vector<int>* self) { return self->init(); }

void pop_back__Q25x_std102vector_Q216CPreCacheManager14t_PreCacheItem_Q25x_std47allocator_Q216CPreCacheManager14t_PreCacheItem__Fv(NamedListsVector* self) { self->pop_back(); }

ResourceEntry* GetResourceEntry__38TResourceManagerCFUi(const ResourceTable* self, unsigned int index) { return &self->entries.first[index]; }

ResourceEntry* GetResourceEntry__42TResourceManagerCFUi(const ResourceTable* self, unsigned int index) { return &self->entries.first[index]; }

ResourceEntry* GetResourceEntry__27TResourceManagerCFUi(const ResourceTable* self, unsigned int index) { return &self->entries.first[index]; }

void push_back__Q25x_std34vector_Pv_Q25x_std13allocator_Pv__FRCPv(x_std::vector<int>* self, const int& value) {
    if (self->capacity <= self->last)
        reserve__Q25x_std34vector_Pv_Q25x_std13allocator_Pv__FUi(self, self->size() + 1);
    self->append(value);
}

void __dt__Q25x_std60vector_Q25x_std6string_Q25x_std26allocator_Q25x_std6string__Fv(x_std::vector<Pair>* self, int flags) {
    clear__Q25x_std60vector_Q25x_std6string_Q25x_std26allocator_Q25x_std6string__Fv(self);
    x_std::deallocate(self->first);
    if (flags & 1)
        __builtin_delete(self);
}

x_std::vector<int>* __ct__Q25x_std60vector_Q25x_std6string_Q25x_std26allocator_Q25x_std6string__FRCQ25x_std26allocator_Q25x_std6string_(x_std::vector<int>* self) { return self->init(); }

void push_back__Q25x_std102vector_Q216CPreCacheManager14t_PreCacheItem_Q25x_std47allocator_Q216CPreCacheManager14t_PreCacheItem__FRCQ216CPreCacheManager14t_PreCacheItem(NamedListsVector* self, const NamedLists& value) {
    if (self->capacity <= self->last)
        construct_up__Q25x_std102vector_Q216CPreCacheManager14t_PreCacheItem_Q25x_std47allocator_Q216CPreCacheManager14t_PreCacheItem__FPQ216CPreCacheManager14t_PreCacheItemPQ216CPreCacheManager14t_PreCacheItemPCQ216CPreCacheManager14t_PreCacheItem(self, self->size() + 1);
    self->append(value);
}

void push_back__Q25x_std60vector_Q25x_std6string_Q25x_std26allocator_Q25x_std6string__FRCQ25x_std6string(x_std::vector<NameText>* self, const NameText& value) {
    if (self->capacity <= self->last)
        reserve__Q25x_std60vector_Q25x_std6string_Q25x_std26allocator_Q25x_std6string__FUi(self, self->size() + 1);
    self->append(value);
}

void push_back__Q25x_std32vector_i_Q25x_std12allocator_i__FRCi(x_std::vector<int>* self, const int& value) {
    if (self->capacity <= self->last)
        reserve__Q25x_std32vector_i_Q25x_std12allocator_i__FUi(self, self->size() + 1);
    self->append(value);
}

x_std::vector<int>* __ct__Q25x_std86vector_26TResourceHandle_8x_bitmap__Q25x_std39allocator_26TResourceHandle_8x_bitmap___FRCQ25x_std39allocator_26TResourceHandle_8x_bitmap__(x_std::vector<int>* self) { return self->init(); }

x_std::vector<int>* __ct__Q25x_std108vector_37TResourceHandle_18CGeometryResources__Q25x_std50allocator_37TResourceHandle_18CGeometryResources___FRCQ25x_std50allocator_37TResourceHandle_18CGeometryResources__(x_std::vector<int>* self) { return self->init(); }

x_std::vector<int>* __ct__Q25x_std116vector_41TResourceHandle_Q24Anim15CSkeletonStream__Q25x_std54allocator_41TResourceHandle_Q24Anim15CSkeletonStream___FRCQ25x_std54allocator_41TResourceHandle_Q24Anim15CSkeletonStream__(x_std::vector<int>* self) { return self->init(); }

x_std::vector<int>* __ct__Q25x_std112vector_39TResourceHandle_Q25Morph12CMorphStream__Q25x_std52allocator_39TResourceHandle_Q25Morph12CMorphStream___FRCQ25x_std52allocator_39TResourceHandle_Q25Morph12CMorphStream__(x_std::vector<int>* self) { return self->init(); }

x_std::vector<int>* __ct__Q25x_std34vector_Pv_Q25x_std13allocator_Pv__FRCQ25x_std13allocator_Pv_(x_std::vector<int>* self) { return self->init(); }

void pop_back__Q25x_std86vector_26TResourceHandle_8x_bitmap__Q25x_std39allocator_26TResourceHandle_8x_bitmap___Fv(x_std::vector<HandleA>* self) { self->pop_back(); }

void pop_back__Q25x_std108vector_37TResourceHandle_18CGeometryResources__Q25x_std50allocator_37TResourceHandle_18CGeometryResources___Fv(x_std::vector<HandleB>* self) { self->pop_back(); }

void pop_back__Q25x_std116vector_41TResourceHandle_Q24Anim15CSkeletonStream__Q25x_std54allocator_41TResourceHandle_Q24Anim15CSkeletonStream___Fv(x_std::vector<HandleC>* self) { self->pop_back(); }

void pop_back__Q25x_std112vector_39TResourceHandle_Q25Morph12CMorphStream__Q25x_std52allocator_39TResourceHandle_Q25Morph12CMorphStream___Fv(x_std::vector<HandleD>* self) { self->pop_back(); }

void pop_back__Q25x_std34vector_Pv_Q25x_std13allocator_Pv__Fv(x_std::vector<int>* self) { self->pop_back(); }

void push_back__Q25x_std86vector_26TResourceHandle_8x_bitmap__Q25x_std39allocator_26TResourceHandle_8x_bitmap___FRC26TResourceHandle_8x_bitmap_(x_std::vector<HandleA>* self, const HandleA& value) {
    if (self->capacity <= self->last)
        reserve__Q25x_std86vector_26TResourceHandle_8x_bitmap__Q25x_std39allocator_26TResourceHandle_8x_bitmap___FUi(self, self->size() + 1);
    self->append(value);
}

void push_back__Q25x_std108vector_37TResourceHandle_18CGeometryResources__Q25x_std50allocator_37TResourceHandle_18CGeometryResources___FRC37TResourceHandle_18CGeometryResources_(x_std::vector<HandleB>* self, const HandleB& value) {
    if (self->capacity <= self->last)
        reserve__Q25x_std108vector_37TResourceHandle_18CGeometryResources__Q25x_std50allocator_37TResourceHandle_18CGeometryResources___FUi(self, self->size() + 1);
    self->append(value);
}

void push_back__Q25x_std116vector_41TResourceHandle_Q24Anim15CSkeletonStream__Q25x_std54allocator_41TResourceHandle_Q24Anim15CSkeletonStream___FRC41TResourceHandle_Q24Anim15CSkeletonStream_(x_std::vector<HandleC>* self, const HandleC& value) {
    if (self->capacity <= self->last)
        reserve__Q25x_std116vector_41TResourceHandle_Q24Anim15CSkeletonStream__Q25x_std54allocator_41TResourceHandle_Q24Anim15CSkeletonStream___FUi(self, self->size() + 1);
    self->append(value);
}

void push_back__Q25x_std112vector_39TResourceHandle_Q25Morph12CMorphStream__Q25x_std52allocator_39TResourceHandle_Q25Morph12CMorphStream___FRC39TResourceHandle_Q25Morph12CMorphStream_(x_std::vector<HandleD>* self, const HandleD& value) {
    if (self->capacity <= self->last)
        reserve__Q25x_std112vector_39TResourceHandle_Q25Morph12CMorphStream__Q25x_std52allocator_39TResourceHandle_Q25Morph12CMorphStream___FUi(self, self->size() + 1);
    self->append(value);
}

void __dt__Q25x_std44vector_P5CLink_Q25x_std18allocator_P5CLink__Fv(x_std::vector<int>* self, int flags) {
    self->destroy();
    if (flags & 1)
        __builtin_delete(self);
}

void __dt__Q25x_std66vector_16CRechargingCause_Q25x_std29allocator_16CRechargingCause__Fv(x_std::vector<Pair>* self, int flags) {
    self->destroy();
    if (flags & 1)
        __builtin_delete(self);
}

void reserve__Q25x_std66vector_16CRechargingCause_Q25x_std29allocator_16CRechargingCause__FUi(x_std::vector<Pair>* self, unsigned int count) { self->reserve(count); }

void insert__Q25x_std44vector_P5CLink_Q25x_std18allocator_P5CLink__FUiUiRCP5CLink(x_std::vector<int>* self, unsigned int index, unsigned int count, const int& value) {
    self->insert(index, count, value);
}

void reserve__Q25x_std44vector_P5CLink_Q25x_std18allocator_P5CLink__FUi(x_std::vector<int>* self, unsigned int count) { self->reserve(count); }

void pop_back__Q25x_std44vector_P5CLink_Q25x_std18allocator_P5CLink__Fv(x_std::vector<int>* self) { self->pop_back(); }
}
