// Vexx (GJXP51): world_effects_front
// Range: 0x801F4698 - 0x801FEF00 (43112 bytes, 120 functions). An empty body is a stub: that function is not written yet.
#include "game/enemies_world_combat_decls.hpp"

extern "C" {
int fn_801F4698(Argument0_fn_801F4698* argument0, int argument1) {
    fn_80218AA0(argument0, argument1);
    argument0->field32 = reinterpret_cast<int>(&lbl_802D1710);
    return reinterpret_cast<int>(argument0);
}

void fn_801F46D4(Argument0_fn_801F46D4* argument0, int argument1) {
    argument0->field32 = reinterpret_cast<int>(&lbl_802D1710);
    fn_80218BB0(argument0, argument1);
}

void fn_801F4704() {
}

void fn_801F4708() {
}

void fn_801F470C() {
}

void fn_801F4710() {
    if (lbl_802A7E40 == 0) {
        fn_801F6D08();
    }
    lbl_802A7E40->field36 = 0;
    ENG_SetAlphaBlendEnable__Fi(0);
    _g_pMaterialManager->Slot10(_g_pMaterialManager->field12496, 0, 0, 0.0f);
    fn_8002E9CC(1, 4, 5, 0);
    fn_8002A8BC();
}

int fn_801F47A8(float number1, float number2) {
    Result___nw__FUi* value20 = static_cast<Result___nw__FUi*>(operator new(140));
    return fn_801F47F0(reinterpret_cast<Argument0_fn_801F47F0*>(value20), number1, number2);
}

int fn_801F47F0(Argument0_fn_801F47F0* argument0, float number1, float number2) {
    fn_8007D2EC(argument0, number1);
    argument0->field32 = reinterpret_cast<int>(&lbl_802D1790);
    return reinterpret_cast<int>(argument0);
}

void fn_801F482C(Argument0_fn_801F482C* argument0, int argument1) {
    argument0->field32 = reinterpret_cast<int>(&lbl_802D1790);
    fn_8007D890(argument0, argument1);
}

void fn_801F485C() {
}

void fn_801F4860() {
    // not written yet
}

void fn_801F4F64() {
    // not written yet
}

int fn_801F57DC() {
    Result___nw__FUi* value10 = static_cast<Result___nw__FUi*>(operator new(112));
    return fn_801F5804(reinterpret_cast<Argument0_fn_801F5804*>(value10));
}

int fn_801F5804(Argument0_fn_801F5804* argument0) {
    fn_8007DE70(argument0);
    argument0->field32 = reinterpret_cast<int>(&lbl_802D17E0);
    x_printf__FPCce("Post: Waterwarp created\n");
    argument0->field72 = fn_8000630C();
    if (lbl_802A7E40 == 0) {
        fn_801F6D08();
    }
    fn_801F6D4C(reinterpret_cast<Argument0_fn_801F6D4C*>(lbl_802A7E40));
    return reinterpret_cast<int>(argument0);
}

void fn_801F5874() {
    // not written yet
}

void fn_801F58E4(Argument0_fn_801F58E4* argument0) {
    if (static_cast<unsigned int>(argument0->field8 - 1) > 1) {
        return;
    }
    argument0->field68 = argument0->field68 + 1;
}

void fn_801F5904(Argument0_fn_801F5904* argument0) {
    if (static_cast<unsigned int>(argument0->field8 - 1) > 1) {
        return;
    }
    if (argument0->field68 <= 0) {
        return;
    }
    argument0->field68 = argument0->field68 - 1;
}

void fn_801F592C() {
}

int fn_801F5930(Result___nw__FUi*) {
    // not written yet
    return 0;
}

void fn_801F59DC() {
    // not written yet
}

void fn_801F5AEC() {
    // not written yet
}

void fn_801F5BC8() {
    // not written yet
}

void fn_801F5D8C() {
    // not written yet
}

void fn_801F5EE4() {
    // not written yet
}

void fn_801F603C() {
    // not written yet
}

void fn_801F6370() {
    // not written yet
}

void fn_801F6594() {
    // not written yet
}

void fn_801F66C8() {
    // not written yet
}

void fn_801F6988() {
    // not written yet
}

void fn_801F6B88() {
    // not written yet
}

void fn_801F6D08() {
    if (lbl_802A7E40 == 0) {
        Result___nw__FUi* value24 = static_cast<Result___nw__FUi*>(operator new(60));
        lbl_802A7E40 = reinterpret_cast<Data_lbl_802A7E40*>(fn_801F5930(value24));
    }
}

void fn_801F6D4C(Argument0_fn_801F6D4C* argument0) {
    argument0->field52 = argument0->field52 + 1;
}

void fn_801F6D5C(Argument0_fn_801F6D5C* argument0) {
    argument0->field56 = argument0->field56 + 1;
}

void fn_801F6D6C(Argument0_fn_801F6D6C* argument0, int argument1) {
    argument0->field0 = 0;
    argument0->field4 = 0;
    argument0->field72 = 0;
    if ((argument1 & 1) != 0) {
        operator delete(argument0);
    }
}

void fn_801F6DA4() {
    // not written yet
}

void fn_801F6E0C() {
    // not written yet
}

void fn_801F6F68() {
    // not written yet
}

void fn_801F75A4(Enemy* self, int argument1) {
    self->field608 = reinterpret_cast<int>(&lbl_802D1830);
    fn_800E25E4(self, argument1);
}

void fn_801F75D4() {
    // not written yet
}

void fn_801F7650() {
}

void fn_801F7654() {
}

void fn_801F7658() {
}

void fn_801F765C() {
}

int fn_801F7660(Argument0_fn_801F7660* argument0, int argument1, int argument2) {
    fn_800E7DD0(argument0, argument1, argument2);
    argument0->field56 = 0;
    argument0->field96 = 0;
    argument0->field136 = 0;
    argument0->field16 = reinterpret_cast<int>(&lbl_802D1B90);
    return reinterpret_cast<int>(argument0);
}

void fn_801F76AC(Argument0_fn_801F76AC* argument0, int argument1) {
    argument0->field16 = reinterpret_cast<int>(&lbl_802D1B90);
    fn_800E7E2C(argument0, 0);
    if ((argument1 & 1) != 0) {
        sym_dl__19CGameClassAllocatorPv(argument0);
    }
}

int fn_801F76FC(Argument0_fn_801F76FC* argument0, int argument1) {
    int value18 = argument0->field12;
    if (fn_800E7B78(value18) == 0) {
        int value28 = argument0->field140;
        if (value28 != 0) {
            int value34 = argument0->field12;
            fn_800E73B8(value28, argument1, fn_800E7B78(value34));
        }
    }
    return 0;
}

int fn_801F7760() {
    return 0;
}

int fn_801F7768(Argument0_fn_801F7768* argument0, int argument1) {
    int value18 = argument0->field12;
    if (fn_800E7B78(value18) == 0) {
        Argument0_fn_801F7768_140* value28 = argument0->field140;
        if (value28 != 0) {
            int value34 = argument0->field12;
            fn_800E7514(value28, argument1, fn_800E7B78(value34));
            argument0->field140->Slot105();
            fn_800E7D18(argument0->field12);
            argument0->field140->Slot106();
        }
    }
    return 0;
}

int fn_801F780C(Argument0_fn_801F780C* argument0, int argument1, int argument2, int argument3) {
    Result___nw__FUi* value24 = static_cast<Result___nw__FUi*>(operator new(904));
    fn_800E7198(value24, argument1, argument2, argument3, argument0->field12);
    value24->field888 = 0;
    value24->field608 = reinterpret_cast<int>(&lbl_802D1830);
    value24->field896 = reinterpret_cast<int>(argument0);
    return reinterpret_cast<int>(value24);
}

void fn_801F787C() {
    // not written yet
}

void fn_801F7AA8() {
    // not written yet
}

void fn_801F7AD8(Argument0_fn_801F7AD8* argument0) {
    if (argument0 != 0) {
        argument0->Slot1(3);
    }
}

int fn_801F7B18(Argument0_fn_801F7B18* argument0) {
    int value74r3 = 0;
    switch (argument0->field32) {
        case 1: {
            value74r3 = fn_801FA7B8(static_cast<Argument0_fn_801FA7B8*>(operator new(360)), argument0);
            break;
        }
        case 2: {
            value74r3 = fn_802028C4(operator new(1008), argument0);
            break;
        }
        case 3: {
            value74r3 = fn_801FBD2C(operator new(360));
            break;
        }
    }
    return value74r3;
}

void fn_801F7BA0() {
    // not written yet
}

void fn_801F7DBC() {
    // not written yet
}

void fn_801F8138() {
    // not written yet
}

void fn_801F8364(int, int, int, int, int, int, Data_lbl_8031ED54*, Data_lbl_8031ED60*) {
    // not written yet
}

void fn_801F84D4() {
}

void fn_801F84D8() {
}

void fn_801F84DC(int argument0, int argument1, int argument2, int argument3, int argument4, int argument5) {
    if (lbl_8031ED5C == 0) {
        lbl_8031ED54.field0 = 0.0f;
        lbl_8031ED5C = 1;
        lbl_8031ED54.field4 = 0.0f;
    }
    if (lbl_8031ED68 == 0) {
        lbl_8031ED60.field0 = 1.0f;
        lbl_8031ED68 = 1;
        lbl_8031ED60.field4 = 1.0f;
    }
    fn_801F8364(argument0, argument1, argument2, argument3, argument4, argument5, &lbl_8031ED54, &lbl_8031ED60);
}

void fn_801F856C() {
    // not written yet
}

void fn_801F86B4(Argument0_fn_801FA5E8*) {
    // not written yet
}

void fn_801F8798() {
    // not written yet
}

void fn_801F88FC() {
    // not written yet
}

void fn_801F9028() {
    // not written yet
}

void fn_801F9264() {
    // not written yet
}

void fn_801F9740() {
    // not written yet
}

void fn_801F9B74() {
    // not written yet
}

void fn_801F9E04() {
    // not written yet
}

void fn_801F9FFC() {
    // not written yet
}

void fn_801FA1DC() {
    // not written yet
}

void fn_801FA388(void*, int, int, int, int) {
    // not written yet
}

void fn_801FA4E4() {
    // not written yet
}

void fn_801FA51C() {
    // not written yet
}

void fn_801FA53C() {
    // not written yet
}

int fn_801FA5A4(Argument0_fn_801FA5A4* argument0) {
    sym_CMeshResource___ct(argument0);
    argument0->field76 = reinterpret_cast<int>(&lbl_802D1D58);
    fn_801FA638(reinterpret_cast<Argument0_fn_801FA638*>(argument0));
    return reinterpret_cast<int>(argument0);
}

void fn_801FA5E8(Argument0_fn_801FA5E8* argument0, int argument1) {
    argument0->field76 = reinterpret_cast<int>(&lbl_802D1D58);
    fn_801F86B4(argument0);
    fn_801FA638(reinterpret_cast<Argument0_fn_801FA638*>(argument0));
    fn_800FBBE4(argument0, argument1);
}

void fn_801FA638(Argument0_fn_801FA638* argument0) {
    argument0->field104 = 0;
    argument0->field188 = 0;
    argument0->field100 = 0;
    argument0->field84 = 0;
    argument0->field88 = -1;
}

void fn_801FA658() {
    // not written yet
}

void fn_801FA71C() {
    // not written yet
}

void fn_801FA774() {
    // not written yet
}

int fn_801FA79C(Argument0_fn_801FA79C* argument0) {
    return reinterpret_cast<Argument0_fn_801FA79C_92*>(argument0->field92)->field16.DoArgument0_fn_801FA79C_92In160();
}

int fn_801FA7B8(Argument0_fn_801FA7B8* argument0, Argument0_fn_801F7B18* argument1) {
    fn_8020D410(argument0, argument1);
    argument0->field88 = reinterpret_cast<int>(&lbl_802D1BD0);
    fn_801FA84C(argument0);
    return reinterpret_cast<int>(argument0);
}

void fn_801FA7FC(Argument0_fn_801FA7FC* argument0, int argument1) {
    argument0->field88 = reinterpret_cast<int>(&lbl_802D1BD0);
    fn_801FA850();
    fn_801FA84C(argument0);
    fn_800FB4DC(argument0, argument1);
}

void fn_801FA84C(void* argument0) {
}

void fn_801FA850() {
}

void fn_801FA854() {
    // not written yet
}

void fn_801FA8F8(Argument0_fn_801FA8F8* argument0, int argument1, int argument2) {
    fn_801FA940(reinterpret_cast<Argument0_fn_801FA940*>(argument0->field92), argument1, argument2);
}

void fn_801FA91C(Argument0_fn_801FA91C* argument0, int argument1, int argument2) {
    fn_801FA970(reinterpret_cast<Argument0_fn_801FA970*>(argument0->field92), argument1, argument2);
}

void fn_801FA940(Argument0_fn_801FA940* argument0, int argument1, int argument2) {
    fn_801FA388(argument0, argument0->field100, 1, argument1, argument2);
}

void fn_801FA970(Argument0_fn_801FA970* argument0, int argument1, int argument2) {
    fn_801FA388(argument0, argument0->field100, 0, argument1, argument2);
}

void fn_801FA9A0() {
    // not written yet
}

void fn_801FAAC8() {
    // not written yet
}

int fn_801FAC5C(Argument0_fn_801FAFF0*) {
    // not written yet
    return 0;
}

void fn_801FAE14(Argument0_fn_801FAFF0*) {
    // not written yet
}

void fn_801FAFF0(Argument0_fn_801FAFF0* argument0) {
    if (lbl_8031ED70 != argument0->field0) {
        fn_801FB040();
    }
    fn_801FB044(argument0);
    lbl_8031ED70 = argument0->field0;
}

void fn_801FB040() {
}

void fn_801FB044(Argument0_fn_801FAFF0* argument0) {
    if (fn_801FAC5C(argument0) != 0) {
        fn_801FAE14(argument0);
    }
}

void fn_801FB080() {
    // not written yet
}

void fn_801FB1E8() {
    // not written yet
}

void fn_801FB5A4() {
    // not written yet
}

void fn_801FB750() {
    // not written yet
}

void fn_801FBA90() {
    // not written yet
}

int fn_801FBD2C(void*) {
    // not written yet
    return 0;
}

void fn_801FBD8C(Argument0_fn_801FBD8C* argument0, int argument1) {
    argument0->field88 = reinterpret_cast<int>(&lbl_802D1D80);
    fn_8020E4C0(argument0, argument1);
}

void fn_801FBDBC() {
    // not written yet
}

void fn_801FBE14() {
    // not written yet
}

void fn_801FBE7C() {
    // not written yet
}

void fn_801FBECC() {
    // not written yet
}

void fn_801FBF28(int argument0) {
    fn_8020E984(argument0);
}

void fn_801FBF48() {
}

void fn_801FBF4C() {
    // not written yet
}

void fn_801FBFB0() {
}

int fn_801FBFB4(int argument0) {
    return argument0 + 320;
}

void fn_801FBFBC() {
    // not written yet
}

void fn_801FC040() {
    // not written yet
}

void Fatal__FPCce() {
    // not written yet
}

void fn_801FC1FC() {
    // not written yet
}

void fn_801FC4FC() {
    // not written yet
}

void fn_801FD0C8() {
    // not written yet
}
}
