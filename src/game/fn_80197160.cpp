
struct vector3 {
    float x;
    float y;
    float z;
};

extern "C" {
extern float lbl_8027CEA8;
extern const float fPLAYER_MIN_WALL_SLOPE_NORMAL_Y;

int FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(
    void* level, void* collision, void* actor, int mode,
    const vector3& from, const vector3& to, float radius);

int fn_80197160(void* self, const vector3& from, const vector3& to,
                void* collision) {
    const float* zero=&lbl_8027CEA8;
    int result = 0;
    void* level = *(void**)((char*)self + 0x58);
    if (FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(
            level, collision, self, 3, from, to, *zero) != 0) {
        vector3 surface = *(const vector3*)((char*)collision + 0x24);
        float height = surface.y;
        if (height < *zero)
            height = -height;
        int blocking=0; if(height < fPLAYER_MIN_WALL_SLOPE_NORMAL_Y)blocking=1;
        if (blocking)
            result = 1;
    }
    return result;
}
}
