// NONMATCHING: 252/248 instructions (-16 bytes)
// BLOCKER: register-matrix
// NOTES: fn_801934fc | 252 B vs 248 B | one extra saved register/constant live-range; retail keeps the zero constant in

struct radian3 {
    float x, y, z;
};

extern "C" {
extern const float lbl_8027CC84;
void BuildAngles(radian3* out, const void* q) __asm__("BuildAngles__15CSchizoRotationFRC10quaternion");
float x_ModAngle2(float angle) __asm__("x_ModAngle2__Ff");
void SetRotations(void* self, const radian3& angles) __asm__("SetRotations__6CActorFRC7radian3");

void fn_801934FC(void* selfv, float delta)
{
    char* self = static_cast<char*>(selfv);

    if (*(float*)(self + 0x59C) == lbl_8027CC84)
        return;

    radian3 angles;
    if (*(int*)(self + 0xF4) != 0)
        BuildAngles(&angles, self + 0xF8);
    else
        angles = *(radian3*)(self + 0x108);

    float yaw = angles.y;
    float angle = x_ModAngle2(*(float*)(self + 0x59C));
    *(float*)(self + 0x59C) = angle;

    if (delta != lbl_8027CC84) {
        float magnitude = angle < lbl_8027CC84 ? -angle : angle;
        if (magnitude > delta) {
            if (angle < lbl_8027CC84)
                delta = -delta;
            *(float*)(self + 0x59C) = angle - delta;
            yaw = yaw + delta;
        } else {
            yaw = yaw + angle;
            *(float*)(self + 0x59C) = lbl_8027CC84;
        }
    } else {
        yaw = yaw + angle;
    }

    angles.y = yaw;
    SetRotations(self, angles);
}
}
