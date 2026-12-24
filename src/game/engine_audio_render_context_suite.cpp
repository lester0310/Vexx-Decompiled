// Vexx (GJXP51) - Span Area 3: engine_audio_render_context_suite
// Range: 0x80246370 - 0x8024F6EC (37756 bytes, 294 functions)

#include "game/x_vector.hpp"

typedef x_std::vector<int> IntVector;  // elements of 4 bytes
struct Item16 { int a, b, c, d; };
struct Vector3 {
    float x, y, z;
    Vector3() { x = y = z = 0.0f; }
};
struct VectorPair { Vector3 first, second; };
class InPlace;
inline void* operator new(unsigned int, InPlace* place) { return place; }
struct ListLink { ListLink* next; ListLink* previous; };
struct ItemList {
    int words[2];
    ListLink root;       // 8
    unsigned int count;  // 16
};
struct ListPosition {
    ListLink* position;
    ListPosition(ListLink* link) : position(link) {}
};

// Objects that the accessors below read and write. Only the offsets, sizes and kinds of the fields are known.
struct Object1 {
    char unknown0[52];
    int field52;
    char unknown56[8];
    int field64;
    int field68;
    float field72;
    float field76;
    float field80;
    unsigned int field84;
    int field88;
    unsigned short field92;
};
struct Object2 {
    char unknown0[64];
    float field64;
    float field68;
    int field72;
    unsigned short field76;
};
struct Object3 {
    int field0;
    unsigned short field4;
    char unknown6[58];
    int field64;
    int field68;
    float field72;
    float field76;
    unsigned int field80;
};

class CPlayerObject {
public:
    void SpeedUsedToDetermineWalkingMode();
};

class SL_3DParms {
public:
    void Load3DParmsFromBuffer();
};

extern "C" {
// 0x80246370 (156 bytes): fn_80246370
void fn_80246370() {
}
}

extern "C" {
// 0x8024640C (40 bytes): fn_8024640C
IntVector* fn_8024640C(IntVector* self) { return self->init(); }
}

extern "C" {
// 0x80246434 (156 bytes): fn_80246434
void fn_80246434() {
}
}

extern "C" {
// 0x802464D0 (120 bytes): fn_802464D0
void fn_802464D0() {
}
}

extern "C" {
// 0x80246548 (40 bytes): fn_80246548
IntVector* fn_80246548(IntVector* self) { return self->init(); }
}

extern "C" {
// 0x80246570 (156 bytes): fn_80246570
void fn_80246570() {
}
}

extern "C" {
// 0x8024660C (292 bytes): fn_8024660C
void fn_8024660C() {
}
}

extern "C" {
// 0x80246730 (40 bytes): fn_80246730
IntVector* fn_80246730(IntVector* self) { return self->init(); }
}

extern "C" {
// 0x80246758 (112 bytes): fn_80246758
void fn_80246758() {
}
}

extern "C" {
// 0x802467C8 (148 bytes): fn_802467C8
void fn_802467C8() {
}
}

extern "C" {
// 0x8024685C (16 bytes): fn_8024685C
void fn_8024685C(IntVector* self) { self->pop_back(); }
}

extern "C" {
// 0x8024686C (912 bytes): fn_8024686C
void fn_8024686C() {
}
}

extern "C" {
// 0x80246BFC (176 bytes): fn_80246BFC
void fn_80246BFC() {
}
}

extern "C" {
// 0x80246CAC (40 bytes): fn_80246CAC
IntVector* fn_80246CAC(IntVector* self) { return self->init(); }
}

extern "C" {
// 0x80246CD4 (156 bytes): fn_80246CD4
void fn_80246CD4() {
}
}

extern "C" {
// 0x80246D70 (912 bytes): fn_80246D70
void fn_80246D70() {
}
}

extern "C" {
// 0x80247100 (176 bytes): fn_80247100
void fn_80247100() {
}
}

extern "C" {
// 0x802471B0 (40 bytes): fn_802471B0
IntVector* fn_802471B0(IntVector* self) { return self->init(); }
}

extern "C" {
// 0x802471D8 (8 bytes): __ml__17safe_ptrCFv
void __ml__17safe_ptrCFv() {
}
}

extern "C" {
// 0x802471E0 (52 bytes): fn_802471E0
void fn_802471E0() {
}
}

extern "C" {
// 0x80247214 (68 bytes): fn_80247214
void fn_80247214() {
}
}

extern "C" {
// 0x80247258 (400 bytes): fn_80247258
void fn_80247258() {
}
}

extern "C" {
// 0x802473E8 (40 bytes): fn_802473E8
IntVector* fn_802473E8(IntVector* self) { return self->init(); }
}

extern "C" {
// 0x80247410 (108 bytes): fn_80247410
void fn_80247410() {
}
}

extern "C" {
// 0x8024747C (212 bytes): fn_8024747C
void fn_8024747C() {
}
}

extern "C" {
// 0x80247550 (156 bytes): fn_80247550
void fn_80247550() {
}
}

extern "C" {
// 0x802475EC (112 bytes): fn_802475EC
void fn_802475EC() {
}
}

extern "C" {
// 0x8024765C (40 bytes): fn_8024765C
IntVector* fn_8024765C(IntVector* self) { return self->init(); }
}

