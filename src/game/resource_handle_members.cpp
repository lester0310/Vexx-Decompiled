#include "game/resource_pak.hpp"

extern "C" {
ResourcePak* LoadResourcePakFile__27TResourceManager_8x_bitmap_FPcUi(ResourceTable* self, const char* name, int argument) {
    char path[1024];
    ResourceSystem_CleanFileName__FPCcPc(name, path);
    unsigned int hash = x_crc32__FPCUcUiUi(path, x_strlen__FPCc(path), 0);
    ResourcePak* pak = 0;
    for (x_std::list<ResourcePak*>::iterator it = self->paks.begin(); it != self->paks.end(); ++it) {
        if ((*it)->hash == hash) {
            pak = *it;
            break;
        }
    }
    if (pak) {
        ++pak->users;
    } else {
        pak = self->OpenPak(path, argument, hash);
        self->paks.push_back(pak);
        self->pakBytes += pak->size;
    }
    return pak;
}

ResourcePak* LoadResourcePakFile__42TResourceManager_Q24Anim15CSkeletonStream_FPcUi(ResourceTable* self, const char* name, int argument) {
    char path[1024];
    ResourceSystem_CleanFileName__FPCcPc(name, path);
    unsigned int hash = x_crc32__FPCUcUiUi(path, x_strlen__FPCc(path), 0);
    ResourcePak* pak = 0;
    for (x_std::list<ResourcePak*>::iterator it = self->paks.begin(); it != self->paks.end(); ++it) {
        if ((*it)->hash == hash) {
            pak = *it;
            break;
        }
    }
    if (pak) {
        ++pak->users;
    } else {
        pak = self->OpenPak(path, argument, hash);
        self->paks.push_back(pak);
        self->pakBytes += pak->size;
    }
    return pak;
}

void reserve__Q25x_std34vector_Pv_Q25x_std13allocator_Pv__FUi(x_std::vector<int>* self, unsigned int count) { self->reserve(count); }

void reserve__Q25x_std84vector_25CReferenceCountedResource_Q25x_std38allocator_25CReferenceCountedResource__FUi(x_std::vector<ResourceEntry>* self, unsigned int count) { self->reserve(count); }

// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
DEFINE_RESOURCE_TYPE(HandleA, ReserveResource__27TResourceManager_8x_bitmap_FPCc, LoadFile__27TResourceManager_8x_bitmap_FUiPCc, LoadResource__27TResourceManager_8x_bitmap_FPCc)

void reserve__Q25x_std86vector_26TResourceHandle_8x_bitmap__Q25x_std39allocator_26TResourceHandle_8x_bitmap___FUi(x_std::vector<HandleA>* self, unsigned int count) { self->reserve(count); }

void reserve__Q25x_std108vector_37TResourceHandle_18CGeometryResources__Q25x_std50allocator_37TResourceHandle_18CGeometryResources___FUi(x_std::vector<HandleB>* self, unsigned int count) { self->reserve(count); }

// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
DEFINE_RESOURCE_TYPE(HandleC, ReserveResource__42TResourceManager_Q24Anim15CSkeletonStream_FPCc, LoadFile__42TResourceManager_Q24Anim15CSkeletonStream_FUiPCc, LoadResource__42TResourceManager_Q24Anim15CSkeletonStream_FPCc)

void reserve__Q25x_std116vector_41TResourceHandle_Q24Anim15CSkeletonStream__Q25x_std54allocator_41TResourceHandle_Q24Anim15CSkeletonStream___FUi(x_std::vector<HandleC>* self, unsigned int count) { self->reserve(count); }
}
