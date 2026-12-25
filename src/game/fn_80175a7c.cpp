struct Vec3 {
    float x, y, z;
};

extern "C" {
extern const float lbl_8027A4BC;
extern const struct Vec3 m_ZeroVector__6CActor;
float BounceBack__6CActorFR6CActorRC10CCollision(void*, void*, void*);
void AddPhysics__6CActorFv(void* self);

float BounceBack__13CPlayerObjectFR6CActorRC10CCollision(char* self, void* a1, char* a2) {
    float result = lbl_8027A4BC;
    if (!*(int*)(self + 2128)) {
        result = BounceBack__6CActorFR6CActorRC10CCollision(self, a1, a2);
    } else {
        int* m2;
        int* m = *(int**)(self + 324);
        // Keep the guarded reads distinct, as in player_swim_paddle.
        m2 = m;
        m = 0;
        m = m2;
        int v1 = 0;
        int isNull = (m == 0);
        if (!isNull)
            v1 = *m;
        int v2;
        if (v1 == 86 ||
            ((v2 = 0), (m = 0), (!isNull ? (v2 = *m2) : 0), (m = (int*)v1), v2 == 87)) {
            Vec3 normal, proj;
            Vec3* d = &normal;
            const Vec3* src = (Vec3*)(a2 + 36);
            int x = *(int*)(a2 + 36);
            int y = *(int*)&src->y;
            int z = *(int*)&src->z;
            *(int*)&normal.x = x;
            *(int*)&d->y = y;
            *(int*)&d->z = z;
            Vec3* n = d;
            d = 0;
            char* phys = *(char**)(self + 276);
            const Vec3* vel = phys ? (Vec3*)(phys + 28) : &m_ZeroVector__6CActor;
            float dot = vel->x * normal.x + vel->y * n->y + vel->z * n->z;
            if (dot < lbl_8027A4BC) {
                if (!*(char**)(self + 276))
                    AddPhysics__6CActorFv(self);
                proj.y = n->y * dot;
                proj.z = n->z * dot;
                proj.x = normal.x * dot;
                char* body = *(char**)(self + 276);
                Vec3* p = (Vec3*)(body + 28);
                *(float*)(body + 28) -= proj.x;
                p->y -= proj.y;
                p->z -= proj.z;
            }
            return BounceBack__6CActorFR6CActorRC10CCollision(self, a1, a2);
        }
    }
    return result;
}
}
