// Actor grid registration, animation and material access.
struct PlacementLevel {
    char field0[28];
    void *collision, *update, *render;
};
struct PlacementMeshMethods {
    char field0[96];
    short offset, reserved;
    int (*query)(void*);
};
struct PlacementMesh {
    char field0[88];
    PlacementMeshMethods* methods;
};
struct PlacementGeometry {
    int field0;
    PlacementMesh* mesh;
    PlacementMesh* getMesh() { return mesh; }
};
struct PlacementDrawInfo { char field0[12]; void* changes; };
extern "C" const float lbl_80267CB0;
struct MaterialChange {
    int index;
    float value;
    MaterialChange() : index(0), value(lbl_80267CB0) {}
};
struct PlacementActor {
    char field0[40];
    unsigned char field28;
    char field29[5];
    unsigned char active;
    char field2F[17];
    unsigned flags;
    char field44[20];
    PlacementLevel* level;
    char field5C[32];
    void *parent, *field80;
    char field84[12];
    PlacementGeometry* geometry;
    char field94[16];
    void* collision;
    char fieldA8[316];
    PlacementDrawInfo* draw;
    char field1E8[20];
    char* type;
    char field200[44];
    void *collisionEntry, *renderEntry, *updateEntry;
    int hasCollision() const { return collision ? 1 : 0; }
    int hasDrawInfo() const { return draw ? 1 : 0; }
    int renderFlag() const {
        if (!(flags & 64)) return 0;
        return 1;
    }
    int renderable() const {
        int result = 0;
        if (renderFlag() && active) result = 1;
        return result;
    }
    PlacementMesh* mesh() const {
        if (geometry) return geometry->getMesh();
        return 0;
    }
};

extern "C" {
void RemoveActor__17CActorUpdateGridsFR6CActorRPCv(void*, PlacementActor*, void*&);
void RemoveActor__17CActorRenderGridsFR6CActorRPCv(void*, PlacementActor*, void*&);
void RemoveActor__20CActorCollisionGridsFR6CActorRPCv(void*, PlacementActor*, void*&);
void AddActor__17CActorRenderGridsFR6CActorRPCv(void*, PlacementActor*, void*&);
void AddActor__20CActorCollisionGridsFR6CActorRPCv(void*, PlacementActor*, void*&);
void SetRenderGridPlacement__6CActorFv(PlacementActor*);

void removeUpdateGrid(PlacementActor* a) {
    if (a->updateEntry) RemoveActor__17CActorUpdateGridsFR6CActorRPCv(a->level->update, a, a->updateEntry);
}
void RemoveRenderGridPlacement__6CActorFv(PlacementActor* a) {
    if (a->renderEntry) RemoveActor__17CActorRenderGridsFR6CActorRPCv(a->level->render, a, a->renderEntry);
}
void SetCollisionGridPlacement__6CActorFv(PlacementActor* a) {
    if (a->level && a->hasCollision())
        AddActor__20CActorCollisionGridsFR6CActorRPCv(a->level->collision, a, a->collisionEntry);
    else if (a->collisionEntry)
        RemoveActor__20CActorCollisionGridsFR6CActorRPCv(a->level->collision, a, a->collisionEntry);
}
void fn_800D6450(PlacementActor* a, int value) {
    a->field28 = value;
    SetRenderGridPlacement__6CActorFv(a);
}
void SetRenderGridPlacement__6CActorFv(PlacementActor* a) {
    if (a->level && a->renderable() && !a->parent && !a->field80)
        AddActor__17CActorRenderGridsFR6CActorRPCv(a->level->render, a, a->renderEntry);
    else if (a->renderEntry)
        RemoveActor__17CActorRenderGridsFR6CActorRPCv(a->level->render, a, a->renderEntry);
}
void fn_800D6524(PlacementActor* a) {
    if (a->collisionEntry) RemoveActor__20CActorCollisionGridsFR6CActorRPCv(a->level->collision, a, a->collisionEntry);
    if (a->renderEntry) RemoveActor__17CActorRenderGridsFR6CActorRPCv(a->level->render, a, a->renderEntry);
    if (a->updateEntry) RemoveActor__17CActorUpdateGridsFR6CActorRPCv(a->level->update, a, a->updateEntry);
}

extern const float lbl_80267CAC, lbl_80267CB8;
void SetAnimationMultiplier__9CGeometryFfi(PlacementGeometry*, float);
float AnimationMultiplier__9CGeometryCFv(PlacementGeometry*);
void setAnimationMultiplier(PlacementActor* a, float rate) {
    if (a->geometry) SetAnimationMultiplier__9CGeometryFfi(a->geometry, rate);
}
float AnimationMultiplier__6CActorCFv(const PlacementActor* a) {
    if (a->geometry) return AnimationMultiplier__9CGeometryCFv(a->geometry);
    return lbl_80267CAC;
}
int MaterialIndex__6CActorCFPCc(const PlacementActor* a) {
    PlacementMesh* mesh = a->geometry ? a->geometry->mesh : 0;
    if (!mesh) return -1;
    return mesh->methods->query(reinterpret_cast<char*>(mesh) + mesh->methods->offset);
}

MaterialChange* Find__16CMaterialChangesFi(void*, int);
void AddDrawInfo__6CActor(PlacementActor*);
void Add__14CActorDrawInfoFRC15CMaterialChange(PlacementDrawInfo*, const MaterialChange&);
void SetMaterialVisibility__6CActorFif(PlacementActor* a, int index, float value) {
    if (index < 0) return;
    int add = 1;
    if (a->hasDrawInfo() && a->draw->changes) {
        MaterialChange* change = Find__16CMaterialChangesFi(a->draw->changes, index);
        if (change) {
            change->value = value;
            add = 0;
        }
    }
    if (add) {
        if (!a->draw) AddDrawInfo__6CActor(a);
        MaterialChange change;
        change.index = index;
        change.value = value;
        Add__14CActorDrawInfoFRC15CMaterialChange(a->draw, change);
    }
}
void SetMaterialPlayAndHoldAtFrame__5CMeshFii(PlacementMesh*, int, void*);
void SetMaterialPlayAndHoldAtFrame__6CActorFii(PlacementActor* a, int index, void* value) {
    if (a->mesh()) SetMaterialPlayAndHoldAtFrame__5CMeshFii(a->mesh(), index, value);
}
float Strength__6CActorCFv() { return lbl_80267CB8; }
void SetStrength__6CActorFf() {}

struct PlacementValue { int fields[3]; };
extern PlacementValue lbl_80309F78;
extern int lbl_80309F84;
void fn_8023F274(PlacementValue*, int);
PlacementValue Color__6CActorCFv() {
    if (!lbl_80309F84) {
        fn_8023F274(&lbl_80309F78, 0);
        lbl_80309F84 = 1;
    }
    return lbl_80309F78;
}
void SetColor__6CActorFRC7fcolor3() {}
void* Bounds__6CActorCFv(PlacementActor* a) {
    void* result = 0;
    if (a->type) result = a->type + 188;
    return result;
}
}
