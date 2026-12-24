// Vexx (GJXP51): enemies_world_combat_tail
// Range: 0x801FEF00 - 0x80207978 (35448 bytes, 120 functions). An empty body is a stub: that function is not written yet.
#include "game/enemies_world_combat_decls.hpp"

extern "C" {
void fn_801FEF00(Enemy*, Local8_fn_80200B18*, int, int) {
    // not written yet
}

void fn_801FF44C(Enemy*, int, Local8_fn_80200B18*, int, int) {
    // not written yet
}

void fn_801FF7B8() {
    // not written yet
}

void fn_801FF9EC() {
    // not written yet
}

void fn_801FFBF0() {
    // not written yet
}

void fn_802003B0(Argument0_fn_802003B0* argument0, int argument1) {
    argument0->field40 = reinterpret_cast<int>(&lbl_802D20E0);
    fn_80071464(argument0, 0);
    if ((argument1 & 1) != 0) {
        sym_dl__19CGameClassAllocatorPv(argument0);
    }
}

void fn_80200400(Argument0_fn_80200400* argument0, int argument1) {
    argument0->field16 = reinterpret_cast<int>(&lbl_802D20A8);
    fn_80074838(argument0, 0);
    if ((argument1 & 1) != 0) {
        sym_dl__19CGameClassAllocatorPv(argument0);
    }
}

void fn_80200450() {
}

int fn_80200454() {
    Result__19CGameClassAllocatorUi* value14 = sym_nw__19CGameClassAllocatorUi(24);
    fn_80074804(value14);
    value14->field20 = 0;
    value14->field16 = reinterpret_cast<int>(&lbl_802D20A8);
    return reinterpret_cast<int>(value14);
}

void fn_802004A0() {
    // not written yet
}

void fn_802005BC(Argument0_fn_802005BC* argument0, int argument1) {
    argument0->field64 = reinterpret_cast<int>(&lbl_802D2068);
    fn_80074A20(argument0, 0);
    if ((argument1 & 1) != 0) {
        sym_dl__19CGameClassAllocatorPv(argument0);
    }
}

void fn_8020060C() {
    // not written yet
}

void fn_8020069C(Argument0_fn_8020069C* argument0, int argument1) {
    if (argument0->field18 == 1) {
        fn_8002EBC8(0);
        fn_8002E438(6, argument1, 0, 3, 255);
        fn_8000D32C(-2.5f);
    } else {
        fn_8002EBC8(1);
        fn_8002E438(6, 0, 0, 3, 255);
        fn_8000D32C(0.0f);
    }
}

int fn_8020072C(Result___nw__FUi*) {
    // not written yet
    return 0;
}

void fn_802007AC() {
    // not written yet
}

int fn_8020084C(int argument0, int argument1) {
    Result__19CGameClassAllocatorUi* value18 = sym_nw__19CGameClassAllocatorUi(48);
    fn_80074588(value18, argument1);
    value18->field44 = 0;
    value18->field40 = reinterpret_cast<int>(&lbl_802D20E0);
    return reinterpret_cast<int>(value18);
}

void fn_802008A0() {
    // not written yet
}

void fn_80200958() {
    // not written yet
}

int fn_80200A34(Enemy* self, int argument1, int argument2) {
    int value38r0 = 1;
    if (self->field4 != 0) {
        value38r0 = fn_80218690(self->field4) == 0;
    }
    if (value38r0 != 0) {
        fn_80200B18(self, argument1, argument2);
    }
    return 0;
}

void fn_80200A9C() {
    // not written yet
}

void fn_80200B18(Enemy* self, int argument1, int argument2) {
    Local8_fn_80200B18 local8;
    self->field12640 = 0;
    fn_801FEF00(self, &local8, argument1, argument2);
    fn_801FF44C(self, local8.field0, &local8, 0, argument2);
    self->field12640 = 0;
}

void fn_80200B78() {
    // not written yet
}

void fn_80200C74() {
    // not written yet
}

void fn_80200C80() {
    // not written yet
}

void fn_80200D58() {
    // not written yet
}

void fn_80201000() {
    // not written yet
}

void fn_802011EC() {
    // not written yet
}

void fn_802013F8() {
    // not written yet
}

void fn_80201714() {
    // not written yet
}

void fn_80201C18(Enemy* self, int argument1) {
    self->field1092 = reinterpret_cast<int>(&lbl_802D2108);
    fn_80201DDC(self);
    fn_802185A8(self, argument1);
}

void fn_80201C60() {
    // not written yet
}

void fn_80201D24() {
    // not written yet
}

void fn_80201DDC(Enemy* self) {
    if (self->field456 != 0) {
        fn_8000D198(self->field456);
        fn_801345E0(self->field456);
        if (self->field456 != 0) {
            fn_80134084(self->field456, 3);
        }
    }
}

void fn_80201E30() {
}

void fn_80201E34() {
    fn_80006174();
}

void fn_80201E54() {
    // not written yet
}

void sym_CSystem_Install() {
    // not written yet
}

void fn_80201F40() {
    if (_g_pFogManager != 0) {
        _g_pFogManager->Slot1(3);
    }
    _g_pFogManager = 0;
    fn_80203F48();
}

void fn_80201F9C() {
    GC_DRAW_Clear(lbl_8030AA38.field80);
    ENG_SetGlobalAlpha(lbl_8030AA38.field84);
}

int fn_80201FD8() {
    Result___nw__FUi* value10 = static_cast<Result___nw__FUi*>(operator new(12656));
    return fn_8020072C(value10);
}

int fn_80202000() {
    Result___nw__FUi* value18 = static_cast<Result___nw__FUi*>(operator new(49208));
    fn_800F3958(value18);
    value18->field49204 = reinterpret_cast<int>(&lbl_802D23C0);
    return reinterpret_cast<int>(value18);
}

int fn_8020204C() {
    Result___nw__FUi* value10 = static_cast<Result___nw__FUi*>(operator new(136));
    return fn_80204170(value10);
}

void fn_80202074() {
    // not written yet
}

void fn_802020CC(Argument0_fn_802020CC* argument0, int argument1) {
    argument0->field76 = reinterpret_cast<int>(&lbl_802D2300);
    if (argument0->field128 != 0) {
        operator delete[](reinterpret_cast<void*>(argument0->field128));
    }
    argument0->field128 = 0;
    if (argument0->field132 != 0) {
        operator delete[](reinterpret_cast<void*>(argument0->field132));
    }
    argument0->field132 = 0;
    if (argument0->field136 != 0) {
        operator delete[](reinterpret_cast<void*>(argument0->field136));
    }
    argument0->field136 = 0;
    if (argument0->field140 != 0) {
        operator delete[](reinterpret_cast<void*>(argument0->field140));
    }
    argument0->field140 = 0;
    if (argument0->field144 != 0) {
        operator delete[](reinterpret_cast<void*>(argument0->field144));
    }
    argument0->field144 = 0;
    if (argument0->field148 != 0) {
        operator delete[](reinterpret_cast<void*>(argument0->field148));
    }
    argument0->field148 = 0;
    if (argument0->field152 != 0) {
        operator delete[](reinterpret_cast<void*>(argument0->field152));
    }
    argument0->field152 = 0;
    if (argument0->field156 != 0) {
        operator delete[](reinterpret_cast<void*>(argument0->field156));
    }
    argument0->field156 = 0;
    if (argument0->field160 != 0) {
        operator delete[](reinterpret_cast<void*>(argument0->field160));
    }
    argument0->field160 = 0;
    fn_801277A4(argument0);
    argument0->field76 = reinterpret_cast<int>(&lbl_802D2320);
    if (argument0->field96 != 0) {
        argument0->field96->Slot1(3);
    }
    argument0->field96 = 0;
    fn_0x8022A05C(&argument0->field100, 2);
    fn_800F413C(&argument0->field80, 2);
    fn_800FBBE4(argument0, argument1);
}

void sym_CDynamicMeshResource_Load() {
    // not written yet
}

int fn_802028C4(void*, Argument0_fn_801F7B18*) {
    // not written yet
    return 0;
}

void fn_80202AD8() {
    // not written yet
}

void fn_80202C7C() {
    // not written yet
}

void fn_80203208() {
    // not written yet
}

void fn_80203244() {
    // not written yet
}

void fn_802034D8() {
    // not written yet
}

void fn_802038C4() {
    // not written yet
}

void fn_80203DF0() {
    // not written yet
}

void fn_80203EA0(Enemy* self, int argument1) {
    self->field88 = reinterpret_cast<int>(&lbl_802D2178);
    if (self->field984 != 0) {
        operator delete[](reinterpret_cast<void*>(self->field984));
    }
    self->field984 = 0;
    fn_802091D4(self, argument1);
}

void fn_80203EFC() {
    // not written yet
}

void fn_80203F48() {
    // not written yet
}

void fn_80203F88() {
    // not written yet
}

void fn_80204090() {
    // not written yet
}

int fn_8020411C(Argument0_fn_8020411C* argument0) {
    return argument0->field92->field126;
}

int fn_80204128(Argument0_fn_80204128* argument0, int argument1) {
    return *reinterpret_cast<int*>(reinterpret_cast<char*>(argument0->field92->field160) + argument1 * 12);
}

void fn_8020413C() {
    // not written yet
}

int fn_80204170(Result___nw__FUi*) {
    // not written yet
    return 0;
}

void fn_802042F8() {
    // not written yet
}

void fn_80204468(Argument0_fn_80204468* argument0, int argument1) {
    argument0->field68 = reinterpret_cast<int>(&lbl_802D2340);
    fn_80126558(argument0, argument1);
}

void fn_80204498(Argument0_fn_80204498* argument0) {
    int value28r9 = 1;
    if (argument0->field32 == 0) {
        value28r9 = 0;
    }
    if (value28r9 != 0) {
        fn_80014604(1);
        argument0->field44 = 1;
    } else {
        argument0->Slot3();
    }
}

void fn_80204508(Argument0_fn_80204508* argument0) {
    fn_80014604(0);
    argument0->field44 = 0;
}

void fn_80204540() {
    // not written yet
}

void fn_80204658() {
}

void fn_8020465C() {
    // not written yet
}

void fn_80204678() {
}

void fn_8020467C() {
    // not written yet
}

void fn_802046AC() {
    // not written yet
}

void fn_802048A8(Argument0_fn_802048A8* argument0, int argument1) {
    argument0->field16 = reinterpret_cast<int>(&lbl_802D23A0);
    if (argument0->field20 != 0) {
        operator delete[](reinterpret_cast<void*>(argument0->field20));
    }
    argument0->field20 = 0;
    if (argument0->field28 != 0) {
        operator delete[](reinterpret_cast<void*>(argument0->field28));
    }
    argument0->field28 = 0;
    if (argument0->field32 != 0) {
        operator delete[](reinterpret_cast<void*>(argument0->field32));
    }
    argument0->field32 = 0;
    fn_800FC824(argument0, argument1);
}

void fn_8020492C() {
    // not written yet
}

void sym_CPS2StreamingVideoManager_SetPresentMode() {
    // not written yet
}

void sym_CPS2StreamingVideoManager_PlatformPlay() {
    // not written yet
}

void fn_80205198() {
    // not written yet
}

void fn_802051E8(Enemy* self, int argument1) {
    self->field300 = reinterpret_cast<int>(&lbl_802D23E0);
    fn_80084310(self, argument1);
}

void fn_80205218(Argument0_fn_80205218* argument0) {
    if (argument0->field0 != 1) {
        fn_80084590();
    }
}

void fn_80205244(Argument0_fn_80205244* argument0) {
    if (argument0->field0 != 1) {
        fn_80084594();
    }
}

void sym_CPS2StreamingVideoManager_PlatformStop() {
    // not written yet
}

void fn_802052C4() {
    // not written yet
}

int fn_8020537C(Enemy* self) {
    self->field308 = 1;
    return self->field304;
}

int fn_8020538C(Enemy* self) {
    self->field308 = 0;
    return self->field304;
}

void fn_8020539C() {
    // not written yet
}

void fn_8020542C() {
    // not written yet
}

void fn_802054EC() {
    // not written yet
}

void fn_802056B8() {
    // not written yet
}

void fn_80205804() {
    // not written yet
}

void fn_80205870() {
    // not written yet
}

float fn_80205900(int argument0, float number1) {
    lbl_802A7FC4 = argument0;
    return number1;
}

void fn_8020590C(Argument0_fn_8020590C* argument0, Argument1_fn_8020590C* argument1) {
    if (lbl_802A7FA0 == 1) {
        argument0->field0 = lbl_8031FE0C.field0;
        argument1->field0 = lbl_8031FE0C.field4;
        return;
    }
    argument0->field0 = 0;
    argument1->field0 = 0;
}

void fn_80205948(int argument0, int argument1) {
    if (lbl_802A7FA0 != 1) {
        return;
    }
    lbl_802A7FA8 = argument0;
    lbl_802A7FAC = argument1;
}

void fn_8020596C() {
    // not written yet
}

void sym_PS2_MPEG_SetOrigin(int argument0, int argument1) {
    lbl_802A7FD0 = argument0;
    lbl_802A7FD4 = argument1;
}

void fn_802059C8() {
    // not written yet
}

void fn_80205AFC() {
    // not written yet
}

void fn_80205F44() {
    // not written yet
}

void fn_80205FF0() {
    // not written yet
}

void fn_80206078() {
    // not written yet
}

void fn_802061C8() {
    // not written yet
}

void fn_80206280() {
    // not written yet
}

void fn_80206354() {
    // not written yet
}

void fn_80206508() {
    // not written yet
}

void fn_80206600() {
    // not written yet
}

void fn_80206868() {
    // not written yet
}

void fn_80206BEC() {
    // not written yet
}

void fn_80206D98() {
    // not written yet
}

float fn_80206EB4() {
    fn_80031A3C();
    int value14 = fn_80032A14();
    if (lbl_802A80DC != 0) {
        fn_8014E46C(lbl_802A80DC);
    }
    float value34 = fn_80032A3C(value14);
    lbl_802A80D8 = 0;
    return value34;
}

void fn_80206F0C() {
    lbl_8031EE25 = 1;
}

void fn_80206F1C() {
    lbl_8031EE25 = 0;
}

int fn_80206F2C(int argument0) {
    int value18 = lbl_8031ED80.field332;
    int value1c = lbl_8031ED80.field336;
    int value20 = lbl_8031ED80.field340;
    int value24 = lbl_8031ED80.field156;
    int value54r3;
    if (fn_802193F0(argument0, value18, value1c, value20, value24) != 0) {
        value54r3 = 0;
    } else {
        lbl_8031ED80.field344 = *reinterpret_cast<int*>(reinterpret_cast<char*>(&lbl_8031ED80.field216) + lbl_8031ED80.field180 * 12);
        value54r3 = 1;
    }
    return value54r3;
}

void fn_80206F94() {
    // not written yet
}

void fn_80207028() {
    // not written yet
}

void fn_8020706C() {
    // not written yet
}

float fn_802070B8() {
    if (lbl_8031ED80.field160 != 0) {
        return lbl_8031ED80.field76;
    }
    return 0.0f;
}

int fn_802070E0() {
    if (lbl_8031ED80.field160 == 0) {
        return 0;
    }
    return lbl_8031ED80.field80;
}

void fn_80207100() {
    // not written yet
}

void fn_802072B0() {
    // not written yet
}

void fn_8020779C() {
    // not written yet
}
}
