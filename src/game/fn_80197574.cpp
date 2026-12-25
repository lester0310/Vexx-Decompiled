// Vexx (GJXP51) - Span Area 1: ContactWithInhibitor__13CPlayerObjectFP6CActor
// Address: 0x80197574 - 0x801975E8 (size 0x74)
// Symbol: ContactWithInhibitor__13CPlayerObjectFP6CActor (ContactWithInhibitor__13CPlayerObjectFP6CActor)

extern "C" {
extern const float lbl_8027CEAC;
int safe_list_empty(const void*);
void push_back__Q25x_stdt4list2Zt8safe_ptr1Z6CActorZQ25x_stdt9allocator1Zt8safe_ptr1Z6CActorRCt8safe_ptr1Z6CActor(void*, const void*);
}

struct safe_ptr {
    char data[12];
    safe_ptr(void* actor) __asm__("__ct__17safe_ptr_6CActor_FP6CActor");
    ~safe_ptr() __asm__("_._t8safe_ptr1Z6CActor");
};

extern "C" void ContactWithInhibitor__13CPlayerObjectFP6CActor(char* self, void* actor) {
    void* list = self + 0xAC4;
    if (safe_list_empty(list) != 0) {
        float zero = lbl_8027CEAC;
        *(float*)(self + 0xAE0) = zero;
        *(float*)(self + 0xADC) = zero;
    }
    safe_ptr sp(actor);
    push_back__Q25x_stdt4list2Zt8safe_ptr1Z6CActorZQ25x_stdt9allocator1Zt8safe_ptr1Z6CActorRCt8safe_ptr1Z6CActor(list, &sp);
}
