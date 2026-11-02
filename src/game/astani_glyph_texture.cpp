extern "C" void* fn_8015A148(void* fontManager, int glyphId)
{
    if (fontManager != 0)
    {
        char* fm = static_cast<char*>(fontManager);
        char** textures = *reinterpret_cast<char***>(fm + 0x18);
        if (textures != 0 && glyphId >= 0 && glyphId < 128)
            return textures[glyphId];
    }
    return 0;
}
