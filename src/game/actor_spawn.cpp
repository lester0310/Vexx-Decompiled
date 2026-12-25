// Actor spawning and mesh hot point initialization.
struct SpawnActor;
struct SpawnVector {
    float x, y, z;
    void operator+=(const SpawnVector& v) { x += v.x; y += v.y; z += v.z; }
};
struct SpawnCallback {
    short offset, reserved;
    void (*invoke)(void*, SpawnActor*);
};
struct SpawnMethods {
    char field0[104];
    short eventOffset, reserved;
    void (*event)(void*, int, SpawnActor*, void*);
    char field70[584];
    SpawnCallback spawned, owner;
};
struct SpawnSpecialties { char field0[84]; const void* context; };
struct HotPointMethod {
    short offset, reserved;
    void (*invoke)(void*, void*, int);
};
struct SpawnMesh { char field0[88]; char* methods; };
struct SpawnGeometry { int field0; SpawnMesh* mesh; SpawnMesh* get() { return mesh; } };
struct SpawnType { char field0[72]; void* points; };
struct SpawnActor {
    char field0[72];
    SpawnVector position;
    int field54;
    void* level;
    char field5C[52];
    SpawnGeometry* geometry;
    char field94[360];
    SpawnType* type;
    char field200[12];
    SpawnSpecialties* specialties;
    char field210[80];
    SpawnMethods* methods;
    SpawnMesh* mesh() { if (geometry) return geometry->get(); return 0; }
};
extern "C" {
int Summarize__6CActorCFPci(void*, int value) { return value; }
extern const char lbl_80267608[];
const char* actorIdText() { return lbl_80267608; }
int ShouldCollideWith__6CActorCFRC6CActor() { return 1; }

SpawnVector WorldDirection__6CActorCFRC7vector3(SpawnActor*, const SpawnVector&);
SpawnActor* SpawnActor__6CLevelFPCvPCcPCcRC7vector3P6CActor(void*, const void*, const char*, const char*, const SpawnVector&, SpawnActor*);
SpawnActor* SpawnActor__6CActorFPCcPCcPC7vector3PC7vector3(SpawnActor* a, const char* type, const char* name,
                                                        const SpawnVector* local, const SpawnVector* world) {
    SpawnVector position = a->position;
    if (local) position += WorldDirection__6CActorCFRC7vector3(a, *local);
    if (world) position += *world;
    SpawnActor* result = SpawnActor__6CLevelFPCvPCcPCcRC7vector3P6CActor(a->level,
        a->specialties ? a->specialties->context : 0, type, name, position, 0);
    a->methods->spawned.invoke(reinterpret_cast<char*>(a) + a->methods->spawned.offset, result);
    return result;
}

struct SpawnAssociates { char field0[48]; char owner[12]; };
SpawnAssociates* AddAssociatesIntermediate(SpawnActor*);
int link__t8safe_ptr1Z6CActorP6CActor(void*, SpawnActor*);
void HandleSpawnedActor__6CActorFR6CActor(SpawnActor* a, SpawnActor* owner) {
    link__t8safe_ptr1Z6CActorP6CActor(AddAssociatesIntermediate(a)->owner, owner);
    a->methods->event(reinterpret_cast<char*>(a) + a->methods->eventOffset, 41, a, 0);
    owner->methods->owner.invoke(reinterpret_cast<char*>(owner) + owner->methods->owner.offset, a);
}
void HandleBeingSpawned__6CActorFR6CActor() {}

int HotPointCount__14CActorTypeInfoCFv(SpawnType*);
void CreateMeshHotPoints__6CActorFv(SpawnActor* a) {
    if (a->mesh() && a->type && a->type->points) {
        SpawnMesh* mesh = a->mesh();
        HotPointMethod* method = reinterpret_cast<HotPointMethod*>(mesh->methods + 216);
        method->invoke(reinterpret_cast<char*>(mesh) + method->offset, a->type->points,
                       HotPointCount__14CActorTypeInfoCFv(a->type));
    }
}
}
