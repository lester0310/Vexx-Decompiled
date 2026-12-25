struct Sub {
    char pad[0x24];
    int field_24;
};

extern "C" {
void EndRound__Q26Bosses5CSumoFii(void*, int, void*);

void AdvanceLaughMode__Q26Bosses5CSumoFf(void* self) {
    if (*(unsigned char*)((char*)self + 0x6c) != 0) {
        void* vtbl = *(void**)((char*)self + 0x260);
        typedef void* (*VFunc1)(void*);
        short off1 = *(short*)((char*)vtbl + 0x6a8);
        VFunc1 fn1 = *(VFunc1*)((char*)vtbl + 0x6ac);
        void* res = fn1((char*)self + off1);

        EndRound__Q26Bosses5CSumoFii(self, 1, res);

        Sub* sub = *(Sub**)((char*)self + 0x144);
        bool has = (sub != 0);
        if (has) {
            sub->field_24 = 0;
        }

        void* vtbl2 = *(void**)((char*)self + 0x260);
        typedef void (*VFunc2)(void*, int);
        short off2 = *(short*)((char*)vtbl2 + 0x260);
        VFunc2 fn2 = *(VFunc2*)((char*)vtbl2 + 0x264);
        fn2((char*)self + off2, 1);
    }
}
}
