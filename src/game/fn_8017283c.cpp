struct vector3 {
    float x;
    float y;
    float z;
    vector3() {}
};

extern "C" {
extern const float lbl_8027A3C0;
extern const float lbl_8027A3C4;

float x_frand__Fff(float, float);
void x_sincos__FfRfRf(float, float&, float&);
void AddPhysics__6CActorFv(void*);

void SetupFireBounce__13CPlayerObjectFv(char* self) {
    const float* p_zero = &lbl_8027A3C0;
    vector3 pos;
    vector3* p_pos = &pos;
    float f30 = x_frand__Fff(*(float*)(self + 1260), *(float*)(self + 1264));
    float f31 = x_frand__Fff(*(float*)(self + 1268), *(float*)(self + 1272));
    float rand_angle = x_frand__Fff(*p_zero, lbl_8027A3C4);
    float zero_val = *p_zero;
    float angles[5];
    pos.x = zero_val;
    p_pos->y = zero_val;
    p_pos->z = -f31;
    x_sincos__FfRfRf(rand_angle, angles[0], angles[1]);
    float sin_val = angles[0];
    float cos_val = angles[1];
    float z = p_pos->z;
    float x = pos.x;
    float new_x = cos_val * x + sin_val * z;
    float new_z = cos_val * z - sin_val * x;
    void* phys = *(void**)(self + 276);
    pos.x = new_x;
    p_pos->z = new_z;
    if (phys == 0) {
        AddPhysics__6CActorFv(self);
    }
    *(vector3*)((char*)*(void**)(self + 276) + 28) = pos;
    if (*(void**)(self + 276) == 0) {
        AddPhysics__6CActorFv(self);
    }
    *(float*)((char*)*(void**)(self + 276) + 32) = f30;
}
}
