struct Vec3 {
    float x, y, z;
    inline void Zero(float f) {
        z = f;
        y = f;
        x = f;
    }
    inline float Length() const;
};

extern "C" {
float x_sqrt__Ff(float x);
}

inline float Vec3::Length() const {
    return x_sqrt__Ff(x * x + y * y + z * z);
}

extern "C" void ManageVelocityOverride__13CPlayerObjectFf(char* self, float dt) {
    Vec3 scaled;
    float zero = 0.0f;
    float timer = *(float*)(self + 0x814);
    if (!(timer > zero))
        return;

    timer -= dt;
    *(float*)(self + 0x814) = timer;
    if (*(int*)(self + 0x818) != 0) {
        if (timer <= zero) {
            ((Vec3*)(self + 0x808))->Zero(zero);
            *(int*)(self + 0x818) = 0;
        } else {
            Vec3* v = (Vec3*)(self + 0x808);
            float newLen = v->Length() - *(float*)(self + 0x81C) * dt;
            float curLen = v->Length();
            if (curLen > zero) {
                curLen = newLen / curLen;
            } else {
                curLen = zero;
            }
            float x = v->x * curLen;
            float y = v->y * curLen;
            float z = v->z * curLen;
            v->x = x;
            v->y = y;
            v->z = z;
        }
    }

    if (*(float*)(self + 0x814) > 0.0f) {
        Vec3* vel = (Vec3*)(self + 0x808);
        Vec3* pos = (Vec3*)(self + 0x11C);
        scaled.x = vel->x * dt;
        scaled.y = vel->y * dt;
        scaled.z = vel->z * dt;
        pos->x += scaled.x;
        Vec3* p = &scaled;
        float y = pos->y + p->y;
        float z = pos->z + p->z;
        pos->y = y;
        pos->z = z;
    }
}
