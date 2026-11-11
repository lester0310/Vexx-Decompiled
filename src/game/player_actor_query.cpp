struct List {
    char* data;
    int pad;
    int size;
};

extern "C" {
void fn_8022599C(void*);
void push_back__Q25x_stdt6vector2ZP6CActorZQ25x_stdt9allocator1ZP6CActorRCP6CActor(void*, void*);
void fn_802256C0(void*);

void fn_80168304(void* player) {
    char* actor = 0;
    char* cur;

    char* p = (char*)player;
    fn_8022599C(p + 0xA80);

    char* level = *(char**)(p + 0x58);
    List* list = *(List**)(level + 0xAC);
    char* r11 = 0;
    if (list->size != 0) {
        r11 = list->data;
    }
    cur = r11;
    char* it = (char*)&cur;

    while (true) {
        bool cond = (cur != 0);
        if (!cond) {
            break;
        }
        actor = cur;
        bool flag = true;
        if (!(*(unsigned int*)(actor + 0x34) & 0x20000000)) {
            flag = false;
        }
        if (flag) {
            push_back__Q25x_stdt6vector2ZP6CActorZQ25x_stdt9allocator1ZP6CActorRCP6CActor(p + 0xA80, &actor);
        }
        fn_802256C0(it);
    }
}
}
