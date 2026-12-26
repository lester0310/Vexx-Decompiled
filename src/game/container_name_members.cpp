#include "game/stl_containers.hpp"

extern "C" {
// Name INFERRED (not recovered): describes what the code does.
const int& minimum_int__FRCiRCi(const int& a, const int& b) { return a <= b ? a : b; }

// Name INFERRED (not recovered): describes what the code does.
const int& maximum_int__FRCiRCi(const int& a, const int& b) { return a >= b ? a : b; }

const unsigned int& maximum_unsigned__FRCUiRCUi(const unsigned int& a, const unsigned int& b) { return a >= b ? a : b; }

// Name INFERRED (not recovered): describes what the code does.
const unsigned int& minimum_unsigned__FRCUiRCUi(const unsigned int& a, const unsigned int& b) { return a <= b ? a : b; }

void __dt__Q25x_std62vector_PQ25x_std6string_Q25x_std27allocator_PQ25x_std6string__Fv(x_std::vector<int>* self, int flags) {
    self->destroy();
    if (flags & 1)
        __builtin_delete(self);
}

void reserve__Q25x_std62vector_PQ25x_std6string_Q25x_std27allocator_PQ25x_std6string__FUi(x_std::vector<int>* self, unsigned int count) { self->reserve(count); }

void reserve__Q25x_std52vector_P9CMaterial_Q25x_std22allocator_P9CMaterial__FUi(x_std::vector<int>* self, unsigned int count) { self->reserve(count); }

DEFINE_RESOURCE_WAIT(WaitForCompletion__42TResourceManager_Q24Anim15CSkeletonStream_FUi, lbl_802592AC)

DEFINE_RESOURCE_DATA(LookUp__42TResourceManager_Q24Anim15CSkeletonStream_FUi, WaitForCompletion__42TResourceManager_Q24Anim15CSkeletonStream_FUi)

DEFINE_RESOURCE_WAIT(WaitForCompletion__40TResourceManager_Q25Morph12CMorphStream_FUi, lbl_802592AC)

DEFINE_RESOURCE_DATA(LookUp__40TResourceManager_Q25Morph12CMorphStream_FUi, WaitForCompletion__40TResourceManager_Q25Morph12CMorphStream_FUi)

DEFINE_RESOURCE_WAIT(WaitForCompletion__38TResourceManager_18CGeometryResources_FUi, lbl_802592AC)

DEFINE_RESOURCE_DATA(LookUp__38TResourceManager_18CGeometryResources_FUi, WaitForCompletion__38TResourceManager_18CGeometryResources_FUi)

void ignore_arena_count__FRCUi() {}

void UNREF__FRCUi() {}

void reserve__Q25x_std56vector_P10CLinkEvent_Q25x_std24allocator_P10CLinkEvent__FUi(x_std::vector<int>* self, unsigned int count) { self->reserve(count); }

void reserve__Q25x_std64vector_P14CCollisionPart_Q25x_std28allocator_P14CCollisionPart__FUi(x_std::vector<int>* self, unsigned int count) { self->reserve(count); }

void reserve__Q25x_std52vector_P9CPathNode_Q25x_std22allocator_P9CPathNode__FUi(x_std::vector<int>* self, unsigned int count) { self->reserve(count); }

void reserve__Q25x_std44vector_P5CPath_Q25x_std18allocator_P5CPath__FUi(x_std::vector<int>* self, unsigned int count) { self->reserve(count); }

void __dt__Q25x_std46vector_P6CLevel_Q25x_std19allocator_P6CLevel__Fv(x_std::vector<int>* self, int flags) {
    self->destroy();
    if (flags & 1)
        __builtin_delete(self);
}

void clear__Q25x_std76vector_Q25CGame13CPendingLevel_Q25x_std34allocator_Q25CGame13CPendingLevel__Fv(x_std::vector<FlaggedName>* self) { self->clear(); }

void erase__Q25x_std96vector_Q25CGame23CActorAwaitingLevelLoad_Q25x_std44allocator_Q25CGame23CActorAwaitingLevelLoad__FUiUi(x_std::vector<LinkRecord>* self, unsigned int index, unsigned int count) { self->erase(index, count); }

void reserve__Q25x_std46vector_P6CLevel_Q25x_std19allocator_P6CLevel__FUi(x_std::vector<int>* self, unsigned int count) { self->reserve(count); }

void reserve__Q25x_std76vector_Q25CGame13CPendingLevel_Q25x_std34allocator_Q25CGame13CPendingLevel__FUi(x_std::vector<FlaggedName>* self, unsigned int count) { self->reserve(count); }
}
