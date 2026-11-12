// NONMATCHING: 112/108 instructions (-16 bytes)
// BLOCKER: codegen
// NOTES: ### fn_80194668

extern "C" {
void BuildAngles__15CSchizoRotationFRC10quaternion(void*, void*);
float x_ModAngle2__Ff(float);

void fn_80194668(char* self) {
    struct Vec3 { int x, y, z; };
    Vec3 q;
    if (*(int*)(self + 0xf4) != 0) {
        BuildAngles__15CSchizoRotationFRC10quaternion(&q, self + 0xf8);
    } else {
        q = *(Vec3*)(self + 0x108);
    }
    *(float*)(self + 0xa7c) = x_ModAngle2__Ff(*(float*)&q);
}
}
