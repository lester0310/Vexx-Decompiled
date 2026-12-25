// Vexx (GJXP51)
extern "C" {
extern void* lbl_802B3E60;
void __ct__10CLinkEventFv(void*);
void __ct__13CPlayerAttackFv(void*);

void* __ct__33CLinkEventToApplyJinxAttackDamageFv(char* self) {
    __ct__10CLinkEventFv(self);
    *(void**)(self + 0x28) = &lbl_802B3E60;
    __ct__13CPlayerAttackFv(self + 0x2c);
    return self;
}
}
