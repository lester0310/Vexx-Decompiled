// Vexx (GJXP51) - Span Area 1: fn_801bcf54
// Address: 0x801BCF54 - 0x801BD018 (size 0xC4)
// Symbol: fn_801BCF54 (fn_801BCF54)

extern "C" {
void* Player__6CLevelCFi(void*, int);
void HandleDeath__6CActorFv(void*);

void fn_801BCF54(void* self) {
    char* p = (char*)self;
    if (*(unsigned char*)(p + 0x3AD) != 0 && *(unsigned char*)(p + 0x3AE) == 0) {
        void* physics = *(void**)(p + 0x144);
        bool ok = physics != 0;
        if (ok) {
            *(unsigned int*)((char*)physics + 0x24) = 0;
        }
        char* vtbl = *(char**)(p + 0x260);
        short delta = *(short*)(vtbl + 0x468);
        void (*fn)(void*) = *(void (**)(void*))(vtbl + 0x46C);
        fn(p + delta);
        HandleDeath__6CActorFv(self);
        *(unsigned char*)(p + 0x3AE) = 1;
    } else {
        char* player = (char*)Player__6CLevelCFi(*(void**)(p + 0x58), 0);
        if (player != 0) {
            char* vtbl = *(char**)(player + 0x260);
            short delta = *(short*)(vtbl + 0x68);
            void (*fn)(void*, int, int, void*) = *(void (**)(void*, int, int, void*))(vtbl + 0x6C);
            fn(player + delta, 51, 0, self);
        }
    }
}
}
