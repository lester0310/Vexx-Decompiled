extern "C" {
extern const float lbl_80279F78;
extern const float lbl_80279F7C;
extern const float lbl_80279F80;
extern const float lbl_802A7A50;
extern const float lbl_802A7A54;
extern const float lbl_802A7B0C;

int FollowBehavior__13CJinxedCameraCFv(void*);

// 0x80169F58: Determine ledge corner turning and facing direction
float CurrentMaxHorizontalVelocity__13CPlayerObjectCFv(void* player)
{
    char* p = static_cast<char*>(player);
    int behavior = FollowBehavior__13CJinxedCameraCFv(
        *reinterpret_cast<void**>(p + 0x58));
    if ((behavior & 0x10) != 0)
    {
        char* region = *reinterpret_cast<char**>(p + 0x144);
        int regionId = 0;
        if (region != 0)
            regionId = *reinterpret_cast<int*>(region);
        if (regionId == 224)
        {
            bool active = *reinterpret_cast<int*>(p + 0x288) != 0;
            if (active)
                return lbl_80279F78;
        }
    }

    float result = *reinterpret_cast<float*>(p + 0x2AC);
    if (*reinterpret_cast<float*>(p + 0x844) < lbl_802A7A50)
    {
        bool bothZero =
            *reinterpret_cast<float*>(p + 0x5A4) == lbl_80279F7C
            && *reinterpret_cast<float*>(p + 0x5A8) == lbl_80279F7C;
        if (!bothZero)
            result = lbl_802A7A54;
    }

    char* region2 = *reinterpret_cast<char**>(p + 0x144);
    int regionId2 = 0;
    if (region2 != 0)
        regionId2 = *reinterpret_cast<int*>(region2);
    if (regionId2 == 25)
    {
        float limit = *reinterpret_cast<float*>(p + 0x594);
        result = lbl_802A7B0C;
        float speed = *reinterpret_cast<float*>(p + 0x2A0);
        if (limit > speed)
            result = result * lbl_80279F80;
    }

    return result;
}
}
