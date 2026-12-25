struct Vec3 {
    float x, y, z;
};

extern "C" {
extern const float lbl_8031E3AC;
extern const float lbl_8027A664;
extern const float lbl_8027A668;
float x_sqrt__Ff(float);

int CheckForFeetHangingOverEdge__13CPlayerObjectCFRC10CCollision(const char* self, const char* arg) {
    const float* selfPos = (const float*)(self + 72);
    const float* argPos;
    float height;
    // This single-pass loop keeps height in f11 and preserves the address order.
    do {
        argPos = (const float*)(arg + 24);
        height = selfPos[1];
    } while (0);

    float dy = height - argPos[1];
    if (*(const int*)(arg + 92) >= 0) {
        float threshold = lbl_8031E3AC;
        float zero = lbl_8027A664;
        if (threshold < zero)
            threshold = -threshold;

        if (dy > threshold) {
            Vec3 diff = *(const Vec3*)argPos;
            Vec3* d = &diff;
            d->x -= selfPos[0];
            d->y -= height;
            d->z -= selfPos[2];
            diff.y = zero;

            float dist = x_sqrt__Ff(d->x * d->x + d->y * d->y + d->z * d->z);
            if (dist > lbl_8027A668)
                return 1;
        }
    }
    return 0;
}
}
