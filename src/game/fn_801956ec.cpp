// NONMATCHING: 164/160 instructions (-16 bytes)
// BLOCKER: frame-size
// NOTES: ### fn_801956ec — 0/40 (best 39/40, size 156/160; array form 164/160)

extern "C" {
extern const float lbl_8027CDB4;
extern const float lbl_8027CDB0;

void SetupFireBounce__13CPlayerObjectFv(void *self);
float *fn_8022DBB4(float *a, float *b) __asm__("fn_0x8022DBB4");
void *fn_800D231C(void *self);

void OnFireSetup__13CPlayerObjectFR6CActor(void *object) {
    char *self = (char *)object;
    struct {
        float arg0;
        float arg1;
        int pad[4];
    } frame;
    *(unsigned char *)(self + 0x70) = 1;
    SetupFireBounce__13CPlayerObjectFv(self);

    void *physics = *(void **)(self + 0x200);
    float first = physics != 0
        ? *(float *)((char *)physics + 0x18)
        : lbl_8027CDB4;
    float second = lbl_8027CDB0;

    frame.arg0 = first;
    frame.arg1 = second;
    float *result = fn_8022DBB4(&frame.arg0, &frame.arg1);
    float value = *result;

    void *linked = fn_800D231C(self);
    *(float *)((char *)linked + 0x18) = value;

    *(int *)(self + 0x268) = 1;
    *(int *)(self + 0xA90) = 0;
    *(float *)(self + 0xA94) = second;
}
}
