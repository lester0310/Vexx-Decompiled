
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

float RunningDownhill__13CPlayerObjectCFv(void* self) {
    char* s = (char*)self;
    float result = lbl_8027C190;
    char* phys = *(char**)(s + 276);
    V* src = phys != 0 ? (V*)(phys + 28) : (V*)m_ZeroVector__6CActor;
    V v; V* vec=&v; *vec=*src;
    float zero = lbl_8027C190;

    v.y=zero;
    if (*(int*)(s + 2124) == 0) {
        return result;
    }


    float d = vec->x * vec->x + vec->y * vec->y + vec->z * vec->z;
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
