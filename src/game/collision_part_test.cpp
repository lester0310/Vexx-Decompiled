#include "game/Q_Collision.hpp"

class CCollisionPart;

extern "C" {
extern const float lbl_8026E21C;
extern const float lbl_8026E220;

void Initialize__14CCollisionPartFv(char* self) {
    self[0x30] = 1;
    *(float*)(self + 0x2C) = lbl_8026E21C;
    self[0x31] = 1;
}

bool ContainsPoint__14CCollisionPartCFRC7vector3(const CCollisionPart* self, const vector3* pt) {
    typedef float (*VFn)(const CCollisionPart*, const vector3*);
    struct VTableEntry { short delta; short pad; VFn fn; };
    char* vtbl = *(char**)((char*)self + 0x34);
    VTableEntry* entry = (VTableEntry*)(vtbl + 0x28);
    float dist = entry->fn((const CCollisionPart*)((char*)self + entry->delta), pt);
    return dist <= lbl_8026E220;
}

bool TestIntersectionWithSphere__14CCollisionPartCFRC7vector3f(const CCollisionPart* self, const void* arg, float radius) {
    typedef bool (*VFn)(const CCollisionPart*, void*, const void*);
    struct VTableEntry { short delta; short pad; VFn fn; };
    char stack_buf[12];
    char* vtbl = *(char**)((char*)self + 0x34);
    VTableEntry* entry = (VTableEntry*)(vtbl + 0x40);
    return entry->fn((const CCollisionPart*)((char*)self + entry->delta), stack_buf, arg);
}
}
