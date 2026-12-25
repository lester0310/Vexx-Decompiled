struct radian3 {
    float x, y, z;
};

struct quaternion {
    float x, y, z, w;
};

extern "C" {
extern float lbl_8027A014;
extern const float lbl_8027A018;
extern const float lbl_8027A01C;
extern const float lbl_8027A020;
extern const float lbl_8027A024;
extern const float lbl_8027A028;

void Bank__13CPlayerObjectFfff(void*, float, float, float);
void BuildAngles__15CSchizoRotationFRC10quaternion(radian3*, const quaternion&);
float x_ModAngle2__Ff(float);
void SetRotations__6CActorFRC7radian3(void*, const radian3&);
static inline void applyTurn(char* self, float pending, float turnStep) {
    float maxTurn = turnStep;
    if (pending != turnStep) {
        radian3 rot;
        if (*(int*)(self + 244) != 0) {
            BuildAngles__15CSchizoRotationFRC10quaternion(&rot, *(quaternion*)(self + 248));
        } else {
            const int* src = (const int*)(self + 264);
            *(int*)&rot.x = *(int*)(self + 264);
            *(int*)&rot.y = src[1];
            *(int*)&rot.z = src[2];
        }
        float yaw = rot.y;
        float diff = x_ModAngle2__Ff(*(float*)(self + 1436));
        *(float*)(self + 1436) = diff;
        if (maxTurn != lbl_8027A014) {
            float absDiff = (diff < lbl_8027A014) ? -diff : diff;
            if (absDiff > maxTurn) {
                if (diff < lbl_8027A014) {
                    turnStep = -maxTurn;
                }
                absDiff = diff - turnStep;
                *(float*)(self + 1436) = absDiff;
                yaw += turnStep;
            } else {
                yaw += diff;
                *(float*)(self + 1436) = lbl_8027A014;
            }
        } else {
            yaw += diff;
        }
        rot.y = yaw;
        SetRotations__6CActorFRC7radian3(self, rot);
    }
}

void CalculateGlidingTurning__13CPlayerObjectFf(char* self, float elapsed) {
    float input = *(float*)(self + 1444);
    float delta = *(volatile float*)&lbl_8027A014;
    float speed = *(volatile float*)(self + 1216);
    if (input != delta) {
        delta = speed * lbl_8027A018 * -input * elapsed;
    }
    *(float*)(self + 1436) = delta;
    float pending = *(volatile float*)(self + 1436);
    applyTurn(self, pending, *(volatile float*)&lbl_8027A014);

    float value = lbl_8027A01C;
    radian3 rot;
    if (*(int*)(self + 244) != 0) {
        BuildAngles__15CSchizoRotationFRC10quaternion(&rot, *(quaternion*)(self + 248));
    } else {
        const int* src = (const int*)(self + 264);
        *(int*)&rot.x = *(int*)(self + 264);
        *(int*)&rot.y = src[1];
        *(int*)&rot.z = src[2];
    }
    float pitch = x_ModAngle2__Ff(rot.x) * lbl_8027A020;
    if (pitch > lbl_8027A014) {
        value *= lbl_8027A024 - pitch / *(float*)(self + 1200);
    }
    Bank__13CPlayerObjectFfff(self, value, lbl_8027A028, elapsed);
}
}