extern "C" {
// 0x80247684 (16 bytes): fn_80247684
void fn_80247684(IntVector* self) { self->pop_back(); }
}

extern "C" {
// 0x80247694 (148 bytes): fn_80247694
void fn_80247694() {
}
}

extern "C" {
// 0x80247728 (4 bytes): fn_80247728
void fn_80247728() {
}
}

extern "C" {
// 0x8024772C (40 bytes): fn_8024772C
struct LocalRecord { int words[8]; };
void fn_80247754(LocalRecord* record);
int fn_8024772C() {
    LocalRecord record;
    fn_80247754(&record);
    return 4;
}
}

extern "C" {
// 0x80247754 (4 bytes): fn_80247754
void fn_80247754() {
}
}

extern "C" {
// 0x80247758 (112 bytes): fn_80247758
void fn_80247758() {
}
}

extern "C" {
// 0x802477C8 (32 bytes): fn_802477C8
void fn_802477C8(int* first, int* last, const int& value) {
    for (; first != last; ++first)
        *first = value;
}
}

extern "C" {
// 0x802477E8 (84 bytes): fn_802477E8
void fn_802477E8() {
}
}

extern "C" {
// 0x8024783C (124 bytes): fn_8024783C
void fn_8024783C() {
}
}

extern "C" {
// 0x802478B8 (112 bytes): fn_802478B8
void fn_802478B8() {
}
}

extern "C" {
// 0x80247928 (112 bytes): fn_80247928
void fn_80247928() {
}
}

extern "C" {
// 0x80247998 (44 bytes): fn_80247998
VectorPair* fn_80247998(VectorPair* self) { return new (reinterpret_cast<InPlace*>(self)) VectorPair; }
}

extern "C" {
// 0x802479C4 (68 bytes): fn_802479C4
void fn_802479C4() {
}
}

extern "C" {
// 0x80247A08 (68 bytes): fn_80247A08
void fn_80247A08() {
}
}

extern "C" {
// 0x80247A4C (52 bytes): fn_80247A4C
void fn_80247A4C() {
}
}

extern "C" {
// 0x80247A80 (156 bytes): fn_80247A80
void fn_80247A80() {
}
}

extern "C" {
// 0x80247B1C (292 bytes): fn_80247B1C
void fn_80247B1C() {
}
}

extern "C" {
// 0x80247C40 (112 bytes): fn_80247C40
void fn_80247C40() {
}
}

extern "C" {
// 0x80247CB0 (40 bytes): fn_80247CB0
IntVector* fn_80247CB0(IntVector* self) { return self->init(); }
}

extern "C" {
// 0x80247CD8 (16 bytes): fn_80247CD8
void fn_80247CD8(IntVector* self) { self->pop_back(); }
}

extern "C" {
// 0x80247CE8 (68 bytes): fn_80247CE8
void fn_80247CE8() {
}
}

extern "C" {
// 0x80247D2C (148 bytes): fn_80247D2C
void fn_80247D2C() {
}
}

extern "C" {
// 0x80247DC0 (320 bytes): fn_80247DC0
void fn_80247DC0() {
}
}

extern "C" {
// 0x80247F00 (288 bytes): fn_80247F00
void fn_80247F00() {
}
}

extern "C" {
// 0x80248020 (772 bytes): fn_80248020
void fn_80248020() {
}
}

extern "C" {
// 0x80248324 (152 bytes): fn_80248324
void fn_80248324() {
}
}

extern "C" {
// 0x802483BC (140 bytes): fn_802483BC
void fn_802483BC() {
}
}

extern "C" {
// 0x80248448 (40 bytes): fn_80248448
IntVector* fn_80248448(IntVector* self) { return self->init(); }
}

extern "C" {
// 0x80248470 (108 bytes): fn_80248470
void fn_80248470() {
}
}

extern "C" {
// 0x802484DC (40 bytes): fn_802484DC
IntVector* fn_802484DC(IntVector* self) { return self->init(); }
}

extern "C" {
// 0x80248504 (48 bytes): fn_80248504
void fn_80248504() {
}
}

extern "C" {
// 0x80248534 (52 bytes): fn_80248534
void fn_80248534() {
}
}

extern "C" {
// 0x80248568 (52 bytes): fn_80248568
void fn_80248568() {
}
}

extern "C" {
// 0x8024859C (1056 bytes): fn_8024859C
void fn_8024859C() {
}
}

extern "C" {
// 0x802489BC (124 bytes): fn_802489BC
void fn_802489BC() {
}
}

extern "C" {
// 0x80248A38 (40 bytes): fn_80248A38
IntVector* fn_80248A38(IntVector* self) { return self->init(); }
}

extern "C" {
// 0x80248A60 (72 bytes): fn_80248A60
void fn_80248A60() {
}
}

extern "C" {
// 0x80248AA8 (32 bytes): fn_80248AA8
void* Find__20CNamedItemSearchTreeFPCc(void* self, const char* name);
void* fn_80248AA8(void* self, const char* name) { return Find__20CNamedItemSearchTreeFPCc(self, name); }
}

extern "C" {
// 0x80248AC8 (32 bytes): fn_80248AC8
void* fn_80248AC8(void* self, const char* name) { return Find__20CNamedItemSearchTreeFPCc(self, name); }
}

extern "C" {
// 0x80248AE8 (172 bytes): fn_80248AE8
void fn_80248AE8() {
}
}

