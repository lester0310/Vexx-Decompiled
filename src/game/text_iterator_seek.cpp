extern "C" void fn_801A0D74(void* textIter, int offset)
{
    if (textIter != 0)
    {
        char* t = static_cast<char*>(textIter);
        *reinterpret_cast<int*>(t + 0x2C) = offset;
    }
}
