// Vexx (GJXP51)
extern "C" {
int GroundClearanceToGlide__13CPlayerObjectFv();

int ShouldBeginGliding__13CPlayerObjectFv(char* self) {
    int res = 0;
    if (*(int*)(self + 0x8ac) == 1) {
        if (GroundClearanceToGlide__13CPlayerObjectFv() != 0) {
            res = 1;
        }
    }
    return res;
}
}
