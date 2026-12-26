// Spring manager, 0x800ED4F4 - 0x800EE2F4.
// INFERRED: the file name, from the class.
struct Matrix4;
struct AnimationData { int id, first, last; float speed; int mode; float blend; int flags; };
struct Mesh {
    char field0[88];
    virtual void destroy();
    virtual void update(float seconds, float* from, float* to);
    virtual void render(const Matrix4& matrix, float alpha);
#define UNUSED4(n) virtual void n##0(); virtual void n##1(); virtual void n##2(); virtual void n##3();
    virtual void a0(); virtual void a1(); virtual void a2();
    virtual int materialIndex(int part);
    UNUSED4(b) UNUSED4(c)
    virtual void setAnimation(const AnimationData& data);
    virtual void d1(); virtual void d2(); virtual void d3();
    UNUSED4(e)
    virtual void f0(); virtual void f1();
    virtual void loadAnimations(const void* streams);
    virtual void f3();
    virtual void hotPoint(int index, Matrix4& result) const;
    virtual void collisionHotPoint(int index, Matrix4& result) const;
    virtual void bindMatrix(int index, Matrix4& result) const;
    virtual void boneMatrixAtTime(Matrix4& result, int bone, float time, int flags) const;
    UNUSED4(g) UNUSED4(h)
    virtual void g8();
    virtual void initializeOverrideTable() const;
    virtual void initializeOverride(int bone, void* callback, const Matrix4& matrix, void* context, int flags) const;
    virtual void deactivateOverride(int bone) const;
    virtual void activateOverride(int bone) const;
    virtual int isOverrideActive(int bone) const;
    virtual void forceMaterial(int material);
    virtual int material();
};
struct Parser;
extern "C" {
void __builtin_delete(void*);
}
struct Vector3 { float x, y, z; Vector3() {} Vector3(float a, float b, float c) : x(a), y(b), z(c) {} void set(float a, float b, float c) { x = a; y = b; z = c; } void clear() { x = y = z = 0.0f; } void add(const Vector3& v, float s) { set(x + v.x * s, y + v.y * s, z + v.z * s); } void add(const Vector3& v) { set(x + v.x, y + v.y, z + v.z); } };
struct Allocator { Allocator() {} };
struct GeometryHolder { void* field0; Mesh* mesh; };
struct ActorPhysics { char field0[28]; Vector3 velocity;  void setVelocity(const Vector3& value) { velocity = value; } };
struct ActorPassengers { char field0[32]; int count; };
struct Actor {
    char field0[41];
    signed char order;
    char field2A[8];
    unsigned char matrixDirty;
    unsigned options;
    char field38[16];
    Vector3 position;
    int field54;
    struct ActorLevel* level;
    char field5C[24];
    const char* name;
    int field78;
    Actor* parent;
    char field80[16];
    GeometryHolder* geometry;
    Vector3 size;
    char fieldA0[116];
    ActorPhysics* physics;
    int field118;
    Vector3 delta;
    char field128[96];
    float world[16];
    char field1C8[64];
    ActorPassengers* passengers;
    char field20C[84];
    const void* methods;
    inline void setVelocity(const Vector3& value);
    void setDelta(const Vector3& value) { delta = value; }
    int passengerCount() const { int count = 0; if (passengers) count = passengers->count; return count; }
    inline void refreshMatrix();
};
struct ActorCamera : Actor { int field264; int view[1]; };
struct ActorLevel { char field0[52]; Vector3 gravity; char field40[300]; ActorCamera* camera; };
struct SpringPoint {
    Vector3 position, velocity, force;
    float mass;
    int field28;
    void* operator new[](unsigned size);
    void addForce(const Vector3& v) { force.add(v); }
};
struct SpringSystem {
    Vector3 pull;
    float fieldC, field10;
    SpringPoint *first, *second, *current, *next;
    int count;
    void* springs;
    int springCount;
    const Vector3& position(int i) const { return current[i].position; }
    inline void connect();
    void setMass(int i, float mass) { if (mass < 0.0001f) first[i].mass = 0.0f; else first[i].mass = 1.0f / mass; }
    float mass(int i) const { return current[i].mass == 0.0f ? 0.0f : 1.0f / current[i].mass; }
    void setDamping(int i, float damping) { *(float*)&first[i].field28 = damping; }
    void setPosition(int i, Vector3 position) { first[i].position = position; }
    void setForce(int i, const Vector3& force) { current[i].force = force; }
};
struct SpringManager : Actor {
    int field264;
    SpringSystem system;
    float field298, field29C, field2A0, field2A4;
    int field2A8, field2AC;
    float field2B0, field2B4, field2B8;
    int field2BC;
    int list[2];
};
extern "C" {
Actor* __ct__6CActorFPCcPCcPCc_800BA2D4(Actor*, const char*, const char*, const char*);
void __dt__6CActorFv(Actor*, int);
void SetRendered__6CActorFi(Actor*, int);
void SetCollision__6CActorFfi(Actor*, float, int);
void SetCollides__6CActorFi(Actor*, int);
void Setup__6CActorFv(Actor*);
int ParseProperty__6CActorFR15CTextFileParser(Actor*, Parser*);
int GetProperty__15CTextFileParserFPvPC9CProperty(Parser*, void*, const void*);
void* __nw__FUi(unsigned);
void* __ct__Q25x_std102list_PQ214CSpringManager16CRegisteredActor_Q25x_std48allocator_PQ214CSpringManager16CRegisteredActor__FRCQ25x_std48allocator_PQ214CSpringManager16CRegisteredActor_(void*, const Allocator&);
extern const char __vt__12CScreenShake[], __vt__14CSpringManager[], __vt__11CVideoActor[], __vt__11CWaterActor[];
}
struct RegisteredActor { void* operator new(unsigned size) { return __nw__FUi(size); }
    Actor* actor; int point; float field8, fieldC;
    RegisteredActor(Actor* a, int p, float x, float y) : actor(a), point(p), field8(x), fieldC(y) {} };
