
extern "C" {
extern float lbl_80281EC4;
extern float lbl_80281EC8;
void UseStep__6CActorFi(void*, int);
float x_frand__Fff(float, float);
const float& max__H1Zf_5x_stdRCX01T1_RCX01(const float&, const float&);

struct Vector3 {
    float x;
    float y;
    float z;
};

void ExitAttackMode__Q26Bosses5CSumoFv(char* self) {
    float* p = (float*)(self + 0x5F4);
    UseStep__6CActorFi(self, 1);
    *(float*)(self + 0x388) = lbl_80281EC4;

    float f = p[1];
    float r = x_frand__Fff(-f, f);
    p[2] = p[0] + r;
    Vector3 lim;
    const float* pZero = &lbl_80281EC8;
    float c = *pZero;
    lim.x = c;
    p[2] = max__H1Zf_5x_stdRCX01T1_RCX01(p[2], lim.x);
    p[3] = c;
}
}
