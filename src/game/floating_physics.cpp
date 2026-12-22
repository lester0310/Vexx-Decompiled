// Vexx (GJXP51) - floating_physics
// Address: 0x8012A600 - 0x8012A6E8, 3 functions.

extern "C" {
extern int GetProperty__15CTextFileParserFPvPC9CProperty(void*, void*, void*);
extern int fn_800B8098(void*, void*);
extern float lbl_8026F68C;

// 0x8012A600 (40 bytes): fn_8012A600 — CFloatingPhysics ctor: zero six floats
// at offsets 4..0x18 from lbl_8026F68C (0.0); field 0 untouched. Self-return
// keeps the base copy (mr r11,r3); retail store order 0x18,4,0xc,8,0x10,0x14.
void* fn_8012A600(void* self) {
    volatile float* p = (volatile float*)self;
    p[6] = lbl_8026F68C;
    p[1] = lbl_8026F68C;
    p[3] = lbl_8026F68C;
    p[2] = lbl_8026F68C;
    p[4] = lbl_8026F68C;
    p[5] = lbl_8026F68C;
    return self;
}
extern int lbl_8026F62C[];
extern float lbl_8026F690;
extern float lbl_8026F694;

// 0x8012A628 (136 bytes): fn_8012A628 — parse FloatingPhysics property; if
// matched, replace sentinel lbl_8026F690 at +8/+12 with lbl_8026F694.
int fn_8012A628(void* self, void* parser) {
    int result = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, lbl_8026F62C) != 0) {
        float sentinel = lbl_8026F690;
        result = 1;
        if (*(float*)((char*)self + 8) == sentinel) {
            *(float*)((char*)self + 8) = lbl_8026F694;
        }
        if (*(float*)((char*)self + 12) == sentinel) {
            *(float*)((char*)self + 12) = lbl_8026F694;
        }
    }
    return result;
}

// 0x8012A6B0 (56 bytes): fn_8012A6B0 — IsProperty: same shape as fn_8012A448
// with the FloatingPhysics property-table label.
int fn_8012A6B0(void* self, void* parser) {
    return fn_800B8098(self, lbl_8026F62C) != 0;
}
}
