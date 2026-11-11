// Vexx (GJXP51)
extern "C" {
extern const float lbl_8027D2F4;
extern const float lbl_8027D2F8;
extern const float lbl_8027D2FC;
extern const float lbl_8027D300;

struct S {
    float a, b, c, d, e;
};

S* fn_8019A074(S* r3) {
    float a = lbl_8027D2F4;
    float b = lbl_8027D2F8;
    float c = lbl_8027D2FC;
    float f = lbl_8027D300;
    r3->a = a;
    r3->b = b;
    r3->c = c;
    r3->e = r3->d = f;
    return r3;
}
}
