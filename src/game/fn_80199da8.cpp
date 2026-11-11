// Vexx (GJXP51)
extern "C" {
extern const float lbl_8027D234;
extern const float lbl_8027D238;
extern const float lbl_8027D23C;

struct S {
    float a, b, c, d;
};

S* fn_80199DA8(S* r3) {
    float f0 = lbl_8027D234;
    float f1 = lbl_8027D238;
    float f2 = lbl_8027D23C;
    r3->b = f1;
    r3->c = f2;
    r3->d = r3->a = f0;
    return r3;
}
}
