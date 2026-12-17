struct Vec3 {
    float x, y, z;
};

extern "C" {
extern const float lbl_8027C28C;
extern const float lbl_802A7AD8;

int fn_8018F064(void*);
int fn_801EE2D0(void*);
void fn_801EE0C8(void*);
void fn_801744CC(Vec3*, void*);
int fn_801746A0(void*, const Vec3*, float);
void OrientPlayerOnCliff(void*);

void fn_80187820(char* self) {
    if (fn_8018F064(self)) return;

    Vec3 input;
    Vec3* p = &input;
    float zero = 0.0f;
    input.x = zero;
    p->y = zero;
    p->z = zero;
    char* part = self + 3944;
    if (fn_801EE2D0(part) == 1) return;
    char* mode = *(char**)(self + 324);
    float time, tmp;
    if (mode) {
        tmp = *(float*)(mode + 16);
        time = tmp;
    } else {
        time = zero;
    }
    tmp = lbl_8027C28C;
    if (time < tmp) return;

    Vec3 dir;
    if (*(int*)(self + 2660) == 2) {
        dir = input;
        float z = 0.0f;
        int state;
        if (dir.x == z) {
            if (*(int*)(self + 2552)) {
                state = 0;
                *(int*)(self + 2660) = state;
                goto done;
            } else if (dir.y > z) {
                goto positive;
            } else {
                state = *(int*)(self + 2548);
                *(int*)(self + 2660) = state;
                goto done;
            }
        } else if (dir.y == z) {
            state = 0;
            if (!(dir.x < z)) state = 1;
            *(int*)(self + 2660) = state;
            goto done;
        } else if (dir.y < z) {
            state = *(int*)(self + 2548);
            *(int*)(self + 2660) = state;
            goto done;
        } else {
        positive:
            state = *(int*)(self + 2544);
        }
        *(int*)(self + 2660) = state;
    done:
        ;
    }

    fn_801EE0C8(part);
    Vec3 position;
    fn_801744CC(&position, self);
    Vec3 copy;
    ((int*)&copy)[0] = ((int*)&position)[0];
    ((int*)&copy)[1] = ((int*)&position)[1];
    ((int*)&copy)[2] = ((int*)&position)[2];
    volatile char pad[8];
    fn_801746A0(self, &copy, lbl_802A7AD8);
    OrientPlayerOnCliff(self);
}
}
