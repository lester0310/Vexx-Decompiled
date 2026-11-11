// Vexx (GJXP51)
extern "C" {
extern const float lbl_8027CEDC;
struct Param { int id; float val; };
void fn_80251E30(void*, Param*);

void fn_801979BC(char* self) {
    Param p;
    p.id = 0xb;
    p.val = lbl_8027CEDC;
    fn_80251E30(self + 0xa4c, &p);
}
}
