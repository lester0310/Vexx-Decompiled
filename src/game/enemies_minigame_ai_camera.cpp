// Vexx (GJXP51): enemies_minigame_ai_camera
//
// INFERRED: a name such as field324, Slot76 or Argument1_... only tells the place: the byte offset of a field, the number of a virtual
// function or the position of an argument. The types come from how the code uses the values.

#include "game/minigame_effects.hpp"

struct Data_lbl_802D0EC0;
struct Data_lbl_802D0F08;
struct Data_lbl_802D1230;
struct Data_lbl_802D1278;
struct Data_lbl_802D12C0;
struct Data_lbl_802D15E8;
struct Data_lbl_802D1638;
struct Data_lbl_802D1688;
struct Data_lbl_802D16D8;
struct Data_ssing__15CPostProcessing;
struct Data_lbl_802A7E40;
struct Argument0_MiniGameCJinxedMiniGameAIGetMiniGameRef;
struct Argument0_MiniGameCJinxedMiniGameAIGetMiniGameRef_88;
struct Argument0___ct__17CShimmerEffectPS2FP6CLevelP8x_bitmap;
struct Argument0_fn_801F0870;
struct Argument0_fn_801F0F4C;
struct Argument0_fn_801F0F60;
struct Argument0_fn_801F1018;
struct Argument0_fn_801F18B4;
struct Argument0_fn_801F192C;
struct Argument0_fn_801F19B4;
struct Argument0_fn_801F1A04;
struct Argument0_fn_801F1A40;
struct Argument0_fn_801F2468;
struct Argument0_fn_801F24E0;
struct Argument0_fn_801F2550;
struct Argument0_fn_801F2570;
struct Argument0_fn_801F30DC;
struct Argument0_fn_801F314C;
struct Argument0_fn_801F31BC;
struct Argument0_fn_801F31DC;
struct Argument0_fn_801F4344;
struct Argument0_fn_801F467C;
struct Argument1_fn_801F467C;
struct Result___nw__FUi;
struct Enemy;
struct Enemy620;
struct Enemy632;

struct Enemy632 {
    int field0;
};

struct Data_lbl_802D1230 {
    int field0;
};

struct Data_lbl_802D0F08 {
    int field0;
};

struct Data_lbl_802D12C0 {
    int field0;
};

struct Data_lbl_802D15E8 {
    int field0;
};

struct Data_lbl_802D1278 {
    int field0;
};

struct Data_lbl_802D1688 {
    int field0;
};

struct Data_lbl_802D0EC0 {
    int field0;
};

struct Data_lbl_802D16D8 {
    int field0;
};

struct Data_lbl_802D1638 {
    int field0;
};

struct Argument0_fn_801F1018 {
    int field0;
};

struct Argument0_fn_801F0870 {
    int field0;
};

struct Argument0_fn_801F0F4C {
    int field0;
};

struct Argument0_fn_801F467C {
    int field0;
};

struct Argument0_fn_801F0F60 {
    int field0;
};

struct Argument1_fn_801F467C {
    int field0;
};

struct Result___nw__FUi {
    int field0;
    float field4;
};

struct Data_lbl_802A7E40 {
    char unknown0[36];
    int field36;
};

struct Argument0_fn_801F19B4 {
    char unknown0[8];
    int field8;
};

struct Argument0_fn_801F192C {
    char unknown0[32];
    int field32;
};

struct Argument0_fn_801F24E0 {
    char unknown0[32];
    int field32;
};

struct Argument0_fn_801F4344 {
    char unknown0[32];
    int field32;
};

struct Argument0_fn_801F314C {
    char unknown0[32];
    int field32;
};

struct Data_ssing__15CPostProcessing {
    char unknown0[64];
    int field64;
};

struct Argument0_MiniGameCJinxedMiniGameAIGetMiniGameRef_88 {
    char unknown0[940];
    int field940;
};

struct Argument0___ct__17CShimmerEffectPS2FP6CLevelP8x_bitmap {
    char unknown0[32];
    int field32;
};

struct Argument0_fn_801F2570 {
    char unknown0[8];
    int field8;
    char unknown12[24];
    int field36;
};

struct Argument0_fn_801F31DC {
    char unknown0[8];
    int field8;
    char unknown12[24];
    int field36;
};

struct Argument0_fn_801F31BC {
    char unknown0[8];
    int field8;
    char unknown12[24];
    int field36;
};

struct Argument0_fn_801F2550 {
    char unknown0[8];
    int field8;
    char unknown12[24];
    int field36;
};

struct Argument0_fn_801F1A40 {
    char unknown0[8];
    int field8;
    char unknown12[24];
    int field36;
};

struct Argument0_fn_801F30DC {
    char unknown0[32];
    int field32;
    char unknown36[4];
    int field40;
};

struct Argument0_MiniGameCJinxedMiniGameAIGetMiniGameRef {
    char unknown0[88];
    Argument0_MiniGameCJinxedMiniGameAIGetMiniGameRef_88* field88;
};

struct Argument0_fn_801F1A04 {
    char unknown0[8];
    int field8;
    char unknown12[24];
    int field36;
    char unknown40[8];
    int field48;
};

struct Argument0_fn_801F18B4 {
    char unknown0[32];
    int field32;
    char unknown36[4];
    int field40;
    char unknown44[4];
    int field48;
};

struct Argument0_fn_801F2468 {
    char unknown0[32];
    int field32;
    char unknown36[4];
    int field40;
    char unknown44[12];
    int field56;
};

struct Enemy {
    char unknown0[608];
    int field608;
    char unknown612[8];
    Enemy620* field620;
    char unknown624[8];
    Enemy632* field632;
};

struct Enemy620Base {
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5(Enemy*, int);
    virtual void Slot6(Enemy*, int);
    virtual void Slot7(Enemy*, int);
};
struct Enemy620 : Enemy620Base {

};

