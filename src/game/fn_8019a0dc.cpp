// Vexx (GJXP51)
extern "C" {
extern const float lbl_8027D310;
extern const float lbl_8027D314;
extern const float lbl_8027D318;

struct S {
    float a, b, c, d;
};

S* fn_8019A0DC(S* r3) {
    float f0 = lbl_8027D310;
    float f1 = lbl_8027D314;
    float f2 = lbl_8027D318;
    r3->b = f1;
    r3->c = f2;
    r3->d = r3->a = f0;
    return r3;
}
}
