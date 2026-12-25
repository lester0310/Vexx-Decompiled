extern "C" {
extern const char* lbl_802A7BB0;
extern const char* lbl_802A7BB4;

void* Player__6CLevelCFi(void* level, int index);
int x_strcmp__FPCcT0(const char* a, const char* b);
void HandleHey__6CActorFR6CActorP6CActorPCcf(void* self, void* a1, void* a2, const char* msg, float f);

void HandleHey__Q26Bosses10CBaseMummyFR6CActorP6CActorPCcf(char* self, void* a1, void* a2, const char* msg, float f) {
    if (msg != 0) {
        void* player = Player__6CLevelCFi(*(void**)(self + 0x58), 0);
        if (a2 != self && a2 == player) {
            if (x_strcmp__FPCcT0(msg, lbl_802A7BB0) == 0) {
                *(int*)(self + 0x580) = 1;
            } else if (x_strcmp__FPCcT0(msg, lbl_802A7BB4) == 0) {
                *(int*)(self + 0x580) = 0;
            }
        }
    }
    HandleHey__6CActorFR6CActorP6CActorPCcf(self, a1, a2, msg, f);
}
}
