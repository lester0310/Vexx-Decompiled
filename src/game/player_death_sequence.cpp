struct Vec3 {
    float x, y, z;
};

extern "C" {
extern const float lbl_8027C2BC;
extern const float lbl_8027C2C0;
int fn_801EF5C4(void*, Vec3*, int);
int fn_801EBBF4(void*, int);
void fn_801EBA34(Vec3*, void*, int);
float x_sqrt__Ff(float);
void fn_801885CC(void*, Vec3*);

void fn_80188304(char* self) {
    Vec3 move;
    Vec3* m = &move;
    const float* pScale = &lbl_8027C2BC;
    float zero = lbl_8027C2C0;
    move.x = zero;
    m->y = zero;
    int index = *(int*)(self + 2660);
    m->z = zero;
    char* sub = self + 3944;
    int* side = (int*)(self + 2660);
    if (fn_801EF5C4(sub, m, index) && fn_801EBBF4(sub, *side)) {
        Vec3 target;
        Vec3 pos;
        Vec3 delta;
        volatile char pad[8];
        float scale = *pScale;
        move.x *= scale;
        m->y *= scale;
        m->z *= scale;
        fn_801EBA34(&target, sub, *side);
        pos = *(Vec3*)(self + 72);
        target.y = zero;
        pos.y = zero;
        delta.x = target.x - pos.x;
        delta.y = zero;
        delta.z = target.z - pos.z;
        float dist = x_sqrt__Ff(delta.x * delta.x + zero + delta.z * delta.z);
        float amount;
        if (*side == 0) {
            amount = -move.x - dist;
            if (amount > zero) amount = zero;
            amount = -amount;
        } else {
            amount = move.x - dist;
            if (amount < zero) amount = zero;
        }
        move.x = amount;
        m->y = zero;
        m->z = zero;
    }
    fn_801885CC(self, &move);
}
}
