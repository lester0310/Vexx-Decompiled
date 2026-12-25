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
void* GetJinxedCamera__13CPlayerObjectFv(void*);
void fn_80177D00(void*);
void FirstPersonOn__13CJinxedCameraFv(void*);

void FirstPersonOn__13CPlayerObjectFv(Player* player) {
    void* res = GetJinxedCamera__13CPlayerObjectFv(player);
    int arg = 0x1a;

    if (player->GetMode() == 0x34 || player->GetMode() == 0x35) {
        fn_80177D00(player);
    } else {
        if (player->GetMode() == 0x3f) {
            arg = 0xd7;
        }
        char* self = (char*)player;
        char* vtbl = *(char**)(self + 0x260);
        short off = *(short*)(vtbl + 0x260);
        typedef void (*VFunc)(void*, int);
        VFunc fn = *(VFunc*)(vtbl + 0x264);
        fn(self + off, arg);
    }

    FirstPersonOn__13CJinxedCameraFv(res);
}
}

