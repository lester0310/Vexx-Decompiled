// Vexx (GJXP51) - HUD
// Range: 0x80208C54 - 0x80209018.
#include "game/blend_backdrop_hud_types.hpp"

extern "C" {
extern void* __vt__4CHUD[];
void AddPublicSetting__6CActorFQ26CActor17PublicSettingType(CActor*, int);
}

// Strings of the inline functions in x_debug.hpp. Retail has them once for every original source file; this unit joins several.
extern const char lbl_80289CD4[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_80289D00[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_80289D1C[] = "Filename not saved in release builds.";
extern const char lbl_80289D44[] = "[Hud]";
struct SpriteIterator {
    SpriteList::link* position;
    CScreenSprite*& operator*() const { return reinterpret_cast<SpriteList::node*>(position)->value; }
    SpriteIterator& operator++() {
        position = position->next;
        return *this;
    }
    bool operator!=(const SpriteIterator& other) const { return position != other.position; }
};
struct DebugOptions {
    int unknown0[4];
    int showHud;                    // 16
};

extern "C" {
extern DebugOptions Show__13DebugSettings;
SpriteIterator begin__Q25x_std60list_P13CScreenSprite_Q25x_std27allocator_P13CScreenSprite__Fv(SpriteList*);
SpriteIterator end__Q25x_std60list_P13CScreenSprite_Q25x_std27allocator_P13CScreenSprite__Fv(SpriteList*);
SpriteIterator erase__Q25x_std60list_P13CScreenSprite_Q25x_std27allocator_P13CScreenSprite__FQ35x_std60list_P13CScreenSprite_Q25x_std27allocator_P13CScreenSprite__8iterator(SpriteList*, SpriteIterator);
void __ct__Q25x_std60list_P13CScreenSprite_Q25x_std27allocator_P13CScreenSprite__FRCQ25x_std27allocator_P13CScreenSprite_(SpriteList*, const x_std::allocator&);
void __dt__Q25x_std60list_P13CScreenSprite_Q25x_std27allocator_P13CScreenSprite__Fv(SpriteList*, int);
void push_back__Q25x_std60list_P13CScreenSprite_Q25x_std27allocator_P13CScreenSprite__FRCP13CScreenSprite(SpriteList*, CScreenSprite* const&);

void fn_80208EF4(CHUD*);

// 0x80208C54: Render
void Render__4CHUDFv(CHUD* self) {
    if (self->IsVisible() && Show__13DebugSettings.showHud && (!self->camera || self->level->m_renderCamera == self->camera)) {
        SpriteIterator it;
        for (it = begin__Q25x_std60list_P13CScreenSprite_Q25x_std27allocator_P13CScreenSprite__Fv(self->Sprites()); it != end__Q25x_std60list_P13CScreenSprite_Q25x_std27allocator_P13CScreenSprite__Fv(self->Sprites()); ++it)
            (*it)->Render();
    }
}

// 0x80208D58: RemoveSprite
bool RemoveSprite__4CHUDFPC13CScreenSprite(CHUD* self, const CScreenSprite* sprite) {
    CScreenSprite* found = 0;
    SpriteIterator position;
    if (sprite) {
        for (SpriteList::link* it = begin__Q25x_std60list_P13CScreenSprite_Q25x_std27allocator_P13CScreenSprite__Fv(self->Sprites()).position; Differs(it, end__Q25x_std60list_P13CScreenSprite_Q25x_std27allocator_P13CScreenSprite__Fv(self->Sprites()).position) && !found; it = it->next) {
            if (reinterpret_cast<SpriteList::node*>(it)->value == sprite) {
                position.position = it;
                erase__Q25x_std60list_P13CScreenSprite_Q25x_std27allocator_P13CScreenSprite__FQ35x_std60list_P13CScreenSprite_Q25x_std27allocator_P13CScreenSprite__8iterator(self->Sprites(), position);
                found = reinterpret_cast<SpriteList::node*>(it)->value;
            }
        }
    }
    return found != 0;
}

// 0x80208E2C: constructor
CHUD* __ct__4CHUDFPC7CCamera(CHUD* self, CCamera* camera) {
    __ct__6CActorFPCcPCcPCc_800BA2D4(self, "[Hud]", 0, 0);
    SetTable(self, __vt__4CHUD);
    __ct__Q25x_std60list_P13CScreenSprite_Q25x_std27allocator_P13CScreenSprite__FRCQ25x_std27allocator_P13CScreenSprite_(self->Sprites(), x_std::allocator());
    fn_80208EF4(self);
    self->camera = camera;
    SetRenderOrder__6CActorFSc(self, 113);
    return self;
}

// 0x80208EA0: destructor
void __dt__4CHUDFv(CHUD* self, int flags) {
    SetTable(self, __vt__4CHUD);
    fn_80208EF4(self);
    __dt__Q25x_std60list_P13CScreenSprite_Q25x_std27allocator_P13CScreenSprite__Fv(self->Sprites(), 2);
    __dt__6CActorFv(self, flags);
}

// 0x80208EF4
void fn_80208EF4(CHUD* self) {
    self->camera = 0;
    self->updateMode = 2;
    AddPublicSetting__6CActorFQ26CActor17PublicSettingType(self, 0x80000);
}
}

// 0x80208F28
void CHUD::Update(float time) {
    if (active) {
        SpriteIterator it;
        for (it = begin__Q25x_std60list_P13CScreenSprite_Q25x_std27allocator_P13CScreenSprite__Fv(Sprites()); it != end__Q25x_std60list_P13CScreenSprite_Q25x_std27allocator_P13CScreenSprite__Fv(Sprites()); ++it)
            (*it)->Update(time);
    }
}

// 0x80208FE4
void CHUD::AddSprite(void* sprite) {
    CScreenSprite* added = static_cast<CScreenSprite*>(sprite);
    if (added)
        push_back__Q25x_std60list_P13CScreenSprite_Q25x_std27allocator_P13CScreenSprite__FRCP13CScreenSprite(Sprites(), added);
}

// 44 bytes: the constants of the next original source file start on an 8-byte boundary.
extern const char lbl_80289D54[44] = "Blocking on an async load for CRC=%x.\n";
