// 0x80180470: Calculate damage scalar based on current claw power charge
extern "C" float fn_80180470(void* player, float baseDamage)
{
    char* p = static_cast<char*>(player);
    float charge = *reinterpret_cast<float*>(p + 0x4B8);
    if (charge > 1.0f)
        return baseDamage * charge;
    return baseDamage;
}