extern "C" {
// 0x80248B94 (68 bytes): fn_80248B94
void fn_80248B94() {
}
}

extern "C" {
// 0x80248BD8 (32 bytes): fn_80248BD8
void* fn_80248BD8(void* self, const char* name) { return Find__20CNamedItemSearchTreeFPCc(self, name); }
}

extern "C" {
// 0x80248BF8 (32 bytes): Add_pointer__20CNamedItemSearchTreeFPCcRb
void Add_pointer__20CNamedItemSearchTreeFPCcRb() {
}
}

extern "C" {
// 0x80248C18 (76 bytes): fn_80248C18
void fn_80248C18() {
}
}

extern "C" {
// 0x80248C64 (40 bytes): fn_80248C64
void fn_80248C64(void* argument, void (*const* function)(void*)) { (*function)(argument); }
}

extern "C" {
// 0x80248C8C (156 bytes): fn_80248C8C
void fn_80248C8C() {
}
}

extern "C" {
// 0x80248D28 (292 bytes): fn_80248D28
void fn_80248D28() {
}
}

extern "C" {
// 0x80248E4C (40 bytes): fn_80248E4C
IntVector* fn_80248E4C(IntVector* self) { return self->init(); }
}

extern "C" {
// 0x80248E74 (16 bytes): fn_80248E74
void fn_80248E74(IntVector* self) { self->pop_back(); }
}

extern "C" {
// 0x80248E84 (112 bytes): fn_80248E84
void fn_80248E84() {
}
}

extern "C" {
// 0x80248EF4 (56 bytes): fn_80248EF4
void fn_80248EF4() {
}
}

extern "C" {
// 0x80248F2C (316 bytes): fn_80248F2C
void fn_80248F2C() {
}
}

extern "C" {
// 0x80249068 (136 bytes): fn_80249068
void fn_80249068() {
}
}

extern "C" {
// 0x802490F0 (40 bytes): fn_802490F0
IntVector* fn_802490F0(IntVector* self) { return self->init(); }
}

extern "C" {
// 0x80249118 (108 bytes): fn_80249118
void fn_80249118() {
}
}

// 0x80249184 (8 bytes): CPlayerObject::SpeedUsedToDetermineWalkingMode
void CPlayerObject::SpeedUsedToDetermineWalkingMode() {
}

extern "C" {
// 0x8024918C (12 bytes): fn_8024918C
ListPosition fn_8024918C(ItemList* self) { return ListPosition(&self->root); }
}

extern "C" {
// 0x80249198 (56 bytes): fn_80249198
void fn_80249198() {
}
}

extern "C" {
// 0x802491D0 (148 bytes): fn_802491D0
void fn_802491D0() {
}
}

extern "C" {
// 0x80249264 (208 bytes): fn_80249264
void fn_80249264() {
}
}

extern "C" {
// 0x80249334 (2976 bytes): fn_80249334
void fn_80249334() {
}
}

extern "C" {
// 0x80249ED4 (68 bytes): KillSimpleParticle
void KillSimpleParticle() {
}
}

extern "C" {
// 0x80249F18 (1452 bytes): fn_80249F18
void fn_80249F18() {
}
}

extern "C" {
// 0x8024A4C4 (2104 bytes): fn_8024A4C4
void fn_8024A4C4() {
}
}

extern "C" {
// 0x8024ACFC (4 bytes): fn_8024ACFC
void fn_8024ACFC() {
}
}

extern "C" {
// 0x8024AD00 (168 bytes): fn_8024AD00
void fn_8024AD00() {
}
}

extern "C" {
// 0x8024ADA8 (16 bytes): fn_8024ADA8
ListPosition fn_8024ADA8(ItemList* self) { return ListPosition(self->root.next); }
}

extern "C" {
// 0x8024ADB8 (12 bytes): fn_8024ADB8
ListPosition fn_8024ADB8(ItemList* self) { return ListPosition(&self->root); }
}

extern "C" {
// 0x8024ADC4 (156 bytes): fn_8024ADC4
void fn_8024ADC4() {
}
}

extern "C" {
// 0x8024AE60 (140 bytes): fn_8024AE60
void fn_8024AE60() {
}
}

extern "C" {
// 0x8024AEEC (16 bytes): fn_8024AEEC
ListPosition fn_8024AEEC(ItemList* self) { return ListPosition(self->root.next); }
}

extern "C" {
// 0x8024AEFC (12 bytes): fn_8024AEFC
ListPosition fn_8024AEFC(ItemList* self) { return ListPosition(&self->root); }
}

extern "C" {
// 0x8024AF08 (56 bytes): fn_8024AF08
void fn_8024AF08() {
}
}

extern "C" {
// 0x8024AF40 (144 bytes): fn_8024AF40
void fn_8024AF40() {
}
}

extern "C" {
// 0x8024AFD0 (100 bytes): __dt__Q220CNamedItemSearchTree5CNodeFv
void __dt__Q220CNamedItemSearchTree5CNodeFv() {
}
}

extern "C" {
// 0x8024B034 (68 bytes): fn_8024B034
void fn_8024B034() {
}
}

extern "C" {
// 0x8024B078 (984 bytes): fn_8024B078
void fn_8024B078() {
}
}

extern "C" {
// 0x8024B450 (136 bytes): fn_8024B450
void fn_8024B450() {
}
}

