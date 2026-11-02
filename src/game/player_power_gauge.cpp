// 0x80188774: Read current suit transform energy gauge level
extern "C" float fn_80188774(const void* player)
{
    const char* p = static_cast<const char*>(player);
    return *reinterpret_cast<const float*>(p + 0x8F4);
}
