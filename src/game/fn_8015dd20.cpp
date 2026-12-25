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
extern void* __vt__14CLoadingScreen[];

void* front__Q25x_std60list_P13CScreenSprite_Q25x_std27allocator_P13CScreenSprite__Fv(void* list);
void pop_front__Q25x_std60list_P13CScreenSprite_Q25x_std27allocator_P13CScreenSprite__Fv(void* list);
void DefaultMemberData__14CLoadingScreenFv(void* self);
void __dt__4viewFv(void* member, int flag);
void __dt__4CHUDFv(void* self, int flag);

void __dt__14CLoadingScreenFv(void* self, int flag) {
    *(void***)((char*)self + 0x260) = __vt__14CLoadingScreen;
    x_std::list<CScreenSprite*>* list = (x_std::list<CScreenSprite*>*)((char*)self + 0x268);
    while (!list->empty()) {
        IThing* sprite = *(IThing**)front__Q25x_std60list_P13CScreenSprite_Q25x_std27allocator_P13CScreenSprite__Fv(list);
        if (sprite) {
            delete sprite;
        }
        pop_front__Q25x_std60list_P13CScreenSprite_Q25x_std27allocator_P13CScreenSprite__Fv(list);
    }
    DefaultMemberData__14CLoadingScreenFv(self);
    __dt__4viewFv((char*)self + 0x2a8, 2);
    __dt__4CHUDFv(self, flag);
}
}