extern "C" {
// 0x8024B4D8 (40 bytes): fn_8024B4D8
IntVector* fn_8024B4D8(IntVector* self) { return self->init(); }
}

extern "C" {
// 0x8024B500 (108 bytes): fn_8024B500
void fn_8024B500() {
}
}

extern "C" {
// 0x8024B56C (156 bytes): fn_8024B56C
void fn_8024B56C() {
}
}

extern "C" {
// 0x8024B608 (292 bytes): fn_8024B608
void fn_8024B608() {
}
}

extern "C" {
// 0x8024B72C (40 bytes): fn_8024B72C
IntVector* fn_8024B72C(IntVector* self) { return self->init(); }
}

extern "C" {
// 0x8024B754 (16 bytes): fn_8024B754
void fn_8024B754(IntVector* self) { self->pop_back(); }
}

extern "C" {
// 0x8024B764 (112 bytes): fn_8024B764
void fn_8024B764() {
}
}

extern "C" {
// 0x8024B7D4 (68 bytes): fn_8024B7D4
void fn_8024B7D4() {
}
}

extern "C" {
// 0x8024B818 (160 bytes): fn_8024B818
void fn_8024B818() {
}
}

extern "C" {
// 0x8024B8B8 (316 bytes): fn_8024B8B8
void fn_8024B8B8() {
}
}

extern "C" {
// 0x8024B9F4 (56 bytes): fn_8024B9F4
void fn_8024B9F4() {
}
}

extern "C" {
// 0x8024BA2C (136 bytes): fn_8024BA2C
void fn_8024BA2C() {
}
}

extern "C" {
// 0x8024BAB4 (108 bytes): fn_8024BAB4
void fn_8024BAB4() {
}
}

extern "C" {
// 0x8024BB20 (40 bytes): fn_8024BB20
IntVector* fn_8024BB20(IntVector* self) { return self->init(); }
}

extern "C" {
// 0x8024BB48 (16 bytes): fn_8024BB48
void fn_8024BB48(x_std::vector<Item16>* self) { self->pop_back(); }
}

extern "C" {
// 0x8024BB58 (4 bytes): fn_8024BB58
void fn_8024BB58() {
}
}

extern "C" {
// 0x8024BB5C (840 bytes): fn_8024BB5C
void fn_8024BB5C() {
}
}

extern "C" {
// 0x8024BEA4 (16 bytes): fn_8024BEA4
void fn_8024BEA4(IntVector* self) { self->pop_back(); }
}

extern "C" {
// 0x8024BEB4 (80 bytes): fn_8024BEB4
void fn_8024BEB4() {
}
}

extern "C" {
// 0x8024BF04 (148 bytes): fn_8024BF04
void fn_8024BF04() {
}
}

extern "C" {
// 0x8024BF98 (112 bytes): fn_8024BF98
void fn_8024BF98() {
}
}

extern "C" {
// 0x8024C008 (68 bytes): fn_8024C008
void fn_8024C008() {
}
}

extern "C" {
// 0x8024C04C (320 bytes): fn_8024C04C
void fn_8024C04C() {
}
}

extern "C" {
// 0x8024C18C (68 bytes): fn_8024C18C
void fn_8024C18C() {
}
}

extern "C" {
// 0x8024C1D0 (320 bytes): fn_8024C1D0
void fn_8024C1D0() {
}
}

extern "C" {
// 0x8024C310 (300 bytes): fn_8024C310
void fn_8024C310() {
}
}

extern "C" {
// 0x8024C43C (120 bytes): fn_8024C43C
void fn_8024C43C() {
}
}

extern "C" {
// 0x8024C4B4 (16 bytes): fn_8024C4B4
int fn_8024C4B4(const ItemList* self) { return self->count == 0; }
}

extern "C" {
// 0x8024C4C4 (148 bytes): fn_8024C4C4
void fn_8024C4C4() {
}
}

extern "C" {
// 0x8024C558 (168 bytes): fn_8024C558
void fn_8024C558() {
}
}

extern "C" {
// 0x8024C600 (16 bytes): fn_8024C600
ListPosition fn_8024C600(ItemList* self) { return ListPosition(self->root.next); }
}

extern "C" {
// 0x8024C610 (12 bytes): fn_8024C610
ListPosition fn_8024C610(ItemList* self) { return ListPosition(&self->root); }
}

extern "C" {
// 0x8024C61C (56 bytes): fn_8024C61C
void fn_8024C61C() {
}
}

extern "C" {
// 0x8024C654 (144 bytes): fn_8024C654
void fn_8024C654() {
}
}

extern "C" {
// 0x8024C6E4 (140 bytes): fn_8024C6E4
void fn_8024C6E4() {
}
}

extern "C" {
// 0x8024C770 (8 bytes): fn_8024C770
unsigned int fn_8024C770(const ItemList* self) { return self->count; }
}

extern "C" {
// 0x8024C778 (984 bytes): fn_8024C778
void fn_8024C778() {
}
}

extern "C" {
// 0x8024CB50 (180 bytes): fn_8024CB50
void fn_8024CB50() {
}
}

extern "C" {
// 0x8024CC04 (108 bytes): fn_8024CC04
void fn_8024CC04() {
}
}

