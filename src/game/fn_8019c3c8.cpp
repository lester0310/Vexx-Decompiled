struct IntVec {
    int pad0;
    int* begin;
    int* end;
    int* cap;
};

struct Node24 {
    char* actor;
    int other;
    IntVec neighbors;
};

struct CActorTree {
    struct CIterator {
        void* m_node;
        bool HasMore() const {
            return m_node != 0;
        }
    };
};

extern "C" {
extern const char* lbl_802A7B38;
extern const float lbl_8027D65C; // 4.01f

void fn_80252968(void* vec, void* alloc);
int x_strcmp__FPCcT0(const char* a, const char* b);
void fn_0x80223C50(void* vec, void* alloc);
void fn_80252990(void* vec, const Node24* elem);
void fn_0x802235C0(void* vec, int flag);
void fn_802256C0(void* it);
void fn_0x8022A3EC(void* vec, const int* val);

void* fn_8019C3C8(char* self, char* level) {
    Node24 node; // 8(r1), 24 B
    char alloc1; // 32(r1)
    char alloc2; // 33(r1)
    CActorTree::CIterator it; // 36(r1)
    int j; // 40(r1)
    

    *(char**)(self + 0) = level;
    char* vec = self + 4;
    fn_80252968(vec, &alloc1);

    char* tree = *(char**)(level + 0xAC);
    void* root = 0;
    if (*(int*)(tree + 8) != 0)
        root = *(void**)tree;
    it.m_node = root;

    while (it.HasMore()) {
        char* actor = (char*)it.m_node;
        int cmp = x_strcmp__FPCcT0(*(const char**)(actor + 0x74), lbl_802A7B38);
        if (cmp == 0) {
            *(void**)(actor + 0x270) = self;
            int idx = *(Node24**)(vec + 8) - *(Node24**)(vec + 4);
            *(int*)(actor + 0x268) = idx;
            node.actor = actor;
            node.other = cmp;
            fn_0x80223C50(&node.neighbors, &alloc2);
            fn_80252990(vec, &node);
            fn_0x802235C0(&node.neighbors, 2);
        }
        fn_802256C0(&it);
    }

    int count = *(Node24**)(vec + 8) - *(Node24**)(vec + 4);
    for (int i = 0; i < count; i++) {
        for (j = 0; j < count; j++) {
            if (i != j) {
                Node24* arr = *(Node24**)(vec + 4);
                char* a = arr[i].actor;
                char* b = arr[j].actor;
                float dz = *(float*)(a + 0x50) - *(float*)(b + 0x50);
                float dx = *(float*)(a + 0x48) - *(float*)(b + 0x48);
                if (dx * dx + dz * dz <= lbl_8027D65C) {
                    fn_0x8022A3EC(&arr[i].neighbors, &j);
                }
            }
        }
    }

    return self;
}
}