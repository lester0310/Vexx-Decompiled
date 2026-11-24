
struct Vec3 {
    float x, y, z;
};

struct RadiusHolder {
    int pad;
    float radius;
};

struct Entry40 {
    int m_00;
    RadiusHolder* m_04;
    int m_08;
    Vec3 m_0C;
    Vec3 m_18;
    int m_24;
};

struct Vec40 {
    void* allocator;
    Entry40* begin;
    Entry40* end;
};

extern "C" {
Vec3 WorldDirection__6CActorCFRC7vector3(const void* actor, const Vec3& dir);
int fn_800D3C0C(void* obj, void* arg1, const Vec3* origin, const Vec3* delta, int flags, float radius);

Entry40* fn_80167288(const Vec40* vec, void* arg1, const void* actor, const Vec3* pos, void* obj) {
    volatile char pad[8];
    Entry40* found = 0;
    Entry40* it = vec->begin;
    while (found == 0 && it != vec->end) {
        Vec3 delta = WorldDirection__6CActorCFRC7vector3(actor, it->m_0C);
        Vec3 endPt;
        Vec3* pEnd = &endPt;
        pEnd->x = delta.x + pos->x;
        pEnd->y = delta.y + pos->y;
        pEnd->z = delta.z + pos->z;

        delta.x = pEnd->x - it->m_18.x;
        delta.y = pEnd->y - it->m_18.y;
        delta.z = pEnd->z - it->m_18.z;

        if (fn_800D3C0C(obj, arg1, &it->m_18, &delta, 64, it->m_04->radius) != 0) {
            found = it;
        }
        it++;
    }
    return found;
}
}
