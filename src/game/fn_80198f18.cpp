#include "game/view.hpp"

extern "C" {
extern const float lbl_8027CF88;

vector3 WorldDirection__6CActorCFRC7vector3(void*, const vector3&);

void ClimbLeap__13CPlayerObjectF7vector3(char* self, const vector3* dir) {
    vector3 direction = WorldDirection__6CActorCFRC7vector3(self, *dir);
    int* dst = reinterpret_cast<int*>(self + 0x35A0);
    dst[0] = reinterpret_cast<int*>(&direction)[0];
    dst[1] = reinterpret_cast<int*>(&direction)[1];
    dst[2] = reinterpret_cast<int*>(&direction)[2];
    *reinterpret_cast<int*>(self + 0xA6C) = 4;
    *reinterpret_cast<float*>(self + 0x894) = lbl_8027CF88;

    typedef void (*VFn)(void*, int);
    struct Entry { short delta; short pad; VFn fn; };
    char* vtable = *reinterpret_cast<char**>(self + 0x260);
    Entry* entry = reinterpret_cast<Entry*>(vtable + 0x260);
    entry->fn(self + entry->delta, 47);
}
}
