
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
int FindClosestBlockingCollisionFromSphere__6CActorCFR10CCollisionRC7vector3RC7vector3fUi(void* obj, void* arg1, const Vec3* origin, const Vec3* delta, int flags, float radius);

Entry40* FindAttack__20CRecentPlayerAttacksCFR10CCollisionRC6CActorRC7vector3RC6CActor(const Vec40* vec, void* arg1, const void* actor, const Vec3* pos, void* obj) {
    Entry40* found = 0;
    Entry40* it = vec->begin;
    while (found == 0 && it != vec->end) {
        Vec3 endPt;
        Vec3 delta = WorldDirection__6CActorCFRC7vector3(actor, it->m_0C);
        Vec3* pEnd = &endPt;
        endPt.x = delta.x + pos->x;
        endPt.y = delta.y + pos->y;
        endPt.z = delta.z + pos->z;

        const Vec3* origin = &it->m_18;
        float dx = pEnd->x - origin->x;
        float dy = pEnd->y - origin->y;
        float dz = pEnd->z - origin->z;
        delta.x = dx;
        delta.y = dy;
        delta.z = dz;

        if (FindClosestBlockingCollisionFromSphere__6CActorCFR10CCollisionRC7vector3RC7vector3fUi(obj, arg1, origin, &delta, 64, it->m_04->radius) != 0) {
            found = it;
        }
        it++;
    }
    return found;
}
}
