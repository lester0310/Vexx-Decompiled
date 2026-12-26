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
extern float lbl_8027018C; // 0.0f

// 0x8012ECDC (28 bytes): Zero__6sphereFv — center and radius to zero.
void Zero__6sphereFv(Sphere* self) {
    self->center.x = self->center.y = self->center.z = lbl_8027018C;
    self->radius = lbl_8027018C;
}
}
