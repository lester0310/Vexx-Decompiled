extern "C" {
extern void* lbl_802A7B68;
void fn_802256C0(void*);
}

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

extern "C" {
void CheckOutOfBoundRings__Q28MiniGame17CRingsGameRefereeFv(void* thisPtr) {
    char* p = (char*)thisPtr;
    char* level = *(char**)(p + 0x58);
    CActorTree* tree = *(CActorTree**)(level + 0xAC);
    for (CActorTree::CIterator it(tree); it.HasMore(); fn_802256C0(&it)) {
        char* actor = (char*)*it;
        int canCheck = 1;
        if ((*(unsigned int*)(actor + 0x34) & 0x200) == 0) {
            canCheck = 0;
        }
        if (canCheck && *(unsigned char*)(actor + 0x30) == 0) {
            char* vtableThis = *(char**)(p + 0x260);
            short offsetThis = *(short*)(vtableThis + 0x318);
            typedef int (*VFuncThis)(void*, void*);
            VFuncThis vfuncThis = *(VFuncThis*)(vtableThis + 0x31C);
            if (vfuncThis(p + offsetThis, actor) != 0) {
                void* val = lbl_802A7B68;
                *(int*)(p + 0x3CC) -= 1;

                char* vtableActor = *(char**)(actor + 0x260);
                short offsetActor = *(short*)(vtableActor + 0x68);
                typedef void (*VFuncActor)(void*, int, void*, void*);
                VFuncActor vfuncActor = *(VFuncActor*)(vtableActor + 0x6C);
                vfuncActor(actor + offsetActor, 6, actor, val);
            }
        }
    }
}
}
