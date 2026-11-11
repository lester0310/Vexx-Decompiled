extern "C" {
void fn_800D6328(void* player, int action);
void fn_800D62F0(void* player, int action);

void fn_80184B88(void* player) {
    fn_800D6328(player, 4);
    fn_800D6328(player, 3);

    int type = 0;
    void* p144 = *(void**)((char*)player + 0x144);
    if (p144 != 0) {
        type = *(int*)p144;
    }
    if (type == 0x1A) {
        fn_800D6328(player, 2);
    } else {
        fn_800D62F0(player, 2);
    }

    void* p = *(void**)((char*)player + 0x144);
    void* p11 = p;
    void* node1 = 0;
    bool isNull = (p == 0);
    if (!isNull) {
        node1 = *(void**)((char*)p11 + 0xC);
    }
    if (node1 != 0) {
        void* node2 = 0;
        if (!isNull) {
            node2 = *(void**)((char*)p + 0xC);
        }
        int flag1 = 1;
        if ((*(int*)((char*)node2 + 0xC) & 8) == 0) {
            flag1 = 0;
        }
        if (flag1) {
            if (*(int*)((char*)player + 0xF54) != 0) {
                int flag2 = 1;
                if ((*(int*)((char*)player + 0x40) & 0x02000000) == 0) {
                    flag2 = 0;
                }
                if (flag2) {
                    fn_800D6328(player, 9);
                    fn_800D6328(player, 0xA);
                    return;
                }
            }
        }
    }
    fn_800D62F0(player, 9);
    fn_800D62F0(player, 0xA);
}
}
