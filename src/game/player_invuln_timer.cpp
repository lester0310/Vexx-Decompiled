// 0x8018798C: Post-hit invulnerability period countdown
extern "C" void fn_8018798C(void* player, float elapsed)
{
    char* p = static_cast<char*>(player);
    float invuln = *reinterpret_cast<float*>(p + 0x894);
    if (invuln > 0.0f)
    {
        invuln -= elapsed;
        if (invuln < 0.0f)
            invuln = 0.0f;
        *reinterpret_cast<float*>(p + 0x894) = invuln;
    }
}
