// Vexx (GJXP51) - Span Area 1: fn_8015ee2c
// Address: 0x8015EE2C - 0x8015EE54 (size 0x28)
// Symbol: fn_8015EE2C (fn_8015EE2C)



extern "C" {
extern const float lbl_8027589C;
extern const float lbl_802758A0;

void fn_8015EE2C(void* object, float value) {
    char* bytes = (char*)object;

    if (value < lbl_8027589C) {
        *(float*)(bytes + 0x78) = lbl_802758A0;
    } else {
        *(float*)(bytes + 0x78) = value;
    }
}
}
