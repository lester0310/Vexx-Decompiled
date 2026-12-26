// Vexx (GJXP51) - sphere_zero
// INFERRED: the file name, from the class.
// Address: 0x8012ECDC - 0x8012ECF8, 1 function.

struct Vector {
    float x, y, z;
};

struct Sphere {
    Vector center;
    float radius;
};

extern "C" {

// Strings of the inline functions in x_debug.hpp, not used in this build
extern "C" {
extern const char lbl_80270144[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_80270170[] = "OS HALTED in DebugHalt()\n";
}

// 0x8012ECDC (28 bytes): Zero__6sphereFv — center and radius to zero.
void Zero__6sphereFv(Sphere* self) {
    self->center.x = self->center.y = self->center.z = 0.0f;
    self->radius = 0.0f;
}
}

// No code of the game reads these
extern "C" {
extern const float lbl_80270190 = 0.0f;
extern const char lbl_80270194[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_802701C0[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_802701DC[] = "%*s%s\n";
}
