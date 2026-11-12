// NONMATCHING: 61/63 instructions (+8 bytes)
// BLOCKER: codegen
// NOTES: ## fn_801b21e0

extern "C" {
extern const float lbl_80281A34;
int fn_801B1A48(char* self, float value);
}

#define CALL_VIRTUAL(self, arg) \
    do { \
        int a_ = (arg); \
        char* table_ = *reinterpret_cast<char**>((self) + 0x260); \
        short offset_ = *reinterpret_cast<short*>(table_ + 0x260); \
        void (*fn_)(char*, int) = *reinterpret_cast<void (**)(char*, int)>(table_ + 0x264); \
        fn_((self) + offset_, a_); \
    } while (0)

#define VIRTUAL_INT(self, arg) \
    (*reinterpret_cast<int (**)(char*, int)>(*reinterpret_cast<char**>((self) + 0x260) + 0x264))( \
        (self) + *reinterpret_cast<short*>(*reinterpret_cast<char**>((self) + 0x260) + 0x260), arg)

// 0x801B21E0
extern "C" void fn_801B21E0(char* self)
{
    if (*reinterpret_cast<unsigned char*>(self + 0x6C) == 0)
        return;

    char* ptr = *reinterpret_cast<char**>(self + 0x144);
    int zero = 0;
    int notNull = (ptr != 0);
    if (notNull != 0)
        *reinterpret_cast<int*>(ptr + 0x24) = zero;

    if (*reinterpret_cast<char**>(self + 0x638) != 0)
    {
        *reinterpret_cast<char**>(self + 0x638) = reinterpret_cast<char*>(zero);
        CALL_VIRTUAL(self, 4);
    }
    else if (*reinterpret_cast<char**>(self + 0x634) != 0)
    {
        *reinterpret_cast<char**>(self + 0x634) = reinterpret_cast<char*>(zero);
        CALL_VIRTUAL(self, 4);
    }
    else
    {
        int done;
        if (fn_801B1A48(self, lbl_80281A34) == 0)
            done = VIRTUAL_INT(self, 21);
        else
            done = 0;
        if (done)
            return;
        CALL_VIRTUAL(self, 2);
    }
}
