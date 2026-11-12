// NONMATCHING: 184/188 instructions (+16 bytes)
// BLOCKER: register-matrix
// NOTES: ## fn_801671cc — BLOCKED (closed class 4)

extern "C" {
extern float lbl_80277064;
void fn_80250810(void*, void*);

struct V3 {
    int a;
    int b;
    int c;
};

void fn_801671CC(void* self, int a, void* b, int c, void* v1, void* v2) {
    char* s = (char*)self;
    char local[40];
    float f = lbl_80277064;
    *(volatile int*)(local + 8) = 0;
    *(int*)(local + 4) = 0;
    *(volatile int*)(local + 8) = -1;
    *(float*)(local + 36) = f;
    fn_80250810(self, local);

    char* q = *(char**)(s + 8);
    *(int*)(q - 40) = a;
    char* p = q - 40;
    *(int*)(p + 8) = c;
    *(int*)(p + 4) = (int)b;
    *(V3*)(p + 12) = *(V3*)v1;
    *(V3*)(p + 24) = *(V3*)v2;
    *(float*)(p + 36) = *(float*)((char*)b + 56);
}
}
