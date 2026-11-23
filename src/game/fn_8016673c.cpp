extern "C" {
extern const float lbl_80276FD0;
extern const float lbl_80276FD4;
extern const float lbl_80276FD8;
extern const float lbl_80276FDC;

void fn_8016673C(char* self) {
    float f0 = lbl_80276FD0;
    float f12 = lbl_80276FD4;
    float f11 = lbl_80276FD8;
    float f13 = lbl_80276FDC;

    *(int*)(self + 0x40) = 0;
    *(float*)(self + 0x44) = f0;
    *(float*)(self + 0x48) = f12;
    *(float*)(self + 0x4C) = f0;
    *(float*)(self + 0x54) = f0;
    *(float*)(self + 0x50) = f0;
    *(int*)(self + 0x58) = 0;
    *(float*)(self + 0x60) = f0;
    *(float*)(self + 0x64) = f0;
    *(int*)(self + 0x5C) = 0;

    *(int*)(self + 0x68) = 0;
    *(float*)(self + 0x70) = f12;
    *(float*)(self + 0x6C) = f0;

    *(float*)(self + 0x74) = f0;
    *(float*)(self + 0x7C) = f0;
    *(float*)(self + 0x78) = f0;

    *(float*)(self + 0x08) = f0;
    *(int*)(self + 0x38) = 0;
    *(float*)(self + 0x00) = f0;
    *(float*)(self + 0x04) = f0;
    *(int*)(self + 0x34) = 0;
    *(int*)(self + 0x3C) = 0;

    *(float*)(self + 0x64) = f13 * f13;
    *(float*)(self + 0x60) = f11;
    *(void**)(self + 0x58) = self;
}
}
