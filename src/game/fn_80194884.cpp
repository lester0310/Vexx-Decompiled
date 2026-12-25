struct vector3 {
    float x, y, z;
};

extern "C" {
extern const float lbl_8027CD54;

vector3 ForwardInWorld__6CActorCFv(const void*);
float x_sqrt__Ff(float);
void SetVelocityOverride__13CPlayerObjectFRC7vector3fi(void*, const vector3&, int, float);

void WaterLeapToShoreExit__13CPlayerObjectFR6CActor(char* p) {
    vector3 fwd = ForwardInWorld__6CActorCFv(p);
    vector3* pf = &fwd;
    float len = pf->x * pf->x + pf->y * pf->y + pf->z * pf->z;
    float dist = *(float*)(p + 924);
    float s = x_sqrt__Ff(len);
    if (s > lbl_8027CD54) {
        s = dist / s;
    } else {
        s = lbl_8027CD54;
    }
    pf->x *= s;
    pf->y *= s;
    pf->z *= s;
    SetVelocityOverride__13CPlayerObjectFRC7vector3fi(p, fwd, 1, *(float*)(p + 928));
}
}