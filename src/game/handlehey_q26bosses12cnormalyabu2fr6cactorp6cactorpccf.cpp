extern "C" {
extern const char* PUT_YABU2_INTO_IDLE_5839 __asm__("PUT_YABU2_INTO_IDLE$5839");
extern const char* START_ENCOUNTER_5842 __asm__("START_ENCOUNTER$5842");
extern const char* RAISE_PILLAR_5836 __asm__("RAISE_PILLAR$5836");
extern const char* lbl_802A7CE4;

int x_strcmp__FPCcT0(const char* a, const char* b);
void SetActive__6CActorFi(void* actor, int active);
void SetRendered__6CActorFi(void* actor, int rendered);
void HandleHey__Q26Bosses15CBaseNormalYabuFR6CActorP6CActorPCcf(
    void* self, void* a1, void* a2, const char* msg, float f);

void HandleHey__Q26Bosses12CNormalYabu2FR6CActorP6CActorPCcf(
    char* self, void* a1, void* a2, const char* msg, float f)
{
    volatile char pad[4];
    if (msg != 0) {
        typedef void (*VFn)(void*, int);
        if (x_strcmp__FPCcT0(msg, PUT_YABU2_INTO_IDLE_5839) == 0) {
            SetActive__6CActorFi(self, 1);
            SetRendered__6CActorFi(self, 0);
            char* vt = *(char**)(self + 0x260);
            ((VFn)*(void**)(vt + 0x264))(self + *(short*)(vt + 0x260), 25);
        } else if (x_strcmp__FPCcT0(msg, START_ENCOUNTER_5842) == 0) {
            *(int*)(self + 0x634) = 0;
            *(int*)(self + 0x640) = 1;
            char* vt = *(char**)(self + 0x260);
            ((VFn)*(void**)(vt + 0x264))(self + *(short*)(vt + 0x260), 20);
        } else if (x_strcmp__FPCcT0(msg, RAISE_PILLAR_5836) == 0) {
            char* pillar = *(char**)(*(char**)(self + 0x620));
            typedef void (*VFn4)(void*, int, void*, void*);
            char* vt = *(char**)(pillar + 0x260);
            ((VFn4)*(void**)(vt + 0x6C))(pillar + *(short*)(vt + 0x68), 6, pillar, *(void**)(pillar + 0x74));
        } else if (x_strcmp__FPCcT0(msg, lbl_802A7CE4) == 0) {
            *(int*)(self + 0x634) = 0;
            *(int*)(self + 0x640) = 1;
            if (*(unsigned char*)(self + 0x2E) == 0) {
                SetActive__6CActorFi(self, 1);
                SetRendered__6CActorFi(self, 0);
                char* vt = *(char**)(self + 0x260);
                ((VFn)*(void**)(vt + 0x264))(self + *(short*)(vt + 0x260), 25);
            } else {
                char* vt = *(char**)(self + 0x260);
                ((VFn)*(void**)(vt + 0x264))(self + *(short*)(vt + 0x260), 20);
            }
        }
    }
    HandleHey__Q26Bosses15CBaseNormalYabuFR6CActorP6CActorPCcf(self, a1, a2, msg, f);
}
}
