struct Vec3 {
    float x;
    float y;
    float z;
};

extern "C" {
float x_atan2__Fff(float x, float z);
void SetRotations__6CActorFfff(void* self, float rx, float ry, float rz);
void CalculateUnitForwardAlongGround__13CPlayerObjectFiRC7vector3(void* self, int a, void* b);
void AddPhysics__6CActorFv(void* self);

void BeginPushing__13CPlayerObjectFRC10CCollisionP6CActor(char* self, const char* arg1, char* arg2) {
    *(char**)(self + 2752) = arg2;
    float yaw = x_atan2__Fff(*(const float*)(arg1 + 36), *(const float*)(arg1 + 44));
    SetRotations__6CActorFfff(self, 0.0f, yaw, 0.0f);
    CalculateUnitForwardAlongGround__13CPlayerObjectFiRC7vector3(self, 0, self + 2368);

    char* other = *(char**)(self + 2752);
    if (*(void**)(other + 276) == 0) {
        AddPhysics__6CActorFv(other);
    }
    float zero = 0.0f;
    char* p276 = *(char**)(other + 276);
    Vec3* v1 = (Vec3*)(p276 + 28);
    v1->z = zero;
    v1->y = zero;
    ((Vec3*)(p276 + 28))->x = zero;

    char* other2 = *(char**)(self + 2752);
    Vec3* v2 = (Vec3*)(other2 + 284);
    v2->z = zero;
    v2->y = zero;
    ((Vec3*)(other2 + 284))->x = zero;

    if (*(void**)(self + 276) == 0) {
        AddPhysics__6CActorFv(self);
    }
    char* sp276 = *(char**)(self + 276);
    Vec3* v3 = (Vec3*)(sp276 + 28);
    v3->z = zero;
    v3->y = zero;
    ((Vec3*)(sp276 + 28))->x = zero;

    typedef void (*VFn)(void*, int);
    char* vt = *(char**)(self + 608);
    ((VFn)*(void**)(vt + 612))(self + *(short*)(vt + 608), 6);
}
}
