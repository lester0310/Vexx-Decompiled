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
void fn_801D3550(void* sub, const Vec3* vec);

void fn_801AF40C(char* self) {
    Vec3 dst;
    if (*(int*)(self + 0x5A0) == 0) {
        char* p1 = (char*)Player__6CLevelCFi(*(void**)(self + 0x58), 0);
        const Vec3* p1Pos = (const Vec3*)(p1 + 0x48);
        char* p2 = (char*)Player__6CLevelCFi(*(void**)(self + 0x58), 0);

        Vec3 diff = *(const Vec3*)(p2 + 0x48);
        const Vec3* myPos = (const Vec3*)(self + 0x48);
        diff.x -= myPos->x;
        diff.y -= myPos->y;
        diff.z -= myPos->z;

        float scale = lbl_80281568;
        dst.x = diff.x * scale + p1Pos->x;
        dst.y = p1Pos->y;
        dst.z = diff.z * scale + p1Pos->z;
    } else {
        const Vec3* myPos = (const Vec3*)(self + 0x48);
        dst = *myPos;
        dst.x -= *(float*)(self + 0xC4);
        dst.y = lbl_8028156C;
        dst.z -= *(float*)(self + 0xCC);

        float sq = dst.z * dst.z + dst.x * dst.x;
        bool ok = (sq >= lbl_80281570);
        if (ok) {
            float inv = x_1oversqrt__Ff(sq);
            dst.x *= inv;
            dst.z *= inv;
        }

        float mult = lbl_80281574;
        dst.x *= mult;
        dst.y *= mult;
        dst.z *= mult;

        dst.x += myPos->x;
        dst.y += myPos->y;
        dst.z += myPos->z;
        *(int*)(self + 0x5A0) = 0;
    }

    fn_801D3550(self + 0x53C, &dst);
    fn_801D3550(self + 0x558, &dst);
}
}
