struct Vec3 {
    float x, y, z;
    inline void Zero(float f) {
        z = f;
        y = f;
        x = f;
    }
};

extern "C" {
extern const float lbl_8027A2F8;

float fn_80196D00(void*, void*);
float fn_80196D34(void*);
void SetPosition__6CActorFRC7vector3(void*, const Vec3&);
void AddPhysics__6CActorFv(void*);
float fn_80178FF0(void*, void*);

void fn_801715CC(char* p) {
    Vec3 pos;
    char* target = *(char**)(p + 0xA90);
    Vec3 temp = *(Vec3*)(target + 0x48);
    temp.y = fn_80196D00(p, target);
    temp.y += fn_80196D34(p);
    pos = temp;
    SetPosition__6CActorFRC7vector3(p, pos);

    if (*(void**)(p + 0x114) == 0)
        AddPhysics__6CActorFv(p);
    float zero = lbl_8027A2F8;
    ((Vec3*)(*(char**)(p + 0x114) + 0x1C))->Zero(zero);
    ((Vec3*)(p + 0x11C))->Zero(zero);

    *(float*)(p + 0xABC) = fn_80178FF0(p, *(void**)(p + 0xA90));
}
}