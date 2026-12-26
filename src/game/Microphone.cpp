// Microphone, 0x800E2014 - 0x800E2220.
// INFERRED: the file name, from the class.
struct Matrix4;
struct Vector3 { float x, y, z; Vector3() {} Vector3(float a, float b, float c) : x(a), y(b), z(c) {} };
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
    float world[16];
    char field188[152];
    int field220;
    char field224[60];
    const void* methods;
    int field264;
    int disabled;
};
struct SoundVector { float x, y, z; };
struct Listener { SoundVector position, velocity, forward, up; float field30[16]; };
extern "C" {
// Strings of the inline functions in x_debug.hpp.
extern const char lbl_80268B88[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_80268BB4[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_80268BD0[] = "Filename not saved in release builds.";

Actor* __ct__6CActorFPCcPCcPCc_800BA2D4(Actor*, const char*, const char*, const char*);
void __dt__6CActorFv(Actor*, int);
void Update__6CActorFf(Actor*, float);
void SetRendered__6CActorFi(Actor*, int);
Level* TopmostLevel__5CGameCFUiii(void*, int, int, int);
void AAA_Set3dListenerValue(int, const Listener*);
Vector3 ForwardInWorld__6CActorCFv(const Actor*);
Vector3 UpwardInWorld__6CActorCFv(const Actor*);
void Initialize__11CMicrophoneFv(Actor*);
extern void* _g_Game;
extern const Vector3 m_ZeroVector__6CActor;
extern const char __vt__11CMicrophone[];

void Update__11CMicrophoneFf(Actor* self, float seconds) {
    Update__6CActorFf(self, seconds);
    if (self->level->flags & 0x400) return;
    Level* level = TopmostLevel__5CGameCFUiii(_g_Game, 1, 1, 1);
    if (self->disabled || (level && level != self->level)) return;
    Listener listener;
    Vector3 position = self->position;
    listener.position.x = position.x;
    listener.position.y = position.y;
    listener.position.z = position.z;
    Vector3 velocity = self->physics ? self->physics->velocity : m_ZeroVector__6CActor;
    listener.velocity.x = velocity.x;
    listener.velocity.y = velocity.y;
    listener.velocity.z = velocity.z;
    Vector3 forward = ForwardInWorld__6CActorCFv(self);
    listener.forward.x = forward.x;
    listener.forward.y = forward.y;
    listener.forward.z = forward.z;
    Vector3 up = UpwardInWorld__6CActorCFv(self);
    listener.up.x = up.x;
    listener.up.y = -up.y;
    listener.up.z = up.z;
    AAA_Set3dListenerValue(15, &listener);
}

Actor* __ct__11CMicrophoneFPCcPCcPCc(Actor* self, const char* name, const char* type, const char* tag) {
    __ct__6CActorFPCcPCcPCc_800BA2D4(self, name, type, tag);
    self->methods = __vt__11CMicrophone;
    Initialize__11CMicrophoneFv(self);
    return self;
}

void __dt__11CMicrophoneFv(Actor* self, int flags) {
    self->methods = __vt__11CMicrophone;
    __dt__6CActorFv(self, flags);
}

void Initialize__11CMicrophoneFv(Actor* self) {
    self->order = 127;
    self->disabled = 0;
    self->options |= 0x800;
    SetRendered__6CActorFi(self, 0);
}

// String of the inline functions that wait for a resource.
extern const char lbl_80268BF8[] = "Blocking on an async load for CRC=%x.\n";
}
