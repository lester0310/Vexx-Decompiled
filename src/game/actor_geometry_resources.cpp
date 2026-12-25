// Actor creation and geometry resource lifecycle
struct GeometryPart {
    char state[32];
    unsigned char type;
};
struct GeometryParts {
    int allocator;
    GeometryPart** begin;
    GeometryPart** end;
    GeometryPart* const& at(unsigned i) const { return begin[i]; }
    int size() const { return end - begin; }
};
struct CollisionGeometry {
    char state[8];
    GeometryParts parts;
};
struct ActorGeometry {
    char state[36];
    int loaded;
};
struct GeometryActor {
    char state[50];
    unsigned char dirty;
    char field33[17];
    unsigned flags;
    char field48[72];
    ActorGeometry* geometry;
    char field94[16];
    CollisionGeometry* collision;
    char fieldA8[340];
    char* type;
    char field200[8];
    char* associates;
    char* specialties;
    int field210;
    char* following;
};

extern "C" {
void AddSpecialties__6CActor(GeometryActor*);
void SetHistoryItem__12CHistoryItemFUi(void*, void*);
void* __nw__FUi(unsigned);
void* __nw__19CGameClassAllocatorUi(unsigned);
void* __ct__6CActorFPCcPCcPCc_800BA2D4(void*, const char*, const char*, const char*);
void clear__Q25x_stdt4list2Zt8safe_ptr1Z6CActorZQ25x_stdt9allocator1Zt8safe_ptr1Z6CActor(void*);
void EndFollowingParticles__6CActorFv(GeometryActor*);
void* __opP6CActor__Ct8safe_ptr1Z6CActor(void*);
extern void (*lbl_802A6758)();
void UnloadGeometry__6CActorFv(GeometryActor*);
void RemoveComplexCollisionGeometry__6CActorFv(GeometryActor*);
ActorGeometry* __ct__9CGeometryFP6CActorPCcPC20CStreamFileNamesList(void*, GeometryActor*, const char*, void*);
void fn_800D18A0(GeometryActor*, ActorGeometry*);
int ResourcesAreLoaded__6CActorCFv(GeometryActor*);
const char* GeometryFileName__6CActorCFv(GeometryActor*);
void RemovePart__18CCollisionGeometryFi(CollisionGeometry*, int);
void RefreshCollisionGeometry__6CActorFv(GeometryActor*);
void RefreshWorldSphere__6CActorFv(GeometryActor*);
void* Mesh__6CActorFv(GeometryActor*);
void* Bounds__6CActorCFv(GeometryActor*);
void SetBounds__5CMeshFPC7vector3(void*, void*);
void AddComplexCollisionGeometry__6CActorFv(GeometryActor*);
int ActorCanSkipTurningCollisions__FRC6CActor(GeometryActor*);
void CreateMeshHotPoints__6CActorFv(GeometryActor*);
void CreateAnimationTransitions__6CActorFv(GeometryActor*);
void LoadMorphExpressions__6CActorFv(GeometryActor*);
void fn_800D6524(GeometryActor*);
void SetGridPlacements__6CActorFv(GeometryActor*);

void setDefaultHistory(GeometryActor* self, void* history) {
    if (!self->specialties) AddSpecialties__6CActor(self);
    SetHistoryItem__12CHistoryItemFUi(self->specialties + 24, history);
}

void* Make__6CActorFPCcPCcPCc(const char* a, const char* b, const char* c) {
    return __ct__6CActorFPCcPCcPCc_800BA2D4(__nw__FUi(616), a, b, c);
}

void HandlePortalCrossed__6CActorFP7CPortalP6CActor(GeometryActor* self, void*, void*) {
    int hasAssociates = self->associates ? 1 : 0;
    if (hasAssociates)
        clear__Q25x_stdt4list2Zt8safe_ptr1Z6CActorZQ25x_stdt9allocator1Zt8safe_ptr1Z6CActor(self->associates + 60);
}

void HandleImpendingPortalCrossing__6CActorFP7CPortal(GeometryActor* self) {
    EndFollowingParticles__6CActorFv(self);
}

void* DrivingMachinePart__6CActorCFv(GeometryActor* self) {
    if (self->following) return __opP6CActor__Ct8safe_ptr1Z6CActor(self->following + 4);
    return 0;
}

void LoadGeometry__6CActorFPCci(GeometryActor* self, const char* name, int wait) {
    if (!name || !*name) return;
    UnloadGeometry__6CActorFv(self);
    char* options = self->type ? self->type + 76 : 0;
    fn_800D18A0(self, __ct__9CGeometryFP6CActorPCcPC20CStreamFileNamesList(__nw__19CGameClassAllocatorUi(56), self, name, options));
    if (wait)
        while (!ResourcesAreLoaded__6CActorCFv(self)) lbl_802A6758();
}

void UnloadGeometry__6CActorFv(GeometryActor* self) {
    if (self->geometry) {
        RemoveComplexCollisionGeometry__6CActorFv(self);
        fn_800D18A0(self, 0);
    }
}

int ResourcesAreLoaded__6CActorCFv(GeometryActor* self) {
    if (self->geometry) return self->geometry->loaded;
    return !*GeometryFileName__6CActorCFv(self);
}

void RemoveComplexCollisionGeometry__6CActorFv(GeometryActor* self) {
    int hasCollision = self->collision ? 1 : 0;
    if (hasCollision) {
        for (int i = self->collision->parts.size() - 1; i >= 0; --i)
            if (self->collision->parts.at(i)->type == 4) RemovePart__18CCollisionGeometryFi(self->collision, i);
        RefreshCollisionGeometry__6CActorFv(self);
        RefreshWorldSphere__6CActorFv(self);
    }
}

void HandleMeshLoaded__6CActorFP9CGeometry(GeometryActor* self, ActorGeometry* geometry) {
    fn_800D18A0(self, geometry);
    if (Mesh__6CActorFv(self)) {
        void* resource = Bounds__6CActorCFv(self);
        if (resource) SetBounds__5CMeshFPC7vector3(Mesh__6CActorFv(self), resource);
    }
    AddComplexCollisionGeometry__6CActorFv(self);
    if (ActorCanSkipTurningCollisions__FRC6CActor(self)) self->flags |= 4;
    CreateMeshHotPoints__6CActorFv(self);
}

void HandleAnimationsLoaded__6CActorFP9CGeometry(GeometryActor* self, ActorGeometry* geometry) {
    fn_800D18A0(self, geometry);
    CreateAnimationTransitions__6CActorFv(self);
    LoadMorphExpressions__6CActorFv(self);
}

void HandleAllResourcesLoaded__6CActorFP9CGeometry(GeometryActor* self, ActorGeometry* geometry) {
    fn_800D18A0(self, geometry);
    fn_800D6524(self);
    RefreshCollisionGeometry__6CActorFv(self);
    RefreshWorldSphere__6CActorFv(self);
    SetGridPlacements__6CActorFv(self);
}

void ForceRefresh__6CActorFv(GeometryActor* self) {
    self->dirty |= 15;
}
}
