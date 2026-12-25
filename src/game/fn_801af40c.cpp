struct Vec3 {
    float x, y, z;
};

extern "C" {
extern const float lbl_80281568; // 1.5f
extern const float lbl_8028156C; // 0.0f
extern const float lbl_80281570; // 1e-25f
extern const float lbl_80281574; // 100.0f

void* Player__6CLevelCFi(void* level, int index);
float x_1oversqrt__Ff(float x);
void Set__Q210CGeneralAi7CTargetFRC7vector3(void* sub, const Vec3* vec);

void EnterLockedOnMode__Q26Bosses10CMummyBallFv(char* self) {
    Vec3 dst;
    if (*(int*)(self + 0x5A0) == 0) {
        char* p1 = (char*)Player__6CLevelCFi(*(void**)(self + 0x58), 0);
        const Vec3* p1Pos = (const Vec3*)(p1 + 0x48);
        char* p2 = (char*)Player__6CLevelCFi(*(void**)(self + 0x58), 0);

        Vec3* d = &dst;
        Vec3 diff = *(const Vec3*)(p2 + 0x48);
        const Vec3* myPos = (const Vec3*)(self + 0x48);
        float dx = diff.x - *(float*)(self + 72);
        float dy = diff.y - myPos->y;
        float dz = diff.z - myPos->z;
        diff.x = dx;
        diff.y = dy;
        diff.z = dz;

        float scale = lbl_80281568;
        float x = diff.x * scale + *(float*)(p1 + 72);
        float y = p1Pos->y;
        float z = diff.z * scale + p1Pos->z;
        dst.x = x;
        d->y = y;
        d->z = z;
    } else {
        const Vec3* myPos = (const Vec3*)(self + 0x48);
        Vec3* d = &dst;
        const float* pZero = &lbl_8028156C;
        const float* epsilon = &lbl_80281570;
        dst = *myPos;
        dst.x -= *(float*)(self + 0xC4);
        d->y = *pZero;
        d->z -= *(float*)(self + 0xCC);

        float sq = dst.x * dst.x + d->z * d->z;
        bool ok = (sq >= *epsilon);
        if (ok) {
            float inv = x_1oversqrt__Ff(sq);
            dst.x *= inv;
            d->z *= inv;
        }

        float mult = lbl_80281574;
        dst.x *= mult;
        float y = d->y * mult;
        float z = d->z * mult;
        d->y = y;
        d->z = z;

        dst.x += *(float*)(self + 72);
        d->y += myPos->y;
        d->z += myPos->z;
        *(int*)(self + 0x5A0) = 0;
    }

    Vec3* result = &dst;
    Set__Q210CGeneralAi7CTargetFRC7vector3(self + 0x53C, result);
    Set__Q210CGeneralAi7CTargetFRC7vector3(self + 0x558, result);
}
}
