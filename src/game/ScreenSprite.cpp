// Vexx (GJXP51) - screen_sprite
// INFERRED: the file name, from the class.
// Address: 0x8012F758 - 0x8013031C, 15 functions.

extern "C" {
extern void* _g_Game;
extern void __builtin_delete(void*);
 extern unsigned int DRAW_SetMode__FUi(unsigned int);
extern void* _g_pMaterialManager;
extern void safe_delete_material(void*, void*);
extern void Fatal__FPCce(const char*, ...);
extern const char lbl_80270270[];
extern const float lbl_802702A8;
extern const float lbl_802702AC;
extern const float lbl_802702B0;

// 0x8012F758 (300 bytes): ComputeHotPointOffset__13CScreenSpriteFQ213CScreenSprite8HotPointP7vector2 — map alignment enum (0..8) to (x, y)
// anchor floats in out[0..1], or Fatal on invalid value.
void ComputeHotPointOffset__13CScreenSpriteFQ213CScreenSprite8HotPointP7vector2(void* self, int align, float* out) {
    (void)self;
    switch (align) {
    case 0:
        out[0] = lbl_802702A8;
        out[1] = lbl_802702A8;
        break;
    case 1:
        out[0] = lbl_802702AC;
        out[1] = lbl_802702A8;
        break;
    case 2:
        out[0] = lbl_802702B0;
        out[1] = lbl_802702A8;
        break;
    case 3:
        out[0] = lbl_802702A8;
        out[1] = lbl_802702AC;
        break;
    case 4:
        out[0] = lbl_802702AC;
        out[1] = lbl_802702AC;
        break;
    case 5:
        out[0] = lbl_802702B0;
        out[1] = lbl_802702AC;
        break;
    case 6:
        out[0] = lbl_802702A8;
        out[1] = lbl_802702B0;
        break;
    case 7:
        out[0] = lbl_802702AC;
        out[1] = lbl_802702B0;
        break;
    case 8:
        out[0] = lbl_802702B0;
        out[1] = lbl_802702B0;
        break;
    default:
        Fatal__FPCce(lbl_80270270);
        break;
    }
}
}

struct SpriteColor {
    signed char r, g, b, a;
};

struct view {
    int words[110];
    view() __asm__("__ct__4viewFv");
    ~view();
    void SetViewport(int left, int top, int width, int height) __asm__("SetViewport__4viewiiii");
    void GetViewport(int& left, int& top, int& right, int& bottom) const __asm__("GetViewport__C4viewRiN31");
    void Post() __asm__("ENG_SetActiveView__FRC4view");
};

struct SpriteCameraCall {
    short delta;
    short pad;
    void (*fn)(void*, void*);
};

struct SpriteCamera {
    char pad0[50];
    unsigned char dirty;
    char pad1[73];
    void* actor;
    char pad2[480];
    char* vtable;
    int pad3;
    view viewData;
};

struct SpriteLevel {
    char pad[364];
    SpriteCamera* camera;
};

struct SpriteGame {
    SpriteLevel* level;
    char pad[136];
    float time;
    int ScreenWidth() __asm__("safe_cgame_screen_width");
    int ScreenHeight() __asm__("safe_cgame_screen_height");
};

struct SpriteEntry {
    int handle;
    int width;
    int height;
};

struct SpriteMaterialCall {
    short delta;
    short pad;
    void (*fn)(void*, int, float, int, int);
};

struct SpriteManager {
    char pad[12620];
    char* vtable;
};

struct SpriteAnchor {
    float x, y;
    SpriteAnchor() {} };

struct Sprite {
    int allocator;
    SpriteEntry* entries;
    SpriteEntry* entriesEnd;
    SpriteEntry* entriesLimit;
    int field10;
    int field14;
    float offsetX, offsetY;
    float scaleX, scaleY;
    int field28;
    float u0, v0, u1, v1;
    float field3C;
    int inCamera;
    SpriteColor color;
    int opaque;
    SpriteEntry& Entry(int i) { return entries[i]; }
};

