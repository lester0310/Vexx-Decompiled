// Vexx (GJXP51) - Span Area 1: fn_80179a58
// Address: 0x80179A58 - 0x80179CA8 (size 0x250)
// Symbol: WallJumpFacing__13CPlayerObjectCF7vector3

struct vector3 {
    float x, y, z;
};

struct vec3i {
    int x, y, z;
};

extern "C" {
extern const float lbl_8027A620; // 0.0f
extern const float lbl_8027A624; // 1e-07f
extern const float lbl_8027A628; // 1e+06f
extern const float lbl_8027A62C; // 0.5f
extern const float lbl_8027A630; // 3.14159f

void fn_802516EC(vector3* out, const vector3* input);
float x_1oversqrt__Ff(float);
float x_atan2__Fff(float, float);

static inline void ReadNormal(vector3* dst, const vector3* target) {
    fn_802516EC(dst, target);
}

float WallJumpFacing__13CPlayerObjectCF7vector3(char* self, const vec3i target_v) {
    vector3 v, n, proj, twice;
    const vector3* target = (const vector3*)&target_v;
    vector3* d = &v;
    const vector3* src = (vector3*)(self + 2584);
    int xx = *(int*)(self + 2584);
    int yy = *(int*)&src->y;
    int zz = *(int*)&src->z;
    *(int*)&v.x = xx;
    *(int*)&d->y = yy;
    *(int*)&d->z = zz;

    v.y = lbl_8027A620;
    ReadNormal(&n, target);
    vector3* p = &n;
    float dot = v.x * n.x + d->y * n.y + d->z * n.z;
    proj.x = n.x * dot;
    proj.y = p->y * dot;
    proj.z = p->z * dot;
    twice.x = proj.x + proj.x;
    twice.y = proj.y + proj.y;
    twice.z = proj.z + proj.z;
    v.x -= twice.x;
    d->y -= twice.y;
    d->z -= twice.z;
    vector3* result = p;
    p = 0;
    float inv = 0.0f;
    float x = v.x;
    float y = d->y;
    float z = d->z;

    vector3* normal = d;
    d = 0;
    float sq = x * x + y * y + z * z;
    float eps = lbl_8027A624;
    if (sq >= eps) {
        inv = x_1oversqrt__Ff(sq);
        v.x *= inv;
        float ny = normal->y * inv;
        float nz = normal->z * inv;
        normal->y = ny;
        normal->z = nz;
    } else {
        float scale = lbl_8027A628;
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
    int ix = *(int*)&v.x;
    int iy = *(int*)&normal->y;
    int iz = *(int*)&normal->z;
    *(int*)&n.x = ix;
    *(int*)&result->y = iy;
    *(int*)&result->z = iz;

    // Interpolate from the target toward the normalized reflection.
    float half = lbl_8027A62C;
    float dx = n.x - target->x;
    float dy = n.y - target->y;
    float dz = n.z - target->z;
    n.x = dx * half;
    n.y = dy * half;
    n.z = dz * half;
    // Copy target words via the const by-value parameter so sched2 keeps
    // mem/s/u on the lwz loads, breaking their anti-deps on stack stores.
    vector3* mp = &proj;
    *(int*)&proj.x = target_v.x;
    *(int*)&mp->y = target_v.y;
    *(int*)&mp->z = target_v.z;
    proj.x += n.x;
    proj.y += n.y;
    proj.z += n.z;
    return x_atan2__Fff(proj.x, proj.z) + lbl_8027A630;
}
}
