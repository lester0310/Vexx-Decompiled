// Vexx (GJXP51) - Span Area 1: fn_8016e808
// Address: 0x8016E808 - 0x8016EAC8 (size 0x2C0)
// Symbol: fn_8016E808 (fn_8016E808)

struct radian3 {
    float x, y, z;
};

struct quaternion {
    float x, y, z, w;
};

extern "C" {
    extern const float lbl_802A7A3C; // 0.36f

    void fn_80197400(void*, int);
    void BuildAngles__15CSchizoRotationFRC10quaternion(radian3*, const quaternion*);
    float x_ModAngle2__Ff(float);
    void SetRotations__6CActorFRC7radian3(void*, const radian3*);
    void fn_8016A638(void*);
    void fn_80196F8C(void*, int, float, float);
}

static inline void applyAngleSmoothing(char* self, float maxStep) {
    radian3 rot;
    if (*(int*)(self + 244) != 0) {
        BuildAngles__15CSchizoRotationFRC10quaternion(&rot, (const quaternion*)(self + 248));
    } else {
        rot = *(radian3*)(self + 264);
    }

    float diff = x_ModAngle2__Ff(*(float*)(self + 1436));
    *(float*)(self + 1436) = diff;
    if (maxStep != 0.0f) {
        float absDiff = (diff < 0.0f) ? -diff : diff;
        if (absDiff > maxStep) {
            float step = (diff < 0.0f) ? -maxStep : maxStep;
            *(float*)(self + 1436) = diff - step;
            rot.y += step;
        } else {
            rot.y += diff;
            *(float*)(self + 1436) = 0.0f;
        }
    } else {
        rot.y += diff;
    }
    SetRotations__6CActorFRC7radian3(self, &rot);
}

extern "C" void fn_8016E808(char* self) {
    int* pState = *(int**)(self + 324);
    int state = pState ? *pState : 0;

    switch (state) {
        case 59:
            fn_80197400(self, 3);
            *(int*)(self + 1388) = 0;
            break;
        case 58:
            fn_80197400(self, 2);
            *(int*)(self + 1384) = 0;
            break;
        case 60:
        case 213:
            fn_80197400(self, 10);
            break;
        case 57:
        default:
            fn_80197400(self, 1);
            *(int*)(self + 1380) = 0;
            break;
    }

    if (*(char**)(self + 2856) != 0) {
        float f13 = *(float*)(*(char**)(self + 2856) + 4);
        float f0 = *(float*)(self + 1436) + f13;
        *(float*)(self + 1436) = f0;
        if (f0 != 0.0f) {
            applyAngleSmoothing(self, 0.0f);
        }
    } else {
        fn_8016A638(self);
        float maxStep = *(float*)(self + 860) * 0.017453292f;
        if (*(float*)(self + 1436) != 0.0f) {
            applyAngleSmoothing(self, maxStep);
        }
    }

    *(float*)(self + 1436) = 0.0f;
    fn_80196F8C(self, 1, lbl_802A7A3C, lbl_802A7A3C);
}
