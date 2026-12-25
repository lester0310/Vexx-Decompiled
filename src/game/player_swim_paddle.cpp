struct Vec3 {
    float x, y, z;
};

extern "C" {
extern const float lbl_8027A5C0;
extern const float lbl_8027A5C4;
extern const float lbl_8027A5C8;
extern const float lbl_8027A5CC;
extern const float lbl_8027A5D0;
extern const float lbl_8027A5D4;
extern const float lbl_8027A5D8;

void FaceNormal__10CCollisionCFv(Vec3*, void*);
void BackwardInWorld__6CActorCFv(Vec3*, void*);
float x_acos__Ff(float);
int FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(
    void*, void*, void*, int, void*, Vec3*, float);

int CheckForLeapingFromWaterToShore__13CPlayerObjectFRC10CCollision(char* self, char* collision) {
    char* object = *(char**)collision;
    int allowed = 1;
    if (object) {
        int flags = *(unsigned char*)(object + 25);
        int mask = flags & 32;
        allowed = !mask;
    }

    int stop = 0;
    // Keep the two mode reads separate, as in player_portal_check.
    int* m2;
    int* m = *(int**)(self + 0x144);
    int either = 0;
    m2 = m;
    int v1 = 0;
    int isNull = (m == 0);
    if (!isNull)
        v1 = *m2;
    int v2;
    if (v1 == 63 || ((v2 = 0), (m2 = 0), (!isNull ? (v2 = *m) : 0), (m2 = (int*)v1), v2 == 64))
        either = 1;
    {
        Vec3 a, b;
        if (!either || !allowed ||
            (FaceNormal__10CCollisionCFv(&a, collision), a.y < lbl_8027A5C0) ||
            (FaceNormal__10CCollisionCFv(&b, collision), b.y > lbl_8027A5C4))
            stop = 1;
    }
    if (stop) return 0;
    Vec3 back;
    BackwardInWorld__6CActorCFv(&back, self);
    Vec3* n = (Vec3*)(collision + 36);
    Vec3* v = &back;
    float dot = back.x * *(float*)(collision + 36) + v->y * n->y + v->z * n->z;
    float angle = x_acos__Ff(dot);
    if (!(lbl_8027A5C8 - angle < *(float*)(self + 976) * lbl_8027A5CC)) {
        Vec3 dir;
        Vec3* d = &dir;
        dir.x = lbl_8027A5D0;
        d->y = lbl_8027A5D4;
        d->z = lbl_8027A5D0;
        char hit[104];
        if (!FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(
                *(void**)(self + 88), hit, self, 3, self + 72, d, lbl_8027A5D8)) {
            *(int*)(self + 3144) = 1;
            typedef void (*VFn)(void*, int);
            char* table = *(char**)(self + 608);
            short adj = *(short*)(table + 608);
            VFn fn = *(VFn*)(table + 612);
            fn(self + adj, 72);
            return 1;
        }
    }
    return 0;
}
}
