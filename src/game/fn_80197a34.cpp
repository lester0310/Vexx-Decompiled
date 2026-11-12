// NONMATCHING: 128/124 instructions (-16 bytes)
// BLOCKER: codegen
// NOTES: ## fn_80197a34 — BLOCKED

extern "C" {
extern const float lbl_8027CEF4;

void BuildAngles__15CSchizoRotationFRC10quaternion(float*, const void*);
void SetRotations__6CActorFRC7radian3(void*, const float*);

void fn_80197A34(void* actor) {
    char* p = static_cast<char*>(actor);
    float angles[3];
    if (*reinterpret_cast<int*>(p + 0xF4) != 0) {
        BuildAngles__15CSchizoRotationFRC10quaternion(angles, p + 0xF8);
    } else {
        int* dst = reinterpret_cast<int*>(angles);
        const int* src = reinterpret_cast<const int*>(p + 0x108);
        dst[0] = src[0];
        dst[1] = src[1];
        dst[2] = src[2];
    }
    angles[0] = lbl_8027CEF4;
    angles[2] = lbl_8027CEF4;
    SetRotations__6CActorFRC7radian3(actor, angles);
}
}
