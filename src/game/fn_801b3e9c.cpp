extern "C" {
void AdvancePresummonMode__Q26Bosses5CSumoFf(void* self);
}

void AdvancePresummonMode__Q26Bosses5CSumoFf(void* self) {
    char* obj = (char*)self;
    if (*(unsigned char*)(obj + 0x6c) != 0) {
        char* sub = *(char**)(obj + 0x144);
        bool has_sub = (sub != 0);
        if (has_sub) {
            *(int*)(sub + 0x24) = 0;
        }
        char* vtbl = *(char**)(obj + 0x260);
        short delta = *(short*)(vtbl + 0x6d0);
        void (*fn)(void*) = *(void (**)(void*))(vtbl + 0x6d4);
        fn(obj + delta);
    }
}
