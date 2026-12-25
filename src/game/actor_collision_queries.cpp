// Sphere sweeps, scaling and local collision queries.
struct QueryVector { float x, y, z; };
struct QueryActor {
    char field0[46];
    unsigned char active;
    char field2F[17];
    unsigned flags;
    char field44[20];
    void* level;
    char field5C[14];
    unsigned char scaled;
    char field6B[41];
    QueryVector scale;
    int fieldA0;
    void* geometry;
    int collisionFlag() const {
        int enabled = 1;
        if (!(flags & 128)) enabled = 0;
        return enabled;
    }
    int hasGeometry() const { return geometry ? 1 : 0; }
    int collidable() const {
        int result = 0;
        if (collisionFlag() && active && hasGeometry()) result = 1;
        return result;
    }
};
extern "C" {
extern const float lbl_80267C78, lbl_80267C7C;
int FindClosestBlockingCollisionFromSphere__18CCollisionGeometryCFR10CCollisionRC6CActorRC7vector3RC7vector3f(
    void*, void*, const QueryActor*, const QueryVector&, const QueryVector&, float);
int FindClosestBlockingCollisionFromSphere__18CCollisionGeometryCFR10CCollisionRC6CActorRC7vector3RC7vector3fUi(void*, void*, const QueryActor*, const QueryVector&, const QueryVector&, float, int);
void SetSourceAndTargetInfo__10CCollisionFPC6CActorPC6CActorRC7vector3RC7vector3(
    void*, const QueryActor*, const QueryActor*, const QueryVector&, const QueryVector&);
int FindClosestBlockingCollisionFromSphere__6CActorCFR10CCollisionRC7vector3RC7vector3f(
    const QueryActor* a, void* hit, const QueryVector& from, const QueryVector& to, float radius) {
    int found = 0;
    if (a->collidable() && a->hasGeometry()) {
        if (a->scaled & 1) radius *= lbl_80267C78 / a->scale.x;
        found = FindClosestBlockingCollisionFromSphere__18CCollisionGeometryCFR10CCollisionRC6CActorRC7vector3RC7vector3f(
            a->geometry, hit, a, from, to, radius);
        if (found) SetSourceAndTargetInfo__10CCollisionFPC6CActorPC6CActorRC7vector3RC7vector3(hit, 0, a, from, to);
    }
    return found;
}

int FindClosestBlockingCollisionFromSphere__6CActorCFR10CCollisionRC7vector3RC7vector3fUi(const QueryActor* a, void* hit, const QueryVector& from, const QueryVector& to, float radius, int option) {
    int found = 0;
    if (a->collidable() && a->hasGeometry()) {
        if (a->scaled & 1) radius *= lbl_80267C7C / a->scale.x;
        found = FindClosestBlockingCollisionFromSphere__18CCollisionGeometryCFR10CCollisionRC6CActorRC7vector3RC7vector3fUi(a->geometry, hit, a, from, to, radius, option);
        if (found) SetSourceAndTargetInfo__10CCollisionFPC6CActorPC6CActorRC7vector3RC7vector3(hit, 0, a, from, to);
    }
    return found;
}

void HandleScaleCollisions__6CLevelFR6CActorRC7vector3iPC6CActor(void*, QueryActor*, const QueryVector&, int, const QueryActor*);
void HandleScaleCollisions__6CActorFRC7vector3iPC6CActor(QueryActor* a, const QueryVector& scale, int mode, const QueryActor* other) {
    if (a->collidable() && a->hasGeometry())
        HandleScaleCollisions__6CLevelFR6CActorRC7vector3iPC6CActor(a->level, a, scale, mode, other);
}

QueryVector LocalPosition__6CActorCFRC7vector3(const QueryActor*, const QueryVector&);
QueryVector WorldPosition__6CActorCFRC7vector3(const QueryActor*, const QueryVector&);
int ClosestPartWhichIntersectsSphere__18CCollisionGeometryCFR7vector3RC7vector3fRC6CActorUi(void*, QueryVector&, const QueryVector&, const QueryActor*, float, int);
int ClosestPartWhichIntersectsSphere__6CActorCFR7vector3RC7vector3fUi(const QueryActor* a, QueryVector& out, const QueryVector& point, float radius, int option) {
    int result = -1;
    if (a->collidable() && a->geometry) {
        QueryVector local = LocalPosition__6CActorCFRC7vector3(a, point);
        result = ClosestPartWhichIntersectsSphere__18CCollisionGeometryCFR7vector3RC7vector3fRC6CActorUi(a->geometry, out, local, a, radius / a->scale.x, option);
    }
    if (result >= 0) out = WorldPosition__6CActorCFRC7vector3(a, out);
    return result;
}
}