extern "C" {
extern Data_lbl_802D0EC0 lbl_802D0EC0;
extern Data_lbl_802D0F08 lbl_802D0F08;
extern Data_lbl_802D1230 lbl_802D1230;
extern Data_lbl_802D1278 lbl_802D1278;
extern Data_lbl_802D12C0 lbl_802D12C0;
extern Data_lbl_802D15E8 lbl_802D15E8;
extern Data_lbl_802D1638 lbl_802D1638;
extern Data_lbl_802D1688 lbl_802D1688;
extern Data_lbl_802D16D8 lbl_802D16D8;
extern Data_ssing__15CPostProcessing* _s_pPostProcessing__15CPostProcessing;
extern Data_lbl_802A7E40* lbl_802A7E40;
extern int lbl_8031ED30;
float sym_ct__14CShimmerEffectFP6CLevelP8x_bitmap(Argument0___ct__17CShimmerEffectPS2FP6CLevelP8x_bitmap*, int, int);
int sym_ct__17CShimmerEffectPS2FP6CLevelP8x_bitmap(Argument0___ct__17CShimmerEffectPS2FP6CLevelP8x_bitmap*, int, int);
int fn_8000630C(...);
float fn_8007B214(Argument0_fn_801F18B4*);
void fn_8007B270(Argument0_fn_801F192C*, int);
float fn_8007CA94(Argument0_fn_801F2468*);
void fn_8007CAF8(Argument0_fn_801F24E0*, int);
float fn_8007D124(Argument0_fn_801F30DC*);
void fn_8007D188(Argument0_fn_801F314C*, int);
void fn_8019B83C(int, int, Result___nw__FUi*);
void fn_8019B8A0(Enemy*, int);
void fn_8019B91C(Argument0_fn_801F0870*, int);
void fn_8019BB04(Enemy*, int);
void fn_801F0634(int, int);
void fn_801F065C(Enemy*, int);
void fn_801F068C(int);
int fn_801F06D0(Enemy*, int);
void fn_801F0870(Argument0_fn_801F0870*, int);
void fn_801F0E10(int, int);
int fn_801F0F4C(Argument0_fn_801F0F4C*);
int fn_801F18B4(Argument0_fn_801F18B4*);
int fn_801F2468(Argument0_fn_801F2468*);
int fn_801F30DC(Argument0_fn_801F30DC*);
int fn_801F4698(Result___nw__FUi*, int);
float fn_801F59DC(Data_lbl_802A7E40*);
float fn_801F5AEC(Data_lbl_802A7E40*);
void fn_801F6D08();
void fn_801F6D4C(Data_lbl_802A7E40*);
void fn_801F6D5C(Data_lbl_802A7E40*);
void fn_80218968(Argument0_fn_801F4344*, int);
void x_printf__FPCce(const char*, ...);
int fn_801F070C(MinigameAi* self);
int fn_801F08D8(AiChaseMode* self, MinigameAi* ai);
int fn_801F0B44(AiChaseMode* self, MinigameAi* ai);
int fn_801F0C50(AiChaseMode* self, MinigameAi* ai);
void fn_801F0F94(AiChaseMode* self, MinigameAi* ai);
void fn_801F1048(AiChaseMode* self, MinigameAi* ai);
void fn_801F10D4(MotionBlurEffect* self);
void fn_801F1A6C(TintedBlurEffect* self);
void fn_801F259C(TintedBlurEffect* self);
void fn_801F16C8(MotionBlurEffect* self, float u0, float v0, float u1, float v1, float width, float height, float x, float y);
void fn_801F2008(TintedBlurEffect* self, float u0, float v0, float u1, float v1, float width, float height, float x, float y);
void fn_801F2BAC(TintedBlurEffect* self, float u0, float v0, float u1, float v1, float width, float height, float x, float y);
void fn_801F3208(ShimmerEffect* self);
void fn_801F3A50(ShimmerEffect* self);
void fn_801F43CC(SnapshotEffect* self);
void fn_801F43F8();
void fn_801F4508(SnapshotEffect* self);
}



