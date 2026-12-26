#include "game/stl_containers.hpp"

extern "C" {
x_std::list<int>::iterator rbegin__Q25x_std44list_7TF_FILE_Q25x_std19allocator_7TF_FILE__Fv(x_std::list<int>* self) { return x_std::list<int>::iterator(self->root.previous); }

void UNREF__FRCPCc() {}

void UNREF_b___FRCb() {}

void push_back__Q25x_std66vector_16CLookAheadBuffer_Q25x_std29allocator_16CLookAheadBuffer__FRC16CLookAheadBuffer(x_std::vector<ResourceEntry>* self, const ResourceEntry& value) {
    if (self->capacity <= self->last)
        reserve__Q25x_std66vector_16CLookAheadBuffer_Q25x_std29allocator_16CLookAheadBuffer__FUi(self, self->size() + 1);
    self->append(value);
}

x_std::list<int>::iterator insert__Q25x_std48list_9CTreeFile_Q25x_std21allocator_9CTreeFile__FQ35x_std48list_9CTreeFile_Q25x_std21allocator_9CTreeFile__8iteratorRC9CTreeFile(x_std::list<int>* self, x_std::list<int>::iterator position, const int& value) {
    return self->insert(position, value);
}

x_std::list<int>::iterator end__Q25x_std44list_7TF_FILE_Q25x_std19allocator_7TF_FILE__Fv(x_std::list<int>* self) { return self->end(); }

x_std::list<Owned<NameObject> >::iterator erase__Q25x_std44list_7TF_FILE_Q25x_std19allocator_7TF_FILE__FQ35x_std44list_7TF_FILE_Q25x_std19allocator_7TF_FILE__8iterator(x_std::list<Owned<NameObject> >* self, x_std::list<Owned<NameObject> >::iterator position) {
    return self->eraseLink(position.position);
}

void __dt__Q25x_std32vector_i_Q25x_std12allocator_i__Fv(void* data, int flags) {
    x_std::vector<int>* self = static_cast<x_std::vector<int>*>(data);
    self->destroy();
    if (flags & 1)
        __builtin_delete(self);
}

void insert__Q25x_std32vector_i_Q25x_std12allocator_i__FUiUiRCi(x_std::vector<int>* self, unsigned int index, unsigned int count, const int& value) {
    self->insert(index, count, value);
}

void resize__Q25x_std32vector_i_Q25x_std12allocator_i__FUii(x_std::vector<int>* self, unsigned int count, int value) {
    unsigned int length = self->size();
    if (count == 0)
        self->erase(0, length);
    else if (count > length)
        insert__Q25x_std32vector_i_Q25x_std12allocator_i__FUiUiRCi(self, length, count - length, value);
    else if (count < length)
        self->erase(count, length - count);
}

void __dt__Q25x_std50vector_P8CHistory_Q25x_std21allocator_P8CHistory__Fv(x_std::vector<int>* self, int flags) {
    self->destroy();
    if (flags & 1)
        __builtin_delete(self);
}

void reserve__Q25x_std50vector_P8CHistory_Q25x_std21allocator_P8CHistory__FUi(x_std::vector<int>* self, unsigned int count) { self->reserve(count); }

// Name INFERRED (not recovered): describes what the code does.
bool LimitTo__13CHistoryValueFi(int* self, int value) {
    bool changed;
    if (*self > value) {
        *self = value;
        changed = true;
    } else {
        changed = false;
    }
    return changed;
}

x_std::vector<int>* __ct__Q25x_std62vector_PQ25x_std6string_Q25x_std27allocator_PQ25x_std6string__FRCQ25x_std27allocator_PQ25x_std6string_(x_std::vector<int>* self) { return self->init(); }

x_std::vector<int>* __ct__Q25x_std32vector_i_Q25x_std12allocator_i__FRCQ25x_std12allocator_i_(x_std::vector<int>* self) { return self->init(); }

void push_back__Q25x_std50vector_P8CHistory_Q25x_std21allocator_P8CHistory__FRCP8CHistory(x_std::vector<int>* self, const int& value) {
    if (self->capacity <= self->last)
        reserve__Q25x_std50vector_P8CHistory_Q25x_std21allocator_P8CHistory__FUi(self, self->size() + 1);
    self->append(value);
}

x_std::vector<int>* __ct__Q25x_std50vector_P8CHistory_Q25x_std21allocator_P8CHistory__FRCQ25x_std21allocator_P8CHistory_(x_std::vector<int>* self) { return self->init(); }

void pop_back__Q25x_std50vector_P8CHistory_Q25x_std21allocator_P8CHistory__Fv(x_std::vector<int>* self) { self->pop_back(); }

DEFINE_RESOURCE_UNLOAD(Unload__40TResourceManager_Q25Morph12CMorphStream_FUi, WaitForCompletion__40TResourceManager_Q25Morph12CMorphStream_FUi, destroyResource52)

void erase__Q25x_std112vector_39TResourceHandle_Q25Morph12CMorphStream__Q25x_std52allocator_39TResourceHandle_Q25Morph12CMorphStream___FUiUi(x_std::vector<InlineHandle>* self, unsigned int index, unsigned int count) { self->erase(index, count); }

void __dt__Q25x_std68vector_Q26CLevel9CMenuInfo_Q25x_std30allocator_Q26CLevel9CMenuInfo__Fv(x_std::vector<int>* self, int flags) {
    self->destroy();
    if (flags & 1)
        __builtin_delete(self);
}

void __dt__Q25x_std44vector_P5CProp_Q25x_std18allocator_P5CProp__Fv(x_std::vector<int>* self, int flags) {
    self->destroy();
    if (flags & 1)
        __builtin_delete(self);
}

void __dt__Q25x_std72vector_Q26CLevel10CActorInfo_Q25x_std32allocator_Q26CLevel10CActorInfo__Fv(x_std::vector<int>* self, int flags) {
    self->destroy();
    if (flags & 1)
        __builtin_delete(self);
}

void __dt__Q25x_std48vector_P7CCamera_Q25x_std20allocator_P7CCamera__Fv(x_std::vector<int>* self, int flags) {
    self->destroy();
    if (flags & 1)
        __builtin_delete(self);
}

void __dt__Q25x_std58vector_P11CMicrophone_Q25x_std25allocator_P11CMicrophone__Fv(x_std::vector<int>* self, int flags) {
    self->destroy();
    if (flags & 1)
        __builtin_delete(self);
}

void __dt__Q25x_std46vector_P6CActor_Q25x_std19allocator_P6CActor__Fv(x_std::vector<int>* self, int flags) {
    self->destroy();
    if (flags & 1)
        __builtin_delete(self);
}

void __dt__Q25x_std34vector_Ui_Q25x_std13allocator_Ui__Fv(x_std::vector<int>* self, int flags) {
    self->destroy();
    if (flags & 1)
        __builtin_delete(self);
}

void erase__Q25x_std68vector_Q26CLevel9CTaskInfo_Q25x_std30allocator_Q26CLevel9CTaskInfo__FUiUi(x_std::vector<ActorRecord>* self, unsigned int index, unsigned int count) { self->erase(index, count); }

void reserve__Q25x_std46vector_P6CActor_Q25x_std19allocator_P6CActor__FUi(x_std::vector<int>* self, unsigned int count) { self->reserve(count); }

void reserve__Q25x_std34vector_Ui_Q25x_std13allocator_Ui__FUi(x_std::vector<int>* self, unsigned int count) { self->reserve(count); }

void reserve__Q25x_std48vector_P7CCamera_Q25x_std20allocator_P7CCamera__FUi(x_std::vector<int>* self, unsigned int count) { self->reserve(count); }

void reserve__Q25x_std58vector_P11CMicrophone_Q25x_std25allocator_P11CMicrophone__FUi(x_std::vector<int>* self, unsigned int count) { self->reserve(count); }

void reserve__Q25x_std44vector_P5CProp_Q25x_std18allocator_P5CProp__FUi(x_std::vector<int>* self, unsigned int count) { self->reserve(count); }

void reserve__Q25x_std72vector_Q26CLevel10CActorInfo_Q25x_std32allocator_Q26CLevel10CActorInfo__FUi(x_std::vector<int>* self, unsigned int count) { self->reserve(count); }

void insert__Q25x_std72vector_Q26CLevel10CActorInfo_Q25x_std32allocator_Q26CLevel10CActorInfo__FUiUiRCQ26CLevel10CActorInfo(x_std::vector<int>* self, unsigned int index, unsigned int count, const int& value) {
    self->insert(index, count, value);
}

void resize__Q25x_std72vector_Q26CLevel10CActorInfo_Q25x_std32allocator_Q26CLevel10CActorInfo__FUiQ26CLevel10CActorInfo(x_std::vector<int>* self, unsigned int count, const int& source) {
    int value = source;
    unsigned int length = self->size();
    if (count == 0)
        self->erase(0, length);
    else if (count > length)
        insert__Q25x_std72vector_Q26CLevel10CActorInfo_Q25x_std32allocator_Q26CLevel10CActorInfo__FUiUiRCQ26CLevel10CActorInfo(self, length, count - length, value);
    else if (count < length)
        self->erase(count, length - count);
}

void insert__Q25x_std46vector_P6CActor_Q25x_std19allocator_P6CActor__FUiUiRCP6CActor(x_std::vector<int>* self, unsigned int index, unsigned int count, const int& value) {
    self->insert(index, count, value);
}

void Add__20CActorList_7CRegion_FP7CRegion(x_std::list<ActorLink>* self, ActorLink* actor) {
    if (actor) {
        ActorLink link(actor);
        self->push_back(link);
    }
}

void reserve__Q25x_std68vector_Q26CLevel9CTaskInfo_Q25x_std30allocator_Q26CLevel9CTaskInfo__FUi(x_std::vector<ActorRecord>* self, unsigned int count) { self->reserve(count); }

// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
float Distance__10CCollisionCFv(const float* self) { return self[5]; }

// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
State** __pp__Q210CActorTree14CConstIteratorFv(State** self) {
    *self = (*self)->next;
    return self;
}

void CleanUp__Q26CLevel9CTaskInfoFv(VirtualHolder* self) {
    if (self->owned) {
        delete self->object;
        self->object = 0;
    }
}

void push_back__Q25x_std44vector_P5CPath_Q25x_std18allocator_P5CPath__FRCP5CPath(x_std::vector<int>* self, const int& value) {
    if (self->capacity <= self->last)
        reserve__Q25x_std44vector_P5CPath_Q25x_std18allocator_P5CPath__FUi(self, self->size() + 1);
    self->append(value);
}
}
