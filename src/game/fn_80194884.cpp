struct vector3 {
    float x, y, z;
};

extern "C" {
extern const float lbl_8027CD54;

vector3 ForwardInWorld__6CActorCFv(const void*);
float x_sqrt__Ff(float);
void fn_8019945C(void*, const vector3&, int, float);

void fn_80194884(char* p) {
    vector3 fwd = ForwardInWorld__6CActorCFv(p);
    volatile char pad[4];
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
    fn_8019945C(p, fwd, 1, *(float*)(p + 928));
}
}