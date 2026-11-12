// NONMATCHING: 71/79 instructions (+32 bytes)
// BLOCKER: register-matrix
// NOTES: self/list regs swapped; frame 0x18 vs 0x20

// Vexx (GJXP51) - Span Area 1: fn_8019a564
// Address: 0x8019A564 - 0x8019A6A0 (size 0x13C)
// Symbol: fn_8019A564 (fn_8019A564)

extern "C" {
void Update__6CActorFf(void* self, float dt);
int fn_8017FF0C(void* a, void* b);
void fn_8019B8A0(void* self, void* arg);
void fn_80251C3C(void* list);

void fn_8019A564(void* self, float dt) {
    char* p = static_cast<char*>(self);

    Update__6CActorFf(self, dt);

    if (*(void**)(p + 0x26C) != 0) {
        char* vt = *(char**)(p + 0x260);
        short adj = *(short*)(vt + 0x310);
        typedef int (*Fn0)(void*);
        Fn0 fn0 = *(Fn0*)(vt + 0x314);
        if (fn0(p + adj) != 0) {
            char* obj = *(char**)(p + 0x26C);
            char* vt2 = *(char**)obj;
            short adj2 = *(short*)(vt2 + 0x18);
            typedef void* (*Fn1)(void*, float, void*);
            Fn1 fn1 = *(Fn1*)(vt2 + 0x1C);
            void* r = fn1(obj + adj2, dt, self);
            if (r != 0) {
                fn_8019B8A0(self, r);
            }
        }
    }

    char* list = p + 0x2B0;
    char* begin = *(char**)(list + 4);
    char* end = *(char**)(list + 8);
    if (((unsigned int)(end - begin) >> 4) != 0) {
        *(float*)(begin + 8) += dt;
    }

    char* begin2 = *(char**)(list + 4);
    char* end2 = *(char**)(list + 8);
    if (((unsigned int)(end2 - begin2) >> 4) != 0) {
        char* entry = *(char**)(list + 4);
        if (*(int*)(entry + 0xC) == 0) {
            if (fn_8017FF0C(*(void**)(p + 0x268), *(void**)entry) != 0) {
                *(int*)(*(char**)(list + 4) + 0xC) = 1;
            }
        }
        char* e = *(char**)(list + 4);
        if (*(float*)(e + 8) > *(float*)(e + 4)) {
            fn_80251C3C(list);
        }
    }
}
}
