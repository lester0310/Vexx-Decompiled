#include "game/resource_pak.hpp"

extern "C" {
extern const char lbl_8025B0AC[];

int* find_PP7CCamera_P7CCamera___5x_stdFPP7CCameraPP7CCameraRCP7CCamera(int* first, int* last, const int& value) {
    for (; first != last; ++first) {
        if (*first == value)
            break;
    }
    return first;
}

void push_back__Q25x_std48vector_P7CCamera_Q25x_std20allocator_P7CCamera__FRCP7CCamera(x_std::vector<int>* self, const int& value) {
    if (self->capacity <= self->last)
        reserve__Q25x_std48vector_P7CCamera_Q25x_std20allocator_P7CCamera__FUi(self, self->size() + 1);
    self->append(value);
}

void push_back__Q25x_std68vector_Q26CLevel9CTaskInfo_Q25x_std30allocator_Q26CLevel9CTaskInfo__FRCQ26CLevel9CTaskInfo(x_std::vector<ActorRecord>* self, const ActorRecord& value) {
    if (self->capacity <= self->last)
        reserve__Q25x_std68vector_Q26CLevel9CTaskInfo_Q25x_std30allocator_Q26CLevel9CTaskInfo__FUi(self, self->size() + 1);
    self->append(value);
}

// Name from the official library, identified by use; not in the PS2 symbols.
int* find_PUi_Ui___5x_stdFPUiPUiRCUi(int* first, int* last, const int& value) {
    for (; first != last; ++first) {
        if (*first == value)
            break;
    }
    return first;
}

void push_back__Q25x_std34vector_Ui_Q25x_std13allocator_Ui__FRCUi(x_std::vector<int>* self, const int& value) {
    if (self->capacity <= self->last)
        reserve__Q25x_std34vector_Ui_Q25x_std13allocator_Ui__FUi(self, self->size() + 1);
    self->append(value);
}

void __dt__Q25x_std64vector_P14CLevelFragment_Q25x_std28allocator_P14CLevelFragment__Fv(x_std::vector<int>* self, int flags) {
    self->destroy();
    if (flags & 1)
        __builtin_delete(self);
}

void reserve__Q25x_std64vector_P14CLevelFragment_Q25x_std28allocator_P14CLevelFragment__FUi(x_std::vector<int>* self, unsigned int count) { self->reserve(count); }

void insert__Q25x_std64vector_P14CLevelFragment_Q25x_std28allocator_P14CLevelFragment__FUiUiRCP14CLevelFragment(x_std::vector<int>* self, unsigned int index, unsigned int count, const int& value) {
    self->insert(index, count, value);
}

void resize__Q25x_std64vector_P14CLevelFragment_Q25x_std28allocator_P14CLevelFragment__FUiP14CLevelFragment(x_std::vector<int>* self, unsigned int count, int value) {
    unsigned int length = self->size();
    if (count == 0)
        self->erase(0, length);
    else if (count > length)
        insert__Q25x_std64vector_P14CLevelFragment_Q25x_std28allocator_P14CLevelFragment__FUiUiRCP14CLevelFragment(self, length, count - length, value);
    else if (count < length)
        self->erase(count, length - count);
}

x_std::vector<int>* __ct__Q25x_std64vector_P14CLevelFragment_Q25x_std28allocator_P14CLevelFragment__FRCQ25x_std28allocator_P14CLevelFragment_(x_std::vector<int>* self) { return self->init(); }

void pop_back__Q25x_std64vector_P14CLevelFragment_Q25x_std28allocator_P14CLevelFragment__Fv(x_std::vector<int>* self) { self->pop_back(); }

// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
void clear__Q25x_std70vector_18CRenderSwooshPoint_Q25x_std31allocator_18CRenderSwooshPoint__Fv(x_std::vector<Item392>* self) { self->clear(); }

void CDebugI_PrintToScreen_802269B0(void*, const char*, ...) {}

// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
bool IsSet__8CPartDefCFi(const int* self, int mask) {
    if (*self & mask)
        return true;
    return false;
}

// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
x_std::vector<int>* __ct__Q25x_std70vector_18CRenderSwooshPoint_Q25x_std31allocator_18CRenderSwooshPoint__FRCQ25x_std31allocator_18CRenderSwooshPoint_(x_std::vector<int>* self) { return self->init(); }

// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
void __dt__Q25x_std70vector_18CRenderSwooshPoint_Q25x_std31allocator_18CRenderSwooshPoint__Fv(x_std::vector<Item392>* self, int flags) {
    clear__Q25x_std70vector_18CRenderSwooshPoint_Q25x_std31allocator_18CRenderSwooshPoint__Fv(self);
    x_std::deallocate(self->first);
    if (flags & 1)
        __builtin_delete(self);
}

// Name INFERRED (not recovered): describes what the code does.
void Clear__18CSpawnParticleVarsFv(ActorOwner* self) {
    self->word0 = 0;
    self->word4 = 0;
    link__t8safe_ptr1Z6CActorP6CActor(self->actor, 0);
    self->word24 = 0;
    self->word28 = 0;
}

DEFINE_RESOURCE_WAIT(WaitForCompletion__27TResourceManager_8x_bitmap_FUi, lbl_8025B0AC)

DEFINE_RESOURCE_UNLOAD(Unload__27TResourceManager_8x_bitmap_FUi, WaitForCompletion__27TResourceManager_8x_bitmap_FUi, __dt__8x_bitmapFv)

void erase__Q25x_std86vector_26TResourceHandle_8x_bitmap__Q25x_std39allocator_26TResourceHandle_8x_bitmap___FUiUi(x_std::vector<HandleA>* self, unsigned int index, unsigned int count) { self->erase(index, count); }

DEFINE_RESOURCE_UNLOAD(Unload__38TResourceManager_18CGeometryResources_FUi, WaitForCompletion__38TResourceManager_18CGeometryResources_FUi, __dt__18CGeometryResourcesFv)

void erase__Q25x_std108vector_37TResourceHandle_18CGeometryResources__Q25x_std50allocator_37TResourceHandle_18CGeometryResources___FUiUi(x_std::vector<HandleB>* self, unsigned int index, unsigned int count) { self->erase(index, count); }

DEFINE_RESOURCE_UNLOAD(Unload__42TResourceManager_Q24Anim15CSkeletonStream_FUi, WaitForCompletion__42TResourceManager_Q24Anim15CSkeletonStream_FUi, __dt__Q24Anim15CSkeletonStreamFv)

void erase__Q25x_std116vector_41TResourceHandle_Q24Anim15CSkeletonStream__Q25x_std54allocator_41TResourceHandle_Q24Anim15CSkeletonStream___FUiUi(x_std::vector<HandleC>* self, unsigned int index, unsigned int count) { self->erase(index, count); }

void __dt__Q25x_std34vector_Pv_Q25x_std13allocator_Pv__Fv(x_std::vector<int>* self, int flags) {
    self->destroy();
    if (flags & 1)
        __builtin_delete(self);
}

void insert__Q25x_std32vector_i_Q25x_std12allocator_i__FUiUiPCi(x_std::vector<int>* self, unsigned int index, unsigned int count, const int* values) {
    self->insertRange(index, count, values);
}

void assign__Q25x_std32vector_i_Q25x_std12allocator_i__FPCiPCi(x_std::vector<int>* self, const int* first, const int* last) {
    self->clear();
    if (last > first)
        insert__Q25x_std32vector_i_Q25x_std12allocator_i__FUiUiPCi(self, 0, last - first, first);
}

void clear__Q25x_std60vector_Q25x_std6string_Q25x_std26allocator_Q25x_std6string__Fv(x_std::vector<NameText>* self) { self->clear(); }
}
