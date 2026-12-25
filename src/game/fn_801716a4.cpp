struct Vec3 {
    float x, y, z;
};

extern "C" {
extern float lbl_8027A2FC;
extern const float lbl_8027A300;

int KeepOnPoleWhileSittingOnIt__13CPlayerObjectFv(void* self);
void CalculateDesiredChangeInYawScreenRelative__13CPlayerObjectFv(void* self);
void BuildAngles__15CSchizoRotationFRC10quaternion(Vec3* out, const void* quat);
float x_ModAngle2__Ff(float angle);
void SetRotations__6CActorFRC7radian3(void* self, const Vec3* rot);
float ComputeRelativeToPoleYaw__13CPlayerObjectCFPC6CActor(void* self, int arg);

static inline void applyTurn(char* self, float turnStep, float zero) {
    float maxTurn = turnStep;
    if (*(float*)(self + 1436) != zero) {
        Vec3 rot;
        if (*(int*)(self + 244) != 0) {
            BuildAngles__15CSchizoRotationFRC10quaternion(&rot, self + 248);
        } else {
            const int* src = (const int*)(self + 264);
            *(int*)&rot.x = *(int*)(self + 264);
            *(int*)&rot.y = src[1];
            *(int*)&rot.z = src[2];
        }
        float yaw = rot.y;
        float diff = x_ModAngle2__Ff(*(float*)(self + 1436));
        *(float*)(self + 1436) = diff;
        if (maxTurn != lbl_8027A2FC) {
            float absDiff = (diff < lbl_8027A2FC) ? -diff : diff;
            if (absDiff > maxTurn) {
                if (diff < lbl_8027A2FC) {
                    turnStep = -maxTurn;
                }
                absDiff = diff - turnStep;
                *(float*)(self + 1436) = absDiff;
                yaw += turnStep;
            } else {
                yaw += diff;
                *(float*)(self + 1436) = lbl_8027A2FC;
            }
        } else {
            yaw += diff;
        }
        rot.y = yaw;
        SetRotations__6CActorFRC7radian3(self, &rot);
    }
}

void PoleSitAdvance__13CPlayerObjectFR6CActorf(char* self, float dt) {
    if (KeepOnPoleWhileSittingOnIt__13CPlayerObjectFv(self) == 0) {
        char* vt = *(char**)(self + 0x260);
        typedef void (*VFn)(void*, int);
        ((VFn)*(void**)(vt + 0x264))(self + *(short*)(vt + 0x260), 1);
        return;
    }

    float zero = lbl_8027A2FC;
    bool bothZero = *(float*)(self + 0x5A4) == zero && *(float*)(self + 0x5A8) == zero;
    if (!bothZero) {
        CalculateDesiredChangeInYawScreenRelative__13CPlayerObjectFv(self);
    }

    applyTurn(self, dt * lbl_8027A300, zero);

    float res = ComputeRelativeToPoleYaw__13CPlayerObjectCFPC6CActor(self, *(int*)(self + 0xA90));
    *(float*)(self + 0xABC) = res;

    if (*(int*)(self + 0xA3C) == 174 && *(unsigned char*)(self + 0x6C) != 0) {
        *(int*)(self + 0xA3C) = 80;
        char* vt = *(char**)(self + 0x260);
        typedef void (*VFn2)(void*);
        ((VFn2)*(void**)(vt + 0x2AC))(self + *(short*)(vt + 0x2A8));
    }
}
}
