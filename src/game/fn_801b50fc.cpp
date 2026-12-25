extern "C" {
extern const float lbl_80281F18;
extern const float lbl_80281F1C;

float x_frand__Fff(float min, float max);
const float& max__H1Zf_5x_stdRCX01T1_RCX01(const float& a, const float& b);
void* Player__6CLevelCFi(void* level, int index);
void AddPhysics__6CActorFv(void*);
void SetMass__13CBasicPhysicsFf(void*, float);

static inline void SetMassHelper(char* p, float mass) {
    if (*(void**)(p + 0x114) == 0)
        AddPhysics__6CActorFv(p);
    SetMass__13CBasicPhysicsFf(*(void**)(p + 0x114), mass);
}

void ExitSummonPlayerMode__Q26Bosses6CSumo1Fv(char* p) {
    float* field = (float*)(p + 0x604);
    float tmp[3];
    float rand_val = x_frand__Fff(-field[1], field[1]);
    field[2] = field[0] + rand_val;
    const float* pZero = &lbl_80281F18;
    float zero = *pZero;
    tmp[0] = zero;
    float m = max__H1Zf_5x_stdRCX01T1_RCX01(field[2], tmp[0]);
    field[3] = zero;
    field[2] = m;

    char* player = (char*)Player__6CLevelCFi(*(void**)(p + 0x58), 0);
    *(int*)(player + 0xA5C) = 0x7FFFFFFF;
    *(float*)(p + 0x384) = lbl_80281F1C;

    SetMassHelper(p, *(float*)(p + 0x58C));
}
}
