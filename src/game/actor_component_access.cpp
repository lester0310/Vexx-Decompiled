// Actor type hierarchy, transform refresh and component access
struct ActorType {
    const ActorType* parent;
};
struct ActorVector { float x, y, z; };
struct JoystickState {
    unsigned char active, multiple, inUse, reserved;
    int field4;
    int lastId;
};
struct RefreshMethod {
    short adjustment, reserved;
    void (*apply)(void*, void*);
};
struct ActorData {
    char field0[46];
    unsigned char field2E;
    char field2F[3];
    unsigned char dirty;
    char field33[13];
    unsigned flags;
    int field44;
    ActorVector position;
    char field54[40];
    ActorData* parent;
    char field80[20];
    char orientation[128];
    char* movement;
    char field118[48];
    char transform[184];
    void* health;
    int field204;
    void* associates;
    char* specialties;
    char field210[24];
    JoystickState* state;
    char field22C[52];
    char* methods;
};

extern "C" {
extern char lbl_802A62D0[];
extern ActorVector m_ZeroVector__6CActor;
void AddHealthInfo__6CActor(ActorData*);
void AddAssociates__6CActor(ActorData*);
void AddSpecialties__6CActor(ActorData*);

void* fn_800D221C() {
    return lbl_802A62D0;
}

int dynamic_cast_type_is_in_hierarchy__6CActorFPCQ26CActor22dynamic_cast_info_typePCQ26CActor22dynamic_cast_info_type(
    const ActorType* type, const ActorType* current) {
    return type == current || (current &&
        dynamic_cast_type_is_in_hierarchy__6CActorFPCQ26CActor22dynamic_cast_info_typePCQ26CActor22dynamic_cast_info_type(
            type, current->parent));
}

void* Refresh__6CActorCFv(ActorData* self) {
    if (self->dirty) {
        RefreshMethod* method = reinterpret_cast<RefreshMethod*>(self->methods + 776);
        char* object = reinterpret_cast<char*>(self) + method->adjustment;
        method->apply(object, self->parent ? Refresh__6CActorCFv(self->parent) : 0);
        self->dirty = 0;
    }
    return self->transform;
}

ActorVector* fn_800D22F4(ActorData* self) {
    return &self->position;
}

ActorVector* fn_800D22FC(ActorData* self) {
    ActorVector* value;
    if (self->movement) value = reinterpret_cast<ActorVector*>(self->movement + 28);
    else value = &m_ZeroVector__6CActor;
    return value;
}

void* fn_800D231C(ActorData* self) {
    if (!self->health) AddHealthInfo__6CActor(self);
    return self->health;
}

int fn_800D2358(ActorData* self, unsigned mask) {
    return (self->flags & mask) ? 1 : 0;
}

ActorVector fn_800D2370(const ActorData* self) {
    return self->position;
}

void* fn_800D2394(ActorData* self) {
    return self->orientation;
}

unsigned char fn_800D239C(const ActorData* self) {
    return self->field2E;
}

int fn_800D23A4() {
    return 1;
}

void* AddAssociatesIntermediate(ActorData* self) {
    if (!self->associates) AddAssociates__6CActor(self);
    return self->associates;
}

void* fn_800D23E8(ActorData* self) {
    if (!self->specialties) AddSpecialties__6CActor(self);
    return self->specialties;
}

int JoystickIsActive__6CActorCFv(const ActorData* self) {
    const JoystickState* state = self->state;
    int result = 0;
    if (state->active && !state->multiple) result = !state->inUse;
    return result;
}

int JoysticksAreActive__6CActorCFv(const ActorData* self) {
    return self->state->active && self->state->multiple;
}

int InUseJoysticksAreActive__6CActorCFv(const ActorData* self) {
    return self->state->active && self->state->inUse;
}

int GroundInfoIsActive__6CActorCFv(const ActorData* self) {
    const char* ground = *reinterpret_cast<char**>(self->specialties + 12);
    return *reinterpret_cast<const int*>(ground + 4);
}

int LastJoystickId__6CActorCFv(const ActorData* self) {
    if (self->state) return self->state->lastId;
    return 8;
}
}
