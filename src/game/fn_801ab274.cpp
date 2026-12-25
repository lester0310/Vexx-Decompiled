// Vexx (GJXP51) - Span Area 1: fn_801ab274
// Address: 0x801AB274 - 0x801AB2E4 (size 0x70)
// Symbol: Initialize__4CSunFv (Initialize__4CSunFv)

extern "C" {
void fn_800D6450(void*, int);
extern const float lbl_80280D78;

struct vector3 {
    float x, y, z;
};

struct Obj {
    char pad[0x268];
    float f268;
    float f26c;
    float f270;
    float f274;
    vector3 v278;
    vector3 v284;
};

void Initialize__4CSunFv(Obj* self) {
    *(signed char*)((char*)self + 0x29) = -0x5F;
    fn_800D6450(self, 3);
    vector3* v1 = &self->v278;
    float zero = lbl_80280D78;
    vector3* v2 = &self->v284;
    self->f268 = zero;
    self->f26c = zero;
    self->f270 = zero;
    self->f274 = zero;
    v1->x = zero;
    v1->y = zero;
    v1->z = zero;
    v2->z = zero;
    v2->y = zero;
    v2->x = zero;
}
}
