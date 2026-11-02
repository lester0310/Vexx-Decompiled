// 0x80177E28: Apply drag and velocity dampening when swimming in water
extern "C" void fn_80177E28(void* player, float dampRate, float elapsed)
{
    char* p = static_cast<char*>(player);
    char* phys = *reinterpret_cast<char**>(p + 0x114);
    if (phys != 0)
    {
        float* pVel = reinterpret_cast<float*>(phys + 0x1C);
        pVel[0] -= pVel[0] * dampRate * elapsed;
        pVel[2] -= pVel[2] * dampRate * elapsed;
    }
}
