// Vexx (GJXP51): scene_level_management_suite
// Range: 0x80046F80 - 0x80050620 (38560 bytes, 66 functions). Functions marked "not written yet" are empty stubs.
#include "game/scene_level_management_decls.hpp"

extern "C" {
void fn_80046F80() {
    // not written yet
}

void fn_80047188(Enemy*) {
    // not written yet
}

void sym_CLevel_GetPreCacheFileName() {
    // not written yet
}

void LoadPreCacheFiles__6CLevelFv() {
    // not written yet
}

void Load__6CLevelFPCc() {
    // not written yet
}

void fn_80047F90() {
    // not written yet
}

void LoadVisibilityInfo__6CLevelFPCc() {
    // not written yet
}

void AddActorInstancesFromFile__6CLevelFR15CTextFileParserPC6CActor() {
    // not written yet
}

void AddActorInstances__6CLevelFPCcPC6CActor() {
    // not written yet
}

void fn_8004878C() {
    // not written yet
}

void fn_800488C0(Enemy* self) {
    fn_8007A0B4(self->field404, self->field96);
    Apply__4CFogCFv(&self->field100);
    fn_80048A94(self);
    int value44r0 = 1;
    if (self->field260 == 0) {
        value44r0 = 0;
    }
    if (value44r0 != 0) {
        self->field260->Slot2(self);
    }
    fn_8004F94C(self, 0);
    fn_8004F490(self);
    if ((FollowBehavior__13CJinxedCameraCFv(self) & 2) != 0) {
        if (Camera__6CLevelCFi(self, 0) == 0) {
            sym_CLevel_AddCamera(self, fn_8004FB04(self));
        }
        if (MicrophoneCount__6CLevelCFv(self) == 0) {
            AddMenuMicrophone__6CLevelFv(self);
        }
    }
    if ((FollowBehavior__13CJinxedCameraCFv(self) & 1) != 0) {
        fn_80042FBC(_g_Game, self->field44);
    }
}

void fn_800489C0() {
    // not written yet
}

void fn_80048A94(Enemy*) {
    // not written yet
}

void fn_80048D54() {
    // not written yet
}

void ParseNextActor__6CLevelFR15CTextFileParserPCcPC6CActor() {
    // not written yet
}

void AddActor__6CLevelFP6CActorP6CActor(Enemy*, Argument1_SpawnActor__6CLevelFP6CActorP6CActor*, int, int, int, int, int, int, float, float, float, float, float, float, float, float) {
    // not written yet
}

void AddChildren__6CLevelFP6CActor() {
    // not written yet
}

void RemoveActor__6CLevelFP6CActor(Enemy*, Argument1_RemoveChildren__6CLevelFP6CActor_132*) {
    // not written yet
}

void CreateActor__6CLevelCFPCcPCc() {
    // not written yet
}

void fn_8004A2E8() {
    // not written yet
}

void fn_8004A414() {
    // not written yet
}

void fn_8004A5D4() {
    // not written yet
}

void fn_8004A6F0() {
    // not written yet
}

void fn_8004A870() {
    // not written yet
}

void fn_8004A99C() {
    // not written yet
}

void fn_8004AAF8() {
    // not written yet
}

void fn_8004AC54() {
    // not written yet
}

void fn_8004AEA4() {
    // not written yet
}

void fn_8004B290() {
    // not written yet
}

void sym_CLevel_Render() {
    // not written yet
}

void fn_8004B7E8() {
    // not written yet
}

void fn_8004B92C() {
    // not written yet
}

void fn_8004BD08() {
    // not written yet
}

void fn_8004BE60() {
    // not written yet
}

void fn_8004BF88() {
    // not written yet
}

void fn_8004C264() {
    // not written yet
}

void sym_CLevel_RenderAlphaTriangles() {
    // not written yet
}

void sym_CLevel_RenderOverlays() {
    // not written yet
}

void fn_8004C7D0() {
    // not written yet
}

void FindClosestSolidCollision__6CLevelCFR10CCollisionRC6CActorRC7vector3() {
    // not written yet
}

void fn_8004CE00() {
    // not written yet
}

void fn_8004D238() {
    // not written yet
}

int fn_8004D850(Enemy*, void*, int, int, int) {
    // not written yet
    return 0;
}

void fn_8004DA90() {
    // not written yet
}

void fn_8004DC2C() {
    // not written yet
}

void HandleMoveCollision__6CLevelFR6CActorR6CActorR10CCollisionR18CCollisionResponse() {
    // not written yet
}

void FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f() {
    // not written yet
}

void fn_8004E8CC() {
    // not written yet
}

void fn_8004EAD8() {
    // not written yet
}

void fn_8004EDAC() {
    // not written yet
}

void fn_8004F024() {
    // not written yet
}

void fn_8004F234(int, int, float, float, float, float) {
    // not written yet
}

void fn_8004F3FC() {
    // not written yet
}

void fn_8004F490(Enemy*) {
    // not written yet
}

void fn_8004F5E0() {
    // not written yet
}

void fn_8004F6CC() {
    // not written yet
}

void fn_8004F94C(Enemy*, int) {
    // not written yet
}

void fn_8004FA04(Enemy* self) {
    EnemyIn828_4* value18 = self->field828.DoEnemyIn8280();
    int value74r29;
    int value90r9;
    if (static_cast<unsigned int>(self->field828.DoEnemyIn8281()) > reinterpret_cast<int>(value18)) {
        EnemyIn828_4_0* value30 = value18->field0;
        value74r29 = 0;
        if ((value18->field20 != 0) && (value18->field12 == 0)) {
            value74r29 = 1;
        } else {
            if (value30->field12 == 0) {
                value30->Slot5();
            }
        }
        value90r9 = (value74r29 != 0) || (value30->field12 != 0);
        if (value90r9 != 0) {
            EnemyIn828_4* value9c = self->field828.DoEnemyIn8280();
            if (value9c->field16 != 0) {
                if (value9c->field0 != 0) {
                    value9c->field0->Slot1(3);
                }
                value9c->field0 = 0;
            }
            fn_8022609C(&self->field828, self->field828.DoEnemyIn8280());
        }
    }
}

int fn_8004FB04(Enemy*) {
    // not written yet
    return 0;
}

void AddMenuMicrophone__6CLevelFv(Enemy*) {
    // not written yet
}

void fn_8004FE84() {
    // not written yet
}

void fn_800501B4() {
    // not written yet
}

void fn_80050268() {
    // not written yet
}

void fn_80050388() {
    // not written yet
}

void fn_80050484() {
    // not written yet
}

void fn_80050530() {
    // not written yet
}
}
