// Vexx (GJXP51) - separate copies of inline functions that were first used by the skeletons (skeleton.cpp)
// Range: 0x802455A8 - 0x80245A34 (7 functions)

#include "game/shared_inlines.hpp"

extern "C" {
// 0x802455A8 (624 bytes)
float x_sqrt__Ff(float);
void Normalize__10quaternionFv(quaternion* self);
// The rotation of a matrix. The largest of the four squares is the root that is divided by.
// Name INFERRED (not recovered): describes what the code does.
void SetMatrix__10quaternionFRC7matrix4(quaternion* self, const float (*m)[4]) {
    float w = (m[0][0] + m[1][1] + m[2][2] + lbl_8026A9C4) * lbl_8026A9C8;
    float x = w - (m[1][1] + m[2][2]) * lbl_8026A9CC;
    float y = w - (m[2][2] + m[0][0]) * lbl_8026A9CC;
    float z = w - (m[0][0] + m[1][1]) * lbl_8026A9CC;
    int largest;
    if (w > x)
        largest = w > y ? (w > z ? 0 : 3) : (y > z ? 2 : 3);
    else
        largest = x > y ? (x > z ? 1 : 3) : (y > z ? 2 : 3);
    float scale;
    switch (largest) {
    case 0:
        self->w = x_sqrt__Ff(w);
        scale = lbl_8026A9C8 / self->w;
        self->x = (m[1][2] - m[2][1]) * scale;
        self->y = (m[2][0] - m[0][2]) * scale;
        self->z = (m[0][1] - m[1][0]) * scale;
        break;
    case 1:
        self->x = x_sqrt__Ff(x);
        scale = lbl_8026A9C8 / self->x;
        self->w = (m[1][2] - m[2][1]) * scale;
        self->y = (m[1][0] + m[0][1]) * scale;
        self->z = (m[2][0] + m[0][2]) * scale;
        break;
    case 2:
        self->y = x_sqrt__Ff(y);
        scale = lbl_8026A9C8 / self->y;
        self->w = (m[2][0] - m[0][2]) * scale;
        self->z = (m[2][1] + m[1][2]) * scale;
        self->x = (m[0][1] + m[1][0]) * scale;
        break;
    case 3:
        self->z = x_sqrt__Ff(z);
        scale = lbl_8026A9C8 / self->z;
        self->w = (m[0][1] - m[1][0]) * scale;
        self->x = (m[0][2] + m[2][0]) * scale;
        self->y = (m[1][2] + m[2][1]) * scale;
        break;
    }
    if (self->w < lbl_8026A9D0)
        self->Negate();
    Normalize__10quaternionFv(self);
}
}

extern "C" {
// 0x80245818 (104 bytes)
float Length__10quaternionCFv(const quaternion* self);
// Name INFERRED (not recovered): describes what the code does.
void Normalize__10quaternionFv(quaternion* self) {
    float scale = lbl_8026A9E0 / Length__10quaternionCFv(self);
    self->x *= scale;
    self->y *= scale;
    self->z *= scale;
    self->w *= scale;
}
}

// 0x80245880 (52 bytes): quaternion::Negate
void quaternion::Negate() {
    x = -x;
    y = -y;
    z = -z;
    w = -w;
}

extern "C" {
// 0x802458B4 (20 bytes)
struct TwoInts { int b; int a; TwoInts* zero() { b = 0; a = 0; return this; } };
TwoInts* __ct__29AnimPtr_Q24Anim11CQuaternion_Fv(TwoInts* self) { return self->zero(); }
}

extern "C" {
// 0x802458C8 (172 bytes)
struct AnimPool {
    int words[5];
    virtual void Slot0();
    virtual void Slot1();
    virtual void Release(void* block);
    virtual void Slot3();
    virtual void Forget(void* block);
    void Free(void* block, int count) {
        if (block) {
            Forget(block);
            for (; count != 0; --count) {
            }
            Release(block);
        }
    }
};
struct AnimResourceManager {
    int words[10];
    AnimPool* pool;  // 40
};
struct AnimResource {
    void* block;
    int count;  // -1: not loaded. INFERRED
};
extern AnimResourceManager* _gAnimResourceManager;
void __dt__29AnimPtr_Q24Anim11CQuaternion_Fv(AnimResource* self, int flags) {
    if (self->count != -1)
        _gAnimResourceManager->pool->Free(self->block, self->count);
    if (flags & 1)
        __builtin_delete(self);
}
}

extern "C" {
// 0x80245974 (20 bytes)
TwoInts* __ct__11AnimPtr_Uc_Fv(TwoInts* self) { return self->zero(); }
}

extern "C" {
// 0x80245988 (172 bytes)
void __dt__11AnimPtr_Uc_Fv(AnimResource* self, int flags) {
    if (self->count != -1)
        _gAnimResourceManager->pool->Free(self->block, self->count);
    if (flags & 1)
        __builtin_delete(self);
}
}
