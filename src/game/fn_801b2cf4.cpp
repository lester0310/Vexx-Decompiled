
struct Vec3 { float x, y, z; };

extern "C" {
extern const float lbl_80281CF8;
extern const float lbl_80281CFC;
extern const float lbl_80281D00;

void* Player__6CLevelCFi(void* level, int index);
float x_1oversqrt__Ff(float);

void fn_801B2CF4(char* self) {
    Vec3 diff;
    Vec3* pd = &diff;
    char* player = (char*)Player__6CLevelCFi(*(void**)(self + 88), 0);
    *pd = *(Vec3*)(player + 72);
    Vec3* myPos = (Vec3*)(self + 72);
    pd->x -= myPos->x;
    float pad = lbl_80281CFC;
    pd->y -= myPos->y;
    pd->z -= myPos->z;
    ((float*)pd)[3] = pad;

    float sq = pd->x * pd->x + pd->y * pd->y + pd->z * pd->z;
    bool cond = (sq >= lbl_80281D00);
    if (cond) {
        float inv = x_1oversqrt__Ff(sq);
        pd->x *= inv;
        pd->y *= inv;
        pd->z *= inv;
    }

    float factor = *(float*)(self + 1652) * (*(float*)(self + 1636) * lbl_80281CF8);
    pd->x *= factor;
    pd->y *= factor;
    pd->z *= factor;

    *(float*)(player + 284) += pd->x;
    *(float*)(player + 288) += pd->y;
    *(float*)(player + 292) += pd->z;
}
}
