// NONMATCHING: 51/53 instructions (+8 bytes)
// BLOCKER: codegen
// NOTES: ### fn_801ba230 — 51/53

extern "C" {
extern const float lbl_8031EB68;

void* Player__6CLevelCFi(void* level, int index);
}

extern "C" void fn_801BA230(char* self) {
    void* player = Player__6CLevelCFi(*(void**)(self + 0x58), 0);
    float dx = *(float*)(self + 0x50) - *(float*)((char*)player + 0x50);
    float dz = *(float*)(self + 0x48) - *(float*)((char*)player + 0x48);

    int state;
    if (dz * dz + dx * dx < lbl_8031EB68) {
        *(char*)(self + 0x759) = 1;
        *(char*)(self + 0x75A) = 0;
        state = 34;
        void* obj = *(void**)(self + 0x144);
        int tag = obj ? *(int*)obj : 0;
        if (tag == 34) {
            char* vt = *(char**)(self + 0x260);
            short adj = *(short*)(vt + 0x260);
            void (*fn)(void*, int) = *(void (**)(void*, int))(vt + 0x264);
            fn(self + adj, 0);
        }
    } else {
        state = 26;
    }

    char* vt2 = *(char**)(self + 0x260);
    short adj2 = *(short*)(vt2 + 0x260);
    void (*fn2)(void*, int) = *(void (**)(void*, int))(vt2 + 0x264);
    fn2(self + adj2, state);
}
