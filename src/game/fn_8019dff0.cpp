// Vexx (GJXP51) - Span Area 1: fn_8019dff0
// Address: 0x8019DFF0 - 0x8019E1FC (size 0x20C)
// Symbol: RenderTextOverActor__Q28MiniGame17CRingsGameRefereeFP6CActorPCc

struct vector3 {
    float x, y, z;
};

struct TextRenderParams {
    int id; // 0
    float x; // 4
    float y; // 8
    char pad[8]; // 12
    float scaleX; // 20
    float scaleY; // 24
    char pad2[16]; // 28
    void* viewData; // 44
    void* level; // 48
    char pad3[12]; // 52
};

struct ViewData {
    int data[110]; // 440 bytes
};

extern "C" {
extern char* _g_Game;
extern const float lbl_8027D8B8; // 1.25f
extern const float lbl_8027D8BC; // 0.5f
extern const float lbl_8027D8C0; // 1.0f

void* Refresh__6CActorCFv(void*);
void PointToScreen__4viewQ24view6systemRC7vector3R7vector3(void*, int, const vector3&, vector3&);
void GetSize__5CFontCFPCcRfRf(void*, const char*, float*, float*);
void PrintString__5CFontCFPCcRCQ25CFont16CPrintParameters(void*, const char*, TextRenderParams*);
void __dt__4viewFv(void*, int);

void RenderTextOverActor__Q28MiniGame17CRingsGameRefereeFP6CActorPCc(char* self, char* targetActor, const char* text) {
    char* vtbl = *(char**)(self + 608);
    char* cam = *(char**)(*(char**)(self + 88) + 364);
    short adj = *(short*)(vtbl + 792);
    int (*checkActor)(void*, void*) = *(int (**)(void*, void*))(vtbl + 796);
    if (checkActor(self + adj, targetActor) != 0) return;

    if (text == 0 || *text == '\0') return;
    if (cam == 0) return;

    char* fontMgr = *(char**)(*(char**)(*(char**)(_g_Game + 164) + 4) + 4);

    if ((unsigned char)cam[50]) {
        char* camVtbl = *(char**)(cam + 608);
        char* desc = camVtbl + 776;
        char* adjusted = cam + *(short*)desc;
        void* parent = *(void**)(cam + 124);
        void* refreshed = parent ? Refresh__6CActorCFv(parent) : 0;
        (*(void (**)(void*, void*))(desc + 4))(adjusted, refreshed);
        cam[50] = 0;
    }

    TextRenderParams params;
    ViewData view = *(ViewData*)(cam + 616);

    const vector3& tpos = *(const vector3*)(targetActor + 72);
    vector3 pos = tpos;
    pos.y += lbl_8027D8B8;

    vector3 screenPos;
    PointToScreen__4viewQ24view6systemRC7vector3R7vector3(&view, 0, pos, screenPos);

    float textW, textH;
    GetSize__5CFontCFPCcRfRf(fontMgr, text, &textW, &textH);

    float halfW = textW * lbl_8027D8BC;
    float halfH = textH * lbl_8027D8BC;

    params.id = 52;
    params.x = screenPos.x - halfW;
    params.y = screenPos.y - halfH;
    params.scaleX = lbl_8027D8C0;
    params.scaleY = lbl_8027D8C0;
    params.viewData = &view;
    params.level = *(void**)(self + 88);

    PrintString__5CFontCFPCcRCQ25CFont16CPrintParameters(fontMgr, text, &params);
    __dt__4viewFv(&view, 2);
}
}
