extern "C" {
int* ModeInfo__6CActorCFPCc(void*, void*);
int SetMode__13CPlayerObjectFPCc(void* self, void* arg);
}

int SetMode__13CPlayerObjectFPCc(void* self, void* arg) {
    int res = 0;
    if (arg != 0) {
        int* p = ModeInfo__6CActorCFPCc(self, arg);
        if (p != 0) {
            char* vtbl = *(char**)((char*)self + 0x260);
            short delta = *(short*)(vtbl + 0x260);
            int (*fn)(void*, int) = *(int (**)(void*, int))(vtbl + 0x264);
            res = fn((char*)self + delta, *p);
        }
    }
    return res;
}
