// Collision, update and render grid traversal.
struct GridActor {
    char field0[24];
    GridActor* next;
    GridActor** renderLink() { return this ? &next : 0; }
};
struct ActorGrid {
    char field0[24];
    GridActor** cells;
    int field1C;
    float radius;
};
struct GridAllocator { GridAllocator() {} };
struct GridSet {
    int allocator;
    ActorGrid** begin;
    ActorGrid** end;
    ActorGrid** capacity;
    void* context;
    GridActor* overflow;
    ActorGrid* const& at(unsigned index) const { return begin[index]; }
    GridActor** cell(unsigned key) {
        unsigned grid = (key >> 24) - 1;
        return at(grid)->cells + (key & 0xffffff);
    }
};
struct GridResults { GridActor **begin, **current, **end; };

extern "C" {
void eraseCollision(GridActor**, GridActor*);
void eraseRender(GridActor**, GridActor*);
void fn_8023F85C(GridActor**, GridActor*);
void fn_8023F99C(GridSet*, const GridAllocator&);

void RemoveActor__20CActorCollisionGridsFR6CActorRPCv(GridSet* grids, GridActor* actor, void*& entry) {
    if (entry && grids->context) {
        eraseCollision(grids->cell(reinterpret_cast<unsigned>(entry)), actor);
        entry = 0;
    }
}

void fn_800D7084(ActorGrid*, GridResults*, const void*, void* options);
void fn_800D8D38(GridSet* grids, GridResults* results, const void* bounds, void* options) {
    ActorGrid** end = grids->end;
    for (ActorGrid** it = grids->begin; it != end; ++it)
        fn_800D7084(*it, results, bounds, options);
}

void fn_800D739C(ActorGrid*, GridResults*, const void*, void* options);
void fn_800D8D98(GridSet* grids, GridResults* results, const void* bounds, void* options) {
    ActorGrid** end = grids->end;
    for (ActorGrid** it = grids->begin; it != end; ++it)
        fn_800D739C(*it, results, bounds, options);
}

void RemoveActor__17CActorUpdateGridsFR6CActorRPCv(GridSet* grids, GridActor* actor, void*& entry) {
    if (entry && grids->context) {
        fn_8023F85C(grids->cell(reinterpret_cast<unsigned>(entry)), actor);
        entry = 0;
    }
}

void fn_800D7630(ActorGrid*, GridResults*, const void*);
void fn_800D8E60(GridSet* grids, GridResults* results, const void* bounds) {
    ActorGrid** end = grids->end;
    for (ActorGrid** it = grids->begin; it != end; ++it)
        fn_800D7630(*it, results, bounds);
}

GridSet* fn_800D8EB8(GridSet* grids, void* context) {
    fn_8023F99C(grids, GridAllocator());
    grids->context = context;
    grids->overflow = 0;
    return grids;
}

void RemoveActor__17CActorRenderGridsFR6CActorRPCv(GridSet* grids, GridActor* actor, void*& entry) {
    if (entry && grids->context) {
        unsigned key = reinterpret_cast<unsigned>(entry);
        if (key == 0x7fffffff) eraseRender(&grids->overflow, actor);
        else eraseRender(grids->cell(key), actor);
        entry = 0;
    }
}

void fn_800D7B8C(ActorGrid*, GridResults*, const void*, void* options);
void fn_800D8F80(GridSet* grids, GridResults* results, const void* bounds, void* options) {
    ActorGrid** end = grids->end;
    for (ActorGrid** it = grids->begin; it != end; ++it)
        fn_800D7B8C(*it, results, bounds, options);
}

void fn_800D7F0C(ActorGrid*, GridResults*, const void*, void* options);
void fn_800D8FE0(GridSet* grids, GridResults* results, const void* bounds, void* options) {
    ActorGrid** end = grids->end;
    for (ActorGrid** it = grids->begin; it != end; ++it)
        fn_800D7F0C(*it, results, bounds, options);
}

void InsertByRenderOrder__FR22CQuickVector_P6CActor_P6CActor(GridResults*, GridActor*);
extern void* _g_Game;
extern const char lbl_80267EAC[];
void LogWarning__5CGameFPCce(void*, const char*, ...);
void fn_800D9040(GridSet* grids, GridResults* results) {
    for (GridActor* actor = grids->overflow; actor; actor = *actor->renderLink()) {
        if (results->current < results->end) InsertByRenderOrder__FR22CQuickVector_P6CActor_P6CActor(results, actor);
        else LogWarning__5CGameFPCce(_g_Game, lbl_80267EAC, results->end - results->begin);
    }
}
}
