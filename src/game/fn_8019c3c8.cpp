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

struct NodeVec {
    int pad0;
    Node24* begin;
    Node24* end;
    Node24* cap;
    Node24& at(int n) { return *(begin + n); }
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

void __ct__Q25x_std158vector_Q48MiniGame20CFallAwayGameReferee14CFallAwayArena13ArenaPlatform_Q25x_std75allocator_Q48MiniGame20CFallAwayGameReferee14CFallAwayArena13ArenaPlatform__FRCQ25x_std75allocator_Q48MiniGame20CFallAwayGameReferee14CFallAwayArena13ArenaPlatform_(void* vec, void* alloc);
int x_strcmp__FPCcT0(const char* a, const char* b);
void __ct__Q25x_std32vector_i_Q25x_std12allocator_i__FRCQ25x_std12allocator_i_(void* vec, void* alloc);
void push_back__Q25x_std158vector_Q48MiniGame20CFallAwayGameReferee14CFallAwayArena13ArenaPlatform_Q25x_std75allocator_Q48MiniGame20CFallAwayGameReferee14CFallAwayArena13ArenaPlatform__FRCQ48MiniGame20CFallAwayGameReferee14CFallAwayArena13ArenaPlatform(void* vec, const Node24* elem);
void __dt__Q25x_std32vector_i_Q25x_std12allocator_i__Fv(void* vec, int flag);
void fn_802256C0(void* it);
void push_back__Q25x_std32vector_i_Q25x_std12allocator_i__FRCi(void* vec, const int* val);
}

// Empty STL-style allocator; default-argument temporaries become the
// purge_addressof byte slots at 32(r1)/33(r1).
struct Alloc {
    Alloc() {}
};

// Temporary node: constructed, pushed, then destroyed (vector<int> dtor).
struct NodeT {
    char* actor;
    int other;
    IntVec neighbors;
    NodeT(char* a, int o, const Alloc& al = Alloc()) : actor(a), other(o) {
        __ct__Q25x_std32vector_i_Q25x_std12allocator_i__FRCQ25x_std12allocator_i_(&neighbors, (void*)&al);
    }
    ~NodeT() { __dt__Q25x_std32vector_i_Q25x_std12allocator_i__Fv(&neighbors, 2); }
};

static inline void initVec(void* v, const Alloc& al = Alloc()) {
    __ct__Q25x_std158vector_Q48MiniGame20CFallAwayGameReferee14CFallAwayArena13ArenaPlatform_Q25x_std75allocator_Q48MiniGame20CFallAwayGameReferee14CFallAwayArena13ArenaPlatform__FRCQ25x_std75allocator_Q48MiniGame20CFallAwayGameReferee14CFallAwayArena13ArenaPlatform_(v, (void*)&al);
}

static inline void pushNode(void* v, const NodeT& n) {
    push_back__Q25x_std158vector_Q48MiniGame20CFallAwayGameReferee14CFallAwayArena13ArenaPlatform_Q25x_std75allocator_Q48MiniGame20CFallAwayGameReferee14CFallAwayArena13ArenaPlatform__FRCQ48MiniGame20CFallAwayGameReferee14CFallAwayArena13ArenaPlatform(v, (const Node24*)&n);
}

extern "C" {
void* __ct__Q38MiniGame20CFallAwayGameReferee14CFallAwayArenaFP6CLevel(char* self, char* level) {
    CActorTree::CIterator it; // 36(r1)
    int j;                    // 40(r1)
    // Frame spacer: an 8-byte local whose address escapes only after j's,
    // so purge_addressof gives it 48(r1); flow then deletes the dead cycle.
    long long spacer;
    int acc = 0, acc2 = 0;

    *(char**)(self + 0) = level;
    char* vec = self + 4;
    initVec(vec);

    char* tree = *(char**)(level + 0xAC);
    void* root = 0;
    if (*(int*)(tree + 8) != 0)
        root = *(void**)tree;
    it.m_node = root;

    // Keeps retail's callee-saved copy (mr r28,r31): the dead store makes
    // vec's lifetime distinct from nodes.
    char* nodes = vec;
    vec = 0;
    while (it.HasMore()) {
        char* actor = (char*)it.m_node;
        int cmp = x_strcmp__FPCcT0(*(const char**)(actor + 0x74), lbl_802A7B38);
        if (cmp == 0) {
            int idx = *(Node24**)(nodes + 8) - *(Node24**)(nodes + 4);
            *(void**)(actor + 0x270) = self;
            *(int*)(actor + 0x268) = idx;
            pushNode(nodes, NodeT(actor, 0));
        }
        fn_802256C0(&it);
    }

    int count = *(Node24**)(nodes + 8) - *(Node24**)(nodes + 4);
    for (int i = 0; i < count; i++) {
        for (j = 0; j < count; j++) {
            if (i != j) {
                char* a = ((NodeVec*)nodes)->at(i).actor;
                char* b = ((NodeVec*)nodes)->at(j).actor;
                float dz = *(float*)(a + 0x50) - *(float*)(b + 0x50);
                float dx = *(float*)(a + 0x48) - *(float*)(b + 0x48);
                if (dx * dx + dz * dz <= lbl_8027D65C) {
                    push_back__Q25x_std32vector_i_Q25x_std12allocator_i__FRCi(&((NodeVec*)nodes)->at(i).neighbors, &j);
                }
            }
        }
        acc = acc2 + ((char*)&spacer)[4];
        acc2 = acc;
    }

    return self;
}
}
