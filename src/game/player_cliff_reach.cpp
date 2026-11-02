// 0x8016A490: Arm reach extension during ledge search
extern "C" float fn_8016A490(void* player, float extensionScale)
{
    char* p = static_cast<char*>(player);
    float armLength = *reinterpret_cast<float*>(p + 0x2A4);
    float reach = armLength * extensionScale;

    if (*reinterpret_cast<int*>(p + 0xF4) != 0)
    {
        float* pReach = reinterpret_cast<float*>(p + 0x5C0);
        reach += pReach[1] * 0.5f;
    }

    return reach;
}
