#include "safe_ptr.hpp"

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
extern void* lbl_802B2B90[];

void* front__Q25x_std60list_P13CScreenSprite_Q25x_std27allocator_P13CScreenSprite__Fv(void* list);
void pop_front__Q25x_std60list_P13CScreenSprite_Q25x_std27allocator_P13CScreenSprite__Fv(void* list);
void Initialize__8CGameHUD(void* self);
void __dt__4CHUDFv(void* self, int flag);

void __dt__8CGameHUD(void* self, int flag) {
    *(void***)((char*)self + 0x260) = lbl_802B2B90;
    x_std::list<CScreenSprite*>* list = (x_std::list<CScreenSprite*>*)((char*)self + 0x268);
    while (!list->empty()) {
        IThing* sprite = *(IThing**)front__Q25x_std60list_P13CScreenSprite_Q25x_std27allocator_P13CScreenSprite__Fv(list);
        if (sprite) {
            delete sprite;
        }
        pop_front__Q25x_std60list_P13CScreenSprite_Q25x_std27allocator_P13CScreenSprite__Fv(list);
    }
    *(int*)((char*)self + 0x280) = 0;
    Initialize__8CGameHUD(self);
    ((safe_ptr<CActor>*)((char*)self + 0x298))->~safe_ptr();
    __dt__4CHUDFv(self, flag);
}
}
