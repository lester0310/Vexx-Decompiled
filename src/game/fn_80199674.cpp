// MATCHING: 67/67 instructions (268 B). The body is void, but the retail ABI
// keeps `self` in r3 across the stores; declaring the function as returning
// `char*` and returning `self` reproduces the retail register allocation.

extern "C" {
extern const float lbl_8027D010;
extern const float lbl_8027D014;
extern const float lbl_8027D018;
extern const float lbl_8027D01C;
extern const float lbl_8027D020;
extern const float lbl_8027D024;
extern const float lbl_8027D028;
extern const float lbl_8027D02C;
extern const float lbl_8027D030;
extern const float lbl_8027D034;
extern const float lbl_8027D038;
extern const float lbl_8027D03C;
extern const float lbl_8027D040;
extern const float lbl_8027D044;
extern const float lbl_8027D048;
extern const float lbl_8027D04C;
extern const float lbl_8027D050;

char* fn_80199674(char* self) {
    *(float*)(self + 0x00) = lbl_8027D010;
    *(float*)(self + 0x04) = lbl_8027D014;
    *(float*)(self + 0x08) = lbl_8027D018;
    *(float*)(self + 0x0C) = lbl_8027D01C;
    *(float*)(self + 0x10) = lbl_8027D020;
    *(float*)(self + 0x14) = lbl_8027D020;
    *(float*)(self + 0x18) = lbl_8027D024;
    *(float*)(self + 0x1C) = lbl_8027D028;
    *(float*)(self + 0x20) = lbl_8027D02C;
    *(float*)(self + 0x24) = lbl_8027D030;
    *(float*)(self + 0x28) = lbl_8027D034;
    *(float*)(self + 0x2C) = lbl_8027D038;
    *(float*)(self + 0x30) = lbl_8027D02C;
    *(float*)(self + 0x34) = lbl_8027D03C;
    *(float*)(self + 0x38) = lbl_8027D024;
    *(float*)(self + 0x3C) = lbl_8027D040;
    *(float*)(self + 0x40) = lbl_8027D044;
    *(float*)(self + 0x44) = lbl_8027D048;
    *(float*)(self + 0x48) = lbl_8027D034;
    *(float*)(self + 0x4C) = lbl_8027D01C;
    *(int*)(self + 0x50) = 12;
    *(float*)(self + 0x54) = lbl_8027D04C;
    *(float*)(self + 0x58) = lbl_8027D050;
    *(float*)(self + 0x5C) = lbl_8027D04C;
    return self;
}
}
