extern "C" {
void BuildAngles__15CSchizoRotationFRC10quaternion(void*, void*);
float x_ModAngle2__Ff(float);

struct Vec3 { int x, y, z; };

void UnderwaterSwimSetup__13CPlayerObjectFR6CActor(char* self) {
    Vec3 q;
    if (*(int*)(self + 0xf4) != 0) {
        BuildAngles__15CSchizoRotationFRC10quaternion(&q, self + 0xf8);
    } else {
        const Vec3* p = (const Vec3*)(self + 0x108);
        q.x = *(int*)(self + 0x108);
        q.y = p->y;
        q.z = p->z;
    }
    *(float*)(self + 0xa7c) = x_ModAngle2__Ff(*(float*)&q);
}
}
