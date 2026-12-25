struct Vec3 {
    float x, y, z;
};

extern "C" {
int HasAnyModeFlags__6CActorCFi(void*, int);
void ForwardInWorld__6CActorCFv(Vec3*, void*);
float x_sqrt__Ff(float);
int FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(
    void*, void*, void*, int, Vec3*, Vec3*, float);
int SurfaceIsWall__13CPlayerObjectCF7vector3(void*, Vec3*);
void AddPhysics__6CActorFv(void*);

void UpdateBattleCamTargets__13CPlayerObjectFv(char* self) {
    int ok = 0;
    if (HasAnyModeFlags__6CActorCFi(self, 0x40000)) {
        char hit[104];
        Vec3 pos;
        Vec3 dir;
        pos = *(Vec3*)(self + 72);
        ForwardInWorld__6CActorCFv(&dir, self);
        float radius = 0.5f;
        float length = x_sqrt__Ff(dir.x * dir.x + dir.y * dir.y + dir.z * dir.z);
        float scale = length > 0.0f ? radius / length : 0.0f;
        dir.x *= scale;
        dir.y *= scale;
        dir.z *= scale;
        Vec3* p = &pos;
        Vec3* d = &dir;
        float zero = 0.0f;
        if (!FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(
                *(void**)(self + 88), hit, self, 3, p, d, zero)) {
            pos = *(Vec3*)(self + 72);
            pos.x += dir.x;
            pos.y += dir.y;
            pos.z += dir.z;
            d->y = -1.5f;
            dir.x = zero;
            d->z = zero;
            if (FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(
                    *(void**)(self + 88), hit, self, 3, p, d, zero)) {
                Vec3 normal = *(Vec3*)(hit + 36);
                if (!SurfaceIsWall__13CPlayerObjectCF7vector3(self, &normal)) goto done;
            }
            ok = 1;
        }
    }
done:
    if (ok) {
        *(int*)(self + 2380) = 1;
        if (!*(void**)(self + 276)) AddPhysics__6CActorFv(self);
        char* physics = *(char**)(self + 276);
        Vec3* vel = (Vec3*)(physics + 28);
        vel->z = 0.0f;
        vel->y = 0.0f;
        *(float*)(physics + 28) = 0.0f;
    }
}
}
