// NONMATCHING: 172/176 instructions (+16 bytes)
// BLOCKER: codegen
// NOTES: ### fn_8019479c — 0/44 (size 172/176, compiled one instruction short)

extern "C" {
extern const float lbl_8027CD4C;
extern const float lbl_8027CD50;

struct Vec3 {
    float x;
    float y;
    float z;
};

extern Vec3 m_ZeroVector__6CActor;

void BuildAngles__15CSchizoRotationFRC10quaternion(void* out, const void* q);
void SetRotations__6CActorFRC7radian3(void* self, const void* r);

void fn_8019479C(char* self) {
    Vec3 r;
    if (*(int*)(self + 0xf4) != 0)
        BuildAngles__15CSchizoRotationFRC10quaternion(&r, self + 0xf8);
    else {
        *(int*)&r.x = *(int*)(self + 0x108);
        *(int*)&r.y = *(int*)(self + 0x10c);
        *(int*)&r.z = *(int*)(self + 0x110);
    }

    r.z = lbl_8027CD4C;
    SetRotations__6CActorFRC7radian3(self, &r);
    *(float*)(self + 0xbc4) = r.x;

    Vec3* v;
    char* q = *(char**)(self + 0x114);
    if (q != 0)
        v = (Vec3*)(q + 0x1c);
    else
        v = &m_ZeroVector__6CActor;

    *(float*)(self + 0xbc8) = v->y;
    *(float*)(self + 0xbcc) = lbl_8027CD50;
}
}
