// Vexx (GJXP51) - Span Area 1: fn_801995ac
// Address: 0x801995AC - 0x8019961C (size 0x70)
// Symbol: CanPickUp__13CPlayerObjectCFRC6CActor (CanPickUp__13CPlayerObjectCFRC6CActor)

extern "C" {
int CanPickUp__6CActorCFRC6CActor();
extern const float lbl_8027CFB4;

int CanPickUp__13CPlayerObjectCFRC6CActor(void* self) {
    int ret = 0;
    void* state = *(void**)((char*)self + 0x200);
    int cond = 0;
    if (state == 0 || *(float*)((char*)state + 4) <= lbl_8027CFB4) {
        cond = 1;
    }
    if (cond == 0) {
        if (CanPickUp__6CActorCFRC6CActor() != 0) {
            ret = 1;
        }
    }
    return ret;
}
}
