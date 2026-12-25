// Vexx (GJXP51) - Span Area 1: fn_801b01d0
// Address: 0x801B01D0 - 0x801B023C (size 0x6C)
// Symbol: fn_801B01D0 (fn_801B01D0)

extern "C" {
void HandleDamage__9CCreatureFR11CDamageInfoi(void*, void*);
extern const float lbl_802815E0;

struct StructB {
    char pad[0x34];
    unsigned int flags;
};

struct StructA {
    float val;
    int pad;
    StructB* actor;
};

static inline StructB* check_actor(StructB* r9) {
    if (r9 != 0) {
        int r11 = 1;
        if ((r9->flags & 8) == 0) r11 = 0;
        if (r11 != 0) return r9;
        return 0;
    }
    return 0;
}

void fn_801B01D0(void* self, StructA* arg) {
    StructB* r0 = check_actor(arg->actor);
    if (r0 == 0) {
        arg->val = lbl_802815E0;
    }
    HandleDamage__9CCreatureFR11CDamageInfoi(self, arg);
}
}