struct RegisteredNode { RegisteredNode *next, *previous; RegisteredActor* value; };
extern "C" {
int empty__Q25x_std102list(void*);
void x_memcpy_pointer(void*, const void*, int);
float x_sqrt__Ff(float);
}
inline Vector3 operator-(const Vector3& a, const Vector3& b) { return Vector3(a.x - b.x, a.y - b.y, a.z - b.z); }
inline Vector3 operator*(const Vector3& a, float b) { return Vector3(a.x * b, a.y * b, a.z * b); }
struct RegisteredIt { RegisteredNode* node;
    bool operator!=(const RegisteredIt& other) const { return node != other.node; }
    RegisteredActor*& operator*() const { return node->value; }
    RegisteredIt& operator++() { node = node->next; return *this; } };
extern "C" {
void push_front__Q25x_std102list_PQ214CSpringManager16CRegisteredActor_Q25x_std48allocator_PQ214CSpringManager16CRegisteredActor__FRCPQ214CSpringManager16CRegisteredActor(void*, RegisteredActor* const*);
RegisteredIt begin__Q25x_std102list_PQ214CSpringManager16CRegisteredActor_Q25x_std48allocator_PQ214CSpringManager16CRegisteredActor__Fv(void*, ...);
RegisteredIt fn_80244F94(void*, ...);
RegisteredIt insert__Q25x_std102list_PQ214CSpringManager16CRegisteredActor_Q25x_std48allocator_PQ214CSpringManager16CRegisteredActor__FQ35x_std102list_PQ214CSpringManager16CRegisteredActor_Q25x_std48allocator_PQ214CSpringManager16CRegisteredActor__8iteratorRCPQ214CSpringManager16CRegisteredActor(void*, RegisteredIt, RegisteredActor* const*, ...);
void fn_80244FF0(void*, int);
void __dt__13CSpringSystemFv(SpringSystem*, int);
float x_atan2__Fff(float, float);
void fn_800EE864(SpringSystem*);
int size__Q25x_std102list(const void*);
void SetRotations__6CActorFRC7radian3(Actor*, const Vector3&);
void AddPhysics__6CActorFv(Actor*);
}
inline Vector3 operator/(const Vector3& a, float b) { return a * (1.0f / b); }
inline void Actor::setVelocity(const Vector3& value) { if (!physics) AddPhysics__6CActorFv(this); physics->setVelocity(value); }
inline void SpringSystem::connect() {
    fn_800EE864(this);
    x_memcpy_pointer(second, first, count * sizeof(SpringPoint));
}
extern "C" {
Actor* __ct__14CSpringManagerFPCcPCcPCc(SpringManager* self, const char* name, const char* a, const char* b);
void Initialize__14CSpringManagerFv(SpringManager* self);
void BuildChain__13CSpringSystemFi(SpringSystem* self, int count);
SpringSystem* __ct__13CSpringSystemFv(SpringSystem* self);

// Strings of the inline functions in x_debug.hpp.
extern const char lbl_80269D50[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_80269D7C[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_80269D98[] = "Filename not saved in release builds.";
extern const char lbl_80269DC0[] = "";
struct CProperty { const char* name; int type; int offset; const float* scale; };
extern const CProperty MemberProperties__14CSpringManager[] = {
    {"Damping", 13, 0x298, 0},
    {"DefDamp", 13, 0x2A0, 0},
    {"DefMass", 13, 0x2A4, 0},
    {"AnchorEnds", 13, 0x2A8, 0},
    {"GForce", 13, 0x29C, 0},
    {"ScaleTime", 13, 0x2B0, 0},
    {"SpringTension", 13, 0x2B4, 0},
    {"ObjectMassScale", 13, 0x2B8, 0},
    {0, 0, 0, 0},
};

// 0x800ED4F4 CSpringManager::SetupSprings
void SetupSprings__14CSpringManagerFv(SpringManager* self) {
    self->field2AC = 0;
    BuildChain__13CSpringSystemFi(&self->system, size__Q25x_std102list(self->list));
    RegisteredIt it;
    for (it = begin__Q25x_std102list_PQ214CSpringManager16CRegisteredActor_Q25x_std48allocator_PQ214CSpringManager16CRegisteredActor__Fv(self->list); it != fn_80244F94(self->list); ++it) {
        RegisteredActor* registered = *it;
        float mass = registered->fieldC;
        if (mass == -1.0f) mass = self->field2A4;
        self->system.setMass(registered->point, mass);
        float damping = (*it)->field8;
        if (damping == -1.0f) damping = self->field2A0;
        self->system.setDamping((*it)->point, damping);
        self->system.setPosition((*it)->point, (*it)->actor->position);
    }
    self->system.connect();
    self->system.fieldC = self->field298;
    self->system.pull = self->level->gravity * self->field29C / 60.0f;
    self->system.field10 = self->field2B4;
}

// 0x800ED738 CSpringManager::ApplyForcesToActors
static inline float pitchOf(const Vector3& v) { float flat = x_sqrt__Ff(v.x * v.x + v.z * v.z); return -x_atan2__Fff(v.y, flat); }
void ApplyForcesToActors__14CSpringManagerFv(SpringManager* self) {
    RegisteredIt it;
    for (it = begin__Q25x_std102list_PQ214CSpringManager16CRegisteredActor_Q25x_std48allocator_PQ214CSpringManager16CRegisteredActor__Fv(self->list); it != fn_80244F94(self->list); ++it) {
        Vector3 before, position, after, along;
        float pitch = 0.0f, yaw = 0.0f, flat;
        int neighbours = 0;
        unsigned point = (*it)->point;
        Actor* actor = (*it)->actor;
        position = self->system.position(point);
        actor->setDelta(position - actor->position);
        if (point) {
            before = self->system.position(point - 1);
            neighbours |= 1;
        }
        if (point + 1 < (unsigned)size__Q25x_std102list(self->list)) {
            after = self->system.position(point + 1);
            neighbours |= 2;
        }
        switch (neighbours) {
        case 1:
            along = position - before;
            pitch = pitchOf(along);
            yaw = -x_atan2__Fff(along.x, along.z);
            break;
        case 2:
            along = after - position;
            pitch = pitchOf(along);
            yaw = -x_atan2__Fff(along.x, along.z);
            break;
        case 3: {
            along = position - before;
            float pitchBefore = pitchOf(along);
            float yawBefore = x_atan2__Fff(along.x, along.z);
            along = after - position;
            float pitchAfter = pitchOf(along);
            float yawAfter = x_atan2__Fff(along.x, along.z);
            pitch = (pitchBefore + pitchAfter) / 2.0f;
            yaw = (-yawBefore - yawAfter) / 2.0f;
            break;
        }
        }
        Vector3 rotations(pitch, -yaw, 0.0f);
        SetRotations__6CActorFRC7radian3(actor, rotations);
        actor->setVelocity(Vector3(0.0f, 0.0f, 0.0f));
    }
}

// 0x800EDB64 CSpringManager::ApplyPassengerForcesToSprings
void ApplyPassengerForcesToSprings__14CSpringManagerFv(SpringManager* self) {
    RegisteredIt it;
    for (it = begin__Q25x_std102list_PQ214CSpringManager16CRegisteredActor_Q25x_std48allocator_PQ214CSpringManager16CRegisteredActor__Fv(self->list); it != fn_80244F94(self->list); ++it) {
        Actor* actor = (*it)->actor;
        Vector3 force;
        force.clear();
        unsigned point = (*it)->point;
        if (actor->passengerCount()) {
            float mass = self->system.mass(point);
            if (mass != 0.0f) {
                force.set(0.0f, -self->field2B8, 0.0f);
                if (point > 1) self->system.setForce(point - 2, force * 0.3f);
                if (point) self->system.setForce(point - 1, force * 0.7f);
                self->system.setForce(point, force);
                if (point < (unsigned)size__Q25x_std102list(self->list) - 1) self->system.setForce(point + 1, force * 0.7f);
                if (point < (unsigned)size__Q25x_std102list(self->list) - 2) self->system.setForce(point + 2, force * 0.3f);
            }
        }
    }
}

// String of the inline functions that wait for a resource.
extern const char lbl_80269ED8[] = "Blocking on an async load for CRC=%x.\n";

// 0x800EDE3C Make__14CSpringManagerFPCcPCcPCc
Actor* Make__14CSpringManagerFPCcPCcPCc(const char* name, const char* a, const char* b) {
    return __ct__14CSpringManagerFPCcPCcPCc((SpringManager*)__nw__FUi(728), name, a, b);
}

// 0x800EDE84 CSpringManager::CSpringManager
Actor* __ct__14CSpringManagerFPCcPCcPCc(SpringManager* self, const char* name, const char* a, const char* b) {
    __ct__6CActorFPCcPCcPCc_800BA2D4(self, name, a, b);
    self->methods = __vt__14CSpringManager;
    __ct__13CSpringSystemFv(&self->system);
    __ct__Q25x_std102list_PQ214CSpringManager16CRegisteredActor_Q25x_std48allocator_PQ214CSpringManager16CRegisteredActor__FRCQ25x_std48allocator_PQ214CSpringManager16CRegisteredActor_(self->list, Allocator());
    Initialize__14CSpringManagerFv(self);
    return self;
}

// 0x800EDEDC CSpringManager::~CSpringManager
void __dt__14CSpringManagerFv(SpringManager* self, int flags) {
    self->methods = __vt__14CSpringManager;
    RegisteredIt it;
    for (it = begin__Q25x_std102list_PQ214CSpringManager16CRegisteredActor_Q25x_std48allocator_PQ214CSpringManager16CRegisteredActor__Fv(self->list); it != fn_80244F94(self->list); ++it) __builtin_delete(*it);
    fn_80244FF0(self->list, 2);
    __dt__13CSpringSystemFv(&self->system, 2);
    __dt__6CActorFv(self, flags);
}

// 0x800EDFA0 CSpringManager::Initialize
void Initialize__14CSpringManagerFv(SpringManager* self) {
    SetRendered__6CActorFi(self, 0);
    self->options = 1024;
    SetCollision__6CActorFfi(self, 0.0f, 0);
    SetCollides__6CActorFi(self, 0);
    self->field2AC = 1;
    self->field2B0 = 2.0f;
    self->field2B4 = 5.0f;
    self->field2B8 = 1.0f;
    self->field2BC = 12;
    self->field298 = 0.0f;
    self->field2A0 = 0.0f;
    self->field2A4 = 0.0f;
    self->field2A8 = 0;
    self->field29C = 0.0f;
    self->field2B0 = 0.0f;
    self->field2B4 = 0.0f;
    self->field2B8 = 0.0f;
}

// 0x800EE030 CSpringManager::ParseProperty
bool ParseProperty__14CSpringManagerFR15CTextFileParser(SpringManager* self, Parser* parser) {
    bool parsed = false;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, MemberProperties__14CSpringManager)) parsed = true;
    else if (ParseProperty__6CActorFR15CTextFileParser(self, parser)) parsed = true;
    return parsed;
}

// 0x800EE098 CSpringManager::Setup
void Setup__14CSpringManagerFv(SpringManager* self) {
    self->options = 1024;
    Setup__6CActorFv(self);
    SetCollides__6CActorFi(self, 0);
    self->field2AC = 1;
}

// 0x800EE0E0 CSpringManager::RegisterActor
void RegisterActor__14CSpringManagerFP6CActoriff(SpringManager* self, Actor* actor, int point, float x, float y) {
    if (self->field2AC) {
        RegisteredActor* added = new RegisteredActor(actor, point, x, y);
        if (empty__Q25x_std102list(self->list)) push_front__Q25x_std102list_PQ214CSpringManager16CRegisteredActor_Q25x_std48allocator_PQ214CSpringManager16CRegisteredActor__FRCPQ214CSpringManager16CRegisteredActor(self->list, &added);
        else {
            RegisteredIt it;
            for (it = begin__Q25x_std102list_PQ214CSpringManager16CRegisteredActor_Q25x_std48allocator_PQ214CSpringManager16CRegisteredActor__Fv(self->list); it != fn_80244F94(self->list); ++it)
                if ((*it)->point > added->point) break;
            insert__Q25x_std102list_PQ214CSpringManager16CRegisteredActor_Q25x_std48allocator_PQ214CSpringManager16CRegisteredActor__FQ35x_std102list_PQ214CSpringManager16CRegisteredActor_Q25x_std48allocator_PQ214CSpringManager16CRegisteredActor__8iteratorRCPQ214CSpringManager16CRegisteredActor(self->list, it, &added);
        }
    }
}

// 0x800EE210 CSpringManager::Update
void SetupSprings__14CSpringManagerFv(SpringManager*);
void ApplyPassengerForcesToSprings__14CSpringManagerFv(SpringManager*);
void ApplyForcesToActors__14CSpringManagerFv(SpringManager*);
void ResetForces__13CSpringSystemFv(SpringSystem*);
void Update__13CSpringSystemFf(SpringSystem*, float);
void Update__14CSpringManagerFf(SpringManager* self, float seconds) {
    if (self->field2AC) SetupSprings__14CSpringManagerFv(self);
    if (seconds > 0.033333335f) seconds = 0.033333335f;
    seconds *= self->field2B0;
    seconds *= 3.0f;
    for (int i = 0; i < self->field2BC; ++i) {
        ResetForces__13CSpringSystemFv(&self->system);
        ApplyPassengerForcesToSprings__14CSpringManagerFv(self);
        Update__13CSpringSystemFf(&self->system, seconds / self->field2BC);
    }
    ApplyForcesToActors__14CSpringManagerFv(self);
}
}
