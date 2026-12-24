// Vexx (GJXP51): enemies_minigame_ai_camera
// 47 of 64 functions written. The others are empty stubs.
//
// INFERRED: a name such as field324, Slot76 or Argument1_... only tells the place: the byte offset of a field, the number of a virtual
// function or the position of an argument. The types come from how the code uses the values.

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
}



extern "C" {
int sym_MiniGame_CJinxedMiniGameAI_GetMiniGameRef(Argument0_MiniGameCJinxedMiniGameAIGetMiniGameRef* argument0) {
    return argument0->field88->field940;
}

int fn_801F06D0(Enemy* self, int argument1) {
    fn_8019BB04(self, argument1);
    self->field608 = reinterpret_cast<int>(&lbl_802D0F08);
    return reinterpret_cast<int>(self);
}

void fn_801F070C() {
    // not written yet
}

void fn_801F0798(Enemy* self, int argument1) {
    if (self->field620 != 0) {
        self->field620->Slot5(self, argument1);
    }
}

void fn_801F07E0(Enemy* self, int argument1) {
    if (self->field620 != 0) {
        self->field620->Slot6(self, argument1);
    }
}

void fn_801F0828(Enemy* self, int argument1) {
    if (self->field620 != 0) {
        self->field620->Slot7(self, argument1);
    }
}

void fn_801F0870(Argument0_fn_801F0870* argument0, int argument1) {
    argument0->field0 = reinterpret_cast<int>(&lbl_802D0EC0);
    fn_8019B91C(argument0, argument1);
}

void fn_801F08A0() {
}

void fn_801F08A4() {
}

void fn_801F08A8() {
}

void fn_801F08AC() {
    fn_801F0634(1, 65535);
}

void fn_801F08D8() {
    // not written yet
}

void fn_801F0B44() {
    // not written yet
}

void fn_801F0C50() {
    // not written yet
}

void fn_801F0E10(int argument0, int argument1) {
    if (argument1 != 65535) {
        return;
    }
    if (argument0 == 0) {
        return;
    }
    lbl_8031ED30 = 0;
}

void fn_801F0E38(Enemy* self) {
    fn_8019B8A0(self, self->field632->field0);
}

int fn_801F0E60(Enemy* self) {
    fn_801F06D0(self, 2);
    self->field608 = reinterpret_cast<int>(&lbl_802D12C0);
    return reinterpret_cast<int>(self);
}

void fn_801F0EA0(Enemy* self, int argument1) {
    self->field608 = reinterpret_cast<int>(&lbl_802D12C0);
    fn_801F065C(self, argument1);
}

void fn_801F0ED0(int argument0) {
    fn_801F068C(argument0);
    Result___nw__FUi* value1c = static_cast<Result___nw__FUi*>(operator new(4));
    fn_8019B83C(argument0, 0, reinterpret_cast<Result___nw__FUi*>(fn_801F0F4C(reinterpret_cast<Argument0_fn_801F0F4C*>(value1c))));
    Result___nw__FUi* value38 = static_cast<Result___nw__FUi*>(operator new(8));
    value38->field0 = reinterpret_cast<int>(&lbl_802D1230);
    value38->field4 = 0.0f;
    fn_8019B83C(argument0, 1, value38);
}

int fn_801F0F4C(Argument0_fn_801F0F4C* argument0) {
    argument0->field0 = reinterpret_cast<int>(&lbl_802D1278);
    return reinterpret_cast<int>(argument0);
}

void fn_801F0F60(Argument0_fn_801F0F60* argument0, int argument1) {
    argument0->field0 = reinterpret_cast<int>(&lbl_802D1278);
    fn_801F0870(reinterpret_cast<Argument0_fn_801F0870*>(argument0), argument1);
}

void fn_801F0F90() {
}

void fn_801F0F94() {
    // not written yet
}

void fn_801F1014() {
}

void fn_801F1018(Argument0_fn_801F1018* argument0, int argument1) {
    argument0->field0 = reinterpret_cast<int>(&lbl_802D1230);
    fn_801F0870(reinterpret_cast<Argument0_fn_801F0870*>(argument0), argument1);
}

void fn_801F1048() {
    // not written yet
}

void fn_801F10A4() {
}

void fn_801F10A8() {
    fn_801F0E10(1, 65535);
}

void fn_801F10D4() {
    // not written yet
}

void fn_801F16C8() {
    // not written yet
}

int fn_801F188C() {
    Result___nw__FUi* value10 = static_cast<Result___nw__FUi*>(operator new(52));
    return fn_801F18B4(reinterpret_cast<Argument0_fn_801F18B4*>(value10));
}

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

void fn_801F19B4(Argument0_fn_801F19B4* argument0, int argument1) {
    argument0->field8 = argument1;
    if (argument1 == 0) {
        if (lbl_802A7E40 == 0) {
            fn_801F6D08();
        }
        lbl_802A7E40->field36 = argument1;
    }
}

void fn_801F1A04(Argument0_fn_801F1A04* argument0) {
    if (static_cast<unsigned int>(argument0->field8 - 1) > 1) {
        return;
    }
    if (argument0->field36 == 0) {
        argument0->field48 = _s_pPostProcessing__15CPostProcessing->field64;
    }
    argument0->field36 = argument0->field36 + 1;
}

void fn_801F1A40(Argument0_fn_801F1A40* argument0) {
    if (static_cast<unsigned int>(argument0->field8 - 1) > 1) {
        return;
    }
    if (argument0->field36 <= 0) {
        return;
    }
    argument0->field36 = argument0->field36 - 1;
}

void fn_801F1A68() {
}

void fn_801F1A6C() {
    // not written yet
}

void fn_801F2008() {
    // not written yet
}

int fn_801F2440() {
    Result___nw__FUi* value10 = static_cast<Result___nw__FUi*>(operator new(60));
    return fn_801F2468(reinterpret_cast<Argument0_fn_801F2468*>(value10));
}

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

void fn_801F24E0(Argument0_fn_801F24E0* argument0, int argument1) {
    argument0->field32 = reinterpret_cast<int>(&lbl_802D1638);
    if (lbl_802A7E40 == 0) {
        fn_801F6D08();
    }
    fn_801F59DC(lbl_802A7E40);
    x_printf__FPCce("Post: Prismedgedblur destroyed\n");
    fn_8007CAF8(argument0, argument1);
}

void fn_801F2550(Argument0_fn_801F2550* argument0) {
    if (static_cast<unsigned int>(argument0->field8 - 1) > 1) {
        return;
    }
    argument0->field36 = argument0->field36 + 1;
}

void fn_801F2570(Argument0_fn_801F2570* argument0) {
    if (static_cast<unsigned int>(argument0->field8 - 1) > 1) {
        return;
    }
    if (argument0->field36 <= 0) {
        return;
    }
    argument0->field36 = argument0->field36 - 1;
}

void fn_801F2598() {
}

void fn_801F259C() {
    // not written yet
}

void fn_801F2BAC() {
    // not written yet
}

int fn_801F30B4() {
    Result___nw__FUi* value10 = static_cast<Result___nw__FUi*>(operator new(56));
    return fn_801F30DC(reinterpret_cast<Argument0_fn_801F30DC*>(value10));
}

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

void fn_801F314C(Argument0_fn_801F314C* argument0, int argument1) {
    argument0->field32 = reinterpret_cast<int>(&lbl_802D1688);
    if (lbl_802A7E40 == 0) {
        fn_801F6D08();
    }
    fn_801F59DC(lbl_802A7E40);
    x_printf__FPCce("Post: Radialblur destroyed\n");
    fn_8007D188(argument0, argument1);
}

void fn_801F31BC(Argument0_fn_801F31BC* argument0) {
    if (static_cast<unsigned int>(argument0->field8 - 1) > 1) {
        return;
    }
    argument0->field36 = argument0->field36 + 1;
}

void fn_801F31DC(Argument0_fn_801F31DC* argument0) {
    if (static_cast<unsigned int>(argument0->field8 - 1) > 1) {
        return;
    }
    if (argument0->field36 <= 0) {
        return;
    }
    argument0->field36 = argument0->field36 - 1;
}

void fn_801F3204() {
}

void fn_801F3208() {
    // not written yet
}

void fn_801F3A50() {
    // not written yet
}

int Alloc__14CShimmerEffectFP6CLevelP8x_bitmap(int argument0, int argument1) {
    Result___nw__FUi* value1c = static_cast<Result___nw__FUi*>(operator new(56));
    return sym_ct__17CShimmerEffectPS2FP6CLevelP8x_bitmap(reinterpret_cast<Argument0___ct__17CShimmerEffectPS2FP6CLevelP8x_bitmap*>(value1c), argument0, argument1);
}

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

void fn_801F43CC() {
    // not written yet
}

void fn_801F43F8() {
    // not written yet
}

void fn_801F4508() {
    // not written yet
}

int fn_801F4644(int argument0) {
    Result___nw__FUi* value18 = static_cast<Result___nw__FUi*>(operator new(1296));
    return fn_801F4698(value18, argument0);
}

void fn_801F467C(Argument0_fn_801F467C* argument0, Argument1_fn_801F467C* argument1) {
    argument0->field0 = 640;
    argument1->field0 = 480;
}

int sym_CSnapshotEffect_InTextureRender() {
    return 0;
}
}
