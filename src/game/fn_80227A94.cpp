#include "game/resource_pak.hpp"

extern "C" {
void fn_80227A94(x_std::vector<NameText>* self, unsigned int index, unsigned int count, const NameText* values) {
    self->insertRange(index, count, values);
}

void fn_80227E2C(x_std::vector<NamedLists>* self) { self->clear(); }

void fn_80227ECC(x_std::list<ResourcePak*>* self, ResourcePak* const& value) { self->remove(value); }
}
