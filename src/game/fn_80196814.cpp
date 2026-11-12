// NONMATCHING: 42/46 instructions (+16 bytes)
// BLOCKER: constant-pool
// NOTES: `fn_80196814` | 46 | 42/46 words: identical code but `begin` in `r4` vs `r9` and length in `r9` vs `r11`; allo

extern "C" {
extern const float lbl_8027CE24;

int fn_80251790(void*, int);
void fn_802519C4(void*);
void fn_801978E4(void*, unsigned int);

struct CVector { int unk; char* begin; char* end; };

void fn_80196814(void* actor)
{
    char* p = static_cast<char*>(actor);
    unsigned int selector = 0;

    if (fn_80251790(p + 0x530, 7) != 0)
    {
        if (*reinterpret_cast<int*>(p + 0x84C) == 0)
        {
            void* physics = *reinterpret_cast<void**>(p + 0x144);
            unsigned int type = 0;
            if (physics != 0)
                type = *reinterpret_cast<unsigned int*>(physics);
            if (type != 0x50)
                goto end;
        }

        if (*reinterpret_cast<int*>(p + 0x8AC) != 2)
        {
            CVector* vector = reinterpret_cast<CVector*>(p + 0xA4C);
            if (((unsigned int)(vector->end - vector->begin) >> 3) != 0 &&
                *reinterpret_cast<int*>(vector->begin) == 7)
            {
                fn_802519C4(vector);
            }
            selector = 3;
        }
    }

end:
    fn_801978E4(actor, selector);
    *reinterpret_cast<float*>(p + 0xA74) = lbl_8027CE24;
}
}
