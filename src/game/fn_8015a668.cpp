struct BaseData {
    char pad[0x4c];
};

struct IThing : public BaseData {
    virtual ~IThing();
};

class CHUD {
public:
    void AddSprite(void* sprite);
};

extern "C" {
void* __nw__FUi(unsigned int);
IThing* __ct__14CLetterBoxBarsFPCc(void*, void*);
void RemoveSprite__4CHUDFPC13CScreenSprite(void*, void*);
void Show__14CLetterBoxBarsFv(void*);

void ShowLetterBoxBars__8CGameHUDFPCc(CHUD* self, void* arg) {
    IThing* sprite = __ct__14CLetterBoxBarsFPCc(__nw__FUi(0x64), arg);
    IThing* old = *(IThing**)((char*)self + 0x280);
    if (old != 0) {
        RemoveSprite__4CHUDFPC13CScreenSprite(self, old);
        IThing* cur = *(IThing**)((char*)self + 0x280);
        if (cur) {
            delete cur;
        }
        *(IThing**)((char*)self + 0x280) = 0;
    }
    *(IThing**)((char*)self + 0x280) = sprite;
    Show__14CLetterBoxBarsFv(sprite);
    self->AddSprite(*(void**)((char*)self + 0x280));
}
}
