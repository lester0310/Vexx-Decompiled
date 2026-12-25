extern "C" int ActorProximityAllowsActivation__13CPlayerObjectCFRC6CActor(void*, void*);

class CActor {
public:
    char pad[0x31];
    unsigned char m_active; // 0x31
    char pad32[6];
    unsigned int m_flags;   // 0x38
};

class CActorTree {
public:
    void* m_root;
    int pad;
    int m_count;

    class CConstDeepIterator {
    public:
        CActor* m_node;
        CConstDeepIterator(const CActorTree* tree)
            : m_node(tree->m_count != 0 ? (CActor*)tree->m_root : 0) {}

        bool HasMore() const { return m_node != 0; }
        CActor* operator*() const { return m_node; }
    };
};

extern "C" {
void __pp__Q210CActorTree18CConstDeepIteratorFv(void* self);

int ActivateNearbyInteractiveActor__13CPlayerObjectFv(void* player) {
    char* pPlayer = (char*)player;
    char* level = *(char**)(pPlayer + 0x58);
    CActorTree* tree = *(CActorTree**)(level + 0xAC);
    for (CActorTree::CConstDeepIterator it(tree); it.HasMore();) {
        CActor* actor = *it;
        if (actor->m_active != 0) {
            int canCarry = 1;
            if ((actor->m_flags & 2) == 0) {
                canCarry = 0;
            }
            if (canCarry) {
                if (ActorProximityAllowsActivation__13CPlayerObjectCFRC6CActor(player, actor)) {
                    char* pActor = (char*)actor;
                    char* vtable = *(char**)(pActor + 0x260);
                    short offset = *(short*)(vtable + 0x68);
                    typedef void (*Callback)(void*, int, void*, int);
                    Callback callback = *(Callback*)(vtable + 0x6C);
                    callback(pActor + offset, 0x24, player, 0);
                    return 1;
                }
            }
        }
        __pp__Q210CActorTree18CConstDeepIteratorFv(&it);
    }
    return 0;
}
}
