extern "C" {
extern char lbl_802B61D8;
extern const float lbl_8027D884; // 0.0f
extern const float lbl_8027D888; // -1.0f
extern const float lbl_8027D88C; // 1.0f

void* Player__6CLevelCFi(void* level, int index);
char* fn_800D231C(void* player);
int fn_8019EA50(void* self);
char* fn_80198314(void* player);
void* __nw__FUi(unsigned int size);
void fn_801F06D0(void* actor, int flag);
void SpawnActor__6CLevelFP6CActorP6CActor(void* level, void* actor, void* parent);
void fn_801936B4(void* player, void* spawned);
void fn_8019B6E4(void* self, float dt);

void fn_8019D5DC(char* self, float dt) {
    if (*(int*)(self + 0x2C4) != 0) {
        *(float*)(self + 0x298) += dt;
    }

    *(int*)(self + 0x2A8) = 0;
    *(int*)(self + 0x2A4) = 0;
    int count = *(int*)(self + 0x2AC) + 1;

    for (int i = 0; i < count; i++) {
        char* player = (char*)Player__6CLevelCFi(*(void**)(self + 0x58), i);
        int nAll = *(int*)(self + 0x2A4);
        ((char**)(self + 0x314))[nAll] = player;
        *(int*)(self + 0x2A4) = nAll + 1;

        *(float*)(fn_800D231C(player) + 0x18) = lbl_8027D884;

        int slot = *(int*)(player + 0x5BC);
        typedef int (*VFnCheck)(void*, void*);
        char* vt = *(char**)(self + 0x260);
        if (((VFnCheck)*(void**)(vt + 0x31C))(self + *(short*)(vt + 0x318), player) == 0) {
            int nOut = *(int*)(self + 0x2A8);
            ((char**)(self + 0x324))[nOut] = player;
            *(int*)(self + 0x2A8) = nOut + 1;
            ((float*)(self + 0x304))[slot] = lbl_8027D888;
        } else if (fn_8019EA50(self) != 0) {
            float* timers = (float*)(self + 0x304);
            if (timers[slot] < lbl_8027D884) {
                timers[slot] = lbl_8027D884;
            }
            timers[slot] += dt;
            if (timers[slot] >= lbl_8027D88C) {
                timers[slot] = lbl_8027D888;
                char* prev = fn_80198314(player);
                char* spawned = (char*)__nw__FUi(752);
                fn_801F06D0(spawned, 1);

                volatile unsigned char savedByte = *(unsigned char*)(spawned + 0x2E9);
                (void)savedByte;
                *(void**)(spawned + 0x260) = &lbl_802B61D8;
                *(char**)(spawned + 0x268) = player;
                SpawnActor__6CLevelFP6CActorP6CActor(*(void**)(self + 0x58), spawned, 0);

                typedef void (*VFn0)(void*);
                char* svt = *(char**)(spawned + 0x260);
                ((VFn0)*(void**)(svt + 0x31C))(spawned + *(short*)(svt + 0x318));
                fn_801936B4(player, spawned);

                if (prev != 0) {
                    int slot2 = *(int*)(player + 0x5BC);
                    char* pvt = *(char**)(prev + 0x260);
                    ((VFn0)*(void**)(pvt + 0x1BC))(prev + *(short*)(pvt + 0x1B8));
                    ((void**)(self + 0x344))[slot2] = 0;
                }
            }
        }
    }

    fn_8019B6E4(self, dt);
}
}
