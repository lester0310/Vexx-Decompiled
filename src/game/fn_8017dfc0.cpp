// NONMATCHING: 76/80 instructions (+16 bytes)
// BLOCKER: bool-idiom
// NOTES: li/bne/li/cmpwi bool temp; frame 56 vs 48

// Vexx (GJXP51) - Span Area 1: fn_8017dfc0
// Address: 0x8017DFC0 - 0x8017E100 (size 0x140)
// Symbol: fn_8017DFC0 (fn_8017DFC0)

extern "C" {
extern const float lbl_8027A724;

void fn_802256C0(void*);
int fn_8017E100(void*, void*);
void fn_8017E210(void*, void*);
float fn_800D5650(void*, void*);

class CActorTree {
public:
    void* m_root;
    int pad;
    int m_count;

    class CIterator {
    public:
        void* m_node;
        CIterator(const CActorTree* tree)
            : m_node(tree->m_count != 0 ? tree->m_root : 0) {}
        bool HasMore() const { return m_node != 0; }
        void* operator*() const { return m_node; }
    };
};

int fn_8017DFC0(char* self) {
    int result = 0;
    if ((*(unsigned int*)(self + 0xA5C) & 0x1000) != 0) {
        char* level = *(char**)(self + 0x58);
        CActorTree* tree = *(CActorTree**)(level + 0xAC);
        void* chosen = 0;
        float best = lbl_8027A724;

        for (CActorTree::CIterator it(tree); it.HasMore(); fn_802256C0(&it)) {
            char* actor = (char*)*it;
            if (actor != self && fn_8017E100(self, actor)) {
                if (chosen == 0) {
                    chosen = actor;
                    fn_800D5650(self, chosen);
                } else {
                    float d = fn_800D5650(self, actor);
                    float ad = d < lbl_8027A724 ? -d : d;
                    float ab = best < lbl_8027A724 ? -best : best;
                    if (ad < ab) {
                        chosen = actor;
                        best = d;
                    }
                }
            }
        }

        if (chosen != 0) {
            fn_8017E210(self, chosen);
            result = 1;
        }
    }
    return result;
}
}
