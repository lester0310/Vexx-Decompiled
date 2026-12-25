// Vexx (GJXP51) - Span Area 1: fn_801ac044
// Address: 0x801AC044 - 0x801AC0C8 (size 0x84)
// Symbol: fn_801AC044 (fn_801AC044)

extern "C" {
extern int lbl_8031E784;
extern char lbl_8031E788;
extern char lbl_8031EAB0;

void fn_8012595C(void*);
void fn_8020860C(void*, int, int);
void fn_80208640(void*, int);
void __dt__Q29Rendering28CBufferedLineSegmentVertexesFv(void*, int);

void fn_801AC044(int flag, unsigned int mode) {
    if (mode == 0xFFFF) {
        if (flag != 0) {
            lbl_8031E784 = 0;
            fn_8012595C(&lbl_8031E788);
            fn_8020860C(&lbl_8031EAB0, 0x7E8, 3);
        } else {
            fn_80208640(&lbl_8031EAB0, 2);
            __dt__Q29Rendering28CBufferedLineSegmentVertexesFv(&lbl_8031E788, 2);
        }
    }
}
}
