extern "C" void fn_801A0C3C(void* textIter, int count)
{
    if (textIter != 0)
    {
        char* t = static_cast<char*>(textIter);
        *reinterpret_cast<int*>(t + 0x2C) += count;
    }
}
