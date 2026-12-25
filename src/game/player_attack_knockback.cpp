struct PlayerSub {
    int mode;
};

struct Player {
    char pad[0x144];
    PlayerSub* sub;

    inline bool IsNull() const {
        return sub == 0;
    }

    inline int GetMode() const {
        return IsNull() ? 0 : sub->mode;
    }
};

extern "C" {
int fn_800D01BC(void*);

int PlayAnyModeAnimation__13CPlayerObjectFv(Player* self) {
    if (self->GetMode() == 2 ||
        self->GetMode() == 3 ||
        self->GetMode() == 4 ||
        self->GetMode() == 5) {
        int bit_set = 1;
        if ((*(unsigned int*)((char*)self + 0x44) & 0x00040000) == 0)
            bit_set = 0;
        if (bit_set == 0) {
            goto ret_one;
        }
    }
    return fn_800D01BC(self);
ret_one:
    return 1;
}
}