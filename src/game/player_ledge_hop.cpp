extern "C" void fn_80168524(void*, unsigned char, unsigned char);

// 0x8016A2E8: Small hop to align hand placement across gap
extern "C" void fn_8016A2E8(void* player, int direction, float hopDist)
{
    char* p = static_cast<char*>(player);
    if (direction != 0)
    {
        float* pPos = reinterpret_cast<float*>(p + 0x5C0);
        pPos[0] += hopDist;
        fn_80168524(player, 1, 1);
    }
}