extern "C" {
// 0x8024CC70 (140 bytes): fn_8024CC70
void fn_8024CC70() {
}
}

extern "C" {
// 0x8024CCFC (92 bytes): fn_8024CCFC
void fn_8024CCFC() {
}
}

// 0x8024CD58 (288 bytes): SL_3DParms::Load3DParmsFromBuffer
void SL_3DParms::Load3DParmsFromBuffer() {
}

extern "C" {
// 0x8024CE78 (52 bytes): fn_8024CE78
void fn_8024CE78() {
}
}

extern "C" {
// 0x8024CEAC (8 bytes): fn_8024CEAC
int fn_8024CEAC() { return 52; }
}

extern "C" {
// 0x8024CEB4 (120 bytes): fn_8024CEB4
void fn_8024CEB4() {
}
}

extern "C" {
// 0x8024CF2C (8 bytes): fn_8024CF2C
int fn_8024CF2C() { return 52; }
}

extern "C" {
// 0x8024CF34 (8 bytes): fn_8024CF34
int fn_8024CF34(const Object1* self) { return self->field52; }
}

extern "C" {
// 0x8024CF3C (8 bytes): fn_8024CF3C
void fn_8024CF3C(Object1* self, int value) { self->field52 = value; }
}

extern "C" {
// 0x8024CF44 (8 bytes): fn_8024CF44
int fn_8024CF44() { return 0; }
}

extern "C" {
// 0x8024CF4C (4 bytes): fn_8024CF4C
void fn_8024CF4C() {
}
}

extern "C" {
// 0x8024CF50 (8 bytes): fn_8024CF50
int fn_8024CF50() { return 0; }
}

extern "C" {
// 0x8024CF58 (4 bytes): fn_8024CF58
void fn_8024CF58() {
}
}

extern "C" {
// 0x8024CF5C (8 bytes): fn_8024CF5C
int fn_8024CF5C() { return 0; }
}

extern "C" {
// 0x8024CF64 (4 bytes): fn_8024CF64
void fn_8024CF64() {
}
}

extern "C" {
// 0x8024CF68 (12 bytes): fn_8024CF68
float fn_8024CF68() { return 0.0f; }
}

extern "C" {
// 0x8024CF74 (4 bytes): fn_8024CF74
void fn_8024CF74() {
}
}

extern "C" {
// 0x8024CF78 (12 bytes): fn_8024CF78
float fn_8024CF78() { return 0.0f; }
}

extern "C" {
// 0x8024CF84 (4 bytes): fn_8024CF84
void fn_8024CF84() {
}
}

extern "C" {
// 0x8024CF88 (12 bytes): fn_8024CF88
float fn_8024CF88() { return 0.0f; }
}

extern "C" {
// 0x8024CF94 (4 bytes): fn_8024CF94
void fn_8024CF94() {
}
}

extern "C" {
// 0x8024CF98 (12 bytes): fn_8024CF98
float fn_8024CF98() { return 0.0f; }
}

extern "C" {
// 0x8024CFA4 (4 bytes): fn_8024CFA4
void fn_8024CFA4() {
}
}

extern "C" {
// 0x8024CFA8 (8 bytes): fn_8024CFA8
int fn_8024CFA8() { return 1; }
}

extern "C" {
// 0x8024CFB0 (4 bytes): fn_8024CFB0
void fn_8024CFB0() {
}
}

extern "C" {
// 0x8024CFB4 (12 bytes): fn_8024CFB4
float fn_8024CFB4() { return 0.0f; }
}

extern "C" {
// 0x8024CFC0 (4 bytes): fn_8024CFC0
void fn_8024CFC0() {
}
}

extern "C" {
// 0x8024CFC4 (12 bytes): fn_8024CFC4
float fn_8024CFC4() { return 0.0f; }
}

extern "C" {
// 0x8024CFD0 (4 bytes): fn_8024CFD0
void fn_8024CFD0() {
}
}

extern "C" {
// 0x8024CFD4 (12 bytes): fn_8024CFD4
float fn_8024CFD4() { return 1.0f; }
}

extern "C" {
// 0x8024CFE0 (4 bytes): fn_8024CFE0
void fn_8024CFE0() {
}
}

extern "C" {
// 0x8024CFE4 (12 bytes): fn_8024CFE4
float fn_8024CFE4() { return 0.0f; }
}

extern "C" {
// 0x8024CFF0 (4 bytes): fn_8024CFF0
void fn_8024CFF0() {
}
}

extern "C" {
// 0x8024CFF4 (12 bytes): fn_8024CFF4
float fn_8024CFF4() { return 0.0f; }
}

extern "C" {
// 0x8024D000 (4 bytes): fn_8024D000
void fn_8024D000() {
}
}

extern "C" {
// 0x8024D004 (8 bytes): fn_8024D004
int fn_8024D004() { return 0; }
}

extern "C" {
// 0x8024D00C (4 bytes): fn_8024D00C
void fn_8024D00C() {
}
}

extern "C" {
// 0x8024D010 (8 bytes): fn_8024D010
int fn_8024D010() { return 0; }
}

extern "C" {
// 0x8024D018 (8 bytes): fn_8024D018
int fn_8024D018() { return 0; }
}

extern "C" {
// 0x8024D020 (4 bytes): fn_8024D020
void fn_8024D020() {
}
}

