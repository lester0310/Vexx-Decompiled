struct vector3 {
    float x, y, z;
};

extern "C" {
extern const float lbl_802810E4;
extern const float lbl_802810E8;
extern const float lbl_802810EC;
extern const float lbl_802810F0;
extern const float lbl_802810F4;
char* Camera__15CCameraBehaviorCFv(char*);
float x_sqrt__Ff(float);
float x_1oversqrt__Ff(float);
void SetPosition__6CActorFRC7vector3(void*, const vector3*);

void AdjustLineOfSight__23CMiniGameCameraBehaviorFv(char* self) {
    if (!*(int*)(self + 752)) return;
    vector3 v, temp, dir, step, pos;
    vector3* d = &v;
    vector3* src = (vector3*)(self + 72);
    int ix = *(int*)(self + 72);
    int iy = *(int*)&src->y;
    int iz = *(int*)&src->z;
    *(int*)&v.x = ix;
    *(int*)&d->y = iy;
    *(int*)&d->z = iz;
    vector3* origin = src;
    src = 0;
    char* target = Camera__15CCameraBehaviorCFv(self);
    vector3* other = (vector3*)(target + 1356);
    int tx = *(int*)(target + 1356);
    int ty = *(int*)&other->y;
    int tz = *(int*)&other->z;
    *(int*)&temp.x = tx;
    *(int*)&temp.y = ty;
    *(int*)&temp.z = tz;
    v.x -= temp.x;
    d->y -= temp.y;
    d->z -= temp.z;
    v.y = lbl_802810E4;
    float distance = x_sqrt__Ff(v.x * v.x + d->y * d->y + d->z * d->z);
    float inv = 0.0f;
    float x = v.x;
    float y = d->y;
    float z = d->z;

    vector3* normal = d;
    d = 0;
    float sq = x * x + y * y + z * z;
    float eps = lbl_802810E8;
    if (sq >= eps) {
        inv = x_1oversqrt__Ff(sq);
        v.x *= inv;
        float ny = normal->y * inv;
        float nz = normal->z * inv;
        normal->y = ny;
        normal->z = nz;
    } else {
        float scale = lbl_802810EC;
        float sx = x * scale;
        float sy = y * scale;
        float sz = z * scale;
        float sq2 = sx * sx + sy * sy + sz * sz;
        if (sq2 >= eps) {
            inv = x_1oversqrt__Ff(sq2);
            v.x = sx * inv;
            normal->y = sy * inv;
            normal->z = sz * inv;
        }
    }

    float zero = lbl_802810E4;
    dir.x = zero;
    dir.y = zero;
    dir.z = lbl_802810F0;
    if (*(int*)(self + 752) == 1) {
        vector3* source = (vector3*)(self + 728);
        int a = *(int*)(self + 728);
        int b = *(int*)&source->y;
        int c = *(int*)&source->z;
        *(int*)&dir.x = a;
        *(int*)&dir.y = b;
        *(int*)&dir.z = c;
    }
    // Keep the direction snapshot separate from the optional override.
    do {} while (0);
    int i2x = *(int*)&dir.x;
    int i2y = *(int*)&dir.y;
    int i2z = *(int*)&dir.z;
    *(int*)&temp.x = i2x;
    *(int*)&temp.y = i2y;
    *(int*)&temp.z = i2z;
    float limit = lbl_802810E4;
    float dot = v.x * temp.x + normal->y * temp.y + normal->z * temp.z;
    if (dot == limit) return;

    // Copy all three components back before interpolating.
    vector3* q = &temp;
    vector3* r = &dir;
    int dx = *(int*)&temp.x;
    int dy = *(int*)&q->y;
    int dz = *(int*)&q->z;
    *(int*)&dir.x = dx;
    *(int*)&r->y = dy;
    *(int*)&r->z = dz;
    float half = lbl_802810F4;
    float dx1 = dir.x - v.x;
    float dy1 = dir.y - normal->y;
    float dz1 = dir.z - normal->z;
    dir.x = dx1 * half;
    dir.y = dy1 * half;
    dir.z = dz1 * half;
    vector3* out = &step;
    int x2 = *(int*)&v.x;
    int y2 = *(int*)&normal->y;
    int z2 = *(int*)&normal->z;
    *(int*)&step.x = x2;
    *(int*)&out->y = y2;
    *(int*)&out->z = z2;
    step.x += dir.x;
    step.y += dir.y;
    step.z += dir.z;
    float len = x_sqrt__Ff(step.x * step.x + step.y * step.y + step.z * step.z);
    if (len > limit) len = distance / len;
    else len = lbl_802810E4;
    float scale = len;
    step.x *= scale;
    step.y *= scale;
    step.z *= scale;
    char* anchor = Camera__15CCameraBehaviorCFv(self);
    vector3* source = (vector3*)(anchor + 1356);
    int a = *(int*)(anchor + 1356);
    int b = *(int*)&source->y;
    int c = *(int*)&source->z;
    *(int*)&pos.x = a;
    *(int*)&pos.y = b;
    *(int*)&pos.z = c;
    pos.x += step.x;
    pos.z += step.z;
    pos.y = origin->y;
    SetPosition__6CActorFRC7vector3(self, &pos);
}
}
