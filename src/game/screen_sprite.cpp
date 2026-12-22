// Vexx (GJXP51) - screen_sprite
// Address: 0x8012F758 - 0x8013031C, 15 functions.

extern "C" {
extern void* _g_Game;
extern void __builtin_delete(void*);
 extern unsigned int fn_80011F2C(unsigned int);
extern void* _g_pMaterialManager;
extern void safe_delete_material(void*, void*);
extern void Fatal__FPCce(const char*, ...);
extern const char lbl_80270270[];
extern const float lbl_802702A8;
extern const float lbl_802702AC;
extern const float lbl_802702B0;

// 0x8012F758 (300 bytes): fn_8012F758 — map alignment enum (0..8) to (x, y)
// anchor floats in out[0..1], or Fatal on invalid value.
void fn_8012F758(void* self, int align, float* out) {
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
    extern void* __ct__4viewFv(void*);
    extern void fn_8001166C(void*, int);
}

struct SpriteColor {
    unsigned char r, g, b, a;
};

struct SpriteView {
    int words[110];
    SpriteView() {
        __ct__4viewFv(this);
    }
    ~SpriteView() {
        fn_8001166C(this, 2);
    }
    void SetViewport(int left, int top, int width, int height) __asm__("SetViewport__4viewiiii");
    void GetViewport(int& left, int& top, int& right, int& bottom) const __asm__("GetViewport__C4viewRiN31");
    void Post() __asm__("fn_80005388");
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
    SpriteView viewData;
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
    int f0;
    SpriteEntry* entries;
    char pad8[36];
    float u0, v0, u1, v1;
    int f60;
    int inCamera;
    SpriteColor color;
    int opaque;
};

extern "C" {
    extern const SpriteView* active_view() __asm__("ENG_GetActiveView__Fv");
    extern SpriteGame* sprite_game __asm__("_g_Game");
    extern SpriteManager* sprite_materials __asm__("_g_pMaterialManager");
    extern void* Refresh__6CActorCFv(void*);
    extern int CameraCount(void*) __asm__("fn_80050A00");
    extern SpriteCamera* LevelCamera(void*, int) __asm__("Camera__6CLevelCFi");
    extern void sprite_anchor(void*, int, SpriteAnchor&) __asm__("fn_8012F758");
    extern void count_render(void*, int) __asm__("platform_render_counter_plus_equal");
    extern char sprite_render_counter[] __asm__("lbl_8030AB0C");
    extern void fn_8000D2D0(int, int);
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
    SpriteView screen;
    SpriteView saved;
    SpriteView& current = saved;
    if (sprite_game->level != 0) camera = sprite_game->level->camera;
    current = *active_view();
    if (useActive) {
        current = *active_view();
        current.GetViewport(left, top, right, bottom);
        width = right - left;
        height = bottom - top;
    } else if (camera == 0) {
        current = *active_view();
        width = sprite_game->ScreenWidth();
        height = sprite_game->ScreenHeight();
        screen = current;
        screen.SetViewport(0, 0, width, height);
        screen.Post();
    } else if (self->inCamera) {
        SpriteCamera* active = sprite_game->level->camera;
        CameraRefresh(active);
        current = active->viewData;
        current.GetViewport(left, top, right, bottom);
        width = right - left;
        height = bottom - top;
    } else {
        SpriteLevel* level = sprite_game->level;
        SpriteCamera* last = LevelCamera(level, CameraCount(level) - 1);
        if (sprite_game->level->camera != last) return;
        width = sprite_game->ScreenWidth();
        height = sprite_game->ScreenHeight();
        screen = current;
        screen.SetViewport(0, 0, width, height);
        screen.Post();
    }
    x *= (float)width;
    y *= (float)height;
    x += (float)left;
    y += (float)top;
    float w = (float)self->entries[index].width * scaleX;
    float h = (float)self->entries[index].height * scaleY;
    SpriteAnchor anchor;
    sprite_anchor(self, align, anchor);
    x += anchor.x * w;
    y += anchor.y * h;
    count_render(sprite_render_counter, 2);
    SpriteMaterialCall* call = (SpriteMaterialCall*)(sprite_materials->vtable + 80);
    call->fn((char*)sprite_materials + call->delta, self->entries[index].handle, sprite_game->time, 0, 0);
    fn_80011F2C(useActive ? 0x05353333 : 0x05553333);
    if (self->opaque) {
        fn_8000D2D0(0, 0);
    } else {
        fn_8000D2D0(1, 1);
    }
    self->color.a = (unsigned char)(alpha * 255.0f);
    draw_sprite_quad(self->color, x, y, -1.0f, w, h, self->u0, self->v0, self->u1, self->v1);
    fn_80011F2C(0x05335335);
    fn_8000D2D0(1, 1);
    current.Post();
}
extern char lbl_802B16E8[];
extern void fn_801300AC(void*);
extern void fn_8024B4D8(void*, void*);
extern void fn_8024B450(void*, int, void*);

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
void* fn_8012FF64(void* self, int count) {
    *(void**)((char*)self + 76) = lbl_802B16E8;
    SpriteMaterial empty;
    char allocator;
    fn_8024B4D8(self, &allocator);
    int i = 1;
    do {
    } while (i-- != 0);
    SpriteMaterial* initial = &empty;
    fn_801300AC(self);
    empty.handle = i;
    fn_8024B450(self, count, initial);
    return self;
}
extern void fn_8024B034(void*);
extern void fn_8024B500(void*, int);

// 0x8012FFD8 (212 bytes): fn_8012FFD8 — dtor: restore vtable lbl_802B16E8 at
// +76, delete valid materials in 12-byte vector, clear/reset/destroy vector,
// conditionally __builtin_delete(self).
void fn_8012FFD8(void* self, int flags) {
    SpriteMaterials* entries = (SpriteMaterials*)self;
    *(void**)((char*)self + 76) = lbl_802B16E8;
    unsigned int i;
    for (i = 0; i < (unsigned int)entries->Count(); i++) {
        int mat = entries->At(i).handle;
        if (mat != -1) {
            safe_delete_material(_g_pMaterialManager, (void*)mat);
        }
    }
    fn_8024B034(self);
    fn_801300AC(self);
    fn_8024B500(self, 2);
    if (flags & 1) {
        __builtin_delete(self);
    }
}
extern float lbl_802702F0;
extern float lbl_802702F4;

// 0x801300AC (108 bytes): fn_801300AC — initialise the float/int
// fields from the two globals lbl_802702F0 / lbl_802702F4 and -1 bytes.
void fn_801300AC(void* self) {
    char* s = (char*)self;
    float a = lbl_802702F0;
    float b = lbl_802702F4;
    *(int*)(s + 20) = 0;
    *(int*)(s + 16) = -1;
    *(float*)(s + 60) = b;
    *(float*)(s + 44) = a;
    *(float*)(s + 28) = a;
    *(float*)(s + 24) = a;
    *(float*)(s + 32) = b;
    *(float*)(s + 36) = b;
    *(int*)(s + 40) = 1;
    *(float*)(s + 48) = a;
    *(float*)(s + 52) = b;
    *(float*)(s + 56) = b;
    *(int*)(s + 64) = 1;
    *(volatile signed char*)(s + 71) = -1;
    *(volatile signed char*)(s + 68) = -1;
    *(volatile signed char*)(s + 70) = -1;
    *(volatile signed char*)(s + 69) = -1;
    *(int*)(s + 72) = 1;
}

// 0x80130118 (4 bytes): fn_80130118
void fn_80130118() {
    // Rendering fog effects, debug fonts, buffered lines, and named item trees
}
extern void fn_8012F884(void*, int, float, float, int, float, float, float, int);

// 0x8013011C (76 bytes): fn_8013011C — when self[0x28] is non-zero, forward
// the sprite fields to fn_8012F884. Register mapping (retail): r4 = self[0x14],
// r5 = self[0x10], r6 = 0, f1 = self[0x18], f2 = self[0x1c], f3 = self[0x3c],
// f4 = self[0x20], f5 = self[0x24].
void fn_8013011C(void* self) {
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
extern int fn_80074E94(void*, char*, void*, void*);

// 0x80130168 (188 bytes): fn_80130168 — load/replace material at 12-byte
// vector slot index; returns 1 if loaded != -1.
int fn_80130168(void* self, int index, const char* path) {
    SpriteMaterials* entries = (SpriteMaterials*)self;
    int result = 0;
    if (index >= 0 && (unsigned int)index < (unsigned int)entries->Count()) {
        char buf[260];
        GetDataFileName__5CGameCFPCcPc(_g_Game, path, buf);
        SpriteMaterial& entry = entries->At(index);
        int newMat = fn_80074E94(_g_pMaterialManager, buf, &entry.width, &entry.height);
        if (entry.handle != -1) {
            safe_delete_material(_g_pMaterialManager, (void*)entry.handle);
        }
        entry.handle = newMat;
        result = newMat != -1;
    }
    return result;
}

// 0x80130224 (64 bytes): fn_80130224 — forward sprite fields + incoming float
// (as f3) to fn_8012F884.
void fn_80130224(void* self, float a) {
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

// 0x80130264 (12 bytes): fn_80130264 — stfs f2, 0x1c(r3); stfs f1, 0x18(r3)
// volatile keeps retail's store order.
void fn_80130264(void* self, float a, float b) {
    *(volatile float*)((char*)self + 0x1c) = b;
    *(volatile float*)((char*)self + 0x18) = a;
}

// 0x80130270 (12 bytes): fn_80130270 — stfs f2, 0x24(r3); stfs f1, 0x20(r3)
// volatile keeps retail's store order.
void fn_80130270(void* self, float a, float b) {
    *(volatile float*)((char*)self + 0x24) = b;
    *(volatile float*)((char*)self + 0x20) = a;
}

// 0x8013027C (120 bytes): fn_8013027C — two indirect calls through
// the object at self+76: fn at +44/+52 with first arg self plus the
// halfword offsets at +40/+48, float args preserved across the first.
void fn_8013027C(void* self, void* second, float p1, float p2, float a, float b) {
    void* vt = *(void**)((char*)self + 76);
    typedef void (*Fn1)(void*, void*, float, float, float, float);
    Fn1 fn1 = (Fn1)*(void**)((char*)vt + 44);
    fn1((char*)self + *(short*)((char*)vt + 40), second, p1, p2, a, b);
    vt = *(void**)((char*)self + 76);
    typedef void (*Fn2)(void*, float, float);
    Fn2 fn2 = (Fn2)*(void**)((char*)vt + 52);
    fn2((char*)self + *(short*)((char*)vt + 48), a, b);
}

// 0x801302F4 (20 bytes): fn_801302F4 — stfs f4,0x38; f1,0x2c; f2,0x30; f3,0x34
// volatile keeps retail's store order.
void fn_801302F4(void* self, float a, float b, float c, float d) {
    *(volatile float*)((char*)self + 0x38) = d;
    *(volatile float*)((char*)self + 0x2c) = a;
    *(volatile float*)((char*)self + 0x30) = b;
    *(volatile float*)((char*)self + 0x34) = c;
}

// 0x80130308 (8 bytes): fn_80130308 — stfs f1, 0x3c(r3)
void fn_80130308(void* self, float value) {
    *(float*)((char*)self + 0x3c) = value;
}

// 0x80130310 (12 bytes): fn_80130310 — lwz r0, 0(r4); stw r0, 0x44(r3)
void fn_80130310(void* self, const void* source) {
    *(int*)((char*)self + 0x44) = *(const int*)source;
}
}
