extern "C" void fn_801A0618(void* textIter, int eventCause)
{
    if (textIter != 0)
    {
        char* t = static_cast<char*>(textIter);
        *reinterpret_cast<int*>(t + 0x20) = eventCause;
        *reinterpret_cast<int*>(t + 0x24) = 1;
    }
}
