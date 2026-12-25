extern "C" {
extern const float lbl_8027CEF4;

void BuildAngles__15CSchizoRotationFRC10quaternion(void*, const void*);
void SetRotations__6CActorFRC7radian3(void*, const void*);

struct Vec3 { int x, y, z; };

void ZeroPitchAndRoll__13CPlayerObjectFv(char* self) {
    Vec3 q;
    if (*(int*)(self + 0xf4) != 0) {
        BuildAngles__15CSchizoRotationFRC10quaternion(&q, self + 0xf8);
    } else {
        const Vec3* p = (const Vec3*)(self + 0x108);
        q.x = *(int*)(self + 0x108);
        q.y = p->y;
        q.z = p->z;
    }
    ((float*)&q)[0] = lbl_8027CEF4;
    ((float*)&q)[2] = lbl_8027CEF4;
    SetRotations__6CActorFRC7radian3(self, &q);
}
}
