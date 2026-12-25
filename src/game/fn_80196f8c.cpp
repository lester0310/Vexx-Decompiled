// Vexx (GJXP51) - Span Area 1: SetStepping__13CPlayerObjectFiff
// Address: 0x80196F8C - 0x80197030 (size 0xA4)
// Symbol: SetStepping__13CPlayerObjectFiff (SetStepping__13CPlayerObjectFiff)

extern "C" {
void UseStep__6CActorFi(void *self, int flag);

void *SetStepping__13CPlayerObjectFiff(void *self, int enabled, float first, float second) {
    // Unused 16-byte local: forces the retail 0x30 frame (stfd f30/f31 + stmw r30).
    float stack_pad[4];

    // A single `tmp` is reused by all three diamonds.  Keeping one pseudo live
    // across the body stops cse1 from renaming the load destination and deleting
    // the copy, which is what keeps jump_optimize from hoisting the `li 0`.
    void *container;
    void *container3;
    void *tmp;
    void *v1;
    void *v2;
    void *v3;

    (void)stack_pad;

    // The enabled flag is passed through in r4; cse folds both argument copies,
    // which lets the scheduler emit `mr r30,r4` before `mr r31,r3`.
    UseStep__6CActorFi(self, enabled);

    if (enabled != 0) {
        container = *(void **)((char *)self + 0x20C);
        if (container != 0) {
            tmp = *(void **)((char *)container + 8);
            v1 = tmp;
        } else {
            v1 = 0;
        }
        *(float *)((char *)v1 + 0x8) = first;

        container = *(void **)((char *)self + 0x20C);
        if (container != 0) {
            tmp = *(void **)((char *)container + 8);
            v2 = tmp;
        } else {
            v2 = 0;
        }
        *(float *)((char *)v2 + 0xC) = second;

        // Separate container pseudo for the last diamond: it coalesces with v3
        // into r3, while the first two diamonds stay in r9.
        container3 = *(void **)((char *)self + 0x20C);
        if (container3 != 0) {
            tmp = *(void **)((char *)container3 + 8);
            v3 = tmp;
        } else {
            v3 = 0;
        }
        *(float *)((char *)v3 + 0x10) = first;
        return v3;
    }
}
}