extern "C" {
// 0x801F06C4 (12 bytes)
int sym_MiniGame_CJinxedMiniGameAI_GetMiniGameRef(Argument0_MiniGameCJinxedMiniGameAIGetMiniGameRef* argument0) {
    return argument0->field88->field940;
}

// 0x801F06D0 (60 bytes)
int fn_801F06D0(Enemy* self, int argument1) {
    fn_8019BB04(self, argument1);
    self->field608 = reinterpret_cast<int>(&lbl_802D0F08);
    return reinterpret_cast<int>(self);
}

// 0x801F070C (140 bytes)
int fn_801F070C(MinigameAi* self) {
    int canAct = 0;
    JinxedMinigame* game = self->level->minigame;
    if (game->isPlaying && fn_8019E9F4(game) == 0 && !self->body->IsDead())
        canAct = 1;
    return canAct;
}

// 0x801F0798 (72 bytes)
void fn_801F0798(Enemy* self, int argument1) {
    if (self->field620 != 0) {
        self->field620->Slot5(self, argument1);
    }
}

// 0x801F07E0 (72 bytes)
void fn_801F07E0(Enemy* self, int argument1) {
    if (self->field620 != 0) {
        self->field620->Slot6(self, argument1);
    }
}

// 0x801F0828 (72 bytes)
void fn_801F0828(Enemy* self, int argument1) {
    if (self->field620 != 0) {
        self->field620->Slot7(self, argument1);
    }
}

// 0x801F0870 (48 bytes)
void fn_801F0870(Argument0_fn_801F0870* argument0, int argument1) {
    argument0->field0 = reinterpret_cast<int>(&lbl_802D0EC0);
    fn_8019B91C(argument0, argument1);
}

// 0x801F08A0 (4 bytes)
void fn_801F08A0() {
}

// 0x801F08A4 (4 bytes)
void fn_801F08A4() {
}

// 0x801F08A8 (4 bytes)
void fn_801F08A8() {
}

// 0x801F08AC (44 bytes)
void fn_801F08AC() {
    fn_801F0634(1, 65535);
}

// 0x801F08D8 (620 bytes)
int fn_801F08D8(AiChaseMode* self, MinigameAi* ai) {
    JinxedMinigame* game = aiGetMinigame(ai);
    if (ai->steps.HasSteps())
        return 0;
    if (fn_80198354(ai->body)) {
        clearSteps(ai->steps);
        AiSteps_Add(&ai->steps, AiStep(0, 0.1f));
    } else if (!fn_801F0538(ai) && !fn_8019ED20(game, ai->body)) {
        AiBody* body = ai->body;
        if (!body->isIt)
            return 0;
        AiBody* target = AiTarget_Get(&ai->target);
        if (target && target->IsTarget()) {
            float distance = aiFlatDistanceSquared(body, target);
            if (aiSquare(3.5f) < distance && distance < aiSquare(5.0f)) {
                if (aiAbs(fn_800D5650(body, target)) < 0.20943952f) {
                    AiBody* rival = game->rival;
                    if (rival) {
                        float angle = aiAbs(fn_800D5650(body, rival));
                        if (angle > 1.527163f && angle < 1.6144296f) {
                            fn_8019BA54(ai, &target->position);
                            ai->speed = lbl_8027D4E4;
                            AiSteps_Add(&ai->steps, AiStep(7, 0.1f));
                            AiSteps_Add(&ai->steps, AiStep(0, 0.25f));
                            return 0;
                        }
                    }
                }
            }
        }
        if (fn_801F0B44(self, ai))
            return ai->modes->second;
        fn_801F0F94(self, ai);
        if (target) {
            fn_8019A6A0(ai, &target->position);
            ai->speed = lbl_8027D4E4;
        }
    }
    return 0;
}

// 0x801F0B44 (268 bytes)
int fn_801F0B44(AiChaseMode* self, MinigameAi* ai) {
    JinxedMinigame* game = aiGetMinigame(ai);
    AiBody* body = ai->body;
    AiBody* chased = game->chased;
    static float reach = aiSquare(0.85f);
    if (aiFlatDistanceSquared(body, chased) < reach) {
        int count = game->entryCount;
        for (int i = 0; i < count; ++i) {
            AiPawn* pawn = game->entries[i]->pawn;
            bool valid = pawn != 0;
            if (valid) {
                AiBody* chased = game->chased;
                if (chased == AiTarget_Get(&pawn->target))
                    return 0;
            }
        }
        if (x_rand2__Fii(0, 3))
            return 1;
    }
    return 0;
}

// 0x801F0C50 (448 bytes)
int fn_801F0C50(AiChaseMode* self, MinigameAi* ai) {
    AiBody* chased = aiGetMinigame(ai)->chased;
    AiBody* body = ai->body;
    if (!chased->isIt || !body->isIt) {
        ai->speed = lbl_8027D4E0;
        if (x_rand2__Fii(0, 99) < 69) {
            AiSteps_Add(&ai->steps, AiStep(0, 0.35f));
            AiSteps_Add(&ai->steps, AiStep(9, 0.0f));
        } else if (!body->isIt) {
            AiSteps_Add(&ai->steps, AiStep(2, 0.0f));
        }
    } else if (x_rand2__Fii(0, 99) < 60) {
        AiSteps_Add(&ai->steps, AiStep(0, 0.25f));
        AiSteps_Add(&ai->steps, AiStep(9, 0.0f));
        ai->speed = lbl_8027D4E0;
    } else {
        ai->speed = lbl_8027D4E0;
        addThreeSteps(ai->steps, 1, 0.1f);
    }
    return ai->modes->first;
}

// 0x801F0E10 (40 bytes)
void fn_801F0E10(int argument0, int argument1) {
    if (argument1 != 65535) {
        return;
    }
    if (argument0 == 0) {
        return;
    }
    lbl_8031ED30 = 0;
}

// 0x801F0E38 (40 bytes)
void fn_801F0E38(Enemy* self) {
    fn_8019B8A0(self, self->field632->field0);
}

// 0x801F0E60 (64 bytes)
int fn_801F0E60(Enemy* self) {
    fn_801F06D0(self, 2);
    self->field608 = reinterpret_cast<int>(&lbl_802D12C0);
    return reinterpret_cast<int>(self);
}

// 0x801F0EA0 (48 bytes)
void fn_801F0EA0(Enemy* self, int argument1) {
    self->field608 = reinterpret_cast<int>(&lbl_802D12C0);
    fn_801F065C(self, argument1);
}

// 0x801F0ED0 (124 bytes)
void fn_801F0ED0(int argument0) {
    fn_801F068C(argument0);
    Result___nw__FUi* value1c = static_cast<Result___nw__FUi*>(operator new(4));
    fn_8019B83C(argument0, 0, reinterpret_cast<Result___nw__FUi*>(fn_801F0F4C(reinterpret_cast<Argument0_fn_801F0F4C*>(value1c))));
    Result___nw__FUi* value38 = static_cast<Result___nw__FUi*>(operator new(8));
    value38->field0 = reinterpret_cast<int>(&lbl_802D1230);
    value38->field4 = 0.0f;
    fn_8019B83C(argument0, 1, value38);
}

// 0x801F0F4C (20 bytes)
int fn_801F0F4C(Argument0_fn_801F0F4C* argument0) {
    argument0->field0 = reinterpret_cast<int>(&lbl_802D1278);
    return reinterpret_cast<int>(argument0);
}

// 0x801F0F60 (48 bytes)
void fn_801F0F60(Argument0_fn_801F0F60* argument0, int argument1) {
    argument0->field0 = reinterpret_cast<int>(&lbl_802D1278);
    fn_801F0870(reinterpret_cast<Argument0_fn_801F0870*>(argument0), argument1);
}

// 0x801F0F90 (4 bytes)
void fn_801F0F90() {
}

// 0x801F0F94 (128 bytes)
void fn_801F0F94(AiChaseMode* self, MinigameAi* ai) {
    AiBody* body = ai->body;
    JinxedMinigame* game = aiGetMinigame(ai);
    AiBody* found = fn_801A043C(game, body);
    if (found) {
        AiTarget_Set(&ai->target, found);
        fn_801A0484(game, ai, 0);
    } else {
        AiBody* next = fn_8019FE00(game, ai);
        AiTarget_Set(&ai->target, next);
    }
}

// 0x801F1014 (4 bytes)
void fn_801F1014() {
}

// 0x801F1018 (48 bytes)
void fn_801F1018(Argument0_fn_801F1018* argument0, int argument1) {
    argument0->field0 = reinterpret_cast<int>(&lbl_802D1230);
    fn_801F0870(reinterpret_cast<Argument0_fn_801F0870*>(argument0), argument1);
}

// 0x801F1048 (92 bytes)
void fn_801F1048(AiChaseMode* self, MinigameAi* ai) {
    AiBody* chased = aiGetMinigame(ai)->chased;
    AiTarget_Set(&ai->target, chased);
    fn_8019BA54(ai, &chased->position);
    self->elapsed = 0.0f;
}

// 0x801F10A4 (4 bytes)
void fn_801F10A4() {
}

// 0x801F10A8 (44 bytes)
void fn_801F10A8() {
    fn_801F0E10(1, 65535);
}

// 0x801F10D4 (1524 bytes)
void fn_801F10D4(MotionBlurEffect* self) {
    if (!self->IsActive())
        return;
    beginMaterials();
    updateFog();
    fn_80011F2C(0x05555333);
    beginMaterials();
    fn_8002E6E8(1);
    if (ScreenCopies::Get()->Screen()) {
        fn_8002CE7C(ScreenCopies::Get()->Screen(), 0);
        fn_8002A56C(1);
        fn_8002A29C(0, 1, 4, 60, 0, 125);
        fn_8002E50C(0, 0, 0, 4);
        fn_8002DCE4(0, 0);
        ENG_SetAlphaBlendEnable__Fi(1);
        fn_8002EB50(1, 7, 1);
        fn_8002E9CC(1, 4, 5, 3);
        fn_8002AED4(0);
        ScreenBitmap* target = getRenderTarget();
        float u0, v0, u1, v1;
        if (!self->cameras.empty()) {
            for (ScreenCamera** item = self->cameras.begin(); item != self->cameras.end(); ++item) {
                ScreenCamera* camera = *item;
                if (!self->user || self->user->Uses(camera)) {
                    view seen;
                    seen = camera->View();
                    int left, top, right, bottom;
                    seen.GetViewport(left, top, right, bottom);
                    float x0 = left;
                    float y0 = top;
                    float x1 = right;
                    float y1 = bottom;
                    float width = x1 - x0;
                    float height = y1 - y0;
                    float scaleX = 1.0f / target->Width();
                    float scaleY = 1.0f / target->Height();
                    u0 = x0;
                    v0 = y0;
                    u1 = x1;
                    v1 = y1;
                    fn_801F16C8(self, u0 * scaleX, v0 * scaleY, u1 * scaleX, v1 * scaleY, width, height, x0, y0);
                }
            }
        } else {
            float width = target->Width();
            float height = target->Height();
            u0 = v0 = 0.0f;
            u1 = v1 = 1.0f;
            fn_801F16C8(self, u0, v0, u1, v1, width, height, 0.0f, 0.0f);
        }
        fn_8002EB50(1, 3, 1);
        fn_8002E9CC(1, 4, 5, 0);
        ENG_SetAlphaBlendEnable__Fi(0);
        beginMaterials();
        ScreenCopies::Get()->isCurrent = 0;
        fn_801F6988(ScreenCopies::Get(), 1, 0, 0, 0, 0);
        ScreenCopies::Get()->isCurrent = 1;
    }
}

// 0x801F16C8 (452 bytes)
void fn_801F16C8(MotionBlurEffect* self, float u0, float v0, float u1, float v1, float width, float height, float x, float y) {
    Vertex positions[6];
    TexCoord uvs[6];
    VertexColor colors[6];
    float right = x + width;
    float bottom = y + height;
    int white = 255;
    unsigned char alpha = static_cast<unsigned char>(self->amount * 255.0f);
    int count = 0;
    positions[count].x = x;
    positions[count].y = y;
    positions[count].z = 1.0f;
    uvs[count].u = u0;
    uvs[count].v = v0;
    colors[count].r = white;
    colors[count].g = white;
    colors[count].b = white;
    colors[count].a = alpha;
    ++count;
    positions[count].x = right;
    positions[count].y = y;
    positions[count].z = 1.0f;
    uvs[count].u = u1;
    uvs[count].v = v0;
    colors[count].r = white;
    colors[count].g = white;
    colors[count].b = white;
    colors[count].a = alpha;
    ++count;
    positions[count].x = right;
    positions[count].y = bottom;
    positions[count].z = 1.0f;
    uvs[count].u = u1;
    uvs[count].v = v1;
    colors[count].r = white;
    colors[count].g = white;
    colors[count].b = white;
    colors[count].a = alpha;
    ++count;
    positions[count].x = x;
    positions[count].y = y;
    positions[count].z = 1.0f;
    uvs[count].u = u0;
    uvs[count].v = v0;
    colors[count].r = white;
    colors[count].g = white;
    colors[count].b = white;
    colors[count].a = alpha;
    ++count;
    positions[count].x = right;
    positions[count].y = bottom;
    positions[count].z = 1.0f;
    uvs[count].u = u1;
    uvs[count].v = v1;
    colors[count].r = white;
    colors[count].g = white;
    colors[count].b = white;
    colors[count].a = alpha;
    ++count;
    positions[count].x = x;
    positions[count].y = bottom;
    positions[count].z = 1.0f;
    uvs[count].u = u0;
    uvs[count].v = v1;
    colors[count].r = white;
    colors[count].g = white;
    colors[count].b = white;
    colors[count].a = alpha;
    fn_80013DC0(count + 1, positions, colors, uvs, 0, 0);
}

// 0x801F188C (40 bytes)
int fn_801F188C() {
    Result___nw__FUi* value10 = static_cast<Result___nw__FUi*>(operator new(52));
    return fn_801F18B4(reinterpret_cast<Argument0_fn_801F18B4*>(value10));
}

// 0x801F18B4 (120 bytes)
int fn_801F18B4(Argument0_fn_801F18B4* argument0) {
    fn_8007B214(argument0);
    argument0->field48 = 0;
    argument0->field32 = reinterpret_cast<int>(&lbl_802D15E8);
    x_printf__FPCce("Post: Motionblur created\n");
    argument0->field40 = fn_8000630C();
    if (lbl_802A7E40 == 0) {
        fn_801F6D08();
    }
    fn_801F6D4C(lbl_802A7E40);
    return reinterpret_cast<int>(argument0);
}

// 0x801F192C (136 bytes)
void fn_801F192C(Argument0_fn_801F192C* argument0, int argument1) {
    argument0->field32 = reinterpret_cast<int>(&lbl_802D15E8);
    if (lbl_802A7E40 == 0) {
        fn_801F6D08();
    }
    lbl_802A7E40->field36 = 0;
    if (lbl_802A7E40 == 0) {
        fn_801F6D08();
    }
    fn_801F59DC(lbl_802A7E40);
    x_printf__FPCce("Post: Motionblur destroyed\n");
    fn_8007B270(argument0, argument1);
}

// 0x801F19B4 (80 bytes)
void fn_801F19B4(Argument0_fn_801F19B4* argument0, int argument1) {
    argument0->field8 = argument1;
    if (argument1 == 0) {
        if (lbl_802A7E40 == 0) {
            fn_801F6D08();
        }
        lbl_802A7E40->field36 = argument1;
    }
}

// 0x801F1A04 (60 bytes)
void fn_801F1A04(Argument0_fn_801F1A04* argument0) {
    if (static_cast<unsigned int>(argument0->field8 - 1) > 1) {
        return;
    }
    if (argument0->field36 == 0) {
        argument0->field48 = _s_pPostProcessing__15CPostProcessing->field64;
    }
    argument0->field36 = argument0->field36 + 1;
}

// 0x801F1A40 (40 bytes)
void fn_801F1A40(Argument0_fn_801F1A40* argument0) {
    if (static_cast<unsigned int>(argument0->field8 - 1) > 1) {
        return;
    }
    if (argument0->field36 <= 0) {
        return;
    }
    argument0->field36 = argument0->field36 - 1;
}

// 0x801F1A68 (4 bytes)
void fn_801F1A68() {
}

// 0x801F1A6C (1436 bytes)
void fn_801F1A6C(TintedBlurEffect* self) {
    if (!self->IsActive() && self->cameras.empty())
        return;
    ScreenBitmap* target = getRenderTarget();
    beginMaterials();
    updateFog();
    fn_80011F2C(0x05555333);
    if (fn_801F6988(ScreenCopies::Get(), 1, 0, 0, 1, 0)) {
        beginMaterials();
        fn_8002E6E8(1);
        fn_8002CE7C(ScreenCopies::Get()->Screen(), 0);
        fn_8002A56C(1);
        fn_8002A29C(0, 1, 4, 60, 0, 125);
        fn_8002E50C(0, 0, 0, 4);
        fn_8002DCE4(0, 0);
        ENG_SetAlphaBlendEnable__Fi(1);
        fn_8002EB50(1, 7, 1);
        fn_8002E9CC(1, 1, 0, 3);
        fn_8002AED4(0);
        float u0, v0, u1, v1;
        if (!self->cameras.empty()) {
            for (ScreenCamera** item = self->cameras.begin(); item != self->cameras.end(); ++item) {
                ScreenCamera* camera = *item;
                if (!self->user || self->user->Uses(camera)) {
                    view seen;
                    seen = camera->View();
                    int left, top, right, bottom;
                    seen.GetViewport(left, top, right, bottom);
                    float x0 = left;
                    float y0 = top;
                    float x1 = right;
                    float y1 = bottom;
                    float width = x1 - x0;
                    float height = y1 - y0;
                    float scaleX = 1.0f / target->Width();
                    float scaleY = 1.0f / target->Height();
                    self->camera = *item;
                    u0 = x0;
                    v0 = y0;
                    u1 = x1;
                    v1 = y1;
                    fn_801F2008(self, u0 * scaleX, v0 * scaleY, u1 * scaleX, v1 * scaleY, width, height, x0, y0);
                }
            }
        } else {
            float width = target->Width();
            float height = target->Height();
            self->camera = screenEffects->camera;
            u0 = v0 = 0.0f;
            u1 = v1 = 1.0f;
            fn_801F2008(self, u0, v0, u1, v1, width, height, 0.0f, 0.0f);
        }
        fn_8002EB50(1, 3, 1);
        fn_8002E9CC(1, 4, 5, 0);
        ENG_SetAlphaBlendEnable__Fi(0);
        beginMaterials();
    }
}

// 0x801F2008 (1080 bytes)
void fn_801F2008(TintedBlurEffect* self, float u0, float v0, float u1, float v1, float width, float height, float x, float y) {
    unsigned char red = static_cast<unsigned char>(self->red * 255.0f);
    unsigned char green = static_cast<unsigned char>(self->green * 255.0f);
    unsigned char blue = static_cast<unsigned char>(self->blue * 255.0f);
    float strength = 1.0f;
    float drawnWidth = width;
    float drawnHeight = height;
    float inset = 0.1f;
    float left = u0;
    float top = v0;
    float right = u1;
    float bottom = v1;
    float lastWidth = drawnWidth * 0.6f;
    float lastHeight = drawnHeight * 0.6f;
    ScreenCamera* camera = self->camera;
    if (camera) {
        static AiVec3 lastPosition;
        static AiVec3 lastRotation;
        AiVec3 position = camera->position;
        AiVec3 rotation;
        GetRotations__6CActorCFP7radian3(camera, &rotation);
        AiVec3 moved;
        moved = position - lastPosition;
        if (x_sqrt__Ff(moved.SquaredLength()) > 0.25f) {
            lbl_802A7E34 = 1;
            if (lbl_802A7E30 > 0.1f)
                lbl_802A7E30 -= 0.026666667f;
            lastPosition = position;
            lastRotation = rotation;
        } else if (lbl_802A7E34 == 1) {
            if (lbl_802A7E30 < 0.95f) {
                lbl_802A7E30 += 0.006666667f;
            } else {
                lbl_802A7E30 = 0.95f;
                lbl_802A7E34 = 0;
            }
        }
    } else {
        lbl_802A7E34 = 0;
    }
    int steps = 16;
    float stepWidth = (lastWidth - width) / steps;
    float stepHeight = (lastHeight - height) / steps;
    float stepU = (u1 - u0) * inset / steps;
    float stepV = (v1 - v0) * inset / steps;
    for (int i = 0; i < steps; ++i) {
        if (i > 0) {
            if (lbl_802A7E34 == 1)
                strength = lbl_802A7E30;
            else if (i < steps - 1)
                strength = 0.7f;
            else
                strength = 0.95f;
        } else {
            strength = 1.0f;
        }
        VertexColor color;
        color.r = red;
        color.g = green;
        color.b = blue;
        color.a = static_cast<int>(strength * 255.0f);
        fn_80012AD8(color, x + width * 0.5f - drawnWidth * 0.5f, y + height * 0.5f - drawnHeight * 0.5f, 1.0f, drawnWidth, drawnHeight,
            left, top, right, bottom);
        drawnWidth += stepWidth;
        drawnHeight += stepHeight;
        left += stepU;
        right -= stepU;
        top += stepV;
        bottom -= stepV;
    }
}

// 0x801F2440 (40 bytes)
int fn_801F2440() {
    Result___nw__FUi* value10 = static_cast<Result___nw__FUi*>(operator new(60));
    return fn_801F2468(reinterpret_cast<Argument0_fn_801F2468*>(value10));
}

// 0x801F2468 (120 bytes)
int fn_801F2468(Argument0_fn_801F2468* argument0) {
    fn_8007CA94(argument0);
    argument0->field56 = 0;
    argument0->field32 = reinterpret_cast<int>(&lbl_802D1638);
    x_printf__FPCce("Post: Prismedgedblur created\n");
    argument0->field40 = fn_8000630C();
    if (lbl_802A7E40 == 0) {
        fn_801F6D08();
    }
    fn_801F6D4C(lbl_802A7E40);
    return reinterpret_cast<int>(argument0);
}

// 0x801F24E0 (112 bytes)
void fn_801F24E0(Argument0_fn_801F24E0* argument0, int argument1) {
    argument0->field32 = reinterpret_cast<int>(&lbl_802D1638);
    if (lbl_802A7E40 == 0) {
        fn_801F6D08();
    }
    fn_801F59DC(lbl_802A7E40);
    x_printf__FPCce("Post: Prismedgedblur destroyed\n");
    fn_8007CAF8(argument0, argument1);
}

// 0x801F2550 (32 bytes)
void fn_801F2550(Argument0_fn_801F2550* argument0) {
    if (static_cast<unsigned int>(argument0->field8 - 1) > 1) {
        return;
    }
    argument0->field36 = argument0->field36 + 1;
}

// 0x801F2570 (40 bytes)
void fn_801F2570(Argument0_fn_801F2570* argument0) {
    if (static_cast<unsigned int>(argument0->field8 - 1) > 1) {
        return;
    }
    if (argument0->field36 <= 0) {
        return;
    }
    argument0->field36 = argument0->field36 - 1;
}

// 0x801F2598 (4 bytes)
void fn_801F2598() {
}

// 0x801F259C (1552 bytes)
void fn_801F259C(TintedBlurEffect* self) {
    int users = 0;
    if (!self->cameras.empty()) {
        for (ScreenCamera** item = self->cameras.begin(); item != self->cameras.end(); ++item) {
            ScreenCamera* camera = *item;
            if (!self->user || self->user->Uses(camera) == 1)
                ++users;
        }
    }
    if (!self->IsActive() && (self->cameras.empty() || users <= 0))
        return;
    beginMaterials();
    fn_80011F2C(0x05555335);
    if (!self->cameras.empty()) {
        if (!fn_801F6988(ScreenCopies::Get(), 1, 0, 0, 0, 0))
            return;
    } else {
        if (!fn_801F6988(ScreenCopies::Get(), 1, 0, 0, 1, 0))
            return;
    }
    beginMaterials();
    fn_8002E6E8(1);
    fn_8002CE7C(ScreenCopies::Get()->Screen(), 0);
    fn_8002A56C(1);
    fn_8002A29C(0, 1, 4, 60, 0, 125);
    fn_8002E50C(0, 0, 0, 4);
    fn_8002DCE4(0, 0);
    ENG_SetAlphaBlendEnable__Fi(1);
    fn_8002EB50(1, 7, 1);
    fn_8002E9CC(1, 4, 5, 3);
    fn_8002AED4(0);
    ScreenBitmap* target = getRenderTarget();
    float u0, v0, u1, v1;
    if (!self->cameras.empty()) {
        for (ScreenCamera** item = self->cameras.begin(); item != self->cameras.end(); ++item) {
            ScreenCamera* camera = *item;
            if (!self->user || self->user->Uses(camera)) {
                view seen;
                seen = camera->View();
                int left, top, right, bottom;
                seen.GetViewport(left, top, right, bottom);
                float x0 = left;
                float y0 = top;
                float x1 = right;
                float y1 = bottom;
                float width = x1 - x0;
                float height = y1 - y0;
                float scaleX = 1.0f / target->Width();
                float scaleY = 1.0f / target->Height();
                u0 = x0;
                v0 = y0;
                u1 = x1;
                v1 = y1;
                fn_801F2BAC(self, u0 * scaleX, v0 * scaleY, u1 * scaleX, v1 * scaleY, width, height, x0, y0);
            }
        }
    } else {
        float width = target->Width();
        float height = target->Height();
        u0 = v0 = 0.0f;
        u1 = v1 = 1.0f;
        fn_801F2BAC(self, u0, v0, u1, v1, width, height, 0.0f, 0.0f);
    }
    fn_8002EB50(1, 3, 1);
    fn_8002E9CC(1, 4, 5, 0);
    ENG_SetAlphaBlendEnable__Fi(0);
    beginMaterials();
}

// 0x801F2BAC (1288 bytes)
void fn_801F2BAC(TintedBlurEffect* self, float u0, float v0, float u1, float v1, float width, float height, float x, float y) {
    unsigned char red = static_cast<unsigned char>(self->red * 255.0f);
    unsigned char green = static_cast<unsigned char>(self->green * 255.0f);
    unsigned char blue = static_cast<unsigned char>(self->blue * 255.0f);
    int halfWidth = static_cast<int>(width) / 2;
    int halfHeight = static_cast<int>(height) / 2;
    float centerU = (u1 - u0) * 0.5f;
    float centerV = (v1 - v0) * 0.5f;
    float leftU = -centerU;
    float topV = -centerV;
    Vertex positions[48];
    VertexColor colors[48];
    Vertex corners[48];
    TexCoord uvs[48];
    for (int i = 0; i < 8; ++i) {
        positions[i * 6].x = -halfWidth;
        positions[i * 6].y = -halfHeight;
        positions[i * 6].z = 0.0f;
        corners[i * 6].x = leftU;
        corners[i * 6].y = topV;
        positions[i * 6 + 1].x = halfWidth;
        positions[i * 6 + 1].y = -halfHeight;
        positions[i * 6 + 1].z = 0.0f;
        corners[i * 6 + 1].x = centerU;
        corners[i * 6 + 1].y = topV;
        positions[i * 6 + 2].x = halfWidth;
        positions[i * 6 + 2].y = halfHeight;
        positions[i * 6 + 2].z = 0.0f;
        corners[i * 6 + 2].x = centerU;
        corners[i * 6 + 2].y = centerV;
        positions[i * 6 + 3].x = halfWidth;
        positions[i * 6 + 3].y = halfHeight;
        positions[i * 6 + 3].z = 0.0f;
        corners[i * 6 + 3].x = centerU;
        corners[i * 6 + 3].y = centerV;
        positions[i * 6 + 4].x = -halfWidth;
        positions[i * 6 + 4].y = halfHeight;
        positions[i * 6 + 4].z = 0.0f;
        corners[i * 6 + 4].x = leftU;
        corners[i * 6 + 4].y = centerV;
        positions[i * 6 + 5].x = -halfWidth;
        positions[i * 6 + 5].y = -halfHeight;
        positions[i * 6 + 5].z = 0.0f;
        corners[i * 6 + 5].x = leftU;
        corners[i * 6 + 5].y = topV;
        float amount = scaled(i, 0.125f);
        const float range = 6.0f;
        float angle = along(amount, -3.0f, range);
        for (int j = 0; j < 6; ++j) {
            int index = i * 6 + j;
            positions[index].x += halfWidth + x;
            positions[index].y += halfHeight + y;
            corners[index].z = 0.0f;
            turnCorner(corners[index], angle * 0.017453292f);
            uvs[index].u = corners[index].x + u0 + centerU;
            uvs[index].v = corners[index].y + v0 + centerV;
            colors[index].r = red;
            colors[index].g = green;
            colors[index].b = blue;
            colors[index].a = 64;
        }
    }
    int left, top, right, bottom;
    ENG_Get2DClipArea(left, top, right, bottom);
    int screenWidth, screenHeight;
    ENG_GetResolution__FRiRi(screenWidth, screenHeight);
    fn_8000601C(0, 0, screenWidth, screenHeight);
    fn_80013DC0(48, positions, colors, uvs, 0, 1);
    fn_8000601C(left, top, right, bottom);
}

// 0x801F30B4 (40 bytes)
int fn_801F30B4() {
    Result___nw__FUi* value10 = static_cast<Result___nw__FUi*>(operator new(56));
    return fn_801F30DC(reinterpret_cast<Argument0_fn_801F30DC*>(value10));
}

// 0x801F30DC (112 bytes)
int fn_801F30DC(Argument0_fn_801F30DC* argument0) {
    fn_8007D124(argument0);
    argument0->field32 = reinterpret_cast<int>(&lbl_802D1688);
    x_printf__FPCce("Post: Radialblur created\n");
    argument0->field40 = fn_8000630C();
    if (lbl_802A7E40 == 0) {
        fn_801F6D08();
    }
    fn_801F6D4C(lbl_802A7E40);
    return reinterpret_cast<int>(argument0);
}

// 0x801F314C (112 bytes)
void fn_801F314C(Argument0_fn_801F314C* argument0, int argument1) {
    argument0->field32 = reinterpret_cast<int>(&lbl_802D1688);
    if (lbl_802A7E40 == 0) {
        fn_801F6D08();
    }
    fn_801F59DC(lbl_802A7E40);
    x_printf__FPCce("Post: Radialblur destroyed\n");
    fn_8007D188(argument0, argument1);
}

// 0x801F31BC (32 bytes)
void fn_801F31BC(Argument0_fn_801F31BC* argument0) {
    if (static_cast<unsigned int>(argument0->field8 - 1) > 1) {
        return;
    }
    argument0->field36 = argument0->field36 + 1;
}

// 0x801F31DC (40 bytes)
void fn_801F31DC(Argument0_fn_801F31DC* argument0) {
    if (static_cast<unsigned int>(argument0->field8 - 1) > 1) {
        return;
    }
    if (argument0->field36 <= 0) {
        return;
    }
    argument0->field36 = argument0->field36 - 1;
}

// 0x801F3204 (4 bytes)
void fn_801F3204() {
}

// 0x801F3208 (2120 bytes)
void fn_801F3208(ShimmerEffect* self) {
    if (!self->IsActive())
        return;
    ScreenBitmap* target = getRenderTarget();
    ScreenCamera* mainCamera = screenEffects->camera;
    ScreenLevel* level = currentLevel(self);
    int missing = 1;
    if (level && (mainCamera || !self->cameras.empty()) && Camera__6CLevelCFi(level, 0))
        missing = 0;
    if (!missing && self->particles->count) {
        beginMaterials();
        fn_80011F2C(0x05555335);
        if (!fn_801F6988(ScreenCopies::Get(), 1, 0, 0, 0, 0))
            return;
        fn_800137F8(1, 0, 1, 1.0f, 0.5f, 1, 1, 0, 0, 1, 1);
        int width, height;
        ENG_GetResolution__FRiRi(width, height);
        fn_801F603C(ScreenCopies::Get(), width, height, 1, 1);
        updateFog();
        if (!self->cameras.empty()) {
            ScreenCamera* lastCamera = level->camera;
            for (ScreenCamera** item = self->cameras.begin(); item != self->cameras.end(); ++item) {
                ScreenCamera* camera = *item;
                if (!self->user || self->user->Uses(camera)) {
                    view seen;
                    seen = camera->View();
                    int left, top, right, bottom;
                    seen.GetViewport(left, top, right, bottom);
                    float x0 = left;
                    float y0 = top;
                    float x1 = right;
                    float y1 = bottom;
                    float width = target->Width();
                    float scaleX = quotient(1.0f, width);
                    float height = target->Height();
                    float scaleY = quotient(1.0f, height);
                    float u0 = x0 * scaleX;
                    float u1 = x1 * scaleX;
                    float v0 = y0 * scaleY;
                    float v1 = y1 * scaleY;
                    level->camera = camera;
                    beginRender(level, camera);
                    if (_g_pMaterialManager)
                        renderDeferred(_g_pMaterialManager);
                    Matrix4 matrix;
                    getViewMatrix(camera, matrix);
                    screenEffects->SetWarpCount(2);
                    screenEffects->SetWarp(0, 0.002f, 0.5f, 0.4f, 1.0f);
                    screenEffects->SetWarp(1, u1 - u0, v1 - v0, u0, v0);
                    renderParticles(self->particles, matrix, 1);
                    screenEffects->warps = 0;
                    if (_g_pMaterialManager)
                        _g_pMaterialManager->RenderDeferred(1, 1);
                    endRender(level, camera);
                }
            }
            level->camera = lastCamera;
        } else {
            if (_g_pMaterialManager)
                renderDeferred(_g_pMaterialManager);
            Matrix4 matrix;
            getViewMatrix(mainCamera, matrix);
            screenEffects->SetWarpCount(2);
            screenEffects->SetWarp(0, 0.002f, 0.5f, 0.4f, 1.0f);
            screenEffects->SetWarp(1, 1.0f, 1.0f, 0.0f, 0.0f);
            renderParticles(self->particles, matrix, 1);
            screenEffects->warps = 0;
            if (_g_pMaterialManager)
                _g_pMaterialManager->RenderDeferred(1, 1);
        }
        if (!fn_801F6B88(ScreenCopies::Get(), 1, 0, 1, 1)) {
            fn_8002E9CC(1, 4, 5, 0);
            return;
        }
        fn_8002E6E8(1);
        fn_8002CE7C(ScreenCopies::Get()->Screen(), 0);
        fn_8002CE7C(ScreenCopies::Get()->Bumps(), 1);
        fn_8002E50C(0, 0, 0, 255);
        fn_8002DCE4(0, 3);
        fn_8002A56C(1);
        fn_8002A29C(0, 1, 4, 60, 0, 125);
        fn_8002DB1C(1);
        fn_8002D9E4(0, 0, 1);
        fn_8002D810(0, 1, 1);
        fn_8002DB90(0, 0, 1, 0, 1);
        float amount = 0.1f;
        float half = 0.5f;
        float warp[2][3] = {
            { amount * half, 0.0f, 0.0f },
            { 0.0f, amount * half, 0.0f },
        };
        fn_8002D6B0(1, warp, 1);
        fn_800137F8(1, 1, 0, 1.0f, 0.0f, 0, 0, 0, 0, 0, 1);
        fn_8002DB48(0);
        fn_8002DB1C(0);
    }
    fn_8002E9CC(1, 4, 5, 0);
}

// 0x801F3A50 (2100 bytes)
void fn_801F3A50(ShimmerEffect* self) {
    if (!self->IsActive())
        return;
    ScreenBitmap* target = getRenderTarget();
    ScreenCamera* mainCamera = screenEffects->camera;
    ScreenLevel* level = currentLevel(self);
    if (level && (mainCamera || !self->cameras.empty()) && self->particles->count && hasSecondStage(self->particles) == 1) {
        beginMaterials();
        fn_80011F2C(0x05555335);
        if (!fn_801F6988(ScreenCopies::Get(), 1, 0, 0, 1, 0))
            return;
        fn_800137F8(1, 0, 1, 1.0f, 0.5f, 1, 1, 0, 0, 1, 1);
        int width, height;
        ENG_GetResolution__FRiRi(width, height);
        fn_801F603C(ScreenCopies::Get(), width, height, 1, 1);
        updateFog();
        if (!self->cameras.empty()) {
            ScreenCamera* lastCamera = level->camera;
            for (ScreenCamera** item = self->cameras.begin(); item != self->cameras.end(); ++item) {
                ScreenCamera* camera = *item;
                if (!self->user || self->user->Uses(camera)) {
                    view seen;
                    seen = camera->View();
                    int left, top, right, bottom;
                    seen.GetViewport(left, top, right, bottom);
                    float x0 = left;
                    float y0 = top;
                    float x1 = right;
                    float y1 = bottom;
                    float width = target->Width();
                    float scaleX = quotient(1.0f, width);
                    float height = target->Height();
                    float scaleY = quotient(1.0f, height);
                    float u0 = x0 * scaleX;
                    float u1 = x1 * scaleX;
                    float v0 = y0 * scaleY;
                    float v1 = y1 * scaleY;
                    level->camera = camera;
                    beginRender(level, camera);
                    if (_g_pMaterialManager)
                        renderDeferred(_g_pMaterialManager);
                    Matrix4 matrix;
                    getViewMatrix(camera, matrix);
                    screenEffects->SetWarpCount(2);
                    screenEffects->SetWarp(0, 0.002f, 0.5f, 0.4f, 1.0f);
                    screenEffects->SetWarp(1, u1 - u0, v1 - v0, u0, v0);
                    renderParticles(self->particles, matrix, 2);
                    screenEffects->warps = 0;
                    if (_g_pMaterialManager)
                        _g_pMaterialManager->RenderDeferred(1, 1);
                    endRender(level, camera);
                }
            }
            level->camera = lastCamera;
        } else {
            if (_g_pMaterialManager)
                renderDeferred(_g_pMaterialManager);
            Matrix4 matrix;
            getViewMatrix(mainCamera, matrix);
            screenEffects->SetWarpCount(2);
            screenEffects->SetWarp(0, 0.002f, 0.5f, 0.4f, 1.0f);
            screenEffects->SetWarp(1, 1.0f, 1.0f, 0.0f, 0.0f);
            renderParticles(self->particles, matrix, 2);
            screenEffects->warps = 0;
            if (_g_pMaterialManager)
                _g_pMaterialManager->RenderDeferred(1, 1);
        }
        if (!fn_801F6B88(ScreenCopies::Get(), 1, 0, 1, 1)) {
            fn_8002E9CC(1, 4, 5, 0);
            return;
        }
        fn_8002E6E8(1);
        fn_8002CE7C(ScreenCopies::Get()->Screen(), 0);
        fn_8002CE7C(ScreenCopies::Get()->Bumps(), 1);
        fn_8002E50C(0, 0, 0, 255);
        fn_8002DCE4(0, 3);
        fn_8002A56C(1);
        fn_8002A29C(0, 1, 4, 60, 0, 125);
        fn_8002DB1C(1);
        fn_8002D9E4(0, 0, 1);
        fn_8002D810(0, 1, 1);
        fn_8002DB90(0, 0, 1, 0, 1);
        float amount = 0.1f;
        float half = 0.5f;
        float warp[2][3] = {
            { amount * half, 0.0f, 0.0f },
            { 0.0f, amount * half, 0.0f },
        };
        fn_8002D6B0(1, warp, 1);
        fn_800137F8(1, 1, 0, 1.0f, 0.0f, 0, 0, 0, 0, 0, 1);
        fn_8002DB48(0);
        fn_8002DB1C(0);
    }
    fn_8002E9CC(1, 4, 5, 0);
}

// 0x801F4284 (64 bytes)
int Alloc__14CShimmerEffectFP6CLevelP8x_bitmap(int argument0, int argument1) {
    Result___nw__FUi* value1c = static_cast<Result___nw__FUi*>(operator new(56));
    return sym_ct__17CShimmerEffectPS2FP6CLevelP8x_bitmap(reinterpret_cast<Argument0___ct__17CShimmerEffectPS2FP6CLevelP8x_bitmap*>(value1c), argument0, argument1);
}

// 0x801F42C4 (128 bytes)
int sym_ct__17CShimmerEffectPS2FP6CLevelP8x_bitmap(Argument0___ct__17CShimmerEffectPS2FP6CLevelP8x_bitmap* argument0, int argument1, int argument2) {
    sym_ct__14CShimmerEffectFP6CLevelP8x_bitmap(argument0, argument1, argument2);
    argument0->field32 = reinterpret_cast<int>(&lbl_802D16D8);
    x_printf__FPCce("Post: Shimmer created\n");
    if (lbl_802A7E40 == 0) {
        fn_801F6D08();
    }
    fn_801F6D4C(lbl_802A7E40);
    if (lbl_802A7E40 == 0) {
        fn_801F6D08();
    }
    fn_801F6D5C(lbl_802A7E40);
    return reinterpret_cast<int>(argument0);
}

// 0x801F4344 (136 bytes)
void fn_801F4344(Argument0_fn_801F4344* argument0, int argument1) {
    argument0->field32 = reinterpret_cast<int>(&lbl_802D16D8);
    if (lbl_802A7E40 == 0) {
        fn_801F6D08();
    }
    fn_801F59DC(lbl_802A7E40);
    if (lbl_802A7E40 == 0) {
        fn_801F6D08();
    }
    fn_801F5AEC(lbl_802A7E40);
    x_printf__FPCce("Post: Shimmer destroyed\n");
    fn_80218968(argument0, argument1);
}

// 0x801F43CC (44 bytes)
void fn_801F43CC(SnapshotEffect* self) {
    fn_80218A28(self);
}

// 0x801F43F8 (272 bytes)
void fn_801F43F8() {
    beginMaterials();
    fn_8002E6E8(1);
    fn_8002CE7C(ScreenCopies::Get()->Screen(), 0);
    fn_8002A56C(1);
    fn_8002A29C(0, 1, 4, 60, 0, 125);
    fn_8002E50C(0, 0, 0, 255);
    fn_8002DCE4(0, 3);
    fn_8002E9CC(1, 1, 0, 3);
    ENG_SetAlphaBlendEnable__Fi(1);
}

// 0x801F4508 (316 bytes)
void fn_801F4508(SnapshotEffect* self) {
    if (ScreenCopies::Get()->isCurrent)
        return;
    fn_800137F8(1, 1, 0, 1.0f, 1.0f, 0, 1, 0, 1, 0, 1);
    ScreenCamera* source = self->Source();
    ScreenLevel* level = self->Onto();
    if (level && source)
        level->Render(source);
    fn_801F6988(ScreenCopies::Get(), 1, 0, 0, 1, 0);
    ScreenCopies::Get()->isCurrent = 1;
}

// 0x801F4644 (56 bytes)
int fn_801F4644(int argument0) {
    Result___nw__FUi* value18 = static_cast<Result___nw__FUi*>(operator new(1296));
    return fn_801F4698(value18, argument0);
}

// 0x801F467C (20 bytes)
void fn_801F467C(Argument0_fn_801F467C* argument0, Argument1_fn_801F467C* argument1) {
    argument0->field0 = 640;
    argument1->field0 = 480;
}

// 0x801F4690 (8 bytes)
int sym_CSnapshotEffect_InTextureRender() {
    return 0;
}
}
