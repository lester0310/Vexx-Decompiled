// MATCHING: 48/48 instructions with owned .rodata; frame via -mps-float.
extern "C" {
int fn_8019ECF0(void*);
void PlayerLosesRings__Q28MiniGame17CRingsGameRefereeFP13CPlayerObjecti(void*, void*, int);

void ScatterPlayerRings__Q28MiniGame17CRingsGameRefereeFP13CPlayerObjectf(void* a, void* b, float f) {

    if (f > 0.0f) {
        int n = fn_8019ECF0(a);
        if (n > 0) {
            int m = (int)((float)n * f / 100.0f);
            if (m > n) {
                m = n;
            }
            if (m == 0) {
                m = 1;
            }
            PlayerLosesRings__Q28MiniGame17CRingsGameRefereeFP13CPlayerObjecti(a, b, m);
        }
    }
}
}
