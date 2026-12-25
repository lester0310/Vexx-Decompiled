extern "C" {
extern const float lbl_80279F10;
extern void* _g_JinxedGame;

int FollowBehavior__13CJinxedCameraCFv(void*);
void fn_80177EDC(void*);
void* GetJinxedCamera__13CPlayerObjectFv(void*);

// 0x80168DB8: Check camera behavior relative to cliff/ledge state
void ManageBattleCam__13CPlayerObjectFv(void* player)
{
    char* p = static_cast<char*>(player);
    int behavior = FollowBehavior__13CJinxedCameraCFv(
        *reinterpret_cast<void**>(p + 0x58));
    if ((behavior & 0x10) != 0)
        return;

    int flags = *reinterpret_cast<int*>(p + 0x890);

    if (flags == 0)
    {
        char* region = *reinterpret_cast<char**>(p + 0x144);
        int regionId = 0;
        if (region != 0)
            regionId = *reinterpret_cast<int*>(region);
        if (regionId != 27)
            goto afterCamera;
    }

    {
        float* pVec = *reinterpret_cast<float**>(p + 0x200);
        bool skip = pVec == 0 || pVec[1] <= lbl_80279F10;
        if (!skip)
        {
            char* game = static_cast<char*>(_g_JinxedGame);
            if (*reinterpret_cast<int*>(game + 0x154) != 0)
            {
                fn_80177EDC(player);
                return;
            }
        }
    }

afterCamera:
    if (GetJinxedCamera__13CPlayerObjectFv(player) != 0)
    {
        char* obj = static_cast<char*>(GetJinxedCamera__13CPlayerObjectFv(player));
        char* vtbl = *reinterpret_cast<char**>(obj + 0x260);
        short offset = *reinterpret_cast<short*>(vtbl + 0x358);
        void (*fn)(void*) = *reinterpret_cast<void (**)(void*)>(vtbl + 0x35C);
        fn(obj + offset);
    }
}
}