extern "C" {
// 0x8024D024 (8 bytes): fn_8024D024
int fn_8024D024() { return 0; }
}

extern "C" {
// 0x8024D02C (4 bytes): fn_8024D02C
void fn_8024D02C() {
}
}

extern "C" {
// 0x8024D030 (8 bytes): fn_8024D030
int fn_8024D030() { return 0; }
}

extern "C" {
// 0x8024D038 (4 bytes): fn_8024D038
void fn_8024D038() {
}
}

extern "C" {
// 0x8024D03C (8 bytes): fn_8024D03C
int fn_8024D03C() { return 0; }
}

extern "C" {
// 0x8024D044 (4 bytes): fn_8024D044
void fn_8024D044() {
}
}

extern "C" {
// 0x8024D048 (8 bytes): fn_8024D048
int fn_8024D048() { return 0; }
}

extern "C" {
// 0x8024D050 (120 bytes): fn_8024D050
void fn_8024D050() {
}
}

extern "C" {
// 0x8024D0C8 (76 bytes): fn_8024D0C8
void fn_8024D0C8() {
}
}

extern "C" {
// 0x8024D114 (8 bytes): fn_8024D114
int fn_8024D114(const Object1* self) { return self->field64; }
}

extern "C" {
// 0x8024D11C (8 bytes): fn_8024D11C
void fn_8024D11C(Object1* self, int value) { self->field64 = value; }
}

extern "C" {
// 0x8024D124 (8 bytes): fn_8024D124
int fn_8024D124(const Object1* self) { return self->field68; }
}

extern "C" {
// 0x8024D12C (8 bytes): fn_8024D12C
void fn_8024D12C(Object1* self, int value) { self->field68 = value; }
}

extern "C" {
// 0x8024D134 (8 bytes): fn_8024D134
float fn_8024D134(const Object1* self) { return self->field72; }
}

extern "C" {
// 0x8024D13C (8 bytes): fn_8024D13C
void fn_8024D13C(Object1* self, float value) { self->field72 = value; }
}

extern "C" {
// 0x8024D144 (8 bytes): fn_8024D144
float fn_8024D144(const Object1* self) { return self->field76; }
}

extern "C" {
// 0x8024D14C (8 bytes): fn_8024D14C
float fn_8024D14C(const Object1* self) { return self->field80; }
}

extern "C" {
// 0x8024D154 (8 bytes): fn_8024D154
unsigned int fn_8024D154(const Object1* self) { return self->field84 & 0xFF; }
}

extern "C" {
// 0x8024D15C (8 bytes): fn_8024D15C
unsigned int fn_8024D15C(const Object1* self) { return self->field84; }
}

extern "C" {
// 0x8024D164 (24 bytes): fn_8024D164
void fn_8024D164(Object1* self, unsigned int value) { self->field84 = (self->field84 & ~0xFF) | (value & 0xFF); }
}

extern "C" {
// 0x8024D17C (8 bytes): fn_8024D17C
unsigned int fn_8024D17C(const Object1* self) { return (self->field84 >> 8) & 0xFF; }
}

extern "C" {
// 0x8024D184 (24 bytes): fn_8024D184
void fn_8024D184(Object1* self, unsigned int value) { self->field84 = (self->field84 & ~0xFF00) | ((value & 0xFF) << 8); }
}

extern "C" {
// 0x8024D19C (8 bytes): fn_8024D19C
int fn_8024D19C(const Object1* self) { return self->field88; }
}

extern "C" {
// 0x8024D1A4 (8 bytes): fn_8024D1A4
void fn_8024D1A4(Object1* self, int value) { self->field88 = value; }
}

extern "C" {
// 0x8024D1AC (8 bytes): fn_8024D1AC
unsigned short fn_8024D1AC(const Object1* self) { return self->field92; }
}

extern "C" {
// 0x8024D1B4 (8 bytes): fn_8024D1B4
void fn_8024D1B4(Object1* self, unsigned short value) { self->field92 = value; }
}

extern "C" {
// 0x8024D1BC (120 bytes): fn_8024D1BC
void fn_8024D1BC() {
}
}

extern "C" {
// 0x8024D234 (76 bytes): fn_8024D234
void fn_8024D234() {
}
}

extern "C" {
// 0x8024D280 (8 bytes): fn_8024D280
float fn_8024D280(const Object2* self) { return self->field64; }
}

extern "C" {
// 0x8024D288 (8 bytes): fn_8024D288
float fn_8024D288(const Object2* self) { return self->field68; }
}

extern "C" {
// 0x8024D290 (8 bytes): fn_8024D290
int fn_8024D290(const Object2* self) { return self->field72; }
}

extern "C" {
// 0x8024D298 (8 bytes): fn_8024D298
void fn_8024D298(Object2* self, int value) { self->field72 = value; }
}

extern "C" {
// 0x8024D2A0 (8 bytes): fn_8024D2A0
unsigned short fn_8024D2A0(const Object2* self) { return self->field76; }
}

extern "C" {
// 0x8024D2A8 (8 bytes): fn_8024D2A8
void fn_8024D2A8(Object2* self, unsigned short value) { self->field76 = value; }
}

extern "C" {
// 0x8024D2B0 (120 bytes): fn_8024D2B0
void fn_8024D2B0() {
}
}

extern "C" {
// 0x8024D328 (8 bytes): fn_8024D328
int fn_8024D328() { return 64; }
}

