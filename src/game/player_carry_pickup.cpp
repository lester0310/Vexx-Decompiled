// NONMATCHING: 184/188 instructions (+16 bytes)
// BLOCKER: register-matrix
// NOTES: ## player_carry_pickup (`fn_80183A28`) — BLOCKED (closed class 4)

extern "C" {
extern float lbl_8027C190;
extern float lbl_8027C194;
extern float lbl_8027C198;
extern float lbl_8031E400;
extern float m_ZeroVector__6CActor[3];

struct V {
    float x;
    float y;
    float z;
};

float fn_80183A28(void* self) {
    char* s = (char*)self;
    float result = lbl_8027C190;
    char* phys = *(char**)(s + 276);
    V* src = phys != 0 ? (V*)(phys + 28) : (V*)m_ZeroVector__6CActor;
    V v = *src;
    float zero = lbl_8027C190;

    if (*(int*)(s + 2124) == 0) {
        return result;
    }
    v.y = zero;

    float d = v.x * v.x + v.y * v.y + v.z * v.z;
    if (d > lbl_8027C194) {
        float a = *(float*)(s + 2360);
        if (a < lbl_8027C198) {
            result = a;
            if (result < zero) {
                result = -result;
            }
            result = result / lbl_8031E400;
        }
    }
    return result;
}
}
