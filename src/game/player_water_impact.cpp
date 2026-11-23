struct PlayerSub {
    int mode;
};

struct Player {
    char pad[0x144];
    PlayerSub* sub;

    int GetMode() const {
        return sub ? sub->mode : 0;
    }
};

extern "C" int fn_80178158(Player* player) {
    if (player->GetMode() == 0x49) return 1;
    if (player->GetMode() == 0x4a) return 1;
    if (player->GetMode() == 0x4b) return 1;
    if (player->GetMode() == 0x4c) return 1;
    if (player->GetMode() == 0x4d) return 1;
    if (player->GetMode() == 0x4e) return 1;
    if (player->GetMode() == 0x50) return 1;
    if (player->GetMode() == 0x51) return 1;
    return 0;
}
