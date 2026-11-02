// 0x80188304: Animate death collapse and fade to black
extern "C" int fn_80188304(void* player, float elapsed)
{
    char* p = static_cast<char*>(player);
    float timer = *reinterpret_cast<float*>(p + 0x894);
    timer -= elapsed;
    if (timer <= 0.0f)
    {
        *reinterpret_cast<float*>(p + 0x894) = 0.0f;
        return 1;
    }
    *reinterpret_cast<float*>(p + 0x894) = timer;
    return 0;
}
