// Vexx (GJXP51)
extern "C" {
void SetActive__6CActorFi(void*, int);

struct Container {
    char pad[4];
    char* cur;
    char* end;
};

void fn_8019CA44(char* self) {
    Container* c = (Container*)(self + 4);
    char* end = c->end;
    char* cur = c->cur;
    while (cur != end) {
        SetActive__6CActorFi(*(void**)cur, 1);
        cur += 0x18;
    }
}
}
