extern "C" int fn_80159E28(const char* astaniEncoded, int index)
{
    if (astaniEncoded == 0 || index < 0)
        return 0;
    return static_cast<unsigned char>(astaniEncoded[index]) ^ 0x5A;
}
