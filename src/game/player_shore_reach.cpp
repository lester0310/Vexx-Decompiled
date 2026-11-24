struct vector3 {
    float x, y, z;
};

extern "C" {
extern const float lbl_8027A600;
extern const vector3 lbl_8031E458;

void WorldDirection__6CActorCFRC7vector3(void* out, void* actor, const vector3& v);

void fn_80179508(vector3* out, char* self) {
    vector3 v24 = *(vector3*)(self + 2724);
    vector3* p2712 = (vector3*)(self + 2712);
    float scale = lbl_8027A600;

    v24.x = (v24.x - p2712->x) * scale;
    v24.y = (v24.y - p2712->y) * scale;
    v24.z = (v24.z - p2712->z) * scale;

    vector3 v8 = *p2712;
    v8.x += v24.x;
    v8.y += v24.y;
    v8.z += v24.z;

    vector3 v40;
    WorldDirection__6CActorCFRC7vector3(&v40, self, lbl_8031E458);

    char* p2704 = *(char**)(self + 2704);
    vector3* p72 = (vector3*)(p2704 + 72);

    v8.x += p72->x;
    v8.y += p72->y;
    v8.z += p72->z;

    v8.x += v40.x;
    v8.y += v40.y;
    v8.z += v40.z;

    *out = v8;
}
}
