#ifndef GAME_MINIGAME_DECLS_HPP
#define GAME_MINIGAME_DECLS_HPP
// Declarations that the units at 0x801F06C4 - 0x801F4698 share.
#include "game/minigame_effects.hpp"

struct Data_lbl_802D0EC0;
struct Data_lbl_802D0F08;
struct Data_lbl_802D1230;
struct Data_lbl_802D1278;
struct Data_lbl_802D12C0;
struct Data_lbl_802D16D8;
struct Data_ssing__15CPostProcessing;
struct Argument0_MiniGameCJinxedMiniGameAIGetMiniGameRef;
struct Argument0_MiniGameCJinxedMiniGameAIGetMiniGameRef_88;
struct Argument0___ct__17CShimmerEffectPS2FP6CLevelP8x_bitmap;
struct Argument0_fn_801F0870;
struct Argument0_fn_801F0F4C;
struct Argument0_fn_801F0F60;
struct Argument0_fn_801F1018;
struct Argument0_fn_801F4344;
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

struct Data_lbl_802D1278 {
    int field0;
};

struct Data_lbl_802D0EC0 {
    int field0;
};

struct Data_lbl_802D16D8 {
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

struct Argument0_fn_801F0F60 {
    int field0;
};

struct Result___nw__FUi {
    int field0;
    float field4;
};

struct Argument0_fn_801F4344 {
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

struct Argument0_MiniGameCJinxedMiniGameAIGetMiniGameRef {
    char unknown0[88];
    Argument0_MiniGameCJinxedMiniGameAIGetMiniGameRef_88* field88;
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
extern Data_lbl_802D1230 __vt__Q38MiniGame12CRingsGameAI12CStateAttack;
extern Data_lbl_802D1278 __vt__Q38MiniGame12CRingsGameAI13CStateCollect;
extern Data_lbl_802D12C0 __vt__Q28MiniGame12CRingsGameAI;
extern Data_lbl_802D16D8 __vt__17CShimmerEffectPS2;
extern Data_ssing__15CPostProcessing* _s_pPostProcessing__15CPostProcessing;
extern ScreenCopies* s_pFrameStore;
extern int lbl_8031ED30;
float sym_ct__14CShimmerEffectFP6CLevelP8x_bitmap(Argument0___ct__17CShimmerEffectPS2FP6CLevelP8x_bitmap*, int, int);
int sym_ct__17CShimmerEffectPS2FP6CLevelP8x_bitmap(Argument0___ct__17CShimmerEffectPS2FP6CLevelP8x_bitmap*, int, int);
int ENG_GetRenderTarget__Fv(...);
void AddState__13CStateMachineFUiPQ213CStateMachine6CState(int, int, Result___nw__FUi*);
void SetState__13CStateMachineFPQ213CStateMachine6CState(Enemy*, int);
void __dt__Q213CStateMachine6CStateFv(Argument0_fn_801F0870*, int);
void __ct__11CBaseVexxAIFUi(Enemy*, int);
void __sinit_JinxedMiniGameAI_cpp(int, int);
void __dt__Q28MiniGame17CJinxedMiniGameAIFv(Enemy*, int);
void Setup__Q28MiniGame17CJinxedMiniGameAIFv(int);
int __ct__Q28MiniGame17CJinxedMiniGameAIFUi(Enemy*, int);
void __dt__Q38MiniGame17CJinxedMiniGameAI14CMiniGameStateFv(Argument0_fn_801F0870*, int);
void __sinit_RingsGameAI_cpp(int, int);
int __ct__Q38MiniGame12CRingsGameAI13CStateCollectFv(Argument0_fn_801F0F4C*);
float FrameStore_Release__FPv(ScreenCopies*);
float FrameStore_ReleaseAux__FPv(ScreenCopies*);
void FrameStore_Create__Fv();
void FrameStore_AddUser__FPv(ScreenCopies*);
void FrameStore_AddAuxUser__FPv(ScreenCopies*);
void __dt__14CShimmerEffectFv(Argument0_fn_801F4344*, int);
void x_printf__FPCce(const char*, ...);
int ShouldUpdate__Q28MiniGame17CJinxedMiniGameAICFv(MinigameAi* self);
int Update__Q38MiniGame12CRingsGameAI13CStateCollectFfP13CStateMachine(AiChaseMode* self, MinigameAi* ai);
int CheckForAttackingNearbyPlayer__Q38MiniGame12CRingsGameAI13CStateCollectFPQ28MiniGame17CJinxedMiniGameAI(AiChaseMode* self, MinigameAi* ai);
int Update__Q38MiniGame12CRingsGameAI12CStateAttackFfP13CStateMachine(AiChaseMode* self, MinigameAi* ai);
void UpdateRingTarget__Q38MiniGame12CRingsGameAI13CStateCollectFPQ28MiniGame17CJinxedMiniGameAI(AiChaseMode* self, MinigameAi* ai);
void Setup__Q38MiniGame12CRingsGameAI12CStateAttackFP13CStateMachine(AiChaseMode* self, MinigameAi* ai);
void PostRender__17CShimmerEffectPS2Fv(ShimmerEffect* self);
void PostRenderAfterOverlays__17CShimmerEffectPS2Fv(ShimmerEffect* self);
void PreRender__17CShimmerEffectPS2Fv(SnapshotEffect* self);
void SetupToUseMaterial__18CSnapshotEffectPS2Fv();
void Snap__18CSnapshotEffectPS2Fv(SnapshotEffect* self);
}



extern "C" {
// The messages come before the constants of the drawing functions in the original file, but these units come after them. So no unit owns them here.
extern const char lbl_80287F18[];       // "Post: Shimmer created\n"
extern const char lbl_80287F30[];       // "Post: Shimmer destroyed\n"
}

#endif
