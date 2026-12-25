// Vexx (GJXP51) - Span Area 1: fn_801b5234
// Address: 0x801B5234 - 0x801B52E0 (size 0xAC)
// Symbol: AdvanceKnockout2Mode__Q26Bosses6CSumo1Ff (AdvanceKnockout2Mode__Q26Bosses6CSumo1Ff)

extern "C" {
extern const float lbl_80281F24;
extern const unsigned int lbl_802A7C30;

void AddPhysics__6CActorFv(void*);
void EndRound__Q26Bosses5CSumoFii(void*, int, int);

void AdvanceKnockout2Mode__Q26Bosses6CSumo1Ff(char* self) {
    if (*(int*)(self + 0x114) == 0)
        AddPhysics__6CActorFv(self);

    char* data = *(char**)(self + 0x114);
    float c = lbl_80281F24;
    float* v = (float*)(data + 0x1c);
    v[2] = c;
    v[1] = c;
    *(float*)(data + 0x1c) = c;

    if (*(unsigned char*)(self + 0x6c) != 0) {
        if (*(int*)(self + 0x678) == 0) {
            EndRound__Q26Bosses5CSumoFii(self, 0, 0);
            *(int*)(self + 0x678) = 1;
            char* obj = *(char**)(self + 0x260);
            short adj = *(short*)(obj + 0x68);
            void (*fn)(void*, int, void*, unsigned int) =
                *(void (**)(void*, int, void*, unsigned int))(obj + 0x6c);
            fn(self + adj, 6, self, lbl_802A7C30);
        }
    }
}
}
