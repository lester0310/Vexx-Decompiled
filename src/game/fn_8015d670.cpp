// Vexx (GJXP51) - Span Area 1: fn_8015d670
// Address: 0x8015D670 - 0x8015D888 (size 0x218)
// Symbol: __ct__14CLoadingScreenFv (PS2 suggestion: CLoadingScreen::CLoadingScreen())

struct VFn {
    short adj;
    short pad;
    void* fn;
};

struct SpriteVtbl {
    char pad0[32];
    VFn setTex;   // 32
    VFn setPos;   // 40
    VFn setSize;  // 48
};

struct Sprite {
    char pad0[16];
    int flags;    // 16
    char pad14[76 - 20];
    SpriteVtbl* vtbl; // 76
};

struct LoadingScreen {
    char pad0[608];
    void* vtbl;          // 608
    char pad264[640 - 612];
    Sprite* logo;        // 640
    Sprite* dots[8];     // 644
    char pad2a4[680 - 676];
    char view[4];        // 680
};

typedef void (*SetTexFn)(void*, int, const char*);
typedef void (*SetFFFn)(void*, float, float);

extern "C" {
extern void* __vt__14CLoadingScreen;
extern const char lbl_80274218[];
extern const char lbl_80274260[];

void __ct__4CHUDFPC7CCamera(void*, int);
void __ct__4viewFv(void*);
void DefaultMemberData__14CLoadingScreenFv(void*);
void* __nw__FUi(unsigned int);
void* __ct__13CScreenSpriteFi(void*, int);
void SetAlpha__13CScreenSpriteFf(void*, float);
void AddSprite__4CHUDPv(void*, void*);
void ENG_GetResolution__FRiRi(int&, int&);
void SetZLimits__4viewff(void*, float, float);
void SetViewport__4viewiiii(void*, int, int, int, int);

LoadingScreen* __ct__14CLoadingScreenFv(LoadingScreen* self) {
    __ct__4CHUDFPC7CCamera(self, 0);
    self->vtbl = &__vt__14CLoadingScreen;
    __ct__4viewFv(self->view);
    DefaultMemberData__14CLoadingScreenFv(self);

    for (int i = 0; i < 8; ++i) {
        self->dots[i] = (Sprite*)__ct__13CScreenSpriteFi(__nw__FUi(80), 1);
        Sprite* s = self->dots[i];
        ((SetTexFn)s->vtbl->setTex.fn)((char*)s + s->vtbl->setTex.adj, 0, lbl_80274218);
        self->dots[i]->flags = 0;
        s = self->dots[i];
        ((SetFFFn)s->vtbl->setSize.fn)((char*)s + s->vtbl->setSize.adj, 1.3f, 1.3f);
        SetAlpha__13CScreenSpriteFf(self->dots[i], (float)(i + 1) * (1.0f / 9.0f));
        AddSprite__4CHUDPv(self, self->dots[i]);
    }

    self->logo = (Sprite*)__ct__13CScreenSpriteFi(__nw__FUi(80), 1);
    Sprite* s = self->logo;
    ((SetTexFn)s->vtbl->setTex.fn)((char*)s + s->vtbl->setTex.adj, 0, lbl_80274260);
    self->logo->flags = 0;
    Sprite* s2 = self->logo;
    ((SetFFFn)s2->vtbl->setPos.fn)((char*)s2 + s2->vtbl->setPos.adj, 0.4f, 0.45f);
    Sprite* s3 = self->logo;
    ((SetFFFn)s3->vtbl->setSize.fn)((char*)s3 + s3->vtbl->setSize.adj, 1.0f, 1.0f);
    AddSprite__4CHUDPv(self, self->logo);

    int width, height;
    ENG_GetResolution__FRiRi(width, height);
    SetZLimits__4viewff(self->view, 0.5f, 10000.0f);
    SetViewport__4viewiiii(self->view, 0, 0, width, height);
    return self;
}
}
