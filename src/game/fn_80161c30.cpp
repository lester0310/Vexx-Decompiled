struct ActorList {
    char* at(int pos) { return *(char**)((char*)begin + pos); }
    int pad;
    void** begin;
    void** end;
    int size() const { return end - begin; }
};

extern "C" {

extern void* _g_JinxedGame;
void fn_80050268(void*, int);

void fn_80161C30() {
    char* game = (char*)_g_JinxedGame;
    {
        ActorList* vec = (ActorList*)(game + 8);
        int i = 0;
        if (i < vec->size()) {
            int off = 0;
            ActorList* cur;
            do {
                cur = (ActorList*)(game + 8);
                char* actor = *(char**)((char*)cur->begin + off);
                int flags48 = *(int*)(actor + 0x48);
                int enabled = flags48 & 1;
                int flags4c = *(int*)(actor + 0x4C);
                bool cond;
                if (!enabled || (flags48 & 0x100)) cond = false;
                else cond = !(flags4c & 0x31);
                if (cond) {
                    fn_80050268(actor, 1);
                }
                i++;
                off += 4;
            } while (i < cur->size());
        }
    }
    {
        ActorList* vec = (ActorList*)(game + 24);
        int j = 0;
        if (j < vec->size()) {
            int off = 0;
            do {
                char* actor = ((ActorList*)(game + 24))->at(off);
                int flags48 = *(int*)(actor + 0x48);
                int enabled = flags48 & 1;
                int flags4c = *(int*)(actor + 0x4C);
                bool cond;
                if (!enabled || (flags48 & 0x100)) cond = false;
                else cond = !(flags4c & 0x31);
                if (cond) {
                    fn_80050268(actor, 1);
                }
                off = ++j * 4;
            } while (j < ((ActorList*)(game + 24))->size());
        }
    }
}
}
