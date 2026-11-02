// 0x80186248: Fire damage tick and burn status effect
extern "C" void fn_80186248(void* player, float burnDuration)
{
    char* p = static_cast<char*>(player);
    *reinterpret_cast<float*>(p + 0x8E0) = burnDuration;
    *reinterpret_cast<unsigned int*>(p + 0xA6C) |= 0x40U;
}
