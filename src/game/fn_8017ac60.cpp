
struct Vec3 {
    float x, y, z;
};

extern "C" {
extern const float lbl_8031E3AC;
extern const float lbl_8027A664;
extern const float lbl_8027A668;
float x_sqrt__Ff(float);

int fn_8017AC60(const char* self, const char* arg) {
    const float* selfPos = (const float*)(self + 72);
    const float* argPos = (const float*)(arg + 24);
    float dy = selfPos[1] - argPos[1];
    if (*(const int*)(arg + 92) < 0)
        return 0;

    float zero = lbl_8027A664;
    float thresh = lbl_8031E3AC;
    if (thresh < zero)
        thresh = -thresh;
    if (dy <= thresh)
        return 0;

    Vec3 diff;
    diff.x = argPos[0] - selfPos[0];
    diff.y = zero;
    diff.z = argPos[2] - selfPos[2];

    float dist = x_sqrt__Ff(diff.x * diff.x + diff.y * diff.y + diff.z * diff.z);
    if (dist > lbl_8027A668)
        return 1;
    return 0;
}
}
