// 0x80184CA8: Activate environment switches, levers, and mechanisms
extern "C" int fn_80184CA8(void* player, void* switchActor)
{
    char* p = static_cast<char*>(player);
    if (switchActor != 0)
    {
        *reinterpret_cast<float*>(p + 0x894) = 0.5f;
        return 1;
    }
    return 0;
}
