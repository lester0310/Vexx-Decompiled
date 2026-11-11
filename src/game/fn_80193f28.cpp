// Vexx (GJXP51) - Span Area 1: fn_80193F28
// Address: 0x80193F28 - 0x80193FE0 (size 0xB8)
// Symbol: fn_80193F28 (fn_80193F28)

extern "C" {
extern const float lbl_8027CD20;
extern const float lbl_8027CD24;

void fn_80193F28(void *self) {
    void *physics;
    void *callback;
    float value;
    short thisOffset;

    physics = *(void **)((char *)self + 0x144);
    value = physics != 0
        ? *(float *)((char *)physics + 0x10)
        : lbl_8027CD20;

    if (value > lbl_8027CD24) {
        physics = *(void **)((char *)self + 0x144);
        int hasPhysics = physics != 0;
        if (hasPhysics)
            *(unsigned int *)((char *)physics + 0x24) = 0;

        callback = *(void **)((char *)self + 0x260);
        thisOffset = *(short *)((char *)callback + 0x260);
        ((void (*)(void *, int))(*(void **)((char *)callback + 0x264)))
            ((char *)self + thisOffset, 0xD1);

        void *physicsAfterCallback = *(void **)((char *)self + 0x144);
        int hasPhysics2 = physicsAfterCallback != 0;
        if (hasPhysics2)
            *(unsigned int *)((char *)physicsAfterCallback + 0x24) = 1;
    }
}
}
