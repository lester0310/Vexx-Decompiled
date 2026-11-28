extern "C" {
extern const float lbl_8027CFC4;

struct ActionDef {
    char pad[0x3C];
    int action;
};

struct ActionState {
    int active;
    int flags;
    float value1;
    float value2;
};

struct ActionHandler {
    void* v0;
    ActionDef* defs;
    int count;
    void* vC;
    void* v10;
    void* v14;
    ActionState* states;
};

int fn_80251BB4(const ActionHandler* handler, int action) {
    int idx = -1;
    int i = 0;
    while (idx < 0 && i < handler->count) {
        if (handler->defs[i].action == action)
            idx = i;
        i++;
    }
    if (idx < 0) return 0;
    ActionState* s = &handler->states[idx];
    if (s->active == 0) return 0;
    if (s->flags == 0) return 0;
    return 1;
}

void* fn_80251C3C(void* container, void* pos) {
    char** c = (char**)container;
    char* start = c[1];
    char* finish = c[2];
    unsigned int n = ((char*)finish - (char*)pos) >> 4;
    if (1 < n) {
        char* cur = (char*)pos;
        char* next = (char*)pos + 16;
        for (unsigned int count = n - 1; count > 0; --count) {
            *(int*)(cur + 0) = *(int*)(next + 0);
            *(int*)(cur + 4) = *(int*)(next + 4);
            *(int*)(cur + 8) = *(int*)(next + 8);
            *(int*)(cur + 12) = *(int*)(next + 12);
            cur += 16;
            next += 16;
        }
    }
    c[2] = finish - 16;
    return pos;
}

void fn_80251CE8(void* container) {
    char** c = (char**)container;
    char* start = c[1];
    char* finish = c[2];
    int n = (finish - start) >> 3;
    if (n != 0) {
        c[2] = finish - (n << 3);
    }
}

void fn_80251D20(void* self) {
    int count = *(int*)((char*)self + 8);
    for (int i = 0; i < count; ++i) {
        char* state = *(char**)((char*)self + 24) + i * 16;
        *(int*)(state + 0) = 0;
        *(int*)(state + 4) = 0;
        *(float*)(state + 8) = lbl_8027CFC4;
        *(float*)(state + 12) = lbl_8027CFC4;
    }
}
}
