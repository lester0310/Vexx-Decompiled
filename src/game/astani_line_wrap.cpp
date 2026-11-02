extern "C" int fn_8015A068(const char* text, float maxWidth, float charWidth)
{
    if (text == 0 || charWidth <= 0.0f)
        return 0;
    int charsPerLine = static_cast<int>(maxWidth / charWidth);
    return charsPerLine > 0 ? charsPerLine : 1;
}
