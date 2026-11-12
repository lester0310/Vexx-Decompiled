// NONMATCHING: 73/80 instructions (+28 bytes)
// BLOCKER: register-matrix
// NOTES: register matrix + merged bool mask (andi. 1 / andi. 256)

extern "C" {
extern void* _g_JinxedGame;
void fn_80050268(void*, int);

struct Vector {
    int pad;
    void** begin;
    void** end;
    int size() const { return end - begin; }
};

void fn_80161C30() {
    char* game = (char*)_g_JinxedGame;
    Vector* vec1 = (Vector*)(game + 0x8);
    for (int i = 0; i < vec1->size(); i++) {
        char* actor = (char*)vec1->begin[i];
        int flags48 = *(int*)(actor + 0x48);
        int flags4c = *(int*)(actor + 0x4C);
        bool cond = ((flags48 & 1) != 0 && (flags48 & 0x100) == 0) ? ((flags4c & 0x31) != 0) : false;
        if (cond) {
            fn_80050268(actor, 1);
        }
    }

    Vector* vec2 = (Vector*)(game + 0x18);
    for (int j = 0; j < vec2->size(); j++) {
        char* actor = (char*)vec2->begin[j];
        int flags48 = *(int*)(actor + 0x48);
        int flags4c = *(int*)(actor + 0x4C);
        bool cond = ((flags48 & 1) != 0 && (flags48 & 0x100) == 0) ? ((flags4c & 0x31) != 0) : false;
        if (cond) {
            fn_80050268(actor, 1);
        }
    }
}
}
