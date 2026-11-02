extern "C" int fn_801A0998(void* textIter, float elapsed)
{
    if (textIter != 0)
    {
        char* t = static_cast<char*>(textIter);
        float time = *reinterpret_cast<float*>(t + 0x28) + elapsed;
        *reinterpret_cast<float*>(t + 0x28) = time;
        if (time >= 0.05f)
        {
            *reinterpret_cast<float*>(t + 0x28) = 0.0f;
            *reinterpret_cast<int*>(t + 0x2C) += 1;
            return 1;
        }
    }
    return 0;
}
