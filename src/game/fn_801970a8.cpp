// NONMATCHING: 180/184 instructions (+16 bytes)
// BLOCKER: frame-size
// NOTES: fn_801970a8 | 0/46 | 184 | BLOCKED | class 3 frame size: retail `stwu r1,-0x20` vs compiled `-0x18`, same save

extern "C" {
float fn_8016B604(void* self);
float fn_8017F8D8(void* self);

int fn_801970A8(void* self) {
    float value = fn_8016B604(self) * fn_8017F8D8(self);
    if (value < *(float*)((char*)self + 0x290))
        return 1;
    if (value < *(float*)((char*)self + 0x294))
        return 2;
    if (value < *(float*)((char*)self + 0x298))
        return 3;
    if (value < *(float*)((char*)self + 0x29C))
        return 4;
    if (*(int*)((char*)self + 0x8AC) != 2)
        return 5;
    if (value > *(float*)((char*)self + 0x2A0))
        return 36;
    return 1;
}
}
