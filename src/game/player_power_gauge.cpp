// 0x80188774: Reset and initialise the player suit transform energy gauge
struct Vec3 {
    float x, y, z;
};

extern "C" {
extern const float lbl_802A7A28;
extern Vec3 lbl_8031E410;

void fn_800D1EE8(void *self, unsigned int flags);
void LedgeShimmyExit__13CPlayerObjectFR6CActor(void *object);
}

extern "C" void LedgeShimmyExit__13CPlayerObjectFR6CActor(void *object) {
    char *self = (char *)object;

    *(int *)(self + 0xA68) = 0;
    *(int *)(self + 0xA64) = 2;
    fn_800D1EE8(self, *(unsigned int *)(self + 0x40) | 0x1C);

    char *gauge = self + 0xF68;
    *(int *)(gauge + 0x54) = 0;
    float level = lbl_802A7A28;

    char *limb = *(char **)(self + 0xA4);
    char **table = *(char ***)(limb + 0x0C);
    char *sub = table[2];
    char *vtable = *(char **)(sub + 52);
    short offset = *(short *)(vtable + 16);
    typedef void (*Func)(void *, float);
    Func fn = *(Func *)(vtable + 20);
    fn(sub + offset, level);

    *(Vec3 *)(self + 0x37E0) = lbl_8031E410;
}
