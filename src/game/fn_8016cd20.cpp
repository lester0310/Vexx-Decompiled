// Vexx (GJXP51) - Span Area 1: fn_8016cd20
// Address: 0x8016CD20 - 0x8016CFD8 (size 0x2B8)
// Symbol: FirstPersonAdvance__13CPlayerObjectFR6CActorf (FirstPersonAdvance__13CPlayerObjectFR6CActorf)

struct vector3 {
    float X, Y, Z;
};

struct quaternion {
    float X, Y, Z, W;
};

extern "C" {
extern float lbl_8027A10C;
extern const float lbl_8027A110;
extern const float lbl_8027A114;
    void ReduceVelocity__13CPlayerObjectFf(void*, float);
    void Fall__13CPlayerObjectFi(void*, int);
    void BuildAngles__15CSchizoRotationFRC10quaternion(vector3*, const quaternion*);
    float x_ModAngle2__Ff(float);
    void TurnBodyInFirstPersonMode__13CPlayerObjectFf(void*, float);
    void UpdateFPCameraPosition__13CPlayerObjectFv(void*);
    void* GetBlendedCamera__13CPlayerObjectFv(void*);
    int JoystickIsActive__6CActorCFv(void*);
}

extern "C" void FirstPersonAdvance__13CPlayerObjectFR6CActorf(void* self, float dt) {
    ReduceVelocity__13CPlayerObjectFf(self, dt);

    if (*(int*)((char*)self + 2124) == 0) {
        Fall__13CPlayerObjectFi(self, 1);
        return;
    }

    vector3 angles;
    if (*(int*)((char*)self + 244) != 0) {
        BuildAngles__15CSchizoRotationFRC10quaternion(&angles, (const quaternion*)((char*)self + 248));
    } else {
        const int* s = (const int*)((char*)self + 264);
        ((int*)&angles)[0] = s[0];
        ((int*)&angles)[1] = s[1];
        ((int*)&angles)[2] = s[2];
    }

    *(float*)((char*)self + 3416) -= *(float*)((char*)self + 3412) - angles.Y;

    if (*(int*)((char*)self + 3456) == 0) {
        float rate1 = *(float*)((char*)self + 1244);
        if (*(float*)((char*)self + 1444) == lbl_8027A10C) {
            *(float*)((char*)self + 1436) = lbl_8027A10C;
        } else {
            *(float*)((char*)self + 1436) = rate1 * lbl_8027A110 * -*(float*)((char*)self + 1444) * dt;
        }
        *(float*)((char*)self + 3416) = x_ModAngle2__Ff(*(float*)((char*)self + 3416) + *(float*)((char*)self + 1436));

        float rate2 = *(float*)((char*)self + 1236);
        if (*(float*)((char*)self + 1448) == lbl_8027A10C) {
            *(float*)((char*)self + 1440) = lbl_8027A10C;
        } else {
            *(float*)((char*)self + 1440) = rate2 * lbl_8027A110 * *(float*)((char*)self + 1448) * dt;
        }
        *(float*)((char*)self + 3420) += *(float*)((char*)self + 1440);
    }

    float maxPitch = lbl_8027A114;
    float minPitch = *(float*)((char*)self + 1232) * lbl_8027A110;
    if (*(float*)((char*)self + 3420) > maxPitch) {
        *(float*)((char*)self + 3420) = maxPitch;
    } else if (*(float*)((char*)self + 3420) < minPitch) {
        *(float*)((char*)self + 3420) = minPitch;
    }

    TurnBodyInFirstPersonMode__13CPlayerObjectFf(self, dt);
    UpdateFPCameraPosition__13CPlayerObjectFv(self);

    if (*(int*)((char*)self + 3456) != 0) {
        if (*(int*)((char*)self + 244) != 0) {
            BuildAngles__15CSchizoRotationFRC10quaternion(&angles, (const quaternion*)((char*)self + 248));
        } else {
            const int* s = (const int*)((char*)self + 264);
            ((int*)&angles)[0] = s[0];
            ((int*)&angles)[1] = s[1];
            ((int*)&angles)[2] = s[2];
        }

        float angDiff = x_ModAngle2__Ff(*(float*)((char*)self + 3416) - angles.Y);
        if (angDiff < lbl_8027A10C) {
            angDiff = -angDiff;
        }
        if (angDiff < lbl_8027A110) {
            char* vtbl = *(char**)((char*)self + 608);
            char* desc = vtbl + 608;
            char* adj = (char*)self + *(short*)desc;
            (*(void (**)(void*, int))(desc + 4))(adj, 1);
            return;
        }
    }

    if (*(int*)((char*)self + 244) != 0) {
        BuildAngles__15CSchizoRotationFRC10quaternion(&angles, (const quaternion*)((char*)self + 248));
    } else {
        const int* s = (const int*)((char*)self + 264);
        ((int*)&angles)[0] = s[0];
        ((int*)&angles)[1] = s[1];
        ((int*)&angles)[2] = s[2];
    }
    *(float*)((char*)self + 3412) = angles.Y;

    void* act = GetBlendedCamera__13CPlayerObjectFv(self);
    *(int*)((char*)act + 1476) |= 64;

    int flag = 0;
    if (*(void**)((char*)self + 552) != 0 && JoystickIsActive__6CActorCFv(self) != 0) {
        flag = 1;
    }

    if (flag == 0) {
        char* vtbl = *(char**)((char*)self + 608);
        char* desc = vtbl + 608;
        char* adj = (char*)self + *(short*)desc;
        (*(void (**)(void*, int))(desc + 4))(adj, 1);
    }
}
