// Vexx (GJXP51) - lightning, nav links and quaternions
#include "game/x_vector.hpp"
#include "game/x_list.hpp"
#include "game/x_text.hpp"

struct Pair { int first, second; };

struct Item64 { int words[16]; };
struct Item88 { int words[22]; };
struct Item60 { int words[15]; };
struct Link { int word0, word4; int next; };
struct Handle {
    int value;
    Handle(int v) : value(v) {}
};
enum {
    kResourceFailed = 0xFFFD,
    kResourceNone = 0xFFFE
};
struct ResourceEntry {
    int references;
    unsigned int state;             // 4: a pointer, or 0xFFFD to 0xFFFF
    int word8, word12;
    int loaded;                     // 16
    bool IsPending() const { return !(state - kResourceFailed > 2); }
    bool Is(unsigned int value) const { return state == value; }
};
struct ResourceLoader {
    int words[5];
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void* Resolve(unsigned int state);
};
struct ResourceRequest {
    unsigned int index;
    void (*callback)(void*);
    void* data;
};
extern "C" void ignore_arena_count__FRCUi(const unsigned int&);
extern "C" void UNREF__FRCUi(const void*);
struct ResourceTable {
    int word0;
    ResourceEntry* entries;         // 4
    int words8[8];
    ResourceLoader* loader;         // 40
    int words44[2];
    x_std::list<ResourceRequest> requests;  // 52
    void Check(unsigned int index) const {
        ignore_arena_count__FRCUi(index);
        UNREF__FRCUi(this);
    }
    ResourceEntry& Peek(const unsigned int& index) { return entries[index]; }
    ResourceEntry& Entry(unsigned int index) {
        Check(index);
        return entries[index];
    }
};
struct ResourceHandle {
    unsigned int index;
    ResourceTable* table;
};
struct Quat {
    float x, y, z, w;
    Quat() {}
    Quat(float x_, float y_, float z_, float w_) : x(x_), y(y_), z(z_), w(w_) {}
};

