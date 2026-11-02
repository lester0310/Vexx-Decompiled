// 0x80168524: Indirect virtual dispatch for target limb interaction
extern "C" void fn_80168524(void* player, unsigned char b1, unsigned char b2)
{
    char* p = static_cast<char*>(player);
    char* limb = *reinterpret_cast<char**>(p + 0xA4);
    if (limb != 0)
    {
        char** table = *reinterpret_cast<char***>(limb + 0x0C);
        if (table != 0)
        {
            char* obj0 = table[0];
            char* obj1 = table[1];
            char* obj2 = table[2];
            if (obj0 != 0)
            {
                obj0[48] = 0;
                obj0[49] = 0;
            }
            if (obj1 != 0)
            {
                obj1[48] = 0;
                obj1[49] = 0;
            }
            if (obj2 != 0)
            {
                obj2[48] = b1;
                obj2[49] = b2;
                typedef void (*Func)(void*, float);
                char* vtbl = *reinterpret_cast<char**>(obj2 + 52);
                if (vtbl != 0)
                {
                    short offset = *reinterpret_cast<short*>(vtbl + 16);
                    Func fn = *reinterpret_cast<Func*>(vtbl + 20);
                    fn(obj2 + offset, 1.0f);
                }
            }
        }
    }
}
