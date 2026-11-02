extern "C" void fn_801A0E30(void* textIter, int formatFlags)
{
    if (textIter != 0)
    {
        char* t = static_cast<char*>(textIter);
        *reinterpret_cast<int*>(t + 0x34) = formatFlags;
    }
}
