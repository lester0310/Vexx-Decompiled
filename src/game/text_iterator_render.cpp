extern "C" void fn_801A0F64(const void* textIter, float* outPos)
{
    if (textIter != 0 && outPos != 0)
    {
        const char* t = static_cast<const char*>(textIter);
        outPos[0] = *reinterpret_cast<const float*>(t + 0x38);
        outPos[1] = *reinterpret_cast<const float*>(t + 0x3C);
    }
}
