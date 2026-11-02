extern "C" int FollowBehavior__13CJinxedCameraCFv(void*);

// 0x80169F58: Determine ledge corner turning and facing direction
extern "C" float fn_80169F58(void* player)
{
    char* p = static_cast<char*>(player);
    void* cam = *reinterpret_cast<void**>(p + 0x58);
    if (cam != 0)
    {
        int behavior = FollowBehavior__13CJinxedCameraCFv(cam);
        if ((behavior & 0x10) != 0)
        {
            char* region = *reinterpret_cast<char**>(p + 0x144);
            if (region != 0 && *reinterpret_cast<int*>(region) == 224 && *reinterpret_cast<int*>(p + 0x288) != 0)
            {
                return 1.0f;
            }
        }
    }

    float turnRate = *reinterpret_cast<float*>(p + 0x2AC);
    float stickX = *reinterpret_cast<float*>(p + 0x5A4);
    float stickY = *reinterpret_cast<float*>(p + 0x5A8);

    if (stickX == 0.0f && stickY == 0.0f)
        return 0.0f;

    char* region = *reinterpret_cast<char**>(p + 0x144);
    if (region != 0 && *reinterpret_cast<int*>(region) == 25)
    {
        float speed = *reinterpret_cast<float*>(p + 0x2A0);
        float limit = *reinterpret_cast<float*>(p + 0x594);
        if (limit > speed)
            return turnRate * 0.5f;
    }

    return turnRate;
}
