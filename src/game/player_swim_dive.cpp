struct Vec3 {
    float x, y, z;
};

extern "C" {
extern const float lbl_8027A560;
extern const float lbl_8027A564;
int fn_8017FD6C(char*);
void BuildAngles__15CSchizoRotationFRC10quaternion(Vec3*, const void*);
void AddFloatingPhysics__6CActor(void*);
void HandleDeath__6CActorFv(void*);

void HandleDeath__13CPlayerObjectFv(char* self) {
    Vec3 rot;
    typedef void (*VFn)(void*, int);
    char* entry = *(char**)(self + 608) + 608;
    char* adjusted = self + *(short*)entry;
    int state = fn_8017FD6C(self);
    (*(VFn*)(entry + 4))(adjusted, state);

    char* p = *(char**)(self + 324);
    bool missing = p == 0;
    int first = missing ? 0 : *(int*)p;
    if (first == 119) {
        *(unsigned char*)(self + 50) |= 2;
        if (*(int*)(self + 244) != 0) {
            *(int*)(self + 244) = 0;
            BuildAngles__15CSchizoRotationFRC10quaternion(&rot, self + 248);
            Vec3* dst = (Vec3*)(self + 264);
            int x = *(int*)&rot.x;
            int y = *(int*)&rot.y;
            int z = *(int*)&rot.z;
            *(int*)&dst->x = x;
            *(int*)&dst->y = y;
            *(int*)&dst->z = z;
        }
        *(int*)(self + 3244) = 1;
        *(float*)(self + 264) = lbl_8027A560;
    } else {
        int second = missing ? 0 : *(int*)p;
        if (second == 120) {
            if (*(char**)(self + 280) == 0) AddFloatingPhysics__6CActor(self);
            *(float*)(*(char**)(self + 280) + 24) = lbl_8027A564;
            if (*(char**)(self + 280) == 0) AddFloatingPhysics__6CActor(self);
            *(float*)(*(char**)(self + 280) + 12) = lbl_8027A560;
        }
    }
    p = *(char**)(self + 324);
    bool valid = p != 0;
    if (valid) *(int*)(p + 36) = 1;
    HandleDeath__6CActorFv(self);
}
}
