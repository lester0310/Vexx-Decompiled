// 0x80184420: Calculate forward aiming vector for object toss
extern "C" void fn_80184420(void* player, float* outAimVec)
{
    char* p = static_cast<char*>(player);
    if (outAimVec != 0)
    {
        outAimVec[0] = *reinterpret_cast<float*>(p + 0x108);
        outAimVec[1] = 0.5f;
        outAimVec[2] = *reinterpret_cast<float*>(p + 0x110);
    }
}
