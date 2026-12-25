extern "C" {
extern const char* lbl_802A7BB0;
extern const char* lbl_802A7BB4;
extern const char* lbl_802A7BB8;
extern const char* lbl_802A7BBC;

void* Player__6CLevelCFi(void* level, int index);
int x_strcmp__FPCcT0(const char* a, const char* b);
void HandleHey__6CActorFR6CActorP6CActorPCcf(void* self, void* a1, void* a2, const char* msg, float f);

void HandleHey__Q26Bosses6CMummyFR6CActorP6CActorPCcf(char* self, void* a1, void* a2, const char* msg, float f) {
    const int* pMode = *(const int**)(self + 0x144);
    int mode = pMode ? *pMode : 0;

    if (mode == 16)
        return;

    int handled = 0;
    if (msg != 0) {
        if (x_strcmp__FPCcT0(lbl_802A7BB8, msg) == 0) {
            *(int*)(self + 1428) = 1;
            handled = 1;
        } else if (x_strcmp__FPCcT0(lbl_802A7BBC, msg) == 0) {
            *(int*)(self + 1400) = handled;
            handled = 1;
        }
    }

    if (handled == 0) {
        typedef void (*VFn)(void*, void*, void*, const char*, float);
        char* target = *(char**)(self + 1416);
        char* vt = *(char**)(target + 0x260);
        ((VFn)*(void**)(vt + 0x15C))(target + *(short*)(vt + 0x158), a1, a2, msg, f);
    }

    if (msg != 0) {
        void* player = Player__6CLevelCFi(*(void**)(self + 0x58), 0);
        if (a2 != self && a2 == player) {
            if (x_strcmp__FPCcT0(msg, lbl_802A7BB0) == 0) {
                *(int*)(self + 1408) = 1;
            } else if (x_strcmp__FPCcT0(msg, lbl_802A7BB4) == 0) {
                *(int*)(self + 1408) = 0;
            }
        }
    }

    HandleHey__6CActorFR6CActorP6CActorPCcf(self, a1, a2, msg, f);
}
}
