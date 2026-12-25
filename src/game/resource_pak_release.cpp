#include "game/resource_pak.hpp"

extern "C" {
// TResourceManager<T>::UnLoadResourcePakFile(unsigned int): one copy per resource type.
// The handle is the address of the pack.
void UnLoadResourcePakFile__27TResourceManager_8x_bitmap_FUi(ResourceTable* self, unsigned int handle) {
    ResourcePak* pak = reinterpret_cast<ResourcePak*>(handle);
    bool found = false;
    for (x_std::list<ResourcePak*>::iterator it = self->paks.begin(); it != self->paks.end(); ++it) {
        if (*it != pak)
            continue;
        found = true;
        break;
    }
    if (found && --pak->users == 0) {
        for (unsigned int i = 0; i < self->entries.size(); ++i) {
            if (self->At(i).pak == pak)
                self->Release(i);
        }
        remove__Q25x_std58list_P12CPAKFileData_Q25x_std26allocator_P12CPAKFileData__FRCP12CPAKFileData(&self->paks, pak);
    }
}

void UnLoadResourcePakFile__42TResourceManager_Q24Anim15CSkeletonStream_FUi(ResourceTable* self, unsigned int handle) {
    ResourcePak* pak = reinterpret_cast<ResourcePak*>(handle);
    bool found = false;
    for (x_std::list<ResourcePak*>::iterator it = self->paks.begin(); it != self->paks.end(); ++it) {
        if (*it != pak)
            continue;
        found = true;
        break;
    }
    if (found && --pak->users == 0) {
        for (unsigned int i = 0; i < self->entries.size(); ++i) {
            if (self->At(i).pak == pak)
                self->Release(i);
        }
        remove__Q25x_std58list_P12CPAKFileData_Q25x_std26allocator_P12CPAKFileData__FRCP12CPAKFileData(&self->paks, pak);
    }
}
}
