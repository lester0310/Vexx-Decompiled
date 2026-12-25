// Pickup, 0x800E24D8 - 0x800E25E4.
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
};
struct Parser;
struct CProperty { const char* name; int type; int offset; const float* scale; };
extern "C" {
// Strings of the inline functions in x_debug.hpp.
extern const char lbl_80268CB8[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_80268CE4[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_80268D00[] = "Filename not saved in release builds.";
extern const char lbl_80268D28[] = "";

void* __nw__FUi(unsigned);
Actor* __ct__6CActorFPCcPCcPCc_800BA2D4(Actor*, const char*, const char*, const char*);
int GetProperty__15CTextFileParserFPvPC9CProperty(Parser*, void*, const CProperty*);
int ParseProperty__6CActorFR15CTextFileParser(Actor*, Parser*);
Actor* fn_800E2520(Actor* self, const char* name, const char* type, const char* tag);
void fn_800E2564(Actor* self);
extern const char lbl_802AC338[];

Actor* Make__7CPickupFPCcPCcPCc(const char* name, const char* type, const char* tag) {
    return fn_800E2520((Actor*)__nw__FUi(616), name, type, tag);
}

Actor* fn_800E2520(Actor* self, const char* name, const char* type, const char* tag) {
    __ct__6CActorFPCcPCcPCc_800BA2D4(self, name, type, tag);
    self->methods = lbl_802AC338;
    fn_800E2564(self);
    return self;
}

void fn_800E2564(Actor* self) {
    self->options |= 0x200;
    self->field220 = 8;
}

extern const CProperty lbl_80268D2C[] = {
    {0, 0, 0, 0},
};

int fn_800E257C(Actor* self, Parser* parser) {
    int found = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, lbl_80268D2C)) found = 1;
    else if (ParseProperty__6CActorFR15CTextFileParser(self, parser)) found = 1;
    return found;
}

// String of the inline functions that wait for a resource.
extern const char lbl_80268D3C[] = "Blocking on an async load for CRC=%x.\n";
}
