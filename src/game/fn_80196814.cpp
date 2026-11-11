extern "C" {
extern const float lbl_8027CE24;

int fn_80251790(void*, int);
void fn_802519C4(void*);
void fn_801978E4(void*, unsigned int);

void fn_80196814(void* actor)
{
    char* p = static_cast<char*>(actor);
    unsigned int selector = 0;

    if (fn_80251790(p + 0x530, 7) != 0)
    {
        int maySelect = *reinterpret_cast<int*>(p + 0x84C) != 0;
        if (!maySelect)
        {
            void* physics = *reinterpret_cast<void**>(p + 0x144);
            unsigned int type = physics != 0
                ? *reinterpret_cast<unsigned int*>(physics)
                : 0;
            maySelect = type == 0x50;
        }

        if (maySelect && *reinterpret_cast<int*>(p + 0x8AC) != 2)
        {
            char* vector = p + 0xA4C;
            char* begin = *reinterpret_cast<char**>(p + 0xA50);
            char* end = *reinterpret_cast<char**>(p + 0xA54);
            unsigned int byteLength = 0;
            if (begin != end)
            {
                unsigned long beginAddress =
                    reinterpret_cast<unsigned long>(begin);
                unsigned long endAddress = reinterpret_cast<unsigned long>(end);
                byteLength = static_cast<unsigned int>(endAddress - beginAddress);
            }
            if ((byteLength >> 3) != 0 &&
                *reinterpret_cast<int*>(begin) == 7)
            {
                fn_802519C4(vector);
            }
            selector = 3;
        }
    }

    fn_801978E4(actor, selector);
    *reinterpret_cast<float*>(p + 0xA74) = lbl_8027CE24;
}
}
