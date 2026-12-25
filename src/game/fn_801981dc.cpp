// Vexx GJXP51: shared-exit and call-signature recovery, 2026-11-19.
extern "C" {
extern const float lbl_8027CF34;
int GetRandomIdleTwitchAnimMode__13CPlayerObjectFv(void*);
int PlayAnyModeAnimationFrom__6CActorFi(void*, int);
float x_frand__Fff(float, float);

int BeginIdleTwitchAnim__13CPlayerObjectFf(char* self, float dt) {
    char* p = self;
    if (*(int*)(p + 0x26c) != 0 && *(unsigned int*)(p + 0xa3c) <= 1) {
        float v = *(float*)(p + 0x270) - dt;
        *(float*)(p + 0x270) = v;
        if (v <= lbl_8027CF34) {
            int state = GetRandomIdleTwitchAnimMode__13CPlayerObjectFv(self);
            *(int*)(p + 0xa3c) = state;
            PlayAnyModeAnimationFrom__6CActorFi(p, *(int*)(p + 0xa3c));
            *(int*)(p + 0xf54) = 0;
            *(float*)(p + 0x270) =
                x_frand__Fff(*(float*)(p + 0x4fc), *(float*)(p + 0x500));
        }
    }
    return 0;
}
}
