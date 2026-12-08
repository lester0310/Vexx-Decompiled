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

    struct {
        radian3 angles;
        volatile char pad[16];
    } loc;
    if (*(int*)(self + 0xF4) != 0)
        BuildAngles(&loc.angles, self + 0xF8);
    else {
        const radian3* src = (const radian3*)(self + 0x108);
        int x = *(const int*)&src->x;
        int y = *(const int*)&src->y;
        int z = *(const int*)&src->z;
        *(int*)&loc.angles.x = x;
        *(int*)&loc.angles.y = y;
        *(int*)&loc.angles.z = z;
    }

    float yaw = loc.angles.y;
    float angle = x_ModAngle2(*(float*)(self + 0x59C));
    *(float*)(self + 0x59C) = angle;

    float zero = lbl_8027CC84;
    if (delta != zero) {
        float magnitude = (angle < zero) ? -angle : angle;
        if (magnitude > delta) {
            if (angle < zero)
                delta = -delta;
            magnitude = angle - delta;
            *(float*)(self + 0x59C) = magnitude;
            yaw = yaw + delta;
        } else {
            yaw = yaw + angle;
            *(float*)(self + 0x59C) = zero;
        }
    } else {
        yaw = yaw + angle;
    }

    loc.angles.y = yaw;
    SetRotations(self, loc.angles);
}
}
