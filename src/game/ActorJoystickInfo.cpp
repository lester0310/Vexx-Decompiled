// Joystick information of an actor, 0x800D90D4 - 0x800D9174.
// INFERRED: the file name, from the class.
inline void* operator new(__SIZE_TYPE__, void* place) { return place; }
struct JoystickOwner {
    int kind;
    void* actor;
    JoystickOwner(void* a) : actor(a) {}
};
struct JoystickInfo {
    unsigned char enabled, held, released;
    int kind;
    int x, y;
    JoystickInfo() : x(0), y(0) { enabled = 1; held = 0; released = 0; }
};
struct JoystickAim {
    unsigned char enabled, held, released;
    JoystickOwner owner;
};
extern "C" {
// Strings of the inline functions in x_debug.hpp.
extern const char lbl_80267F18[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_80267F44[] = "OS HALTED in DebugHalt()\n";

void __builtin_delete(void*);

JoystickInfo* __ct__18CActorJoystickInfoFv(JoystickInfo* self) {
    return new (self) JoystickInfo;
}

void __dt__18CActorJoystickInfoFv(JoystickInfo* self, int flags) {
    if (flags & 1) __builtin_delete(self);
}

void SetJoystick__18CActorJoystickInfoFQ212CPs2Joystick6Number(JoystickAim* self, void* actor) {
    self->owner = JoystickOwner(actor);
    self->held = 0;
    self->released = 0;
}

void UseAll__18CActorJoystickInfoFv(JoystickInfo* self) {
    self->held = 1;
    self->released = 0;
}

void UseAllInUse__18CActorJoystickInfoFv(JoystickInfo* self) {
    self->held = 0;
    self->released = 1;
}
}