extern "C" {
// 0x8024D330 (120 bytes): fn_8024D330
void fn_8024D330() {
}
}

extern "C" {
// 0x8024D3A8 (8 bytes): fn_8024D3A8
int fn_8024D3A8() { return 72; }
}

extern "C" {
// 0x8024D3B0 (8 bytes): fn_8024D3B0
int fn_8024D3B0(const Object3* self) { return self->field64; }
}

extern "C" {
// 0x8024D3B8 (8 bytes): fn_8024D3B8
int fn_8024D3B8(const Object3* self) { return self->field68; }
}

extern "C" {
// 0x8024D3C0 (8 bytes): fn_8024D3C0
float fn_8024D3C0(const Object3* self) { return self->field72; }
}

extern "C" {
// 0x8024D3C8 (8 bytes): fn_8024D3C8
float fn_8024D3C8(const Object3* self) { return self->field76; }
}

extern "C" {
// 0x8024D3D0 (8 bytes): fn_8024D3D0
void fn_8024D3D0(Object3* self, int value) { self->field64 = value; }
}

extern "C" {
// 0x8024D3D8 (8 bytes): fn_8024D3D8
void fn_8024D3D8(Object3* self, int value) { self->field68 = value; }
}

extern "C" {
// 0x8024D3E0 (8 bytes): fn_8024D3E0
void fn_8024D3E0(Object3* self, float value) { self->field72 = value; }
}

extern "C" {
// 0x8024D3E8 (8 bytes): fn_8024D3E8
void fn_8024D3E8(Object3* self, float value) { self->field76 = value; }
}

extern "C" {
// 0x8024D3F0 (8 bytes): fn_8024D3F0
unsigned int fn_8024D3F0(const Object3* self) { return self->field80 & 0xFF; }
}

extern "C" {
// 0x8024D3F8 (8 bytes): fn_8024D3F8
unsigned int fn_8024D3F8(const Object3* self) { return self->field80; }
}

extern "C" {
// 0x8024D400 (24 bytes): fn_8024D400
void fn_8024D400(Object3* self, unsigned int value) { self->field80 = (self->field80 & ~0xFF) | (value & 0xFF); }
}

extern "C" {
// 0x8024D418 (8 bytes): fn_8024D418
unsigned int fn_8024D418(const Object3* self) { return (self->field80 >> 8) & 0xFF; }
}

extern "C" {
// 0x8024D420 (24 bytes): fn_8024D420
void fn_8024D420(Object3* self, unsigned int value) { self->field80 = (self->field80 & ~0xFF00) | ((value & 0xFF) << 8); }
}

extern "C" {
// 0x8024D438 (52 bytes): fn_8024D438
void fn_8024D438() {
}
}

extern "C" {
// 0x8024D46C (8 bytes): fn_8024D46C
int fn_8024D46C() { return 60; }
}

extern "C" {
// 0x8024D474 (56 bytes): fn_8024D474
void fn_8024D474() {
}
}

extern "C" {
// 0x8024D4AC (68 bytes): fn_8024D4AC
void fn_8024D4AC() {
}
}

extern "C" {
// 0x8024D4F0 (156 bytes): fn_8024D4F0
void fn_8024D4F0() {
}
}

extern "C" {
// 0x8024D58C (1212 bytes): fn_8024D58C
void fn_8024D58C() {
}
}

extern "C" {
// 0x8024DA48 (136 bytes): fn_8024DA48
void fn_8024DA48() {
}
}

extern "C" {
// 0x8024DAD0 (840 bytes): fn_8024DAD0
void fn_8024DAD0() {
}
}

extern "C" {
// 0x8024DE18 (164 bytes): fn_8024DE18
void fn_8024DE18() {
}
}

extern "C" {
// 0x8024DEBC (912 bytes): fn_8024DEBC
void fn_8024DEBC() {
}
}

extern "C" {
// 0x8024E24C (40 bytes): fn_8024E24C
IntVector* fn_8024E24C(IntVector* self) { return self->init(); }
}

extern "C" {
// 0x8024E274 (108 bytes): fn_8024E274
void fn_8024E274() {
}
}

extern "C" {
// 0x8024E2E0 (40 bytes): fn_8024E2E0
IntVector* fn_8024E2E0(IntVector* self) { return self->init(); }
}

extern "C" {
// 0x8024E308 (40 bytes): fn_8024E308
IntVector* fn_8024E308(IntVector* self) { return self->init(); }
}

extern "C" {
// 0x8024E330 (108 bytes): fn_8024E330
void fn_8024E330() {
}
}

extern "C" {
// 0x8024E39C (40 bytes): fn_8024E39C
IntVector* fn_8024E39C(IntVector* self) { return self->init(); }
}

extern "C" {
// 0x8024E3C4 (108 bytes): fn_8024E3C4
void fn_8024E3C4() {
}
}

extern "C" {
// 0x8024E430 (40 bytes): fn_8024E430
IntVector* fn_8024E430(IntVector* self) { return self->init(); }
}

extern "C" {
// 0x8024E458 (156 bytes): fn_8024E458
void fn_8024E458() {
}
}

extern "C" {
// 0x8024E4F4 (80 bytes): fn_8024E4F4
void fn_8024E4F4() {
}
}

