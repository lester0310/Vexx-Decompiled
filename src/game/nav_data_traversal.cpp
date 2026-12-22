// Vexx (GJXP51) - container members and one named-object destructor
// Range: 0x8022AF04 - 0x8022B8E0
#include "game/x_vector.hpp"
#include "game/x_text.hpp"

struct Pair { int first, second; };

struct NamedObject {
    int word0;
    Text name;                      // 4
    int word8, word12;
    const void* table;              // 16
};

struct ObjectCount {
    int count;
    void Release() { --count; }
};

extern "C" {
extern const void* const lbl_802A8470[];
extern ObjectCount lbl_803078DC;
void fn_0x8022AA88(x_std::vector<int>*, unsigned int, unsigned int, const int&);
void fn_8022A95C(x_std::vector<Pair>*, unsigned int);
void fn_0x8022ADD0(x_std::vector<int>*, unsigned int);
void __dl__19CGameClassAllocatorPv(void*);
void __builtin_delete(void*);
void fn_8022B240(x_std::vector<int>*, unsigned int);
void fn_8022B544(x_std::vector<int>*, unsigned int);
void fn_80221D78(x_std::vector<int>*, unsigned int);

x_std::vector<int>* fn_8022AF04(x_std::vector<int>* self) { return self->init(); }

void fn_8022AF2C(x_std::vector<Pair>* self, const Pair& value) {
    if (self->capacity <= self->last)
        fn_8022A95C(self, self->size() + 1);
    self->append(value);
}

x_std::vector<int>* fn_0x8022AFA4(x_std::vector<int>* self) { return self->init(); }

// 0x8022AFCC: insert one value before a position
int* fn_0x8022AFCC(x_std::vector<int>* self, int* position, const int& value) {
    unsigned int index = position - self->first;
    fn_0x8022AA88(self, index, 1, value);
    return self->first + index;
}

void fn_0x8022B01C(x_std::vector<int>* self, const int& value) {
    if (self->capacity <= self->last)
        fn_0x8022ADD0(self, self->size() + 1);
    self->append(value);
}

// 0x8022B08C: destructor of a counted, named object
void fn_8022B08C(NamedObject* self, int flags) {
    self->table = lbl_802A8470;
    lbl_803078DC.Release();
    self->name.Free();
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

int fn_8022B100() { return 1; }

Pair* fn_8022B108(x_std::vector<Pair>* self, Pair* position) { return self->erase(position); }

void fn_0x8022B1A4(x_std::vector<int>* self, int flags) {
    self->destroy();
    if (flags & 1)
        __builtin_delete(self);
}

void fn_8022B240(x_std::vector<int>* self, unsigned int count) { self->reserve(count); }

x_std::vector<int>* fn_8022B364(x_std::vector<int>* self) { return self->init(); }

void fn_0x8022B38C(x_std::vector<int>* self) { self->pop_back(); }

void fn_8022B39C(x_std::vector<int>* self, const int& value) {
    if (self->capacity <= self->last)
        fn_8022B240(self, self->size() + 1);
    self->append(value);
}

void fn_0x8022B40C(x_std::vector<int>* self, int flags) {
    self->destroy();
    if (flags & 1)
        __builtin_delete(self);
}

void fn_0x8022B4A8(x_std::vector<int>* self, int flags) {
    self->destroy();
    if (flags & 1)
        __builtin_delete(self);
}

void fn_8022B544(x_std::vector<int>* self, unsigned int count) { self->reserve(count); }

x_std::vector<int>* fn_8022B668(x_std::vector<int>* self) { return self->init(); }

void fn_8022B690(x_std::vector<int>* self, const int& value) {
    if (self->capacity <= self->last)
        fn_8022B544(self, self->size() + 1);
    self->append(value);
}

int* fn_8022B700(x_std::vector<int>* self, int* position) { return self->erase(position); }

x_std::vector<int>* fn_8022B794(x_std::vector<int>* self) { return self->init(); }

void fn_0x8022B7BC(x_std::vector<int>* self) { self->pop_back(); }

int* fn_8022B7CC(x_std::vector<int>* self, int* position) { return self->erase(position); }

void fn_0x8022B860(x_std::vector<int>* self) { self->pop_back(); }

void fn_8022B870(x_std::vector<int>* self, const int& value) {
    if (self->capacity <= self->last)
        fn_80221D78(self, self->size() + 1);
    self->append(value);
}
}
