

#include "game/player.hpp"

extern "C" {
void FaceNormal__10CCollisionCFv(vector3*, const CCollision*);
extern const float lbl_8027A5C0;
extern const float lbl_8027A5C4;
extern const float lbl_8027A5C8;
extern const float lbl_8027A5CC;
extern const float lbl_8027A5D0;
extern const float lbl_8027A5D4;
extern const float lbl_8027A5D8;

float x_acos__Ff(float);
int FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(
    void*, void*, void*, int, const void*, vector3*, float);

}

int CPlayerObject::CheckForLeapingFromWaterToShore(const CCollision& collision) {
    char* object = *(char**)&collision;
    int allowed = 1;
    if (object) {
        int flags = *(unsigned char*)(object + 25);
        int mask = flags & 32;
        allowed = !mask;
    }

    int stop = 0;
    // Keep the two mode reads separate, as in player_portal_check.
    int* m2;
    CActorMode* m = m_mode.Get();
    int either = 0;
    m2 = reinterpret_cast<int*>(m);
    int v1 = 0;
    int isNull = (m == 0);
    if (!isNull)
        v1 = *m2;
    int v2;
    if (v1 == 63 || ((v2 = 0), (m2 = 0), (!isNull ? (v2 = m->m_current) : 0), (m2 = (int*)v1), v2 == 64))
        either = 1;
    {
        vector3 a, b;
        if (!either || !allowed ||
            (FaceNormal__10CCollisionCFv(&a, &collision), a.y < lbl_8027A5C0) ||
            (FaceNormal__10CCollisionCFv(&b, &collision), b.y > lbl_8027A5C4))
            stop = 1;
    }
    if (stop) return 0;
    vector3 back = BackwardInWorld();
    const vector3* n = &collision.m_contact.m_normal;
    vector3* v = &back;
    float dot = back.x * collision.m_contact.m_normal.x + v->y * n->y + v->z * n->z;
    float angle = x_acos__Ff(dot);
    if (!(lbl_8027A5C8 - angle < m_parameters.unknown976[0] * lbl_8027A5CC)) {
        vector3 dir;
        vector3* d = &dir;
        dir.x = lbl_8027A5D0;
        d->y = lbl_8027A5D4;
        d->z = lbl_8027A5D0;
        char hit[104];
        if (!FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(
                m_level, hit, this, 3, &m_position, d, lbl_8027A5D8)) {
            unknown3144 = 1;
            SetMode(72);
            return 1;
        }
    }
    return 0;
}
