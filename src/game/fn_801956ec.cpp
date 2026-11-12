// NONMATCHING: 164/160 instructions (-16 bytes)
// BLOCKER: frame-size
// NOTES: ### fn_801956ec — 0/40 (best 39/40, size 156/160; array form 164/160)

extern "C" {
extern const float lbl_8027CDB4;
extern const float lbl_8027CDB0;

void fn_8017283C(void *self);
float *fn_8022DBB4(float *a, float *b);
void *fn_800D231C(void *self);

void fn_801956EC(void *object) {
    char *self = (char *)object;
    *(unsigned char *)(self + 0x70) = 1;
    fn_8017283C(self);

    void *physics = *(void **)(self + 0x200);
    float first = physics != 0
        ? *(float *)((char *)physics + 0x18)
        : lbl_8027CDB4;
    float second = lbl_8027CDB0;

    float args[2];
    args[0] = first;
    args[1] = second;
    float *result = fn_8022DBB4(&args[0], &args[1]);
    float value = *result;

    void *linked = fn_800D231C(self);
    *(float *)((char *)linked + 0x18) = value;

    *(float *)(self + 0xA94) = second;
    *(int *)(self + 0x268) = 1;
    *(int *)(self + 0xA90) = 0;
}
}
