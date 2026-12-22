#include "game/resource_pak.hpp"

extern "C" {
void fn_0x80227F8C(ResourceTable* self, ResourcePak* pak) {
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
        fn_80227ECC(&self->paks, pak);
    }
}

void fn_0x802280EC(ResourceTable* self, ResourcePak* pak) {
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
        fn_80227ECC(&self->paks, pak);
    }
}
}
