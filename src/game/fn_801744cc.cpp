struct vector3 {
    float x, y, z;
};

extern "C" {
extern const float lbl_8027A44C;

void Position__12CWallClimber(vector3*, void*);
void* Refresh__6CActorCFv(void*);

vector3 GetPositionBetweenClimbers__13CPlayerObjectFv(char* self) {
    vector3 mid, sum, a, b, transformed;
    vector3* m = &mid;
    Position__12CWallClimber(&a, *(void**)(self + 2484));
    Position__12CWallClimber(&b, *(void**)(self + 2488));
    sum.x = a.x + b.x;
    sum.y = a.y + b.y;
    sum.z = a.z + b.z;
    float half = lbl_8027A44C;
    mid.x = sum.x * half;
    mid.y = sum.y * half;
    mid.z = sum.z * half;
    if (self[50]) {
        char* table = *(char**)(self + 608);
        char* desc = table + 776;
        char* adjusted = self + *(short*)desc;
        void* parent = *(void**)(self + 124);
        void* refreshed = parent ? Refresh__6CActorCFv(parent) : 0;
        (*(void (**)(void*, void*))(desc + 4))(adjusted, refreshed);
        self[50] = 0;
    }

    char* matrix = self + 328;
    vector3* offset = (vector3*)(self + 14316);
    vector3* pos = (vector3*)(self + 72);
    float fx = *(float*)(self + 14316);
    float fy = offset->y;
    float fz = offset->z;
    transformed.x = *(float*)(self + 328) * fx + *(float*)(matrix + 0x10) * fy + *(float*)(matrix + 0x20) * fz + *(float*)(matrix + 0x30);
    transformed.y = *(float*)(matrix + 0x04) * fx + *(float*)(matrix + 0x14) * fy + *(float*)(matrix + 0x24) * fz + *(float*)(matrix + 0x34);
    transformed.z = *(float*)(matrix + 0x08) * fx + *(float*)(matrix + 0x18) * fy + *(float*)(matrix + 0x28) * fz + *(float*)(matrix + 0x38);

    // Read all three midpoint components before reusing the first position.
    float ax = m->x + transformed.x;
    float ay = m->y + transformed.y;
    float az = m->z + transformed.z;
    a.x = ax;
    a.y = ay;
    a.z = az;
    sum.x = a.x - *(float*)(self + 72);
    sum.y = a.y - pos->y;
    sum.z = a.z - pos->z;
    return sum;
}
}
