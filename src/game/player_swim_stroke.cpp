struct PlayerSub {
    int unk;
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

extern "C" int fn_801782D8(Player* player) {
    int ret = 0;
    if (player->GetMode() == 0x41 ||
        player->GetMode() == 0x42 ||
        player->GetMode() == 0x44 ||
        player->GetMode() == 0x43 ||
        player->GetMode() == 0xd8 ||
        player->GetMode() == 0xd9 ||
        player->GetMode() == 0xda ||
        player->GetMode() == 0xdb) {
        ret = 1;
    }
    return ret;
}