extern "C" {
    extern const view* active_view() __asm__("ENG_GetActiveView__Fv");
    extern SpriteGame* sprite_game __asm__("_g_Game");
    extern SpriteManager* sprite_materials __asm__("_g_pMaterialManager");
    extern void* Refresh__6CActorCFv(void*);
    extern int CameraCount(void*) __asm__("CameraCount__6CLevelCFv");
    extern SpriteCamera* LevelCamera(void*, int) __asm__("Camera__6CLevelCFi");
    extern void sprite_anchor(void*, int, SpriteAnchor&) __asm__("ComputeHotPointOffset__13CScreenSpriteFQ213CScreenSprite8HotPointP7vector2");
    extern void count_render(void*, int) __asm__("platform_render_counter_plus_equal");
    extern char sprite_render_counter[] __asm__("lbl_8030AB0C");
    extern void VRAM_SetWrapMode__Fii(int, int);
    extern void draw_sprite_quad(SpriteColor, float, float, float, float, float, float, float, float, float) __asm__("fn_80012AD8");

    static inline void CameraRefresh(SpriteCamera* cam) {
        if (cam->dirty) {
            SpriteCameraCall* call = (SpriteCameraCall*)(cam->vtable + 776);
            call->fn((char*)cam + call->delta, cam->actor != 0 ? Refresh__6CActorCFv(cam->actor) : 0);
            cam->dirty = 0;
        }
    }

// 0x8012F884 (1760 bytes): fn_8012F884 — CMaterialList::Draw: draw one material as a
// screen-space sprite at (x, y) in the active, camera or full-screen viewport.
void fn_8012F884(void* selfPtr, int align, float x, float y, int index, float alpha, float scaleX, float scaleY, int useActive) {
    Sprite* self = (Sprite*)selfPtr;
    if (index == -1) return;
    int top = 0, left = 0, right = 0, bottom = 0;
    SpriteCamera* camera = 0;
    int width, height;
    view screen;
    view saved;
    if (sprite_game->level != 0) camera = sprite_game->level->camera;
    saved = *active_view();
    if (useActive) {
        saved = *active_view();
        saved.GetViewport(left, top, right, bottom);
        width = right - left;
        height = bottom - top;
    } else if (camera == 0) {
        saved = *active_view();
        width = sprite_game->ScreenWidth();
        height = sprite_game->ScreenHeight();
        screen = saved;
        screen.SetViewport(0, 0, width, height);
        screen.Post();
    } else if (self->inCamera) {
        SpriteCamera* active = sprite_game->level->camera;
        CameraRefresh(active);
        saved = active->viewData;
        saved.GetViewport(left, top, right, bottom);
        width = right - left;
        height = bottom - top;
    } else {
        SpriteLevel* level = sprite_game->level;
        SpriteCamera* last = LevelCamera(level, CameraCount(level) - 1);
        if (sprite_game->level->camera != last) return;
        width = sprite_game->ScreenWidth();
        height = sprite_game->ScreenHeight();
        screen = saved;
        screen.SetViewport(0, 0, width, height);
        screen.Post();
    }
    x *= (float)width;
    y *= (float)height;
    x += (float)left;
    y += (float)top;
    float w = (float)self->Entry(index).width * scaleX;
    float h = (float)self->Entry(index).height * scaleY;
    SpriteAnchor anchor;
    sprite_anchor(self, align, anchor);
    x += anchor.x * w;
    y += anchor.y * h;
    count_render(sprite_render_counter, 2);
    SpriteMaterialCall* call = (SpriteMaterialCall*)(sprite_materials->vtable + 80);
    call->fn((char*)sprite_materials + call->delta, self->Entry(index).handle, sprite_game->time, 0, 0);
    DRAW_SetMode__FUi(useActive ? 0x05353333 : 0x05553333);
    if (self->opaque) {
        VRAM_SetWrapMode__Fii(0, 0);
    } else {
        VRAM_SetWrapMode__Fii(1, 1);
    }
    self->color.a = (unsigned char)(alpha * 255.0f);
    draw_sprite_quad(self->color, x, y, -1.0f, w, h, self->u0, self->v0, self->u1, self->v1);
    DRAW_SetMode__FUi(0x05335335);
    VRAM_SetWrapMode__Fii(1, 1);
    saved.Post();
}
extern char __vt__13CScreenSprite[];
extern void Initialize__13CScreenSpriteFv(void*);
extern void __ct__Q25x_std80vector_Q213CScreenSprite7Texture_Q25x_std36allocator_Q213CScreenSprite7Texture__FRCQ25x_std36allocator_Q213CScreenSprite7Texture_(void*, void*);
extern void resize__Q25x_std80vector_Q213CScreenSprite7Texture_Q25x_std36allocator_Q213CScreenSprite7Texture__FUiQ213CScreenSprite7Texture(void*, int, void*);

struct SpriteMaterial {
    int handle, width, height;
};

struct SpriteMaterials {
    int allocator;
    SpriteMaterial* begin;
    SpriteMaterial* end;

    int Count() const { return end - begin; }
    SpriteMaterial& At(int i) { return begin[i]; }
};

// 0x8012FF64 (116 bytes): construct the vector and fill it with invalid handles.
void* __ct__13CScreenSpriteFi(void* self, int count) {
    *(void**)((char*)self + 76) = __vt__13CScreenSprite;
    SpriteMaterial empty;
    char allocator;
    __ct__Q25x_std80vector_Q213CScreenSprite7Texture_Q25x_std36allocator_Q213CScreenSprite7Texture__FRCQ25x_std36allocator_Q213CScreenSprite7Texture_(self, &allocator);
    int i = 1;
    do {
    } while (i-- != 0);
    SpriteMaterial* initial = &empty;
    Initialize__13CScreenSpriteFv(self);
    empty.handle = i;
    resize__Q25x_std80vector_Q213CScreenSprite7Texture_Q25x_std36allocator_Q213CScreenSprite7Texture__FUiQ213CScreenSprite7Texture(self, count, initial);
    return self;
}
extern void clear__Q25x_std80vector_Q213CScreenSprite7Texture_Q25x_std36allocator_Q213CScreenSprite7Texture__Fv(void*);
extern void __dt__Q25x_std80vector_Q213CScreenSprite7Texture_Q25x_std36allocator_Q213CScreenSprite7Texture__Fv(void*, int);

// 0x8012FFD8 (212 bytes): __dt__13CScreenSpriteFv — dtor: restore vtable __vt__13CScreenSprite at
// +76, delete valid materials in 12-byte vector, clear/reset/destroy vector,
// conditionally __builtin_delete(self).
void __dt__13CScreenSpriteFv(void* self, int flags) {
    SpriteMaterials* entries = (SpriteMaterials*)self;
    *(void**)((char*)self + 76) = __vt__13CScreenSprite;
    unsigned int i;
    for (i = 0; i < (unsigned int)entries->Count(); i++) {
        int mat = entries->At(i).handle;
        if (mat != -1) {
            safe_delete_material(_g_pMaterialManager, (void*)mat);
        }
    }
    clear__Q25x_std80vector_Q213CScreenSprite7Texture_Q25x_std36allocator_Q213CScreenSprite7Texture__Fv(self);
    Initialize__13CScreenSpriteFv(self);
    __dt__Q25x_std80vector_Q213CScreenSprite7Texture_Q25x_std36allocator_Q213CScreenSprite7Texture__Fv(self, 2);
    if (flags & 1) {
        __builtin_delete(self);
    }
}
extern float lbl_802702F0;       // 0.0f
extern const float lbl_802702F4; // 1.0f

// 0x801300AC (108 bytes): Initialize__13CScreenSpriteFv — reset the sprite: no offset, unit scale,
// full texture, white. The zero comes from the unit's lbl_802702F0.
void Initialize__13CScreenSpriteFv(void* self) {
    Sprite* sprite = (Sprite*)self;
    *(int*)((char*)self + 16) = -1;
    *(int*)((char*)self + 20) = 0;
    sprite->offsetX = sprite->offsetY = lbl_802702F0;
    sprite->scaleX = lbl_802702F4;
    sprite->scaleY = lbl_802702F4;
    sprite->field28 = 1;
    sprite->u0 = sprite->v0 = lbl_802702F0;
    sprite->u1 = lbl_802702F4;
    sprite->v1 = lbl_802702F4;
    sprite->field3C = lbl_802702F4;
    sprite->inCamera = 1;
    SpriteColor* color = &sprite->color;
    color->a = -1;
    color->r = -1;
    color->g = -1;
    color->b = -1;
    sprite->opaque = 1;
}

// 0x80130118 (4 bytes): Update__13CScreenSpriteFf
void Update__13CScreenSpriteFf() {
    // Rendering fog effects, debug fonts, buffered lines, and named item trees
}
extern void fn_8012F884(void*, int, float, float, int, float, float, float, int);

// 0x8013011C (76 bytes): Render__13CScreenSpriteFv — when self[0x28] is non-zero, forward
// the sprite fields to fn_8012F884. Register mapping (retail): r4 = self[0x14],
// r5 = self[0x10], r6 = 0, f1 = self[0x18], f2 = self[0x1c], f3 = self[0x3c],
// f4 = self[0x20], f5 = self[0x24].
void Render__13CScreenSpriteFv(void* self) {
    if (*(int*)((char*)self + 0x28) != 0) {
        fn_8012F884(self,
            *(int*)((char*)self + 0x14),
            *(float*)((char*)self + 0x18),
            *(float*)((char*)self + 0x1c),
            *(int*)((char*)self + 0x10),
            *(float*)((char*)self + 0x3c),
            *(float*)((char*)self + 0x20),
            *(float*)((char*)self + 0x24),
            0);
    }
}
extern void GetDataFileName__5CGameCFPCcPc(void*, const char*, char*);
extern int LoadImageFile__16CMaterialManagerFPCcPiPi(void*, char*, void*, void*);

// 0x80130168 (188 bytes): Load__13CScreenSpriteFiPCc — load/replace material at 12-byte
// vector slot index; returns 1 if loaded != -1.
int Load__13CScreenSpriteFiPCc(void* self, int index, const char* path) {
    SpriteMaterials* entries = (SpriteMaterials*)self;
    int result = 0;
    if (index >= 0 && (unsigned int)index < (unsigned int)entries->Count()) {
        char buf[260];
        GetDataFileName__5CGameCFPCcPc(_g_Game, path, buf);
        SpriteMaterial& entry = entries->At(index);
        int newMat = LoadImageFile__16CMaterialManagerFPCcPiPi(_g_pMaterialManager, buf, &entry.width, &entry.height);
        if (entry.handle != -1) {
            safe_delete_material(_g_pMaterialManager, (void*)entry.handle);
        }
        entry.handle = newMat;
        result = newMat != -1;
    }
    return result;
}

// 0x80130224 (64 bytes): DrawTexture__13CScreenSpriteFf — forward sprite fields + incoming float
// (as f3) to fn_8012F884.
void DrawTexture__13CScreenSpriteFf(void* self, float a) {
    fn_8012F884(self,
        *(int*)((char*)self + 20),
        *(float*)((char*)self + 24),
        *(float*)((char*)self + 28),
        *(int*)((char*)self + 16),
        a,
        *(float*)((char*)self + 32),
        *(float*)((char*)self + 36),
        0);
}

// 0x80130264 (12 bytes): CScreenSprite::SetPosition
void SetPosition__13CScreenSpriteFff(void* self, float x, float y) {
    Sprite* sprite = (Sprite*)self;
    sprite->offsetX = x;
    sprite->offsetY = y;
}

// 0x80130270 (12 bytes): CScreenSprite::SetScale
void SetScale__13CScreenSpriteFff(void* self, float x, float y) {
    Sprite* sprite = (Sprite*)self;
    sprite->scaleX = x;
    sprite->scaleY = y;
}

// 0x8013027C (120 bytes): SetRectangle__13CScreenSpriteFffff — two indirect calls through
// the object at self+76: fn at +44/+52 with first arg self plus the
// halfword offsets at +40/+48, float args preserved across the first.
void SetRectangle__13CScreenSpriteFffff(void* self, void* second, float p1, float p2, float a, float b) {
    void* vt = *(void**)((char*)self + 76);
    typedef void (*Fn1)(void*, void*, float, float, float, float);
    Fn1 fn1 = (Fn1)*(void**)((char*)vt + 44);
    fn1((char*)self + *(short*)((char*)vt + 40), second, p1, p2, a, b);
    vt = *(void**)((char*)self + 76);
    typedef void (*Fn2)(void*, float, float);
    Fn2 fn2 = (Fn2)*(void**)((char*)vt + 52);
    fn2((char*)self + *(short*)((char*)vt + 48), a, b);
}

// 0x801302F4 (20 bytes): CScreenSprite::SetUV
void SetUV__13CScreenSpriteFffff(void* self, float u0, float v0, float u1, float v1) {
    Sprite* sprite = (Sprite*)self;
    sprite->u0 = u0;
    sprite->v0 = v0;
    sprite->u1 = u1;
    sprite->v1 = v1;
}

// 0x80130308 (8 bytes): SetAlpha__13CScreenSpriteFf — stfs f1, 0x3c(r3)
void SetAlpha__13CScreenSpriteFf(void* self, float value) {
    *(float*)((char*)self + 0x3c) = value;
}

// 0x80130310 (12 bytes): fn_80130310 — lwz r0, 0(r4); stw r0, 0x44(r3)
void fn_80130310(void* self, const void* source) {
    *(int*)((char*)self + 0x44) = *(const int*)source;
}
}
