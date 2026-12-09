struct Vec3 {
    float x, y, z;
    void operator-=(const Vec3& o) { float ox = o.x, oy = o.y, oz = o.z; x -= ox; y -= oy; z -= oz; }
    void operator+=(const Vec3& o) { x += o.x; y += o.y; z += o.z; }
    void operator*=(float f) { x *= f; y *= f; z *= f; }
    float lengthSq() const { return x * x + y * y + z * z; }
};

extern "C" {
extern const float lbl_80281CF8;
extern const float lbl_80281CFC;
extern const float lbl_80281D00;

void* Player__6CLevelCFi(void* level, int index);
float x_1oversqrt__Ff(float);

void fn_801B2CF4(char* self) {
    Vec3 diff;
    char* player = (char*)Player__6CLevelCFi(*(void**)(self + 88), 0);
    Vec3* myPos = (Vec3*)(self + 72);
    diff = *(Vec3*)(player + 72);
    diff -= *myPos;
    diff.y = lbl_80281CFC;

    float sq = diff.lengthSq();
    bool cond = (sq >= lbl_80281D00);
    if (cond) {
        diff *= x_1oversqrt__Ff(sq);
    }

    float factor = *(float*)(self + 1652) * (*(float*)(self + 1636) * lbl_80281CF8);
    diff *= factor;
    *(Vec3*)(player + 284) += diff;
}
}
