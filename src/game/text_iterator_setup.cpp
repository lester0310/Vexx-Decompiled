extern "C" void fn_801A0B84(void* textIter, int maxChars)
{
    if (textIter != 0)
    {
        char* t = static_cast<char*>(textIter);
        *reinterpret_cast<int*>(t + 0x30) = maxChars;
    }
}
