// Vexx (GJXP51)
extern "C" {
extern const float lbl_8027CE78;

void fn_80178398(void*, const void*, float);

void UpdateSwimStrokes__13CPlayerObjectFf(void* player, float strength) {
    char* p = static_cast<char*>(player);
    float pad[4];
    float sum = lbl_8027CE78;
    float* value = reinterpret_cast<float*>(p + 0xC58);
    char* current = p + 0xC4C;
    for (int i = 5; i != 0; i--) {
        fn_80178398(player, current, strength);
        sum += *value;
        value += 4;
        current += 0x10;
    }
    *reinterpret_cast<float*>(p + 0xCA4) = sum;
}
}
