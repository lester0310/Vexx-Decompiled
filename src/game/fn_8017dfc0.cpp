
// Vexx (GJXP51) - Span Area 1: fn_8017dfc0
// Address: 0x8017DFC0 - 0x8017E100 (size 0x140)
// Symbol: PickUpNearbyCarryableActor__13CPlayerObjectFv (PickUpNearbyCarryableActor__13CPlayerObjectFv)

extern "C" {
extern const float lbl_8027A724;

void fn_802256C0(void*);
int CanCarryActor__13CPlayerObjectFRC6CActor(void*, void*);
void LiftActor__13CPlayerObjectFP6CActor(void*, void*);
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

// Inline bool member keeps retail's materialised flag (li 1 / bne / li 0 / cmpwi).
struct Flags { unsigned int v; bool Has(unsigned m) const { return (v & m) != 0; } };
int PickUpNearbyCarryableActor__13CPlayerObjectFv(char* self) {
    int result = 0;
    // Frame spacer (fn_8019c3c8 lever): its address escapes after the
    // iterator's, so purge_addressof places it at 16(r1) -> 56-byte frame;
    // flow then deletes the dead acc cycle.
    long long spacer;
    int acc = 0, acc2 = 0;
    void* chosen = 0;
    float best = lbl_8027A724;
    if (((Flags*)(self + 0xA5C))->Has(0x1000)) {
        char* level = *(char**)(self + 0x58);
        CActorTree* tree = *(CActorTree**)(level + 0xAC);

        for (CActorTree::CIterator it(tree); it.HasMore(); fn_802256C0(&it)) {
            char* actor = (char*)*it;
            if (actor != self && CanCarryActor__13CPlayerObjectFRC6CActor(self, actor)) {
                if (chosen == 0) {
                    chosen = actor;
                    best = fn_800D5650(self, chosen);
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
        acc = acc2 + ((char*)&spacer)[4];
        acc2 = acc;
    }
    if (chosen != 0) {
        LiftActor__13CPlayerObjectFP6CActor(self, chosen);
        result = 1;
    }
    return result;
}
}