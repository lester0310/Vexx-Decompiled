struct vector3 {
    float x, y, z;
};

extern "C" {
extern const float lbl_802810D8;
extern float lbl_802810DC;
extern const float lbl_802810E0;

char* Camera__15CCameraBehaviorCFv(void* self);
void SetPosition__6CActorFRC7vector3(void* self, const vector3& pos);
float x_1oversqrt__Ff(float);

void CalculateLineOfSight__23CMiniGameCameraBehaviorFv(char* self) {
    if (!Camera__15CCameraBehaviorCFv(self)) return;
    vector3 diff;
    vector3* d = &diff;
    SetPosition__6CActorFRC7vector3(self, *(vector3*)(Camera__15CCameraBehaviorCFv(self) + 72));
    vector3* normal = (vector3*)(self + 728);
    diff = *(vector3*)(self + 72);
    {
        char* target = Camera__15CCameraBehaviorCFv(self);
        vector3 targetPos;
        const vector3* src = (vector3*)(target + 1356);
        int x = *(int*)(target + 1356);
        int y = *(int*)&src->y;
        int z = *(int*)&src->z;
        *(int*)&targetPos.x = x;
        *(int*)&targetPos.y = y;
        *(int*)&targetPos.z = z;
        diff.x -= targetPos.x;
        d->y -= targetPos.y;
        d->z -= targetPos.z;
    }
    *normal = diff;
    *(float*)(self + 732) = lbl_802810D8;
    float inv = 0.0f;
    float x = *(float*)(self + 728);
    float y = normal->y;
    float z = normal->z;
    float sq = x * x + y * y + z * z;
    float eps = lbl_802810DC;
    if (sq >= eps) {
        inv = x_1oversqrt__Ff(sq);
        *(float*)(self + 728) *= inv;
        normal->y *= inv;
        normal->z *= inv;
    } else {
        float scale = lbl_802810E0;
        float sx = x * scale;
        float sy = y * scale;
        float sz = z * scale;
        float sq2 = sx * sx + sy * sy + sz * sz;
        if (sq2 >= eps) {
            inv = x_1oversqrt__Ff(sq2);
            *(float*)(self + 728) = sx * inv;
            normal->y = sy * inv;
            normal->z = sz * inv;
        }
    }

    char* target = Camera__15CCameraBehaviorCFv(self);
    vector3 pos;
    const vector3* src = (const vector3*)(target + 1356);
    int x1 = *(int*)(target + 1356);
    int y1 = *(int*)&src->y;
    int z1 = *(int*)&src->z;
    *(int*)&pos.y = y1;
    *(int*)&pos.z = z1;
    *(int*)&pos.x = x1;
    *(vector3*)(self + 780) = pos;
    *(int*)(self + 756) = 1;
}
}
