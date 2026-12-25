struct radian3 {
    float x, y, z;
};

struct quaternion {
    float x, y, z, w;
};

extern "C" {
extern const float lbl_80279F9C;
extern const float lbl_80279FA0;
extern const float lbl_80279FA4;
extern const float lbl_80279FA8;

void BuildAngles__15CSchizoRotationFRC10quaternion(radian3*, const quaternion&);
float x_ModAngle2__Ff(float);
float CurrentRateOfDeceleration__13CPlayerObjectCFv(void*);
void SetRotations__6CActorFfff(void*, float, float, float);

void TurnPlayerWhileMonkeybarClimbing__13CPlayerObjectFf(char* self, float dt) {
    float step = *(float*)(self + 676) * lbl_80279F9C * dt;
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
    float* remaining = (float*)(self + 1436);
    if (*(int*)(self + 3616)) {
        *remaining = lbl_80279FA0;
        return;
    }
    float zero = lbl_80279FA0;
    if (*remaining == zero) return;
    float diff = x_ModAngle2__Ff(*remaining);
    *remaining = diff;
    float magnitude = diff < zero ? -diff : diff;
    if (magnitude <= step) {
        SetRotations__6CActorFfff(self, zero, yaw + diff, zero);
        *remaining = zero;
        return;
    }

    float speed = CurrentRateOfDeceleration__13CPlayerObjectCFv(self);
    float ratio = *(float*)(self + 1428) / speed;
    float factor = ratio <= lbl_80279FA4 ? ratio : lbl_80279FA4;
    float limit = (factor * lbl_80279FA8 + lbl_80279FA8) * lbl_80279F9C;
    float next = *remaining;
    float magnitude2 = next < zero ? -next : next;
    if (magnitude2 > limit) {
        SetRotations__6CActorFfff(self, zero, yaw + next, zero);
        *remaining = zero;
    } else if (next < zero) {
        SetRotations__6CActorFfff(self, zero, yaw - step, zero);
        *remaining += step;
    } else {
        SetRotations__6CActorFfff(self, zero, yaw + step, zero);
        *remaining -= step;
    }
}
}
