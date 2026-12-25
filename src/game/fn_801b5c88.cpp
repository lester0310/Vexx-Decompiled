extern "C" {
extern const float lbl_80281F44;
float x_frand__Fff(float min, float max);
const float& max__H1Zf_5x_stdRCX01T1_RCX01(const float& a, const float& b);
void AddPhysics__6CActorFv(void*);
void SetMass__13CBasicPhysicsFf(void*, float);

static inline void SetMassHelper(char* p, float mass) {
    if (*(void**)(p + 0x114) == 0)
        AddPhysics__6CActorFv(p);
    SetMass__13CBasicPhysicsFf(*(void**)(p + 0x114), mass);
}

void ExitThrowRockMode__Q26Bosses6CSumo2Fv(char* p) {
    if (*(int*)(p + 0x64C) >= *(int*)(p + 0x648)) {
        float* field = (float*)(p + 0x604);
        float tmp[3];
        float rand_val = x_frand__Fff(-field[1], field[1]);
        field[2] = field[0] + rand_val;
        const float* pZero = &lbl_80281F44;
        float zero = *pZero;
        tmp[0] = zero;
        field[2] = max__H1Zf_5x_stdRCX01T1_RCX01(field[2], tmp[0]);
        field[3] = zero;
    }
    SetMassHelper(p, *(float*)(p + 0x58C));
}
}
