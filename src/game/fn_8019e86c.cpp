
extern "C" {
void* Player__6CLevelCFi(void* level, int index);
void* GetMiniGameAI__13CPlayerObjectCFv(void* player);
void HandleBeingRemovedFromLevel__6CActorFv(void* self);

void fn_8019E86C(char* self) {
    for (int i = 0; i < *(int*)(self + 0x2ac) + 1; i++) {
        void* player = Player__6CLevelCFi(*(void**)(self + 0x58), i);
        int flag = 1;
        if (*(void**)((char*)player + 0x288) == 0) flag = 0;
        if (flag) {
            char* cam = (char*)GetMiniGameAI__13CPlayerObjectCFv(player);
            char* vtable = *(char**)(cam + 0x260);
            short offset = *(short*)(vtable + 0x1b8);
            typedef void (*Method)(void*);
            Method m = *(Method*)(vtable + 0x1bc);
            m(cam + offset);
        }
    }
    if (*(int*)(self + 0x2c8) != 0) {
        *(int*)(self + 0x2c8) = 0;
        char* vtable = *(char**)(self + 0x260);
        short offset = *(short*)(vtable + 0x358);
        typedef void (*Method)(void*);
        Method m = *(Method*)(vtable + 0x35c);
        m(self + offset);
    }
    HandleBeingRemovedFromLevel__6CActorFv(self);
}
}
