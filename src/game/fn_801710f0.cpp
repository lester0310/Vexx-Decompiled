struct ActorVtbl {
    char pad[0xB8];
    short offset;
    float (*func)(void*);
};

struct Actor {
    char pad[0x58];
    ActorVtbl* vtbl;
};

extern "C" {
extern const float lbl_802A7AFC;
extern const float lbl_8027A2CC;
extern const float lbl_8027A2D0;
extern const float lbl_8027A2D4;
extern const float lbl_8027A2D8;
extern const float lbl_8027A2DC;
extern const float lbl_8027A2E0;

Actor* Mesh__6CActorFv(void*);

void MoveActiveHandPoleClimbing__13CPlayerObjectFf(char* self, float dt) {
    float f31 = lbl_802A7AFC * dt;
    Actor* act = Mesh__6CActorFv(self);
    ActorVtbl* vtbl = *(ActorVtbl**)((char*)act + 0x58);
    char* target = (char*)act + vtbl->offset;
    float f1 = ((float (*)(void*))vtbl->func)(target);

    int* pMode = *(int**)(self + 0x144);
    int mode = 0;
    if (pMode != 0)
        mode = *pMode;

    if (mode == 73) {
        if (f1 > lbl_8027A2CC && f1 < lbl_8027A2D0)
            return;
        if (f1 > lbl_8027A2D4 && f1 < lbl_8027A2D8)
            return;
    }

    if (*(float*)(self + 0x5A8) > lbl_8027A2DC) {
        f31 = -f31;
    }

    if (f31 < lbl_8027A2DC) {
        int idx = *(int*)(self + 2660);
        char* p2704 = *(char**)(self + 2704);
        const float* arr = (const float*)(self + 2716);
        float limit = *(float*)(p2704 + 152) * lbl_8027A2E0;
        float cur = arr[idx * 3];
        float neg_limit = -limit;
        if (cur + f31 < neg_limit) {
            f31 = neg_limit - cur;
        }
    } else {
        int idx = *(int*)(self + 2660);
        char* p2704 = *(char**)(self + 2704);
        const float* arr = (const float*)(self + 2716);
        float limit = *(float*)(p2704 + 152) * lbl_8027A2E0;
        float cur = arr[idx * 3];
        if (cur + f31 > limit) {
            f31 = limit - cur;
        }
    }

    *(float*)(self + 2716) += f31;
    *(float*)(self + 2728) += f31;
}
}
