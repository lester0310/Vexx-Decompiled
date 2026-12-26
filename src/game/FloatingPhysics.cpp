// Vexx (GJXP51) - floating_physics
// INFERRED: the file name, from the class.
// Address: 0x8012A600 - 0x8012A6E8, 3 functions.

extern "C" {
extern int GetProperty__15CTextFileParserFPvPC9CProperty(void*, void*, void*);
extern int FindProperty__15CTextFileParserFPC9CProperty(void*, void*);
extern float lbl_8026F68C;

struct FloatingPhysics {
    void* owner;
    float field4;
    float field8;
    float fieldC;
    float field10;
    float field14;
    float field18;
};

// 0x8012A600 (40 bytes): __ct__16CFloatingPhysicsFv — CFloatingPhysics ctor: zero six floats
// at offsets 4..0x18 from lbl_8026F68C (0.0); field 0 untouched.
void* __ct__16CFloatingPhysicsFv(FloatingPhysics* self) {
    self->field4 = lbl_8026F68C;
    self->fieldC = lbl_8026F68C;
    self->field8 = lbl_8026F68C;
    self->field10 = lbl_8026F68C;
    self->field14 = lbl_8026F68C;
    self->field18 = lbl_8026F68C;
    return self;
}
extern int m_MemberProperties__16CFloatingPhysics[];
extern float lbl_8026F690;
extern float lbl_8026F694;

// 0x8012A628 (136 bytes): ParseProperty__16CFloatingPhysicsFR15CTextFileParser — parse FloatingPhysics property; if
// matched, replace sentinel lbl_8026F690 at +8/+12 with lbl_8026F694.
int ParseProperty__16CFloatingPhysicsFR15CTextFileParser(void* self, void* parser) {
    int result = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, m_MemberProperties__16CFloatingPhysics) != 0) {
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

// 0x8012A6B0 (56 bytes): IsProperty__16CFloatingPhysicsFRC15CTextFileParser — IsProperty: same shape as IsProperty__15CAngularPhysicsFRC15CTextFileParser
// with the FloatingPhysics property-table label.
int IsProperty__16CFloatingPhysicsFRC15CTextFileParser(void* self, void* parser) {
    return FindProperty__15CTextFileParserFPC9CProperty(self, m_MemberProperties__16CFloatingPhysics) != 0;
}
}
