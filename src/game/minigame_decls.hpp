#ifndef GAME_MINIGAME_DECLS_HPP
#define GAME_MINIGAME_DECLS_HPP
// Declarations that the units at 0x801F06C4 - 0x801F4698 share.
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
extern Data_lbl_802D0EC0 __vt__Q38MiniGame17CJinxedMiniGameAI14CMiniGameState;
extern Data_lbl_802D0F08 __vt__Q28MiniGame17CJinxedMiniGameAI;
extern Data_lbl_802D1230 __vt__Q38MiniGame144CTakeAwayUserControlAI_Q38MiniGame20CFallAwayGameReferee29NoControlWhileFallingBehavior_Q38MiniGame20CFallAwayGameReferee20RestorePlayerControl_10CStateHold;
extern Data_lbl_802D1278 lbl_802D1278;
extern Data_lbl_802D12C0 __vt__Q28MiniGame144CTakeAwayUserControlAI_Q38MiniGame20CFallAwayGameReferee29NoControlWhileFallingBehavior_Q38MiniGame20CFallAwayGameReferee20RestorePlayerControl_;
extern Data_lbl_802D15E8 __vt__30CMotionBlurFullscreenEffectPS2;
extern Data_lbl_802D1638 __vt__34CPrismEdgedBlurFullscreenEffectPS2;
extern Data_lbl_802D1688 __vt__30CRadialBlurFullscreenEffectPS2;
extern Data_lbl_802D16D8 __vt__17CShimmerEffectPS2;
extern Data_ssing__15CPostProcessing* _s_pPostProcessing__15CPostProcessing;
extern Data_lbl_802A7E40* lbl_802A7E40;
extern int lbl_8031ED30;
float sym_ct__14CShimmerEffectFP6CLevelP8x_bitmap(Argument0___ct__17CShimmerEffectPS2FP6CLevelP8x_bitmap*, int, int);
int sym_ct__17CShimmerEffectPS2FP6CLevelP8x_bitmap(Argument0___ct__17CShimmerEffectPS2FP6CLevelP8x_bitmap*, int, int);
int ENG_GetRenderTarget__Fv(...);
float __ct__27CMotionBlurFullscreenEffectFv(Argument0_fn_801F18B4*);
void __dt__27CMotionBlurFullscreenEffectFv(Argument0_fn_801F192C*, int);
float __ct__31CPrismEdgedBlurFullscreenEffectFv(Argument0_fn_801F2468*);
void __dt__31CPrismEdgedBlurFullscreenEffectFv(Argument0_fn_801F24E0*, int);
float __ct__27CRadialBlurFullscreenEffectFv(Argument0_fn_801F30DC*);
void __dt__27CRadialBlurFullscreenEffectFv(Argument0_fn_801F314C*, int);
void AddState__13CStateMachineFUiPQ213CStateMachine6CState(int, int, Result___nw__FUi*);
void SetState__13CStateMachineFPQ213CStateMachine6CState(Enemy*, int);
void __dt__Q213CStateMachine6CStateFv(Argument0_fn_801F0870*, int);
void __ct__11CBaseVexxAIFUi(Enemy*, int);
void fn_801F0634(int, int);
void __dt__Q28MiniGame17CJinxedMiniGameAIFv(Enemy*, int);
void fn_801F068C(int);
int __ct__Q28MiniGame17CJinxedMiniGameAIFUi(Enemy*, int);
void __dt__Q38MiniGame17CJinxedMiniGameAI14CMiniGameStateFv(Argument0_fn_801F0870*, int);
void fn_801F0E10(int, int);
int fn_801F0F4C(Argument0_fn_801F0F4C*);
int __ct__30CMotionBlurFullscreenEffectPS2Fv(Argument0_fn_801F18B4*);
int __ct__34CPrismEdgedBlurFullscreenEffectPS2Fv(Argument0_fn_801F2468*);
int __ct__30CRadialBlurFullscreenEffectPS2Fv(Argument0_fn_801F30DC*);
int __ct__18CSnapshotEffectPS2FP8x_bitmap(Result___nw__FUi*, int);
float fn_801F59DC(Data_lbl_802A7E40*);
float fn_801F5AEC(Data_lbl_802A7E40*);
void fn_801F6D08();
void fn_801F6D4C(Data_lbl_802A7E40*);
void fn_801F6D5C(Data_lbl_802A7E40*);
void __dt__14CShimmerEffectFv(Argument0_fn_801F4344*, int);
void x_printf__FPCce(const char*, ...);
int fn_801F070C(MinigameAi* self);
int fn_801F08D8(AiChaseMode* self, MinigameAi* ai);
int fn_801F0B44(AiChaseMode* self, MinigameAi* ai);
int Update__Q38MiniGame144CTakeAwayUserControlAI_Q38MiniGame20CFallAwayGameReferee29NoControlWhileFallingBehavior_Q38MiniGame20CFallAwayGameReferee20RestorePlayerControl_10CStateHoldFfP13CStateMachine(AiChaseMode* self, MinigameAi* ai);
void fn_801F0F94(AiChaseMode* self, MinigameAi* ai);
void Setup__Q38MiniGame144CTakeAwayUserControlAI_Q38MiniGame20CFallAwayGameReferee29NoControlWhileFallingBehavior_Q38MiniGame20CFallAwayGameReferee20RestorePlayerControl_10CStateHoldFP13CStateMachine(AiChaseMode* self, MinigameAi* ai);
void Display__30CMotionBlurFullscreenEffectPS2Fv(MotionBlurEffect* self);
void Display__34CPrismEdgedBlurFullscreenEffectPS2Fv(TintedBlurEffect* self);
void Display__30CRadialBlurFullscreenEffectPS2Fv(TintedBlurEffect* self);
void Display__30CMotionBlurFullscreenEffectPS2Fffffffff(MotionBlurEffect* self, float u0, float v0, float u1, float v1, float width, float height, float x, float y);
void Display__34CPrismEdgedBlurFullscreenEffectPS2Fffffffff(TintedBlurEffect* self, float u0, float v0, float u1, float v1, float width, float height, float x, float y);
void fn_801F2BAC(TintedBlurEffect* self, float u0, float v0, float u1, float v1, float width, float height, float x, float y);
void PostRender__17CShimmerEffectPS2Fv(ShimmerEffect* self);
void PostRenderAfterOverlays__17CShimmerEffectPS2Fv(ShimmerEffect* self);
void PreRender__17CShimmerEffectPS2Fv(SnapshotEffect* self);
void SetupToUseMaterial__18CSnapshotEffectPS2Fv();
void fn_801F4508(SnapshotEffect* self);
}



extern "C" {
// The messages come before the constants of the drawing functions in the original file, but these units come after them. So no unit owns them here.
extern const char lbl_80287BF8[];       // "Post: Motionblur created\n"
extern const char lbl_80287C14[];       // "Post: Motionblur destroyed\n"
extern const char lbl_80287CE8[];       // "Post: Prismedgedblur created\n"
extern const char lbl_80287D08[];       // "Post: Prismedgedblur destroyed\n"
extern const char lbl_80287E08[];       // "Post: Radialblur created\n"
extern const char lbl_80287E24[];       // "Post: Radialblur destroyed\n"
extern const char lbl_80287F18[];       // "Post: Shimmer created\n"
extern const char lbl_80287F30[];       // "Post: Shimmer destroyed\n"
}

#endif
