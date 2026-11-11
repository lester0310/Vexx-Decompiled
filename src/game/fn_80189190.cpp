// Vexx (GJXP51) - Span Area 1: fn_80189190
// Address: 0x80189190 - 0x801892EC (size 0x15C)
// Symbol: fn_80189190 (fn_80189190)



extern "C" {
extern const float lbl_8027C30C;
extern const float lbl_8027C310;
extern const float lbl_8027C314;
extern const float lbl_802A7AD8[];

void *fn_800D2ACC(void *self);
int fn_8018F064(void *self);
void fn_801744CC(float *position, void *self);
void fn_801746A0(void *self, const float *position, float distance);
void OrientPlayerOnCliff(void *self);
void fn_801EE2D0(void *subobject);

static inline void fn_80189190_dispatch(void *self, int event) {
    void *descriptor = *(void **)((char *)self + 0x260);
    short thisOffset = *(short *)((char *)descriptor + 0x260);
    void (*callback)(void *, int) =
        (void (*)(void *, int))(*(void **)((char *)descriptor + 0x264));
    callback((char *)self + thisOffset, event);
}

void fn_80189190(void *self) {
    void *queryObject = fn_800D2ACC(self);
    void *queryDescriptor = *(void **)((char *)queryObject + 0x58);
    short queryOffset = *(short *)((char *)queryDescriptor + 0x100);
    int (*query)(void *) =
        (int (*)(void *))(*(void **)((char *)queryDescriptor + 0x104));

    if (query((char *)queryObject + queryOffset) != 0) {
        fn_80189190_dispatch(self, 0x2E);
        return;
    }

    if (fn_8018F064(self) != 0)
        return;

    float position[3];
    fn_801744CC(position, self);
    fn_801746A0(self, position, lbl_802A7AD8[0]);
    OrientPlayerOnCliff(self);

    void *physics = *(void **)((char *)self + 0x144);
    float physicsValue = physics != 0
        ? *(float *)((char *)physics + 0x10)
        : lbl_8027C30C;

    if (!(physicsValue <= lbl_8027C310)) {
        float lateral = *(float *)((char *)self + 0x5A8);
        if (!(lateral >= lbl_8027C314)) {
            fn_80189190_dispatch(self, 0x2A);
            return;
        }
        if (!(lateral <= lbl_8027C310)) {
            fn_80189190_dispatch(self, 0x2B);
            return;
        }

        float vertical = *(float *)((char *)self + 0x5A4);
        if (!(vertical >= lbl_8027C314)) {
            fn_80189190_dispatch(self, 0x2C);
            return;
        }
        if (!(vertical <= lbl_8027C310)) {
            fn_80189190_dispatch(self, 0x2D);
            return;
        }
    }

    if (*(void **)((char *)self + 0x37FC) != 0)
        fn_801EE2D0((char *)self + 0xF68);
}
}
