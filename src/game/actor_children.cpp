// Actor parent links and child iteration
struct ChildActor;
struct SiblingLinks {
    ChildActor* next;
    ChildActor* previous;
};
struct ChildList;
struct ChildIterator {
    ChildActor* node;
    ChildList* list;
    ChildIterator(ChildActor* n, ChildList* l) { list = l; node = n; }
    int operator!=(const ChildIterator& other) const { return node != other.node ? 1 : 0; }
};
struct ChildList {
    ChildActor* first;
    ChildActor* last;
    int count;
    ChildIterator begin() { return ChildIterator(first, this); }
    ChildIterator end() { return ChildIterator(0, this); }
};
struct ActorMesh {
    int type;
    char fields[88];
    char* resource;
};
struct ChildGeometry {
    int field0;
    ActorMesh* mesh;
};
struct ActorPrefix { char state[32]; };
struct ChildActor : ActorPrefix, SiblingLinks {
    char fields[48];
    void* level;
    char field5C[32];
    ChildActor* parent;
    ChildActor* administrativeParent;
    ChildList children;
    ChildGeometry* geometry;
};

extern "C" {
void pushChild(ChildList*, ChildActor*);
ChildIterator eraseChild(ChildList*, ChildActor*, int, ...);
void SpawnActor__6CLevelFP6CActorP6CActor(void*, ChildActor*, ChildActor*);
void RemoveActor__6CLevelFP6CActor(void*, ChildActor*);

void AttachChild__6CActorFP6CActor(ChildActor* self, ChildActor* child) {
    pushChild(&self->children, child);
    child->parent = self;
}

void AttachAdministrativeChild__6CActorFP6CActor(ChildActor* self, ChildActor* child) {
    pushChild(&self->children, child);
    child->administrativeParent = self;
}

void DetachChild__6CActorFP6CActor(ChildActor* self, ChildActor* child) {
    eraseChild(&self->children, child, 0);
    child->administrativeParent = child->parent = 0;
}

void AddChild__6CActorFP6CActor(ChildActor* self, ChildActor* child) {
    if (self->level) SpawnActor__6CLevelFP6CActorP6CActor(self->level, child, self);
    else {
        pushChild(&self->children, child);
        child->parent = self;
    }
}

void fn_800D29F4(ChildActor* self, ChildActor* child) {
    if (self->level) RemoveActor__6CLevelFP6CActor(self->level, child);
    else {
        eraseChild(&self->children, child, 0);
        child->administrativeParent = child->parent = 0;
    }
}

ChildActor* fn_800D2A54(ChildActor* self, unsigned index) {
    ChildIterator it = self->children.begin();
    while (index && it != self->children.end()) {
        it.node = static_cast<SiblingLinks*>(it.node)->next;
        --index;
    }
    return it.node;
}

void HandleHey__6CActorFR6CActorP6CActorPCcf(ChildActor*, ChildActor&, ChildActor*, const char*, float) {}

ActorMesh* Mesh__6CActorFv(ChildActor* self) {
    if (self->geometry) return self->geometry->mesh;
    return 0;
}

const ActorMesh* Mesh__6CActorCFv(const ChildActor* self) {
    return self->geometry ? self->geometry->mesh : 0;
}

void* Skeleton__6CActorCFv(ChildActor* self) {
    ChildGeometry* geometry = self->geometry;
    void* result = 0;
    ActorMesh* mesh = geometry ? geometry->mesh : 0;
    if (mesh && mesh->type == 2) {
        ActorMesh* current = self->geometry ? self->geometry->mesh : 0;
        result = current->resource + 80;
    }
    return result;
}

ChildActor* RootOwner__6CActorCFv(ChildActor* self) {
    while (self->parent) self = self->parent;
    return self;
}
}
