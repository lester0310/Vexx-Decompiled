// NONMATCHING: 136/140 instructions (+16 bytes)
// BLOCKER: register-matrix
// NOTES: fn_80196dec | FAIL size 136/140 bytes (34/35 insns) | class 4 — `f1`/`f2` swap and store order in delta update

struct Vec3 {
    float x, y, z;
};

extern "C" {
extern float lbl_8027CEA0;
float x_atan2__Fff(float, float);
float x_ModAngle__Ff(float);

float fn_80196DEC(char* self, char* other) {
    Vec3 delta = *(Vec3*)(other + 0x48);
    Vec3* base = (Vec3*)(self + 0x48);

    delta.x -= base->x;
    delta.y -= base->y;
    delta.z -= base->z;

    return x_ModAngle__Ff(x_atan2__Fff(delta.x, delta.z) + lbl_8027CEA0);
}
}
