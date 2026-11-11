extern "C" int fn_801782D8(char* self) {
    int v = 0;
    char* sub = *(char**)(self + 0x144);
    int res = 0;
    bool is_null = (sub == 0);
    if (!is_null) v = *(int*)(sub + 4);
    if (v == 0x41) goto ret_one;

    {
        char* s = sub;
        int v2 = 0;
        if (!is_null) v2 = *(int*)(s + 4);
        if (v2 == 0x42) goto ret_one;

        int v3 = 0;
        if (!is_null) v3 = *(int*)(s + 4);
        if (v3 == 0x44) goto ret_one;

        int v4 = 0;
        if (!is_null) v4 = *(int*)(s + 4);
        if (v4 == 0x43) goto ret_one;

        int v5 = 0;
        if (!is_null) v5 = *(int*)(s + 4);
        if (v5 == 0xd8) goto ret_one;

        int v6 = 0;
        if (!is_null) v6 = *(int*)(s + 4);
        if (v6 == 0xd9) goto ret_one;

        int v7 = 0;
        if (!is_null) v7 = *(int*)(s + 4);
        if (v7 == 0xda) goto ret_one;
    }

    {
        int v8 = 0;
        if (!is_null) v8 = *(int*)(sub + 4);
        if (v8 != 0xdb) return res;
    }

ret_one:
    return 1;
}
