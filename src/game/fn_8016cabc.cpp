// Vexx (GJXP51) - Span Area 1: fn_8016cabc
// Address: 0x8016CABC - 0x8016CD20 (size 0x264)
// Symbol: TurnBodyInFirstPersonMode__13CPlayerObjectFf

struct radian3 {
    float x, y, z;
};

struct quaternion {
    float x, y, z, w;
};

extern "C" {
extern const float lbl_8026D6B8; // 0.0166667f
extern const float lbl_8027A0F0; // 0.261799f
extern const float lbl_8027A0F4; // 0.0f
extern const float lbl_8027A0F8; // 0.0872665f
extern const float lbl_8027A0FC; // 2.87979f
extern const float lbl_8027A100; // 0.0174533f
extern const float lbl_8027A104; // 1.0f
extern const float lbl_8027A108; // 0.1f

void BuildAngles__15CSchizoRotationFRC10quaternion(radian3*, const quaternion&);
float x_ModAngle2__Ff(float);
void FloatBlend__FffRffi(float* val, int ticks, float current, float target, float rate);
void SetRotations__6CActorFRC7radian3(void*, const radian3&);
void PlayAnyModeAnimationFrom__6CActorFi(void*, int);

void TurnBodyInFirstPersonMode__13CPlayerObjectFf(char* self, float dt) {
    radian3 rot;
    if (*(int*)(self + 244) != 0) {
        BuildAngles__15CSchizoRotationFRC10quaternion(&rot, *(quaternion*)(self + 248));
    } else {
        const int* src = (const int*)(self + 264);
        *(int*)&rot.x = *(int*)(self + 264);
        *(int*)&rot.y = src[1];
        *(int*)&rot.z = src[2];
    }

    float deltaAngle = x_ModAngle2__Ff(*(float*)(self + 3416) - rot.y);

    // The two single-pass blocks keep deltaAngle in f31 across the smoothing call.
    bool shouldTurn = false;
    if (*(int*)(self + 3448) != 0) {
        shouldTurn = true;
    } else {
        do {
            float absDiff = (deltaAngle < lbl_8027A0F4) ? -deltaAngle : deltaAngle;
            if (absDiff >= lbl_8027A0F8 || *(int*)(self + 3456) != 0) {
                shouldTurn = true;
            }
        } while (0);
    }

    if (shouldTurn) {
        float speedRatio;
        do {
            if (*(int*)(self + 3456) == 0) {
                float absDiff = (deltaAngle < lbl_8027A0F4) ? -deltaAngle : deltaAngle;
                speedRatio = absDiff / (*(float*)(self + 1240) * lbl_8027A100);
            } else {
                speedRatio = lbl_8027A104;
            }
        } while (0);

        int ticks = (int)(dt / lbl_8026D6B8);
        FloatBlend__FffRffi((float*)(self + 3452), ticks, *(float*)(self + 3452),
                    speedRatio * lbl_8027A0FC + lbl_8027A0F0, lbl_8027A108);

        float rotStep = lbl_8027A0F4;
        float zero = rotStep;
        float step = *(float*)(self + 3452) * dt;
        float absDiff = (deltaAngle < zero) ? -deltaAngle : deltaAngle;
        if (absDiff < step) {
            *(int*)(self + 3448) = 0;
            rotStep = deltaAngle;
        } else {
            rotStep = step;
            if (deltaAngle < zero)
                rotStep = -rotStep;
            *(int*)(self + 3448) = 1;
        }

        if (rotStep != lbl_8027A0F4) {
            if (*(int*)(self + 244) != 0) {
                BuildAngles__15CSchizoRotationFRC10quaternion(&rot, *(quaternion*)(self + 248));
            } else {
                const int* src = (const int*)(self + 264);
                *(int*)&rot.x = *(int*)(self + 264);
                *(int*)&rot.y = src[1];
                *(int*)&rot.z = src[2];
            }
            rot.y += rotStep;
            SetRotations__6CActorFRC7radian3(self, rot);

            if (*(int*)(self + 2620) != 175) {
                PlayAnyModeAnimationFrom__6CActorFi(self, 175);
                *(int*)(self + 2620) = 175;
            }
        }
    }

    if (*(int*)(self + 2620) != 26 && *(int*)(self + 3448) == 0) {
        PlayAnyModeAnimationFrom__6CActorFi(self, 26);
        *(int*)(self + 2620) = 26;
    }
}
}
