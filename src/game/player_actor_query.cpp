extern "C" void fn_8022599C(void*);
extern "C" void fn_80225E14(void*, void*);
extern "C" void fn_802256C0(void*);

// 0x80168304: Query active actors within player interaction sphere
extern "C" void fn_80168304(void* player)
{
    char* p = static_cast<char*>(player);
    fn_8022599C(p + 0xA80);

    char* cam = *reinterpret_cast<char**>(p + 0x58);
    char* node = 0;
    if (cam != 0)
    {
        char* list = *reinterpret_cast<char**>(cam + 0xAC);
        if (list != 0 && *reinterpret_cast<int*>(list + 8) != 0)
        {
            node = *reinterpret_cast<char**>(list);
        }
    }

    void* cur = node;
    while (cur != 0)
    {
        char* actor = static_cast<char*>(cur);
        unsigned int flags = *reinterpret_cast<unsigned int*>(actor + 0x34);
        if ((flags & 0x20000000U) == 0)
        {
            fn_80225E14(p + 0xA80, &cur);
        }
        fn_802256C0(&cur);
    }
}
