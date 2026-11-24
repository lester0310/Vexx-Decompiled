extern "C" {
extern const float lbl_80275454; // 0.0f
extern const float lbl_80275458; // 1.0f
extern const float lbl_8027545C; // 0.4f

void fn_8015C6A8(char* self, float dt) {
    volatile char pad[4];
    typedef int (*VFn)(void*);
    char* vt = *(char**)(self + 0x4C);
    int newVal = ((VFn)*(void**)(vt + 0x54))(self + *(short*)(vt + 0x50));

    int oldVal = *(int*)(self + 0x50);
    int changed = (newVal > oldVal);
    *(int*)(self + 0x50) = newVal;

    float zero = lbl_80275454;
    float holdTimer = *(float*)(self + 0x84);
    int stillHolding = (holdTimer > zero);
    *(float*)(self + 0x84) = holdTimer - dt;

    float t = *(float*)(self + 0x70) + dt;
    *(float*)(self + 0x70) = t;

    int state = *(int*)(self + 0x74);
    switch (state) {
    case 0:
        if (stillHolding == 0) {
            *(float*)(self + 0x70) = zero;
            *(int*)(self + 0x74) = 1;
            *(float*)(self + 0x78) = zero;
        }
        break;
    case 1:
        if (stillHolding != 0) {
            float inv = lbl_80275458 - *(float*)(self + 0x78);
            *(int*)(self + 0x74) = 3;
            *(float*)(self + 0x78) = inv;
            *(float*)(self + 0x70) = inv * *(float*)(self + 0x68);
        } else {
            float dur = *(float*)(self + 0x64);
            if (t >= dur) {
                *(int*)(self + 0x74) = 2;
                *(float*)(self + 0x78) = lbl_80275458;
                *(float*)(self + 0x70) = zero;
            } else {
                *(float*)(self + 0x78) = t / dur;
            }
        }
        break;
    case 2:
        if (stillHolding == 0) {
            *(float*)(self + 0x70) = zero;
        } else {
            *(int*)(self + 0x74) = 3;
            *(float*)(self + 0x78) = lbl_80275458;
            *(float*)(self + 0x70) = zero;
        }
        break;
    case 3:
        if (stillHolding == 0) {
            *(int*)(self + 0x74) = 1;
            *(float*)(self + 0x70) = *(float*)(self + 0x78) * *(float*)(self + 0x64);
        } else {
            float dur = *(float*)(self + 0x68);
            if (t >= dur) {
                *(float*)(self + 0x70) = zero;
                *(int*)(self + 0x74) = 0;
                *(float*)(self + 0x78) = zero;
            } else {
                *(float*)(self + 0x78) = lbl_80275458 - (t / dur);
            }
        }
        break;
    }

    if (changed != 0) {
        *(float*)(self + 0x7C) = lbl_80275454;
    } else if (*(float*)(self + 0x7C) < lbl_80275458) {
        *(float*)(self + 0x7C) += dt / lbl_8027545C;
    }
}
}
