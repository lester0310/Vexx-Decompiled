extern "C" int FollowBehavior__13CJinxedCameraCFv(void*);
extern "C" void fn_80177EDC(void*);
extern "C" void* fn_80197AB0(void*);

// 0x80168DB8: Check camera behavior relative to cliff/ledge state
extern "C" void fn_80168DB8(void* player)
{
    char* p = static_cast<char*>(player);
    void* cam = *reinterpret_cast<void**>(p + 0x58);
    if (cam != 0)
    {
        int behavior = FollowBehavior__13CJinxedCameraCFv(cam);
        if ((behavior & 0x10) != 0)
            return;
    }

    int flags = *reinterpret_cast<int*>(p + 0x890);
    char* region = *reinterpret_cast<char**>(p + 0x144);
    if (flags == 0 && region != 0 && *reinterpret_cast<int*>(region) == 27)
    {
        float* pVec = *reinterpret_cast<float**>(p + 0x200);
        if (pVec != 0 && pVec[1] <= 0.0f)
        {
            fn_80177EDC(player);
            return;
        }
    }

    void* obj = fn_80197AB0(player);
    if (obj != 0)
    {
        typedef void (*Func)(void*);
        char* vtbl = *reinterpret_cast<char**>(static_cast<char*>(obj) + 0x260);
        if (vtbl != 0)
        {
            short offset = *reinterpret_cast<short*>(vtbl + 0x358);
            Func fn = *reinterpret_cast<Func*>(vtbl + 0x35C);
            fn(static_cast<char*>(obj) + offset);
        }
    }
}
