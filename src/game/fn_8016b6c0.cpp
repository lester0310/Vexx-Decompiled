extern "C" {
extern const float lbl_8027A05C; // 0.0f
extern const float lbl_8027A060; // 0.174533f
extern const float lbl_8027A064; // 0.0174533f
extern const float lbl_8027A068; // 0.25f
extern const float lbl_8027A06C; // 0.5f
extern const float lbl_8027A070; // 3.14159f
extern const float lbl_8027A074; // 1.0f
extern const float lbl_8027A078; // 1.91986f
extern const float lbl_8027A07C; // 2.0f
extern const float lbl_8027A080; // 0.15f

void fn_8017A820(void* self, int flag);
int fn_80178534(void* self);
int fn_801981DC(void* self, float dt);
void fn_8016A638(void* self);
void BuildAngles__15CSchizoRotationFRC10quaternion(void* outAngles, const void* quat);
float x_ModAngle2__Ff(float angle);
void SetRotations__6CActorFRC7radian3(void* self, const void* rot);
void* fn_800D4710(void* self, int id);
char* fn_800CC600(void* self, void* anim);
void* fn_800D2ACC(void* self);
void fn_800D5944(void* self, int state);
float fn_8016A064(void* self, float dt);
float fn_8016B604(void* self);
float fn_8017F8D8(void* self);
void fn_80169CA0(void* self, float dt, float arg);
int fn_801970A8(void* self);

struct Vec3 {
    float x, y, z;
};

struct AnimParams {
    int f00;
    int f04;
    int f08;
    float f0c;
    int f10;
    float f14;
    int f18;
    int pad;
};

void fn_8016B6C0(char* self, float dt) {
    if (*(int*)(self + 2124) == 0) {
        fn_8017A820(self, 1);
        return;
    }

    if ((*(unsigned char*)(self + 105) & 32) != 0) {
        if (fn_80178534(self) != 0) {
            return;
        }
    }

    if (fn_801981DC(self, dt) != 0) {
        return;
    }

    if (*(float*)(self + 1436) == lbl_8027A05C) {
        fn_8016A638(self);
    }

    float diff1436 = *(float*)(self + 1436);
    if (diff1436 != lbl_8027A05C) {
        float absDiff = (diff1436 < lbl_8027A05C) ? -diff1436 : diff1436;
        if (absDiff < lbl_8027A060) {
            float f30 = *(float*)(self + 676) * lbl_8027A064 * dt;
            float f29 = f30;
            if (diff1436 != lbl_8027A05C) {
                Vec3 rot;
                if (*(int*)(self + 244) != 0) {
                    BuildAngles__15CSchizoRotationFRC10quaternion(&rot, self + 248);
                } else {
                    rot = *(Vec3*)(self + 264);
                }

                float curDiff = x_ModAngle2__Ff(*(float*)(self + 1436));
                *(float*)(self + 1436) = curDiff;
                float f31 = rot.y;

                if (f29 != lbl_8027A05C) {
                    float curAbs = (curDiff < lbl_8027A05C) ? -curDiff : curDiff;
                    if (curAbs > f29) {
                        if (curDiff < lbl_8027A05C) {
                            f30 = -f29;
                        }
                        *(float*)(self + 1436) = curDiff - f30;
                        f31 += f30;
                    } else {
                        f31 += curDiff;
                        *(float*)(self + 1436) = lbl_8027A05C;
                    }
                } else {
                    f31 += curDiff;
                }
                rot.y = f31;
                SetRotations__6CActorFRC7radian3(self, &rot);
            }
        } else {
            float modDiff = x_ModAngle2__Ff(diff1436);
            int targetAnim = (modDiff >= lbl_8027A05C) ? 228 : 227;

            float f30 = *(float*)(self + 676) * lbl_8027A064 * dt;
            float f29 = f30;
            if (*(float*)(self + 1436) != lbl_8027A05C) {
                Vec3 rot;
                if (*(int*)(self + 244) != 0) {
                    BuildAngles__15CSchizoRotationFRC10quaternion(&rot, self + 248);
                } else {
                    rot = *(Vec3*)(self + 264);
                }

                float curDiff = x_ModAngle2__Ff(*(float*)(self + 1436));
                *(float*)(self + 1436) = curDiff;
                float f31 = rot.y;

                if (f29 != lbl_8027A05C) {
                    float curAbs = (curDiff < lbl_8027A05C) ? -curDiff : curDiff;
                    if (curAbs > f29) {
                        if (curDiff < lbl_8027A05C) {
                            f30 = -f29;
                        }
                        *(float*)(self + 1436) = curDiff - f30;
                        f31 += f30;
                    } else {
                        f31 += curDiff;
                        *(float*)(self + 1436) = lbl_8027A05C;
                    }
                } else {
                    f31 += curDiff;
                }
                rot.y = f31;
                SetRotations__6CActorFRC7radian3(self, &rot);
            }

            int curAnim = *(int*)(self + 2620);
            if (curAnim != targetAnim && curAnim != 225) {
                float a1436 = *(float*)(self + 1436);
                if (a1436 < lbl_8027A05C) a1436 = -a1436;
                float blend = ((lbl_8027A074 - (a1436 / lbl_8027A070)) * lbl_8027A068) + lbl_8027A068;

                *(int*)(self + 2620) = targetAnim;
                void* animId = fn_800D4710(self, targetAnim);
                char* info = fn_800CC600(self, animId);

                AnimParams params;
                params.f00 = *(int*)(info + 4);
                params.f04 = *(int*)(info + 8);
                params.f08 = 0;
                params.f0c = lbl_8027A074;
                params.f10 = 4;
                params.f14 = blend;
                params.f18 = 2;

                char* mgr = (char*)fn_800D2ACC(self);
                char* vt = *(char**)(mgr + 88);
                typedef void (*VFnAnim)(void*, void*);
                VFnAnim fnAnim = *(VFnAnim*)(vt + 132);
                fnAnim(mgr + *(short*)(vt + 128), &params);

                *(int*)(self + 2624) = 1;
            }
        }
    } else {
        int animState = *(int*)(self + 2620);
        if ((unsigned int)(animState - 227) <= 1 || animState == 225) {
            *(int*)(self + 2620) = 226;
            fn_800D5944(self, 226);
            *(int*)(self + 2624) = 0;
        }
    }

    int anim2620 = *(int*)(self + 2620);
    if ((unsigned int)(anim2620 - 227) <= 1) {
        if (*(float*)(self + 2120) == lbl_8027A05C && anim2620 != 225) {
            float d1436 = *(float*)(self + 1436);
            if (d1436 < lbl_8027A05C) d1436 = -d1436;
            if (d1436 < lbl_8027A078) {
                *(int*)(self + 2620) = 225;
                void* animId = fn_800D4710(self, 225);
                char* info = fn_800CC600(self, animId);

                AnimParams params;
                params.f00 = *(int*)(info + 4);
                params.f04 = *(int*)(info + 8);
                params.f08 = 0;
                params.f0c = lbl_8027A074;
                params.f10 = 4;
                params.f14 = lbl_8027A06C;
                params.f18 = 2;

                char* mgr = (char*)fn_800D2ACC(self);
                char* vt = *(char**)(mgr + 88);
                typedef void (*VFnAnim)(void*, void*);
                VFnAnim fnAnim = *(VFnAnim*)(vt + 132);
                fnAnim(mgr + *(short*)(vt + 128), &params);

                *(int*)(self + 2624) = 1;
            }
        }
    }

    if (*(int*)(self + 2624) == 0 && *(unsigned char*)(self + 108) != 0) {
        char* vt = *(char**)(self + 608);
        typedef void (*VFn680)(void*);
        VFn680 fn680 = *(VFn680*)(vt + 684);
        fn680(self + *(short*)(vt + 680));
        *(int*)(self + 2620) = 0;
        *(int*)(self + 3924) = 1;
    }

    if (*(int*)(self + 2620) == 113) {
        char* p324 = *(char**)(self + 324);
        float t = (p324 != 0) ? *(float*)(p324 + 16) : lbl_8027A05C;
        if (t <= lbl_8027A07C) {
            *(int*)(self + 2620) = 0;
            char* vt = *(char**)(self + 608);
            typedef void (*VFn680)(void*);
            VFn680 fn680 = *(VFn680*)(vt + 684);
            fn680(self + *(short*)(vt + 680));
            *(int*)(self + 3924) = 1;
        }
    }

    if (*(int*)(self + 3360) != 0) {
        return;
    }

    float f30 = fn_8016A064(self, dt);
    float f1 = fn_8016B604(self);
    *(float*)(self + 2120) = f1;
    float f1_mult = fn_8017F8D8(self);
    float val2120 = *(float*)(self + 2120) * f1_mult;
    *(float*)(self + 2120) = val2120;

    if (val2120 == lbl_8027A05C) {
        fn_80169CA0(self, dt, f30);
        *(float*)(self + 2628) = lbl_8027A05C;
        return;
    }

    float t2628 = *(float*)(self + 2628) + dt;
    *(float*)(self + 2628) = t2628;
    if (t2628 > lbl_8027A080) {
        int nextMode = fn_801970A8(self);
        char* p324 = *(char**)(self + 324);
        int curMode = (p324 != 0) ? *(int*)p324 : 0;
        if (nextMode != curMode) {
            char* vt = *(char**)(self + 608);
            typedef void (*VFn608)(void*, int);
            VFn608 fn608 = *(VFn608*)(vt + 612);
            fn608(self + *(short*)(vt + 608), nextMode);
        }
    } else {
        float f1436 = *(float*)(self + 1436);
        if (f1436 < lbl_8027A05C) f1436 = -f1436;
        if (f1436 < lbl_8027A060) {
            int nextMode = fn_801970A8(self);
            char* p324 = *(char**)(self + 324);
            int curMode = (p324 != 0) ? *(int*)p324 : 0;
            if (nextMode != curMode) {
                char* vt = *(char**)(self + 608);
                typedef void (*VFn608)(void*, int);
                VFn608 fn608 = *(VFn608*)(vt + 612);
                fn608(self + *(short*)(vt + 608), nextMode);
            }
        }
    }
}
}
