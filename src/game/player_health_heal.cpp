// 0x80187820: Health point restoration from hearts and pickups
extern "C" void fn_80187820(void* player, float healAmount)
{
    char* p = static_cast<char*>(player);
    float health = *reinterpret_cast<float*>(p + 0x484);
    float maxHealth = *reinterpret_cast<float*>(p + 0x488);
    health += healAmount;
    if (health > maxHealth)
        health = maxHealth;
    *reinterpret_cast<float*>(p + 0x484) = health;
}
