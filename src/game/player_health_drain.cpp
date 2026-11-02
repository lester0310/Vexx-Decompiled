// 0x80187280: Health point decrement and vitality warning threshold check
extern "C" int fn_80187280(void* player, float drainRate, float elapsed)
{
    char* p = static_cast<char*>(player);
    float health = *reinterpret_cast<float*>(p + 0x484);
    health -= drainRate * elapsed;
    if (health <= 0.0f)
    {
        health = 0.0f;
        *reinterpret_cast<float*>(p + 0x484) = 0.0f;
        return 1;
    }
    *reinterpret_cast<float*>(p + 0x484) = health;
    return 0;
}
