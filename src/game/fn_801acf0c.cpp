// NONMATCHING: 296/300 instructions (+16 bytes)
// BLOCKER: register-matrix
// NOTES: fn_801acf0c | — | 296/300 | `Vec3` source→temp→dest copy: retail re-reads two temp fields; ours keeps them in 

struct Vec3
{
    float x;
    float y;
    float z;
};

extern "C" {
extern const float lbl_802810A8;
extern const float lbl_802810AC;

int safe_list_size(const void *list);
char *fn_80116DA4(char *self);
void fn_801ACDBC(char *self, Vec3 *a, Vec3 *b);
Vec3 fn_801171C0(char *current, const Vec3 *target, int mode, float rate);

void fn_801ACF0C(char *self)
{
    if (safe_list_size(self + 0x2F8) == 0) {
        char *p = fn_80116DA4(self);
        Vec3 tmp = *(Vec3 *)(p + 0x54C);
        *(Vec3 *)(self + 0x30C) = tmp;
    } else {
        Vec3 a;
        Vec3 b;
        Vec3 c;
        fn_801ACDBC(self, &a, &b);
        c = a;
        c.x = (c.x + b.x) * lbl_802810A8;
        c.y = (c.y + b.y) * lbl_802810A8;
        c.z = (c.z + b.z) * lbl_802810A8;
        Vec3 r = fn_801171C0(self + 0x30C, &c, 1, lbl_802810AC);
        *(Vec3 *)(self + 0x30C) = r;
    }
}
}
