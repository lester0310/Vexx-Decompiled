// NONMATCHING: 248/252 instructions (+16 bytes)
// BLOCKER: codegen
// NOTES: ## fn_801722f0

extern "C" {
extern const float lbl_8027A348;
extern const float lbl_8027A34C;
void fn_8016A064(char* self);
void fn_8017E50C(char* self);
}

// 0x801722F0
extern "C" void fn_801722F0(char* self)
{
    if (*reinterpret_cast<int*>(self + 0x84C) != 0)
        fn_8016A064(self);

    char* ptr = *reinterpret_cast<char**>(self + 0x144);
    char* valuePtr = ptr;
    int isNull = (ptr == 0);
    int value = isNull ? 0 : *reinterpret_cast<int*>(valuePtr);

    if (value == 13)
    {
        int flag = (*reinterpret_cast<int*>(self + 0xD30) != 0);
        if (flag != 0)
            fn_8017E50C(self);
    }
    else
    {
        float f;
        if (isNull != 0)
            f = lbl_8027A348;
        else
            f = *reinterpret_cast<float*>(valuePtr + 0x10);
        if (f >= lbl_8027A34C)
        {
            int flag = (*reinterpret_cast<int*>(self + 0xD30) != 0);
            if (flag != 0)
                fn_8017E50C(self);
        }
    }

    if (*reinterpret_cast<unsigned char*>(self + 0x6C) != 0)
    {
        char* table = *reinterpret_cast<char**>(self + 0x260);
        short offset = *reinterpret_cast<short*>(table + 0x260);
        void (*fn)(char*, int) = *reinterpret_cast<void (**)(char*, int)>(table + 0x264);
        fn(self + offset, 1);
    }
}
