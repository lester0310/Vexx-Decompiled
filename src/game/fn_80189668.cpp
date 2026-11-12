// NONMATCHING: 72/74 instructions (+8 bytes)
// BLOCKER: register-matrix
// NOTES: fn_80189668 | 72/74 | 296/296 | store order: only diffs are `stw` order in the 12-byte `lbl_8031E440` copy (`+

extern "C" {
extern int lbl_8031E440[3];
extern const float lbl_8027C324;
extern const float lbl_8027C328;
extern const float lbl_8027C32C;
extern const float lbl_802A7AB0;

void AddPhysics__6CActorFv(void *self);
void *fn_800D2ACC(void *self);
int fn_801EF504(void *self, int value);

void fn_80189668(char *self)
{
    int s0 = ((int *)lbl_8031E440)[0];
    int s1 = ((int *)lbl_8031E440)[1];
    int s2 = ((int *)lbl_8031E440)[2];
    *(int *)(self + 0x37E0) = s0;
    int *dst = (int *)(self + 0x37E0);
    dst[2] = s2;
    dst[1] = s1;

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

    *(int *)(sub + 0x25EC) = fn_801EF504(sub, 51);

    if (*(int *)(self + 0xFB0) == 0) {
        *(int *)(self + 0xA64) = 1;
        char *q = (char *)fn_800D2ACC(self);
        char *vt = *(char **)(q + 0x58);
        short off = *(short *)(vt + 0xC0);
        typedef void (*Callback)(void *, float);
        Callback cb = *(Callback *)(vt + 0xC4);
        cb(q + off, lbl_8027C328);
    } else {
        *(int *)(self + 0xA64) = 0;
        char *q = (char *)fn_800D2ACC(self);
        char *vt = *(char **)(q + 0x58);
        short off = *(short *)(vt + 0xC0);
        typedef void (*Callback)(void *, float);
        Callback cb = *(Callback *)(vt + 0xC4);
        cb(q + off, lbl_8027C32C);
    }

    *(float *)(self + 0x35B4) = lbl_802A7AB0;
    *(float *)(self + 0x36C0) = lbl_802A7AB0;
}
}
