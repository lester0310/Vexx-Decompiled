struct radian3 {
    float x, y, z;
};

struct vector3 {
    float x, y, z;
};

class CActor {
    public:
    void SetAnimationMultiplier(float mult, int flag);
};

extern "C" {
extern const float lbl_8026D6B8;
extern const float lbl_8027A20C;
extern const float lbl_8027A210;
extern const float lbl_8027A214;
extern const float lbl_8027A218;
extern const float lbl_8027A21C;
extern const float lbl_8027A220;
extern const float lbl_8027A224;
extern const float lbl_8027A228;
extern const float lbl_8027A22C;
extern const float lbl_8027A230;
extern const vector3 m_ZeroVector__6CActor;

void BuildAngles__15CSchizoRotationFRC10quaternion(radian3*, const void*);
void SetRotations__6CActorFRC7radian3(void*, const radian3*);
float SwimForceScale__13CPlayerObjectFv(void*);
void fn_80117474(float*, int, float, float, float);
float SwimmingTurnRate__13CPlayerObjectFv(void*);
float x_ModAngle2__Ff(float);
void Bank__13CPlayerObjectFfff(void*, float, float, float);
int fn_80196C74(void*);
void UpdateSwimForce__13CPlayerObjectFv(void*);
int GoFromSwimmingToStanding__13CPlayerObjectFv(void*);
float x_sqrt__Ff(float);

static inline void ChangeMode(char* self, int state) {
    typedef void (*Virt)(void*, int);
    char* vtbl = *(char**)(self + 608);
    short adj = *(short*)(vtbl + 608);
    Virt fn = *(Virt*)(vtbl + 612);
    fn(self + adj, state);
}

static inline void BuildPitchAngles(radian3* rot, const void* q) {
    BuildAngles__15CSchizoRotationFRC10quaternion(rot, q);
}

void UnderwaterIdleAdvance__13CPlayerObjectFR6CActorf(char* player, float dt) {
    radian3 rot;
    radian3 rot2;
    struct {
        float val;
        int pad[10]; // Preserve the retail stack frame.
    } angleParam;
    char* self = (char*)player;
    char* pState = *(char**)(self + 324);
    int missing = pState == 0;
    int state = 0;
    if (!missing) state = *(int*)(pState + 4);
    if (state == 92) {
        float elapsed = !missing ? *(float*)(pState + 16) : lbl_8027A20C;
        if (elapsed < lbl_8027A210) {
            if (*(int*)(self + 244) != 0) {
                BuildAngles__15CSchizoRotationFRC10quaternion(&rot, self + 248);
            } else {
                const int* src = (const int*)(self + 264);
                *(int*)&rot.x = *(int*)(self + 264);
                *(int*)&rot.y = src[1];
                *(int*)&rot.z = src[2];
            }
            rot.x = lbl_8027A214;
            SetRotations__6CActorFRC7radian3(self, &rot);
        }
    }

    {
        float min = lbl_8027A218;
        float one = lbl_8027A220;
        float y = *(float*)(self + 1448);
        float max = lbl_8027A21C;
        float half = lbl_8027A224;
        float span = max - min;
        float radians = lbl_8027A228;
        float input = y + one;
        float norm = input * half;
        float pitch = (norm * span + min) * radians;
        if (*(int*)(self + 244) != 0) {
            BuildPitchAngles(&rot2, self + 248);
        } else {
            const int* src = (const int*)(self + 264);
            *(int*)&rot2.x = *(int*)(self + 264);
            *(int*)&rot2.y = src[1];
            *(int*)&rot2.z = src[2];
        }

        float currentPitch = rot2.x;
        angleParam.val = currentPitch;
        float targetX;
        int isMode3 = (*(int*)(self + 2220) == 3);
        float low = *(float*)(self + 960);
        if (isMode3) low = *(float*)(self + 996);
        float high = *(float*)(self + 964);
        if (isMode3) high = *(float*)(self + 1000);
        do { high -= low; } while (0);
        high = low + high * SwimForceScale__13CPlayerObjectFv(self);
        targetX = high;

        fn_80117474(&angleParam.val, (int)(dt / lbl_8026D6B8), currentPitch, pitch, targetX);
        rot2.x = angleParam.val;
        SetRotations__6CActorFRC7radian3(self, &rot2);

    }
    float rate = SwimmingTurnRate__13CPlayerObjectFv(self);
    float turnStep;
    if (*(float*)(self + 1444) != lbl_8027A20C) {
        *(float*)(self + 1436) = rate * lbl_8027A228 * -*(float*)(self + 1444) * dt;
        turnStep = lbl_8027A20C;
    } else {
        do {} while (0);
        turnStep = lbl_8027A20C;
        *(float*)(self + 1436) = turnStep;
    }
    // Reload the turn limit after storing the new turn value on both paths.
    turnStep = lbl_8027A20C;
    float maxTurn = turnStep;
    if (*(float*)(self + 1436) != lbl_8027A20C) {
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
        do {} while (0);
        if (maxTurn != lbl_8027A20C) {
            float absDiff = (diff < lbl_8027A20C) ? -diff : diff;
            if (absDiff > maxTurn) {
                if (diff < lbl_8027A20C) {
                    turnStep = -maxTurn;
                }
                absDiff = diff - turnStep;
                *(float*)(self + 1436) = absDiff;
                yaw += turnStep;
            } else {
                yaw += diff;
                *(float*)(self + 1436) = lbl_8027A20C;
            }
        } else {
            yaw += diff;
        }
        rot.y = yaw;
        SetRotations__6CActorFRC7radian3(self, &rot);
    }
    Bank__13CPlayerObjectFfff(self, *(float*)(self + 956), lbl_8027A22C, dt);

    if (fn_80196C74(self) != 0) {
        float elapsed = (*(char**)(self + 324) != 0) ? *(float*)(*(char**)(self + 324) + 16) : lbl_8027A20C;
        if (elapsed > lbl_8027A224) {
            if (*(int*)(self + 244) != 0) {
                BuildAngles__15CSchizoRotationFRC10quaternion(&rot, self + 248);
            } else {
                const int* src = (const int*)(self + 264);
                *(int*)&rot.x = *(int*)(self + 264);
                *(int*)&rot.y = src[1];
                *(int*)&rot.z = src[2];
            }
            rot.x = lbl_8027A20C;
            SetRotations__6CActorFRC7radian3(self, &rot);
            ChangeMode(self, 63);
            return;
        }
    }
    UpdateSwimForce__13CPlayerObjectFv(self);
    if (*(float*)(self + 3236) != lbl_8027A20C) {
        int state = (*(int*)(self + 2220) == 3) ? 216 : 66;
        ChangeMode(self, state);
        return;
    }

    if (GoFromSwimmingToStanding__13CPlayerObjectFv(self) == 0) {
        char* phys = *(char**)(self + 276);
        const vector3* v = phys ? (const vector3*)(phys + 28) : &m_ZeroVector__6CActor;
        float speed = x_sqrt__Ff(v->x * v->x + v->y * v->y + v->z * v->z);
        float mult = speed / *(float*)(self + 920) + lbl_8027A230;
        float maxVal = lbl_8027A220;
        float animMult = (mult <= maxVal) ? mult : maxVal;
        ((CActor*)self)->SetAnimationMultiplier(animMult, 1);
    }
}
}
