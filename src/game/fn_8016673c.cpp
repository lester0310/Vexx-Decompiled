extern "C" {
// Keep the first two reads ordered with the stores. All four symbols live in .rodata.
extern float lbl_80276FD0;
extern float lbl_80276FD4;
extern const float lbl_80276FD8;
extern const float lbl_80276FDC;

char* fn_8016673C(char* self) {
    *(int*)(self + 0x40) = 0;
    char* state = self + 0x40;
    float zero = lbl_80276FD0;
    *(float*)(state + 0x04) = zero;
    float limit = lbl_80276FD4;
    *(float*)(state + 0x08) = limit;

    char* position = self + 0x4C;
    *(float*)(self + 0x4C) = zero;
    *(float*)(position + 4) = zero;
    *(float*)(position + 8) = zero;
    *(int*)(state + 0x18) = 0;
    *(float*)(state + 0x20) = zero;
    *(float*)(state + 0x24) = zero;
    *(int*)(state + 0x1C) = 0;

    char* range = self + 0x68;
    *(int*)(self + 0x68) = 0;
    *(float*)(range + 0x08) = limit;
    *(float*)(range + 0x04) = zero;

    char* offset = self + 0x74;
    *(float*)(self + 0x74) = zero;
    *(float*)(offset + 0x04) = zero;
    *(float*)(offset + 0x08) = zero;

    *(float*)(self + 0x00) = zero;
    *(float*)(self + 0x04) = zero;
    *(float*)(self + 0x08) = zero;
    *(int*)(self + 0x34) = 0;
    *(int*)(self + 0x3C) = 0;
    *(int*)(self + 0x38) = 0;

    float radius = lbl_80276FDC;
    *(float*)(state + 0x24) = radius * radius;
    float threshold = lbl_80276FD8;
    *(float*)(state + 0x20) = threshold;
    *(void**)(state + 0x18) = self;
    return self;
}
}
