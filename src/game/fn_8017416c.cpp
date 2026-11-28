// Vexx (GJXP51) - Span Area 1: fn_8017416c
// Address: 0x8017416C - 0x801744CC (size 0x360)

struct vector3 {
    float x, y, z;
};

struct matrix4 {
    float m[4][4];
};

extern "C" {
void* Refresh__6CActorCFv(void*);

static inline void DispatchRefresh(void* actor) {
    if (*(char*)((char*)actor + 50) != 0) {
        char* vtbl = *(char**)((char*)actor + 608);
        void* r = *(void**)((char*)actor + 124);
        void* refresh_obj = 0;
        if (r != 0) {
            refresh_obj = Refresh__6CActorCFv(r);
        }
        short off = *(short*)(vtbl + 776);
        char* adj = (char*)actor + off;
        (*(void (**)(void*, void*))(vtbl + 780))(adj, refresh_obj);
        *(char*)((char*)actor + 50) = 0;
    }
}

static inline void TransformPoint(vector3* out, const matrix4* mat, const vector3* pt) {
    float x = pt->x * mat->m[0][0] + pt->y * mat->m[1][0] + pt->z * mat->m[2][0] + mat->m[3][0];
    float y = pt->x * mat->m[0][1] + pt->y * mat->m[1][1] + pt->z * mat->m[2][1] + mat->m[3][1];
    float z = pt->x * mat->m[0][2] + pt->y * mat->m[1][2] + pt->z * mat->m[2][2] + mat->m[3][2];
    out->x = x;
    out->y = y;
    out->z = z;
}

void fn_8017416C(vector3* out, void* obj) {
    volatile float pad[4];
    (void)pad;

    void* a1 = *(void**)((char*)obj + 14340);
    DispatchRefresh(a1);

    const vector3* p1 = (const vector3*)((char*)obj + 14352);
    const matrix4* m1 = (const matrix4*)((char*)a1 + 328);
    vector3 v1;
    TransformPoint(&v1, m1, p1);

    void* a2 = *(void**)((char*)obj + 14344);
    DispatchRefresh(a2);

    const vector3* p2 = (const vector3*)((char*)obj + 14364);
    const matrix4* m2 = (const matrix4*)((char*)a2 + 328);
    vector3 v2;
    TransformPoint(&v2, m2, p2);

    vector3 mid;
    mid.x = (v1.x + v2.x) * 0.5f;
    mid.y = (v1.y + v2.y) * 0.5f;
    mid.z = (v1.z + v2.z) * 0.5f;

    DispatchRefresh(obj);

    const matrix4* m3 = (const matrix4*)((char*)obj + 328);
    vector3 v3;
    TransformPoint(&v3, m3, &mid);

    vector3 diff;
    diff.x = (mid.x + v3.x) - *(float*)((char*)obj + 72);
    diff.y = (mid.y + v3.y) - *(float*)((char*)obj + 76);
    diff.z = (mid.z + v3.z) - *(float*)((char*)obj + 80);

    *out = diff;
}
}
