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

extern "C" int fn_80178218(Player* player) {
    if (player->GetMode() == 0x41) return 1;
    if (player->GetMode() == 0x42) return 1;
    if (player->GetMode() == 0x44) return 1;
    if (player->GetMode() == 0x43) return 1;
    if (player->GetMode() == 0xd8) return 1;
    if (player->GetMode() == 0xd9) return 1;
    if (player->GetMode() == 0xda) return 1;
    if (player->GetMode() == 0xdb) return 1;
    return 0;
}
