// MATCHING: 48/48 instructions with owned .rodata; uses volatile stack padding.
extern "C" {
int fn_8019ECF0(void*);
void fn_801A0390(void*, void*, int);

void fn_801A02D0(void* a, void* b, float f) {
    volatile double stack_pad;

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
            fn_801A0390(a, b, m);
        }
    }
}
}
