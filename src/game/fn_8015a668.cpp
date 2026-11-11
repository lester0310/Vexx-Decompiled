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
IThing* fn_8015D128(void*, void*);
void fn_80208D58(void*, void*);
void fn_8015D568(void*);

void fn_8015A668(CHUD* self, void* arg) {
    IThing* sprite = fn_8015D128(__nw__FUi(0x64), arg);
    IThing* old = *(IThing**)((char*)self + 0x280);
    if (old != 0) {
        fn_80208D58(self, old);
        IThing* cur = *(IThing**)((char*)self + 0x280);
        if (cur) {
            delete cur;
        }
        *(IThing**)((char*)self + 0x280) = 0;
    }
    *(IThing**)((char*)self + 0x280) = sprite;
    fn_8015D568(sprite);
    self->AddSprite(*(void**)((char*)self + 0x280));
}
}
