extern "C" void fn_8015A0F0(void* textObj, float scrollDelta)
{
    if (textObj != 0)
    {
        char* s = static_cast<char*>(textObj);
        *reinterpret_cast<float*>(s + 12) += scrollDelta;
    }
}
