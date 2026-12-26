
struct vector3 {
    float x, y, z;
};

extern "C" {
extern const float lbl_80281170;
extern const float lbl_80281174;
void AddPhysics__6CActorFv(void* actor);

void Initialize__23CMiniGameCameraBehaviorFv(char* self) {
    float zero = lbl_80281170;
    float one = lbl_80281174;
    *(int*)(self + 0x2f0) = 1;

    vector3* v1 = (vector3*)(self + 0x2d8);
    vector3* v2 = (vector3*)(self + 0x2e4);

    v1->x = zero;
    v1->y = zero;
    vector3* v3 = (vector3*)(self + 0x30c);
    v1->z = one;

    v2->x = zero;
    v2->z = one;
    v2->y = zero;

    v3->z = zero;
    v3->y = zero;
    v3->x = zero;

    AddPhysics__6CActorFv(self);
}
}