extern "C" {
// 0x8024E544 (8 bytes): fn_8024E544
void fn_8024E544(Object3* self, int value) { self->field0 = value; }
}

extern "C" {
// 0x8024E54C (8 bytes): fn_8024E54C
void fn_8024E54C(Object3* self, unsigned short value) { self->field4 = value; }
}

extern "C" {
// 0x8024E554 (984 bytes): fn_8024E554
void fn_8024E554() {
}
}

extern "C" {
// 0x8024E92C (180 bytes): fn_8024E92C
void fn_8024E92C() {
}
}

extern "C" {
// 0x8024E9E0 (140 bytes): fn_8024E9E0
void fn_8024E9E0() {
}
}

extern "C" {
// 0x8024EA6C (92 bytes): fn_8024EA6C
void fn_8024EA6C() {
}
}

extern "C" {
// 0x8024EAC8 (316 bytes): fn_8024EAC8
void fn_8024EAC8() {
}
}

extern "C" {
// 0x8024EC04 (56 bytes): fn_8024EC04
void fn_8024EC04() {
}
}

extern "C" {
// 0x8024EC3C (156 bytes): fn_8024EC3C
void fn_8024EC3C() {
}
}

extern "C" {
// 0x8024ECD8 (292 bytes): fn_8024ECD8
void fn_8024ECD8() {
}
}

extern "C" {
// 0x8024EDFC (32 bytes): fn_8024EDFC
void* fn_8024EDFC(void* self, const char* name) { return Find__20CNamedItemSearchTreeFPCc(self, name); }
}

extern "C" {
// 0x8024EE1C (184 bytes): fn_8024EE1C
void fn_8024EE1C() {
}
}

extern "C" {
// 0x8024EED4 (8 bytes): get__17safe_ptrCFv
void get__17safe_ptrCFv() {
}
}

extern "C" {
// 0x8024EEDC (40 bytes): fn_8024EEDC
IntVector* fn_8024EEDC(IntVector* self) { return self->init(); }
}

extern "C" {
// 0x8024EF04 (32 bytes): fn_8024EF04
void fn_8024EF04(int* first, int* last, const int& value) {
    for (; first != last; ++first)
        *first = value;
}
}

extern "C" {
// 0x8024EF24 (32 bytes): fn_8024EF24
void fn_8024EF24(int* first, int* last, const int& value) {
    for (; first != last; ++first)
        *first = value;
}
}

extern "C" {
// 0x8024EF44 (112 bytes): fn_8024EF44
void fn_8024EF44() {
}
}

extern "C" {
// 0x8024EFB4 (72 bytes): fn_8024EFB4
void fn_8024EFB4() {
}
}

extern "C" {
// 0x8024EFFC (72 bytes): fn_8024EFFC
void fn_8024EFFC() {
}
}

extern "C" {
// 0x8024F044 (72 bytes): fn_8024F044
void fn_8024F044() {
}
}

extern "C" {
// 0x8024F08C (72 bytes): fn_8024F08C
void fn_8024F08C() {
}
}

extern "C" {
// 0x8024F0D4 (72 bytes): fn_8024F0D4
void fn_8024F0D4() {
}
}

extern "C" {
// 0x8024F11C (72 bytes): fn_8024F11C
void fn_8024F11C() {
}
}

extern "C" {
// 0x8024F164 (68 bytes): fn_8024F164
void fn_8024F164() {
}
}

extern "C" {
// 0x8024F1A8 (68 bytes): fn_8024F1A8
void fn_8024F1A8() {
}
}

extern "C" {
// 0x8024F1EC (68 bytes): fn_8024F1EC
void fn_8024F1EC() {
}
}

extern "C" {
// 0x8024F230 (32 bytes): fn_8024F230
void* fn_8024F230(void* self, const char* name) { return Find__20CNamedItemSearchTreeFPCc(self, name); }
}

extern "C" {
// 0x8024F250 (52 bytes): fn_8024F250
void fn_8024F250() {
}
}

extern "C" {
// 0x8024F284 (68 bytes): fn_8024F284
void fn_8024F284() {
}
}

extern "C" {
// 0x8024F2C8 (40 bytes): fn_8024F2C8
IntVector* fn_8024F2C8(IntVector* self) { return self->init(); }
}

extern "C" {
// 0x8024F2F0 (108 bytes): fn_8024F2F0
void fn_8024F2F0() {
}
}

extern "C" {
// 0x8024F35C (156 bytes): fn_8024F35C
void fn_8024F35C() {
}
}

extern "C" {
// 0x8024F3F8 (292 bytes): fn_8024F3F8
void fn_8024F3F8() {
}
}

extern "C" {
// 0x8024F51C (40 bytes): fn_8024F51C
IntVector* fn_8024F51C(IntVector* self) { return self->init(); }
}

extern "C" {
// 0x8024F544 (112 bytes): fn_8024F544
void fn_8024F544() {
}
}

extern "C" {
// 0x8024F5B4 (16 bytes): fn_8024F5B4
void fn_8024F5B4(IntVector* self) { self->pop_back(); }
}

extern "C" {
// 0x8024F5C4 (52 bytes): fn_8024F5C4
void fn_8024F5C4() {
}
}

extern "C" {
// 0x8024F5F8 (244 bytes): fn_8024F5F8
void fn_8024F5F8() {
}
}
