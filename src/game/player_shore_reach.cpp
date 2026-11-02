// 0x80179508: Evaluate shoreline contact and ground proximity
extern "C" int fn_80179508(void* player, float shoreDist)
{
    char* p = static_cast<char*>(player);
    if (shoreDist < 1.0f)
    {
        *reinterpret_cast<int*>(p + 0x8A8) = 0;
        return 1;
    }
    return 0;
}
