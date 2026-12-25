#include "game/resource_pak.hpp"

extern "C" {
void insert__Q25x_std60vector_Q25x_std6string_Q25x_std26allocator_Q25x_std6string__FUiUiPCQ25x_std6string(x_std::vector<NameText>* self, unsigned int index, unsigned int count, const NameText* values) {
    self->insertRange(index, count, values);
}

void fn_80227E2C(x_std::vector<NamedLists>* self) { self->clear(); }

void remove__Q25x_std58list_P12CPAKFileData_Q25x_std26allocator_P12CPAKFileData__FRCP12CPAKFileData(x_std::list<ResourcePak*>* self, ResourcePak* const& value) { self->remove(value); }
}
