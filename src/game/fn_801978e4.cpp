// Vexx (GJXP51)
extern "C" {
extern const float lbl_8027CED8;
struct Param { int id; float val; };
void fn_80251E30(void*, Param*);

void fn_801978E4(char* self, int id) {
    Param p;
    p.id = id;
    p.val = lbl_8027CED8;
    fn_80251E30(self + 0xa4c, &p);
}
}
