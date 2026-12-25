
extern "C" {
extern const float lbl_8027D934;

int NoCollisionWith__Q28MiniGame16CMiniGameRefereeCFPC13CPlayerObjectPC6CActor(void *unused, void *stateOwner, void *flagOwner) {
    int ret = 0;
    int flag = 1;
    if ((*(unsigned int *)((char *)flagOwner + 0x34) & 8) == 0) flag = 0;
    if (flag) {
        void *state = *(void **)((char *)stateOwner + 0x200);
        int cond = 0;
        if (state == 0 || *(float *)((char *)state + 4) <= lbl_8027D934) cond = 1;
        if (cond) ret = 1;
    }
    return ret;
}
}
