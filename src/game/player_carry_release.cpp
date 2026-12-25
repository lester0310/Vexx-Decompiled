// 0x8018455C: Detach carried object upon taking damage or entering water

struct vector3 {
    float x, y, z;
};

extern "C" {
extern const float lbl_8027C1C8;
extern const float lbl_8027C1CC;
extern float lbl_8031E3A8[];

void FloatBlend__FffRffi(float*, int, float, float, float);

void ManageSinkingIntoGroundState__13CPlayerObjectFv(char* self) {
    char* obj = *(char**)(*(char**)(*(char**)(self + 0xA4) + 0xC));
    float height = *(float*)(obj + 8);

    bool damaged = false;
    if (*(int*)(self + 0x84C) != 0) {
        char* carrier = *(char**)(self + 0x8C8);
        if (carrier != 0 && (*(unsigned char*)(carrier + 0x19) & 0x80) != 0) {
            damaged = true;
        }
    }

    if (damaged) {
        if (height < lbl_8027C1C8) {
            float blended;
            FloatBlend__FffRffi(&blended, 1, height, lbl_8027C1C8, lbl_8027C1CC);
            *(float*)(obj + 8) = blended;
        }
    } else if (height > lbl_8031E3A8[1]) {
        *(vector3*)(obj + 4) = *(vector3*)lbl_8031E3A8;
    }
}
}
