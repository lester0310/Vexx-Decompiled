// The pointer chain and mode numbers are established by the retail DOL;
// the types and names of the referenced objects are not yet recovered.
extern "C" int fn_8017DF58(const void* player)
{
    const char* p = static_cast<const char*>(player);
    const char* link = *reinterpret_cast<const char* const*>(p + 0x20C);
    if (link != 0)
    {
        const char* state = *reinterpret_cast<const char* const*>(link + 8);
        if (state != 0 && *reinterpret_cast<const int*>(state + 4) != 0)
            return 1;
    }
    const int* mode = *reinterpret_cast<const int* const*>(p + 0x144);
    return mode != 0 && *mode == 0x18;
}