extern "C" {
void ignore_arena_count__FRCUi(const unsigned int&);
void UNREF__FRCUi(const void*);
float x_sqrt__Ff(float);
void WaitForCompletion__27TResourceManager_8x_bitmap_FUi(ResourceTable*, unsigned int);
void DelReference__27TResourceManager_8x_bitmap_FUi(ResourceTable*, unsigned int);
int ResourceSystem_FindFilename__FPCcRCQ25x_std84vector_25CReferenceCountedResource_Q25x_std38allocator_25CReferenceCountedResource__(const char*, const void*);
void __builtin_delete(void*);
void reserve__Q25x_std56vector_P10CAnimTimer_Q25x_std24allocator_P10CAnimTimer__FUi(x_std::vector<int>*, unsigned int);
void reserve__Q25x_std50vector_P8CNavLink_Q25x_std21allocator_P8CNavLink__FUi(x_std::vector<int>*, unsigned int);
void reserve__Q25x_std50vector_P8CNavNode_Q25x_std21allocator_P8CNavNode__FUi(x_std::vector<int>*, unsigned int);
void reserve__Q25x_std52vector_P9CPathNode_Q25x_std22allocator_P9CPathNode__FUi(x_std::vector<int>*, unsigned int);

int* front__Q25x_std72list_Q210CLightning7CBranch_Q25x_std33allocator_Q210CLightning7CBranch__Fv(char* self) { return reinterpret_cast<int*>(*reinterpret_cast<char**>(self + 8) + 8); }

// Name from the official library, identified by use; not in the PS2 symbols.
const float& min_f___5x_stdFRCfRCf(const float& a, const float& b) { return b < a ? b : a; }

Handle begin__Q25x_std54list_P10CLightning_Q25x_std24allocator_P10CLightning__Fv(const Link* source) { return Handle(source->next); }

void end__Q25x_std54list_P10CLightning_Q25x_std24allocator_P10CLightning__Fv(int** self, char* list) { *self = reinterpret_cast<int*>(list + 8); }

// Name INFERRED (not recovered): describes what the code does.
void UNREF__FRCPi() {}

void __dt__Q25x_std52vector_P9CMaterial_Q25x_std22allocator_P9CMaterial__Fv(x_std::vector<int>* self, int flags) {
    self->destroy();
    if (flags & 1)
        __builtin_delete(self);
}

x_std::vector<int>* __ct__Q25x_std52vector_P9CMaterial_Q25x_std22allocator_P9CMaterial__FRCQ25x_std22allocator_P9CMaterial_(x_std::vector<int>* self) { return self->init(); }

void pop_back__Q25x_std52vector_P9CMaterial_Q25x_std22allocator_P9CMaterial__Fv(x_std::vector<int>* self) { self->pop_back(); }

// 0x8022DCC8: resource of an entry, loading it on first use
void* LookUp__27TResourceManager_8x_bitmap_FUi(ResourceTable* self, unsigned int index) {
    ResourceEntry& entry = self->Entry(index);
    if (entry.Is(kResourceFailed))
        return 0;
    if (entry.loaded)
        return reinterpret_cast<void*>(entry.state);
    if (entry.Is(kResourceNone))
        return 0;
    if (entry.IsPending())
        WaitForCompletion__27TResourceManager_8x_bitmap_FUi(self, index);
    return self->loader->Resolve(self->Peek(index).state);
}

// 0x8022DD98: calls back now, or queues the call until the resource is loaded
void SetResourceCallback__27TResourceManager_8x_bitmap_F26TResourceHandle_8x_bitmap_PFPv_vPv(ResourceTable* self, ResourceHandle* handle, void (*callback)(void*), void* data) {
    const ResourceEntry& entry = self->entries[handle->index];
    if (entry.IsPending() && !entry.Is(kResourceFailed)) {
        ResourceRequest request;
        request.index = handle->index;
        request.callback = callback;
        request.data = data;
        self->requests.push_back(request);
    } else
        callback(data);
    DelReference__27TResourceManager_8x_bitmap_FUi(handle->table, handle->index);
}

void __dt__Q25x_std58vector_P11CBaseShader_Q25x_std25allocator_P11CBaseShader__Fv(x_std::vector<int>* self, int flags) {
    self->destroy();
    if (flags & 1)
        __builtin_delete(self);
}

void clear__Q25x_std46vector_7matrix4_Q25x_std19allocator_7matrix4__Fv(x_std::vector<Item64>* self) { self->clear(); }

void deallocate__Q25x_std28allocator_15CDeferredClient_FP15CDeferredClientUi(x_std::vector<Item88>* self) { self->clear(); }

void insert__Q25x_std64vector_15CDeferredClient_Q25x_std28allocator_15CDeferredClient__FUiUiRC15CDeferredClient(x_std::vector<Item88>* self, unsigned int index, unsigned int count, const Item88& value) {
    self->insert(index, count, value);
}

void resize__Q25x_std64vector_15CDeferredClient_Q25x_std28allocator_15CDeferredClient__FUi15CDeferredClient(x_std::vector<Item88>* self, unsigned int count, const Item88& value) {
    unsigned int length = self->size();
    if (count == 0)
        deallocate__Q25x_std28allocator_15CDeferredClient_FP15CDeferredClientUi(self);
    else if (count > length)
        insert__Q25x_std64vector_15CDeferredClient_Q25x_std28allocator_15CDeferredClient__FUiUiRC15CDeferredClient(self, length, count - length, value);
    else if (count < length)
        self->erase(count, length - count);
}

void reserve__Q25x_std56vector_P10CAnimTimer_Q25x_std24allocator_P10CAnimTimer__FUi(x_std::vector<int>* self, unsigned int count) { self->reserve(count); }

void insert__Q25x_std46vector_7matrix4_Q25x_std19allocator_7matrix4__FUiUiRC7matrix4(x_std::vector<Item64>* self, unsigned int index, unsigned int count, const Item64& value) {
    self->insert(index, count, value);
}

void resize__Q25x_std46vector_7matrix4_Q25x_std19allocator_7matrix4__FUi7matrix4(x_std::vector<Item64>* self, unsigned int count, const Item64& value) {
    unsigned int length = self->size();
    if (count == 0)
        clear__Q25x_std46vector_7matrix4_Q25x_std19allocator_7matrix4__Fv(self);
    else if (count > length)
        insert__Q25x_std46vector_7matrix4_Q25x_std19allocator_7matrix4__FUiUiRC7matrix4(self, length, count - length, value);
    else if (count < length)
        self->erase(count, length - count);
}

bool IsLoaded__27TResourceManager_8x_bitmap_CFUi(ResourceTable* self, unsigned int index) {
    return !self->Entry(index).IsPending();
}

bool FindResource__27TResourceManager_8x_bitmap_CFPCc(const void* self, const char* name) { return ResourceSystem_FindFilename__FPCcRCQ25x_std84vector_25CReferenceCountedResource_Q25x_std38allocator_25CReferenceCountedResource__(name, self) != -1; }

Item60* copy_P17CBaseTextureStage_P17CBaseTextureStage___5x_stdFP17CBaseTextureStageP17CBaseTextureStageP17CBaseTextureStage(const Item60* from, const Item60* end, Item60* to) {
    for (; from != end; ++to, ++from)
        *to = *from;
    return to;
}

x_std::vector<int>* __ct__Q25x_std58vector_P11CBaseShader_Q25x_std25allocator_P11CBaseShader__FRCQ25x_std25allocator_P11CBaseShader_(x_std::vector<int>* self) { return self->init(); }

x_std::vector<int>* __ct__Q25x_std46vector_7matrix4_Q25x_std19allocator_7matrix4__FRCQ25x_std19allocator_7matrix4_(x_std::vector<int>* self) { return self->init(); }

x_std::vector<int>* __ct__Q25x_std64vector_15CDeferredClient_Q25x_std28allocator_15CDeferredClient__FRCQ25x_std28allocator_15CDeferredClient_(x_std::vector<int>* self) { return self->init(); }

void pop_back__Q25x_std58vector_P11CBaseShader_Q25x_std25allocator_P11CBaseShader__Fv(x_std::vector<int>* self) { self->pop_back(); }

void push_back__Q25x_std56vector_P10CAnimTimer_Q25x_std24allocator_P10CAnimTimer__FRCP10CAnimTimer(x_std::vector<int>* self, const int& value) {
    if (self->capacity <= self->last)
        reserve__Q25x_std56vector_P10CAnimTimer_Q25x_std24allocator_P10CAnimTimer__FUi(self, self->size() + 1);
    self->append(value);
}

const int& min_i___5x_stdFRCiRCi(const int& a, const int& b) { return b < a ? b : a; }

void fill_PP16CBaseRenderStage_P16CBaseRenderStage___5x_stdFPP16CBaseRenderStagePP16CBaseRenderStageRCP16CBaseRenderStage(int* from, int* end, const int& value) {
    for (; from != end; ++from)
        *from = value;
}

void __dt__Q25x_std46vector_7matrix4_Q25x_std19allocator_7matrix4__Fv(x_std::vector<Item64>* self, int flags) {
    clear__Q25x_std46vector_7matrix4_Q25x_std19allocator_7matrix4__Fv(self);
    x_std::deallocate(self->first);
    if (flags & 1)
        __builtin_delete(self);
}

void __dt__Q25x_std64vector_15CDeferredClient_Q25x_std28allocator_15CDeferredClient__Fv(x_std::vector<Item88>* self, int flags) {
    deallocate__Q25x_std28allocator_15CDeferredClient_FP15CDeferredClientUi(self);
    x_std::deallocate(self->first);
    if (flags & 1)
        __builtin_delete(self);
}

void __dt__Q25x_std50vector_P8CNavNode_Q25x_std21allocator_P8CNavNode__Fv(x_std::vector<int>* self, int flags) {
    self->destroy();
    if (flags & 1)
        __builtin_delete(self);
}

void __dt__Q25x_std50vector_P8CNavLink_Q25x_std21allocator_P8CNavLink__Fv(x_std::vector<int>* self, int flags) {
    self->destroy();
    if (flags & 1)
        __builtin_delete(self);
}

void reserve__Q25x_std50vector_P8CNavLink_Q25x_std21allocator_P8CNavLink__FUi(x_std::vector<int>* self, unsigned int count) { self->reserve(count); }

void reserve__Q25x_std50vector_P8CNavNode_Q25x_std21allocator_P8CNavNode__FUi(x_std::vector<int>* self, unsigned int count) { self->reserve(count); }

void AddLink__8CNavDataFP8CNavLink(x_std::vector<int>* self, const int& value) {
    if (self->capacity <= self->last)
        reserve__Q25x_std50vector_P8CNavLink_Q25x_std21allocator_P8CNavLink__FUi(self, self->size() + 1);
    self->append(value);
}

void push_back__Q25x_std50vector_P8CNavNode_Q25x_std21allocator_P8CNavNode__FRCP8CNavNode(x_std::vector<int>* self, const int& value) {
    if (self->capacity <= self->last)
        reserve__Q25x_std50vector_P8CNavNode_Q25x_std21allocator_P8CNavNode__FUi(self, self->size() + 1);
    self->append(value);
}

x_std::vector<int>* __ct__Q25x_std50vector_P8CNavNode_Q25x_std21allocator_P8CNavNode__FRCQ25x_std21allocator_P8CNavNode_(x_std::vector<int>* self) { return self->init(); }

x_std::vector<int>* __ct__Q25x_std50vector_P8CNavLink_Q25x_std21allocator_P8CNavLink__FRCQ25x_std21allocator_P8CNavLink_(x_std::vector<int>* self) { return self->init(); }

void clear__Q25x_std50vector_P8CNavNode_Q25x_std21allocator_P8CNavNode__Fv(x_std::vector<float>* self) { self->clear(); }

void __dt__Q25x_std52vector_P9CPathNode_Q25x_std22allocator_P9CPathNode__Fv(x_std::vector<int>* self, int flags) {
    self->destroy();
    if (flags & 1)
        __builtin_delete(self);
}

void __dt__Q25x_std32vector_f_Q25x_std12allocator_f__Fv(x_std::vector<int>* self, int flags) {
    self->destroy();
    if (flags & 1)
        __builtin_delete(self);
}

void insert__Q25x_std32vector_f_Q25x_std12allocator_f__FUiUiRCf(x_std::vector<float>* self, unsigned int index, unsigned int count, const float& value) {
    self->insert(index, count, value);
}

void resize__Q25x_std32vector_f_Q25x_std12allocator_f__FUif(x_std::vector<float>* self, unsigned int count, float value) {
    unsigned int length = self->size();
    if (count == 0)
        self->erase(0, length);
    else if (count > length)
        insert__Q25x_std32vector_f_Q25x_std12allocator_f__FUiUiRCf(self, length, count - length, value);
    else if (count < length)
        self->erase(count, length - count);
}

void __dt__Q25x_std44vector_P5CPath_Q25x_std18allocator_P5CPath__Fv(x_std::vector<int>* self, int flags) {
    self->destroy();
    if (flags & 1)
        __builtin_delete(self);
}

void push_back__Q25x_std52vector_P9CPathNode_Q25x_std22allocator_P9CPathNode__FRCP9CPathNode(x_std::vector<int>* self, const int& value) {
    if (self->capacity <= self->last)
        reserve__Q25x_std52vector_P9CPathNode_Q25x_std22allocator_P9CPathNode__FUi(self, self->size() + 1);
    self->append(value);
}

x_std::vector<int>* __ct__Q25x_std32vector_f_Q25x_std12allocator_f__FRCQ25x_std12allocator_f_(x_std::vector<int>* self) { return self->init(); }

x_std::vector<int>* __ct__Q25x_std52vector_P9CPathNode_Q25x_std22allocator_P9CPathNode__FRCQ25x_std22allocator_P9CPathNode_(x_std::vector<int>* self) { return self->init(); }

void pop_back__Q25x_std52vector_P9CPathNode_Q25x_std22allocator_P9CPathNode__Fv(x_std::vector<int>* self) { self->pop_back(); }

x_std::vector<int>* __ct__Q25x_std44vector_P5CPath_Q25x_std18allocator_P5CPath__FRCQ25x_std18allocator_P5CPath_(x_std::vector<int>* self) { return self->init(); }

void pop_back__Q25x_std44vector_P5CPath_Q25x_std18allocator_P5CPath__Fv(x_std::vector<int>* self) { self->pop_back(); }

float Length__10quaternionCFv(const Quat* self) {
    return x_sqrt__Ff(self->x * self->x + self->y * self->y + self->z * self->z + self->w * self->w);
}

Quat __ml__FRC10quaternionRC10quaternion(const Quat& a, const Quat& b) {
    Quat product;
    product.w = a.w * b.w - a.x * b.x - a.y * b.y - a.z * b.z;
    product.x = a.w * b.x + a.x * b.w + a.y * b.z - a.z * b.y;
    product.y = a.w * b.y + a.y * b.w + a.z * b.x - a.x * b.z;
    product.z = a.w * b.z + a.z * b.w + a.x * b.y - a.y * b.x;
    return product;
}
}
