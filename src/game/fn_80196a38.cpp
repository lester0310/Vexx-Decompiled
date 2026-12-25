// Vexx (GJXP51)
extern "C" {
char* GetJinxedCamera__13CPlayerObjectFv(void*);

void BattleCamOff__13CPlayerObjectFv(char* self) {
    *(int*)(self + 0x890) = 0;
    char* obj = GetJinxedCamera__13CPlayerObjectFv(self);
    char* vtable = *(char**)(obj + 0x260);
    short delta = *(short*)(vtable + 0x358);
    typedef void (*VFn)(void*);
    VFn fn = *(VFn*)(vtable + 0x35c);
    fn(obj + delta);
}
}
