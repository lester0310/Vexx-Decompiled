extern "C" void fn_8015A514(void* iconObj, int isVisible)
{
    if (iconObj != 0)
    {
        char* ic = static_cast<char*>(iconObj);
        *reinterpret_cast<int*>(ic + 0x38) = isVisible;
    }
}
