extern "C" {
int x_strcmp__FPCcT0(const char*, const char*);
void Begin__Q26Bosses9CBaseYabuFv(void*);
void link__t8safe_ptr1Z6CActorP6CActor(void*, void*);
void* __rf__17safe_ptrCFv(void*);
void SetActive__6CActorFi(void*, int);
void fn_802256C0(void*);
}

extern const char* lbl_802A7C70;
extern const char* lbl_802A7C6C;
extern const char* lbl_802A7C74;
extern const char* lbl_802A7C78;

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
    };
};

class safe_ptr {
public:
    void* m_ptr;
    int pad[2];
    void link(void* a) { link__t8safe_ptr1Z6CActorP6CActor(this, a); }
    void* operator->() { return __rf__17safe_ptrCFv(this); }
};

namespace Bosses {
class CNormalYabu1 {
public:
    char pad_00[0x58];
    void* m_level;
    char pad_5c[0x610 - 0x5c];
    safe_ptr m_610;
    safe_ptr m_61c;
    safe_ptr m_628;
    char pad_634[0x640 - 0x634];
    void* m_640;

    void Begin();
};

void CNormalYabu1::Begin() {
    int count = 0;
    Begin__Q26Bosses9CBaseYabuFv(this);
    CActorTree* tree = *(CActorTree**)((char*)m_level + 0xAC);
    for (CActorTree::CIterator it(tree); it.HasMore(); ) {
        CActorTree::CIterator* pit = &it;
        if (x_strcmp__FPCcT0(*(char**)((char*)it.m_node + 0x74), lbl_802A7C70) == 0) {
            m_628.link(it.m_node);
            count++;
            SetActive__6CActorFi(m_628.operator->(), 0);
        } else if (x_strcmp__FPCcT0(*(char**)((char*)it.m_node + 0x74), lbl_802A7C6C) == 0) {
            m_61c.link(it.m_node);
            count++;
            SetActive__6CActorFi(it.m_node, 0);
        } else if (x_strcmp__FPCcT0(*(char**)((char*)it.m_node + 0x74), lbl_802A7C74) == 0) {
            count++;
            m_640 = it.m_node;
        } else if (x_strcmp__FPCcT0(*(char**)((char*)it.m_node + 0x74), lbl_802A7C78) == 0) {
            m_610.link(it.m_node);
            count++;
        }

        if (count == 4) {
            break;
        }
        fn_802256C0(pit);
    }
}
}
