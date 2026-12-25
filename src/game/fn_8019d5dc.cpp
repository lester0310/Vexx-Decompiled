struct SpawnStorage8019D5DC { char bytes[752]; };
struct PlayerSlots8019D5DC { char* entries[4]; };
struct Timers8019D5DC { float entries[4]; };
extern "C" {
extern char __vt__Q28MiniGame98CTakeAwayUserControlAI_Q28MiniGame25WaitForRoundStartBehavior_Q28MiniGame22DefaultOnReleasePolicy_;
extern const float lbl_8027D884;
extern const float lbl_8027D888;
extern const float lbl_8027D88C;

void* Player__6CLevelCFi(void* level, int index);
char* fn_800D231C(void* player);
int fn_8019EA50(void* self);
char* GetMiniGameAI__13CPlayerObjectCFv(void* player);
void __ct__Q28MiniGame17CJinxedMiniGameAIFUi(void* actor, int flag);
void SpawnActor__6CLevelFP6CActorP6CActor(void* level, void* actor, void* parent);
void fn_801936B4(void* player, void* spawned);
void Update__13CStateMachineFf(void* self, float dt);

void Update__Q28MiniGame16CMiniGameRefereeFf(char* self, float dt) {
    volatile unsigned char saved[36]; // Byte at sp+8 and frame padding.
    if (*(int*)(self + 0x2C4) != 0) {
        // Single-pass loops increase the weight of dt so ProDG keeps it in f31.
        do {
            do {
                do {
                    *(float*)(self + 0x298) += dt;
                } while (0);
            } while (0);
        } while (0);
    }

    *(int*)(self + 0x2A4) = 0;
    *(int*)(self + 0x2A8) = 0;
    int count = *(int*)(self + 0x2AC) + 1;

    for (int i = 0; i < count; i++) {
        char* player = (char*)Player__6CLevelCFi(*(void**)(self + 0x58), i);
        int scratch = *(int*)(self + 0x2A4);
        ((PlayerSlots8019D5DC*)(self + 0x314))->entries[scratch] = player;
        *(int*)(self + 0x2A4) = scratch + 1;

        *(float*)(fn_800D231C(player) + 0x18) = lbl_8027D884;

        int slot = *(int*)(player + 0x5BC);
        typedef int (*VFnCheck)(void*, void*);
        char* vt = *(char**)(self + 0x260);
        if (((VFnCheck)*(void**)(vt + 0x31C))(self + *(short*)(vt + 0x318), player) == 0) {
            int nOut = *(int*)(self + 0x2A8);
            ((PlayerSlots8019D5DC*)(self + 0x324))->entries[nOut] = player;
            *(int*)(self + 0x2A8) = nOut + 1;
            ((Timers8019D5DC*)(self + 0x304))->entries[slot] = lbl_8027D888;
        } else if (fn_8019EA50(self) != 0) {
            Timers8019D5DC* timers = (Timers8019D5DC*)(self + 0x304);
            if (timers->entries[slot] < lbl_8027D884) {
                timers->entries[slot] = lbl_8027D884;
            }
            timers->entries[slot] += dt;
            if (timers->entries[slot] >= lbl_8027D88C) {
                timers->entries[slot] = lbl_8027D888;
                char* prev = GetMiniGameAI__13CPlayerObjectCFv(player);
                char* spawned = (char*)new SpawnStorage8019D5DC;
                __ct__Q28MiniGame17CJinxedMiniGameAIFUi(spawned, 1);

                void* level = *(void**)(self + 0x58);
                scratch = *(unsigned char*)(spawned + 0x2E9);
                saved[0] = (unsigned char)scratch;

                *(void**)(spawned + 0x260) = &__vt__Q28MiniGame98CTakeAwayUserControlAI_Q28MiniGame25WaitForRoundStartBehavior_Q28MiniGame22DefaultOnReleasePolicy_;
                *(char**)(spawned + 0x268) = player;
                SpawnActor__6CLevelFP6CActorP6CActor(level, spawned, 0);

                typedef void (*VFn0)(void*);
                char* svt = *(char**)(spawned + 0x260);
                ((VFn0)*(void**)(svt + 0x31C))(spawned + *(short*)(svt + 0x318));
                fn_801936B4(player, spawned);

                if (prev != 0) {
                    char* empty = 0;
                    int slot2 = *(int*)(player + 0x5BC);
                    char* pvt = *(char**)(prev + 0x260);
                    ((VFn0)*(void**)(pvt + 0x1BC))(prev + *(short*)(pvt + 0x1B8));
                    ((PlayerSlots8019D5DC*)(self + 0x344))->entries[slot2] = empty;
                }
            }
        }
    }

    Update__13CStateMachineFf(self, dt);
}
}
