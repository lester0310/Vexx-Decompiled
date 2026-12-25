// Vexx (GJXP51) - Countdown display: construction
// Range: 0x801E6F30 - 0x801E7350 (1056 bytes, 1 function)
// Built with -mps-float. Owns .rodata 0x80287310-0x80287368, so the constants must stay literals.
#include "game/countdown_display.hpp"

extern "C" {
// 0x801E6F30 (1056 bytes)
CCountdownDisplay* __ct__17CCountdownDisplayFfPCcP6CActorfPCcPC10CSoundInfo(CCountdownDisplay* self, float startTime, const char* name, CActor* owner, float rate, const char* file, CSoundInfo* sound) {
    __ct__6CActorFv_800BA1C4(self);
    self->table = __vt__17CCountdownDisplay;
    self->format.Init();
    self->name.Init();
    __t8safe_ptr1Z6CActor(&self->owner);
    self->sprite = 0;
    self->slide.Init();
    bool countsDown = rate > 0.0f;
    self->name = name;
    self->startTime = startTime;
    if (countsDown)
        self->time = startTime;
    else
        self->time = 0.0f;
    self->owner.Link(owner);
    self->rate = rate;
    self->sound = sound;
    self->isPaused = 0;
    self->state = 0;
    self->isInGhostShip = 0;
    self->shown = -1;
    self->pulse = self->alpha = 0.0f;
    AddToGlobalList__17CCountdownDisplayFP17CCountdownDisplay(self);
    self->Actor()->pad92[23] = 2;
    AddPublicSetting__6CActorFQ26CActor17PublicSettingType(self, 0x80000);
    if (file && *file) {
        CScreenSprite* sprite = new CScreenSprite(1);
        delete self->sprite;
        self->sprite = sprite;
        if (sprite->Load(0, file)) {
            self->sprite->index = 0;
            self->sprite->align = 0;
            self->sprite->inCamera = 0;
            self->sprite->SetScale(1.25f, 1.2f);
            int width, height;
            self->sprite->GetSize(width, height);
            float partX = (float)width * 1.25f / 640.0f;
            float partY = (float)height * 1.2f / 480.0f;
            self->slide.from.Set(partX + 1.0f + 0.02f, 0.92f - partY);
            self->slide.to.x = 1.0f - partX;
            self->slide.to.y = self->slide.from.y;
        }
        self->slide.Show();
    }
    CFont* font = _g_Game->fonts->fonts[1];
    self->digitWidth = Width__5CFontCFPCc(font, "3");
    self->pointWidth = Width__5CFontCFPCc(font, ".");
    fn_800D6450(self, 112);
    return self;
}
extern const char lbl_80287354[] = "inside_ghost_ship";
}
