// Vexx (GJXP51) - Span Area 1: fn_8019dff0
// Address: 0x8019DFF0 - 0x8019E1FC (size 0x20C)
// Symbol: fn_8019DFF0

struct vector3 {
    float x, y, z;
};

struct TextRenderParams {
    int id; // 8
    float x; // 12
    float y; // 16
    char pad[8]; // 20, 24
    float scaleX; // 28
    float scaleY; // 32
    char pad2[16]; // 36..48
    void* viewData; // 52
    void* level; // 56
};

struct ViewData {
    int data[108]; // 432 bytes
};

extern "C" {
extern void* _g_Game;
extern const float lbl_8027D8B8; // 1.25f
extern const float lbl_8027D8BC; // 0.5f
extern const float lbl_8027D8C0; // 1.0f

void* Refresh__6CActorCFv(void*);
void PointToScreen__4viewQ24view6systemRC7vector3R7vector3(void*, int, const vector3&, vector3&);
void fn_800B2A6C(void*, const char*, float*, float*);
void fn_800B2334(void*, const char*, TextRenderParams*);
void fn_8001166C(void*, int);

void fn_8019DFF0(char* self, char* targetActor, const char* text) {
    char* vtbl = *(char**)(self + 608);
    short adj = *(short*)(vtbl + 792);
    int (*isDead)(void*) = *(int (**)(void*))(vtbl + 796);
    if (isDead(self + adj) != 0) return;

    if (text == 0 || *text == '\0') return;

    char* level = *(char**)(self + 88);
    char* cam = *(char**)(level + 364);
    if (cam == 0) return;

    char* game = *(char**)_g_Game;
    char* fontMgr = *(char**)(*(char**)(*(char**)(game + 164) + 4) + 4);

    if ((unsigned char)cam[50]) {
        char* camVtbl = *(char**)(cam + 608);
        char* desc = camVtbl + 776;
        char* adjusted = cam + *(short*)desc;
        void* parent = *(void**)(cam + 124);
        void* refreshed = parent ? Refresh__6CActorCFv(parent) : 0;
        (*(void (**)(void*, void*))(desc + 4))(adjusted, refreshed);
        cam[50] = 0;
    }

    ViewData view;
    int* src = (int*)(cam + 616);
    int* dst = view.data;
    for (int i = 0; i < 18; ++i) {
        dst[0] = src[0]; dst[1] = src[1]; dst[2] = src[2];
        dst[3] = src[3]; dst[4] = src[4]; dst[5] = src[5];
        dst += 6;
        src += 6;
    }

    vector3 pos = *(vector3*)(targetActor + 72);
    pos.y += lbl_8027D8B8;

    vector3 screenPos;
    PointToScreen__4viewQ24view6systemRC7vector3R7vector3(&view, 0, pos, screenPos);

    float textW, textH;
    fn_800B2A6C(fontMgr, text, &textW, &textH);

    textW *= lbl_8027D8BC;
    textH *= lbl_8027D8BC;

    TextRenderParams params;
    params.id = 52;
    params.x = screenPos.x - textW;
    params.y = screenPos.y - textH;
    params.scaleX = lbl_8027D8C0;
    params.scaleY = lbl_8027D8C0;
    params.viewData = &view;
    params.level = level;

    fn_800B2334(fontMgr, text, &params);
    fn_8001166C(&view, 2);
}
}
