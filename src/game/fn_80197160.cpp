// NONMATCHING: 188/184 instructions (-16 bytes)
// BLOCKER: register-matrix
// NOTES: fn_80197160 | 0/46 | 184 | BLOCKED | class 4 register matrix: retail saves `r29..r31` (`stmw r29,0x1c`), compi

struct vector3 {
    float x;
    float y;
    float z;
};

extern "C" {
extern const float lbl_8027CEA8;
extern const float lbl_8031E400;

int FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(
    void* level, void* collision, void* actor, int mode,
    const vector3& from, const vector3& to, float radius);

int fn_80197160(void* self, const vector3& from, const vector3& to,
                void* collision) {
    int result = 0;
    void* level = *(void**)((char*)self + 0x58);
    if (FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(
            level, collision, self, 3, from, to, lbl_8027CEA8) != 0) {
        vector3 surface = *(const vector3*)((char*)collision + 0x24);
        float height = surface.y;
        if (height < lbl_8027CEA8)
            height = -height;
        bool blocking = height < lbl_8031E400;
        if (blocking)
            result = 1;
    }
    return result;
}
}
