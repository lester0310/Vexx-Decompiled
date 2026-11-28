struct vector3 { float x, y, z; };
struct quaternion { float x, y, z, w; };

extern "C" {
extern const float lbl_8027D538;
extern const float lbl_8027D53C;
extern const float lbl_8027D540;
extern const float lbl_8027D544;
extern const float lbl_8027D548;
extern const float lbl_8027D54C;

extern int lbl_8031E75C;
extern float lbl_8031E758;

void SetPosition__6CActorFRC7vector3(void*, const vector3*);
void fn_8019A564(void*, float);
void BuildAngles__15CSchizoRotationFRC10quaternion(vector3*, const quaternion*);
float fn_800D55A0(void*, vector3*);
void fn_801936B4(void*, int);
void* fn_80198354(void*);
void fn_802524CC(void*, float, int);
void fn_802524F0(void*, void*);
void* __cl__Ct8safe_ptr1Z6CActor(void*);
float x_1oversqrt__Ff(float);

void fn_8019B070(char* self, float dt) {
    char* actor616 = *(char**)(self + 616);
    vector3* pos72 = (vector3*)(actor616 + 72);
    SetPosition__6CActorFRC7vector3(self, pos72);
    fn_8019A564(self, dt);

    float f13 = *(float*)(self + 748);
    if (f13 <= lbl_8027D538) {
        float f0 = *(float*)(self + 752) + dt;
        *(float*)(self + 752) = f0;
        if (f0 > f13) {
            actor616[50] |= 2;
            vector3* angles = (vector3*)(actor616 + 264);
            if (*(int*)(actor616 + 244) != 0) {
                *(int*)(actor616 + 244) = 0;
                vector3 tempAng;
                BuildAngles__15CSchizoRotationFRC10quaternion(&tempAng, (const quaternion*)(actor616 + 248));
                *angles = tempAng;
            }
            float angY = fn_800D55A0(actor616, (vector3*)(self + 756));
            angles->y += angY;
            vector3 newPos;
            newPos.x = lbl_8027D538;
            newPos.y = pos72->y;
            newPos.z = lbl_8027D538;
            SetPosition__6CActorFRC7vector3(actor616, &newPos);

            char* vtbl = *(char**)(self + 608);
            short adj0 = *(short*)(vtbl + 608);
            void (*fn0)(char*, int) = *(void (**)(char*, int))(vtbl + 612);
            fn0(self + adj0, 0);

            short adj1 = *(short*)(vtbl + 608);
            void (*fn1)(char*, int) = *(void (**)(char*, int))(vtbl + 612);
            fn1(self + adj1, 1);

            fn_801936B4(actor616, 0);
            return;
        }
    } else {
        float f0 = *(float*)(self + 744);
        if (f0 <= lbl_8027D538) {
            f0 += dt;
            *(float*)(self + 744) = f0;
            if (f0 > lbl_8027D53C) {
                fn_801936B4(actor616, 0);
                vector3 newPos;
                newPos.x = lbl_8027D538;
                newPos.y = *(float*)(actor616 + 76);
                newPos.z = lbl_8027D538;
                SetPosition__6CActorFRC7vector3(actor616, &newPos);
                actor616[50] |= 2;
                vector3* angles = (vector3*)(actor616 + 264);
                if (*(int*)(actor616 + 244) != 0) {
                    *(int*)(actor616 + 244) = 0;
                    vector3 tempAng;
                    BuildAngles__15CSchizoRotationFRC10quaternion(&tempAng, (const quaternion*)(actor616 + 248));
                    *angles = tempAng;
                }
                float angY = fn_800D55A0(actor616, (vector3*)(self + 756));
                angles->y += angY;

                char* vtbl = *(char**)(self + 608);
                short adj = *(short*)(vtbl + 440);
                void (*fn)(char*) = *(void (**)(char*))(vtbl + 444);
                fn(self + adj);
                return;
            }
        }
    }

    // Checking container size at 688
    char* container = self + 688;
    int size = (*(int*)(container + 8) - *(int*)(container + 4)) >> 4;
    if (size == 0) {
        char* p512 = *(char**)(actor616 + 512);
        if (p512 != 0 && *(float*)(p512 + 4) > lbl_8027D538) {
            char* p324 = *(char**)(actor616 + 324);
            int val324 = (p324 != 0) ? *(int*)p324 : 0;
            if (val324 != 30) {
                void* r27 = fn_80198354(actor616);
                if (r27 != 0) {
                    char tempElem[16];
                    fn_802524CC(tempElem, lbl_8027D540, 0);
                    fn_802524F0(container, tempElem);
                    return;
                }
                if (lbl_8031E75C == 0) {
                    lbl_8031E75C = 1;
                    lbl_8031E758 = lbl_8027D544 * lbl_8027D544;
                }
                char* target = (char*)__cl__Ct8safe_ptr1Z6CActor(self + 676);
                float dz = *(float*)(actor616 + 80) - *(float*)(target + 80);
                float dx = *(float*)(actor616 + 72) - *(float*)(target + 72);
                float distSq = dx * dx + dz * dz;
                if (distSq < lbl_8031E758) {
                    *(float*)(self + 744) = lbl_8027D538;
                    *(float*)(self + 672) = lbl_8027D538;
                    vector3* v648 = (vector3*)(self + 648);
                    vector3* v756 = (vector3*)(self + 756);
                    v648->x = v756->x - *(float*)(actor616 + 72);
                    v648->y = lbl_8027D538;
                    v648->z = v756->z - *(float*)(actor616 + 80);
                    float dSq = v648->x * v648->x + v648->y * v648->y + v648->z * v648->z;
                    if (dSq >= lbl_8027D548) {
                        float inv = x_1oversqrt__Ff(dSq);
                        v648->x *= inv;
                        v648->y *= inv;
                        v648->z *= inv;
                    }
                    actor616[50] |= 2;
                    vector3* angles = (vector3*)(actor616 + 264);
                    if (*(int*)(actor616 + 244) != 0) {
                        *(void**)(actor616 + 244) = r27;
                        vector3 tempAng;
                        BuildAngles__15CSchizoRotationFRC10quaternion(&tempAng, (const quaternion*)(actor616 + 248));
                        *angles = tempAng;
                    }
                    float angY = fn_800D55A0(actor616, v756);
                    angles->y += angY;

                    char* vtbl = *(char**)(self + 608);
                    short adj0 = *(short*)(vtbl + 608);
                    void (*fn0)(char*, int) = *(void (**)(char*, int))(vtbl + 612);
                    fn0(self + adj0, 0);

                    short adj1 = *(short*)(vtbl + 608);
                    void (*fn1)(char*, int) = *(void (**)(char*, int))(vtbl + 612);
                    fn1(self + adj1, 1);
                } else {
                    vector3 zero;
                    zero.x = lbl_8027D538;
                    zero.y = lbl_8027D538;
                    zero.z = lbl_8027D538;
                    vector3* v648 = (vector3*)(self + 648);
                    v648->x = zero.x - *(float*)(actor616 + 72);
                    v648->y = zero.y;
                    v648->z = zero.y - *(float*)(actor616 + 80);
                    float dSq = v648->x * v648->x + v648->y * v648->y + v648->z * v648->z;
                    if (dSq >= lbl_8027D548) {
                        float inv = x_1oversqrt__Ff(dSq);
                        v648->x *= inv;
                        v648->y *= inv;
                        v648->z *= inv;
                    }
                    *(float*)(self + 672) = lbl_8027D54C;
                }
            }
        }
    }
}
}
