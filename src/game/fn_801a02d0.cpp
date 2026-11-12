// NONMATCHING: 196/192 instructions (-16 bytes)
// BLOCKER: constant-pool
// NOTES: ## fn_801a02d0 — BLOCKED (class 2)

extern "C" {
extern const float lbl_8027DBF8;
extern const float lbl_8027DC08;

int fn_8019ECF0(void*);
void fn_801A0390(void*, void*, int);

void fn_801A02D0(void* a, void* b, float f) {
    if (f <= lbl_8027DBF8) {
        return;
    }
    int n = fn_8019ECF0(a);
    if (n <= 0) {
        return;
    }
    int m = (int)((float)n * f / lbl_8027DC08);
    if (m > n) {
        m = n;
    }
    if (m == 0) {
        m = 1;
    }
    fn_801A0390(a, b, m);
}
}
