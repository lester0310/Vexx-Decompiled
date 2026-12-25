
struct Vec3 {
    int x, y, z;
};
// NONMATCHING: 72/74 instructions (+8 bytes)
// BLOCKER: register-matrix
// NOTES: MonkeyBarForwardSetup__13CPlayerObjectFR6CActor | 72/74 | 296/296 | store order: only diffs are `stw` order in the 12-byte `fPLAYER_POS_RELATIVE_TO_HAND_MIDPOINT_MONKEYBAR` copy (`+

extern "C" {
extern Vec3 fPLAYER_POS_RELATIVE_TO_HAND_MIDPOINT_MONKEYBAR;
extern const float lbl_8027C324;
extern const float lbl_8027C328;
extern const float lbl_8027C32C;
extern const float fPLAYER_MONKEYBAR_PROBE_LENGTH;

void AddPhysics__6CActorFv(void *self);
void *Mesh__6CActorFv(void *self);
int GetClimbHandPosSlotFromMode__12CPlayerClimbF13eMascotAIMode(void *self, int value);

void MonkeyBarForwardSetup__13CPlayerObjectFR6CActor(char *self)
{
    *(Vec3 *)(self + 0x37E0) = fPLAYER_POS_RELATIVE_TO_HAND_MIDPOINT_MONKEYBAR;

    char *sub = self + 0xF68;
    *(int *)(sub + 0x54) = 1;

    if (*(int *)(self + 0x114) == 0)
        AddPhysics__6CActorFv(self);

    float c = lbl_8027C324;
    char *physics = *(char **)(self + 0x114);
    float *a = (float *)(physics + 0x1C);
    float *b = (float *)(self + 0x11C);
    a[2] = c;
    a[1] = c;
    a[0] = c;
    b[2] = c;
    b[1] = c;
    *(int *)(self + 0xA64) = 2;
    b[0] = c;

    *(int *)(sub + 0x25EC) = GetClimbHandPosSlotFromMode__12CPlayerClimbF13eMascotAIMode(sub, 51);

    if (*(int *)(self + 0xFB0) == 0) {
        *(int *)(self + 0xA64) = 1;
        char *q = (char *)Mesh__6CActorFv(self);
        char *vt = *(char **)(q + 0x58);
        short off = *(short *)(vt + 0xC0);
        typedef void (*Callback)(void *, float);
        Callback cb = *(Callback *)(vt + 0xC4);
        cb(q + off, lbl_8027C328);
    } else {
        *(int *)(self + 0xA64) = 0;
        char *q = (char *)Mesh__6CActorFv(self);
        char *vt = *(char **)(q + 0x58);
        short off = *(short *)(vt + 0xC0);
        typedef void (*Callback)(void *, float);
        Callback cb = *(Callback *)(vt + 0xC4);
        cb(q + off, lbl_8027C32C);
    }

    *(float *)(self + 0x35B4) = fPLAYER_MONKEYBAR_PROBE_LENGTH;
    *(float *)(self + 0x36C0) = fPLAYER_MONKEYBAR_PROBE_LENGTH;
}
}
