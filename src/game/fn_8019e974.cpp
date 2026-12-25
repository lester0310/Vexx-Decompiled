
extern "C" {
extern const char lbl_8027D894[];
extern const char lbl_8027D8A0[];
extern const float lbl_8027D91C;

void HandleHey__6CActorFR6CActorP6CActorPCcf(void* self, void* a, void* b, const char* msg, float f);
int x_strcmp__FPCcT0(const char*, const char*);

void HandleHey__Q28MiniGame16CMiniGameRefereeFR6CActorP6CActorPCcf(char* self, void* a, void* b, const char* msg, float f) {
    HandleHey__6CActorFR6CActorP6CActorPCcf(self, a, b, msg, f);
    if (x_strcmp__FPCcT0(msg, lbl_8027D894) == 0) {
        *(int*)(self + 0x2c4) = 1;
        *(float*)(self + 0x298) = lbl_8027D91C;
    } else if (x_strcmp__FPCcT0(msg, lbl_8027D8A0) == 0) {
        *(int*)(self + 0x2cc) = 1;
    }
}
}
