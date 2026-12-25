struct Vec3 {
    float x, y, z;
    inline void ZeroXZY(float f) {
        x = f;
        y = f;
        z = f;
    }
};

extern "C" {
extern const float lbl_8027C300;
extern const Vec3 lbl_8031E428;

void AddPhysics__6CActorFv(void* self);
void PlayAnyModeAnimationFrom__6CActorFi(void* self, int arg);

void ClimbLeapCatchSetup__13CPlayerObjectFR6CActor(char* self) {
    *(int*)(self + 0xFBC) = 1;
    if (*(void**)(self + 0x114) == 0)
        AddPhysics__6CActorFv(self);
    ((Vec3*)(*(char**)(self + 0x114) + 0x1C))->ZeroXZY(lbl_8027C300);
    *(int*)(self + 0x37FC) = 0;

    int prevMode = 0;
    char* pMode = *(char**)(self + 0x144);
    if (pMode != 0)
        prevMode = *(int*)(pMode + 4);

    if (prevMode == 48) {
        switch (*(unsigned int*)(self + 0x35AC)) {
        case 0x10000:
        case 0x90000:
            PlayAnyModeAnimationFrom__6CActorFi(self, 168);
            break;
        case 0x20000:
        case 0xA0000:
            PlayAnyModeAnimationFrom__6CActorFi(self, 171);
            break;
        case 0x40000:
        case 0x50000:
        case 0x60000:
        case 0x80000:
            PlayAnyModeAnimationFrom__6CActorFi(self, 165);
            break;
        }
    } else {
        PlayAnyModeAnimationFrom__6CActorFi(self, 165);
    }

    *(Vec3*)(self + 0x37E0) = lbl_8031E428;
}
}
