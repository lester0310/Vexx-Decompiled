struct vector3 {
    float x, y, z;
};

extern "C" {
extern const float lbl_8027A600;
extern const vector3 lbl_8031E458;

void WorldDirection__6CActorCFRC7vector3(void* out, void* actor, const vector3& v);

vector3* fn_80179508(vector3* out, char* self) {
    vector3 point;
    vector3* dst = &point;
    vector3 offset = *(vector3*)(self + 2724);
    vector3* start = (vector3*)(self + 2712);
    float scale = lbl_8027A600;

    // Preserve the intermediate component stores before scaling the offset.
    float ty = *(volatile float*)&offset.y;
    float tz = *(volatile float*)&offset.z;
    float tx = offset.x;
    float x = tx - start->x;
    *(volatile float*)&offset.x = x;
    float y = ty - *(volatile float*)&start->y;
    *(volatile float*)&offset.y = y;
    float z = tz - *(volatile float*)&start->z;
    *(volatile float*)&offset.x = x * scale;
    *(volatile float*)&offset.y = y * scale;
    *(volatile float*)&offset.z = z * scale;

    int ix = *(int*)(self + 2712);
    int iz = *(volatile int*)&start->z;
    int iy = *(volatile int*)&start->y;
    *(volatile int*)&point.x = ix;
    *(int*)&dst->y = iy;
    *(int*)&dst->z = iz;
    point.x += offset.x;
    dst->y += offset.y;
    dst->z += offset.z;

    vector3 worldDir;
    WorldDirection__6CActorCFRC7vector3(&worldDir, self, lbl_8031E458);

    char* anchor = *(char**)(self + 2704);
    vector3* position = (vector3*)(anchor + 72);

    point.x += position->x;
    dst->y += position->y;
    dst->z += position->z;

    point.x += worldDir.x;
    dst->y += worldDir.y;
    dst->z += worldDir.z;

    *out = *dst;
    return out;
}
}
