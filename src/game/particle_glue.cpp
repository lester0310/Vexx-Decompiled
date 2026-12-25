// Links between particles and actors, 0x800E2220 - 0x800E24D8.
struct Matrix4;
struct Vector3 { float x, y, z; Vector3() {} Vector3(float a, float b, float c) : x(a), y(b), z(c) {} };
struct Matrix { Vector3 x; float xw; Vector3 y; float yw; Vector3 z; float zw; float tx, ty, tz, tw; Vector3 translation() const { return Vector3(tx, ty, tz); } };
struct ActorPhysics { char field0[28]; Vector3 velocity; };
struct Level { char field0[72]; unsigned flags; };
struct Actor {
    char field0[41];
    signed char order;
    char field2A[8];
    unsigned char matrixDirty;
    unsigned options;
    char field38[16];
    Vector3 position;
    int field54;
    Level* level;
    char field5C[32];
    Actor* parent;
    char field80[148];
    ActorPhysics* physics;
    char field118[48];
    Matrix world;
    char field188[152];
    int field220;
    char field224[60];
    const void* methods;
    int field264;
    inline void refreshMatrix();
    inline const Matrix& worldMatrix();
};
struct ActorMethodsAt608 {
    char field0[608];
#define UNUSED4(n) virtual void n##0(); virtual void n##1(); virtual void n##2(); virtual void n##3();
#define UNUSED16(a) UNUSED4(a##w) UNUSED4(a##x) UNUSED4(a##y) UNUSED4(a##z)
    UNUSED16(a) UNUSED16(b) UNUSED16(c) UNUSED16(d) UNUSED16(e) UNUSED16(f)
    virtual void refresh(const Matrix4* parent);
};
struct SafeActor { SafeActor* next; SafeActor* previous; Actor* actor; };
struct ParticleSource { int positionOnly; int field4; SafeActor actor; int hotPoint; };
class CActorPointer { public: Actor& target() const; };
extern "C" {
// Strings of the inline functions in x_debug.hpp.
extern const char lbl_80268C20[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_80268C4C[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_80268C68[] = "Filename not saved in release builds.";

Actor* __opP6CActor__Ct8safe_ptr1Z6CActor(const SafeActor*);
Actor* __rf__17safe_ptrCFv(const SafeActor*);
const Matrix4* Refresh__6CActorCFv(Actor*);
void GetHotPoint__6CActorCFiR7matrix4(Actor*, int, Matrix&);
void AddFollowingParticle__6CActorFP5CEmit(Actor*, void*);
void RemoveFollowingParticle__6CActorFP5CEmit(Actor*, void*);
extern const Vector3 m_ZeroVector__6CActor;
}
inline void Actor::refreshMatrix() {
    if (matrixDirty) {
        ((ActorMethodsAt608*)this)->refresh(parent ? Refresh__6CActorCFv(parent) : 0);
        matrixDirty = 0;
    }
}
inline const Matrix& Actor::worldMatrix() { refreshMatrix(); return world; }
extern "C" {
int ParticleFollow__FPC18CSpawnParticleVarsR7vector3R7matrix4(const ParticleSource* self, Vector3& position, Matrix& matrix) {
    if (__opP6CActor__Ct8safe_ptr1Z6CActor(&self->actor)) {
        if (self->positionOnly) {
            if (self->hotPoint == -1) {
                position = __rf__17safe_ptrCFv(&self->actor)->worldMatrix().translation();
            } else {
                Matrix hotPoint;
                GetHotPoint__6CActorCFiR7matrix4(__rf__17safe_ptrCFv(&self->actor), self->hotPoint, hotPoint);
                position = hotPoint.translation();
            }
        } else {
            if (self->hotPoint == -1) matrix = __rf__17safe_ptrCFv(&self->actor)->worldMatrix();
            else GetHotPoint__6CActorCFiR7matrix4(__rf__17safe_ptrCFv(&self->actor), self->hotPoint, matrix);
            return 1;
        }
    }
    return 0;
}

void ParticleAddToActor__FP5CEmitP6CActor(void* particle, Actor* actor) {
    AddFollowingParticle__6CActorFP5CEmit(actor, particle);
}

void ParticleTellActorWeDied(void* particle, Actor* actor) {
    RemoveFollowingParticle__6CActorFP5CEmit(actor, particle);
}

Vector3 ParticleGetActorVelocity(Actor* actor) {
    return actor->physics ? actor->physics->velocity : m_ZeroVector__6CActor;
}

// String of the inline functions that wait for a resource.
extern const char lbl_80268C90[] = "Blocking on an async load for CRC=%x.\n";
}
