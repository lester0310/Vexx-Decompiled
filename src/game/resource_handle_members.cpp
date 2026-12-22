#include "game/resource_pak.hpp"

extern "C" {
ResourcePak* fn_8022824C(ResourceTable* self, const char* name, int argument) {
    char path[1024];
    fn_800ACD74(name, path);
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

ResourcePak* fn_802283B8(ResourceTable* self, const char* name, int argument) {
    char path[1024];
    fn_800ACD74(name, path);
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

void fn_0x80228524(x_std::vector<int>* self, unsigned int count) { self->reserve(count); }

void fn_80228648(x_std::vector<ResourceEntry>* self, unsigned int count) { self->reserve(count); }

DEFINE_RESOURCE_TYPE(HandleA, fn_80228798, fn_8022897C, fn_80228A98)

void fn_80228B6C(x_std::vector<HandleA>* self, unsigned int count) { self->reserve(count); }

void fn_80228CAC(x_std::vector<HandleB>* self, unsigned int count) { self->reserve(count); }

DEFINE_RESOURCE_TYPE(HandleC, fn_80228DEC, fn_80228FD0, fn_802290EC)

void fn_802291C0(x_std::vector<HandleC>* self, unsigned int count) { self->reserve(count); }
}
