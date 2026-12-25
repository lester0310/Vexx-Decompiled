extern "C" {
extern const float lbl_802815F0;
void* Player__6CLevelCFi(void* level, int index);

typedef void (*VFn)(void*, int);
struct Entry { short delta; short pad; VFn fn; };

void AdvanceTauntMode__Q26Bosses6CMummyFf(char* self) {
    if (*(unsigned char*)(self + 0x6c) != 0) {
        void* player = Player__6CLevelCFi(*(void**)(self + 0x58), 0);
        float* p512 = *(float**)((char*)player + 0x200);
        int cond = (p512 == 0 || p512[1] <= lbl_802815F0);
        if (cond) {
            char* vtable = *(char**)(self + 0x260);
            Entry* entry = (Entry*)(vtable + 0x260);
            entry->fn(self + entry->delta, 1);
        } else {
            char* r9 = *(char**)(self + 0x588);
            *(int*)(r9 + 0x59c) = 0;
            char* vtable = *(char**)(self + 0x260);
            Entry* entry = (Entry*)(vtable + 0x260);
            entry->fn(self + entry->delta, 19);
        }
    }
}
}
