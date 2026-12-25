class CScreenSprite;

namespace x_std {
    class allocator {};
    template <class T, class Alloc = allocator>
    class list {
    public:
        int empty() const;
    };
}

struct BaseData {
    char pad[0x4c];
};

struct IThing : public BaseData {
    virtual ~IThing();
};

extern "C" {
extern void* lbl_802B30B8[];

void* fn_8024FADC(void* list);
void fn_8024FAE8(void* list);
void fn_8015DDC8(void* self);
void __dt__4viewFv(void* member, int flag);
void fn_80208EA0(void* self, int flag);

void fn_8015DD20(void* self, int flag) {
    *(void***)((char*)self + 0x260) = lbl_802B30B8;
    x_std::list<CScreenSprite*>* list = (x_std::list<CScreenSprite*>*)((char*)self + 0x268);
    while (!list->empty()) {
        IThing* sprite = *(IThing**)fn_8024FADC(list);
        if (sprite) {
            delete sprite;
        }
        fn_8024FAE8(list);
    }
    fn_8015DDC8(self);
    __dt__4viewFv((char*)self + 0x2a8, 2);
    fn_80208EA0(self, flag);
}
}
