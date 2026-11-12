// NONMATCHING: 128/132 instructions (+16 bytes)
// BLOCKER: codegen
// NOTES: - `src/game/fn_80198f18.cpp`

#include "game/view.hpp"

extern "C" {
extern const float lbl_8027CF88;

vector3 WorldDirection__6CActorCFRC7vector3(void*, const vector3&);

void fn_80198F18(char* self, const vector3* dir) {
    vector3 direction = WorldDirection__6CActorCFRC7vector3(self, *dir);
    *(float*)(self + 0x35A0) = direction.X;
    *(float*)(self + 0x35A4) = direction.Y;
    *(float*)(self + 0x35A8) = direction.Z;
    *(int*)(self + 0xA6C) = 4;
    *(float*)(self + 0x894) = lbl_8027CF88;

    typedef void (*VFn)(void*, int);
    struct Entry { short delta; short pad; VFn fn; };
    char* vtable = *(char**)(self + 0x260);
    Entry* entry = (Entry*)(vtable + 0x260);
    entry->fn(self + entry->delta, 47);
}
}
