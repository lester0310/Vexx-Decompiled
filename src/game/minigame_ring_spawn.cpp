extern "C" void fn_801A04C4(void* ringObj, const float* pos, float radius)
{
    if (ringObj != 0 && pos != 0)
    {
        char* r = static_cast<char*>(ringObj);
        *reinterpret_cast<float*>(r + 0x48) = pos[0];
        *reinterpret_cast<float*>(r + 0x4C) = pos[1];
        *reinterpret_cast<float*>(r + 0x50) = pos[2];
        *reinterpret_cast<float*>(r + 0x88) = radius;
    }
}
