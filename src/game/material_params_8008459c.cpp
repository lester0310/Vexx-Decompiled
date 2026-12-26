extern "C" {
// Strings of the inline functions in x_debug.hpp, not used in this build
extern const char lbl_80262A0C[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_80262A38[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_80262A54[] = "";
extern const char lbl_80262A58[] = "Filename not saved in release builds.";
}
struct CProperty {
    const char* name;
    int kind;
    int offset;
    const void* extra;
};
// No code of the game reads this table: these settings come from another place. The names tell what the vector is: the ambient light.
extern "C" const CProperty lbl_80262A98[] = {
    {"l_ar", 13, 24, 0},
    {"l_ag", 13, 28, 0},
    {"l_ab", 13, 32, 0},
    {0, 0, 0, 0},
};
extern "C" const char lbl_80262AD8[] = "Blocking on an async load for CRC=%x.\n";

// Retail text 0x8008459C..0x800846D0; class name unknown.
struct Vec3Stub {
    float x;
    float y;
    float z;
};

struct MaterialParams8008459C {
    float f00;      // 0x00 (1.7f)
    float f04;      // 0x04 (0.0f)
    float f08;      // 0x08 (1.0f)
    float f0C;      // 0x0C (0.5f)
    float f10;      // 0x10 (1.5f)
    float f14;      // 0x14 (1.0f)
    Vec3Stub ambient; // 0x18..0x23 (1.0f, 1.0f, 1.0f)
};

struct ActiveMatStub { char unknown0[0x24]; float x, y, z; };
struct MaterialManagerStub {
    ActiveMatStub* active; // 0x00
};

struct ApplyContextStub {
    char unknown0[0x48];
    int flag48; // 0x48
};

struct GlobalParamsStub {
    char unknown0[0x54];
    float f54; // 0x54 (84)
    float f58; // 0x58 (88)
    float f5C; // 0x5C (92)
    float unknown96;
    float f64; // 0x64 (100)
    float unknown104[2];
    float f70; // 0x70 (112)
    float f74; // 0x74 (116)
};

extern "C" {
extern MaterialManagerStub* _g_pMaterialManager;
extern GlobalParamsStub lbl_8030AA38;

void ClampToUnit__7vector3Fv(Vec3Stub*);
void __builtin_delete(void*);

MaterialParams8008459C* __ct__9CLightingFv(MaterialParams8008459C* self) {
    float one = 1.0f;
    Vec3Stub* v = &self->ambient;
    v->x = one;
    v->y = one;
    v->z = one;
    ClampToUnit__7vector3Fv(v);
    self->f00 = 1.7f;
    self->f04 = 0.0f;
    self->f0C = 0.5f;
    self->f10 = 1.5f;
    self->f08 = one;
    self->f14 = one;
    return self;
}

void __dt__9CLightingFv(MaterialParams8008459C* self, int flags) {
    if (flags & 1)
        __builtin_delete(self);
}

void Apply__9CLightingCFR6CLevel(MaterialParams8008459C* self, ApplyContextStub* ctx) {
    if (_g_pMaterialManager != 0 && _g_pMaterialManager->active != 0) {
        ActiveMatStub* m = _g_pMaterialManager->active;
        const Vec3Stub* v = &self->ambient;
        m->x = v->x;
        m->y = v->y;
        m->z = v->z;
    }
    GlobalParamsStub* g = &lbl_8030AA38;
    if (ctx->flag48 != 0) {
        g->f54 = self->f00;
        g->f58 = self->f04;
        g->f5C = self->f08;
        g->f64 = self->f0C;
        g->f70 = self->f10;
        g->f74 = self->f14;
    }
}

}

// No code of the game reads these
extern "C" {
extern const float lbl_80262B14 = 0.0f;
extern const float lbl_80262B18 = 1.0f;
}
