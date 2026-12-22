// Actor activation, timer state and collision geometry.
struct ActorTimers {float first, second, rate;};
struct CollisionGeometry { int flags; float radius; char data[16]; };
struct ActiveActor {
    char field0[46];
    unsigned char active;
    char field2F[21];
    int flags;
    char field48[92];
    CollisionGeometry* collision;
    char fieldA8[348];
    ActorTimers* timers;
    char field208[20];
    unsigned mask1, mask2;
    int hasTimers() {return timers ? 1 : 0;}
    int collides() {if (!(flags & 32)) return 0; return 1;}
    int emptyTimers() {return timers == 0;}
};
extern "C" {
extern const float lbl_80267C4C, lbl_80267C50;
void SuppressParticles__6CActorFi(ActiveActor*, int);
void AddTimers__6CActorFv(ActiveActor*);
void SetUpdateGridPlacement__6CActorFv(ActiveActor*);
void SetRenderGridPlacement__6CActorFv(ActiveActor*);
void SetActive__6CActorFi(ActiveActor* a, int active) {
    int old = a->active;
    a->active = active;
    if (active != old) {
        if (active) SuppressParticles__6CActorFi(a, 0);
        else SuppressParticles__6CActorFi(a, 1);
    }
    if (a->hasTimers()) {
        if (a->emptyTimers()) AddTimers__6CActorFv(a);
        a->timers->rate = !active ? lbl_80267C50 : lbl_80267C4C;
    }
    SetUpdateGridPlacement__6CActorFv(a);
    SetRenderGridPlacement__6CActorFv(a);
}
void* __nw__19CGameClassAllocatorUi(unsigned);
CollisionGeometry* __ct__18CCollisionGeometryFv(void*);
void __dt__18CCollisionGeometryFv(CollisionGeometry*, int);
void Clear__18CCollisionGeometryFv(CollisionGeometry*);
void AddSpherePart__18CCollisionGeometryFf(CollisionGeometry*, float);
void SetCollides__6CActorFi(ActiveActor*, int);
void RefreshWorldSphere__6CActorFv(ActiveActor*);
void SetCollision__6CActorFfi(ActiveActor* a, float radius, int sphere) {
    if (!a->collision) {
        CollisionGeometry* g = __ct__18CCollisionGeometryFv(__nw__19CGameClassAllocatorUi(sizeof(CollisionGeometry)));
        if (a->collision) __dt__18CCollisionGeometryFv(a->collision, 3);
        a->collision = g;
    }
    Clear__18CCollisionGeometryFv(a->collision);
    if (sphere) AddSpherePart__18CCollisionGeometryFf(a->collision, radius);
    a->collision->radius = radius;
    if ((a->mask1 | a->mask2) && !a->collides()) SetCollides__6CActorFi(a, 1);
    RefreshWorldSphere__6CActorFv(a);
}
}
