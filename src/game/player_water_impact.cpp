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

extern "C" int fn_80178158(Player* player) {
    int ret = 0;
    if (player->GetMode() == 0x49 ||
        player->GetMode() == 0x4a ||
        player->GetMode() == 0x4b ||
        player->GetMode() == 0x4c ||
        player->GetMode() == 0x4d ||
        player->GetMode() == 0x4e ||
        player->GetMode() == 0x50 ||
        player->GetMode() == 0x51) {
        ret = 1;
    }
    return ret;
}
