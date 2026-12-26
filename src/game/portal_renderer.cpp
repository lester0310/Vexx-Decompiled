// Vexx (GJXP51) - Portal renderer
// Range: 0x801F6E0C - 0x801F787C (2672 bytes, 14 functions). Owns .rodata 0x80288584-0x80288670.
#include "game/world_effects_front.hpp"
#include "game/platform_game_varargs.hpp"

// Strings of the inline functions in x_debug.hpp, not used in this build
extern "C" {
extern const char lbl_80288514[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_80288540[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_8028855C[] = "Filename not saved in release builds.";
}

extern "C" {
void fn_801F6E0C(void* actor) {
    if (FOG) FOG->Slot3();
    fn_800137F8(0, 1, 0, 1.0f, 1.0f, 0, 0, 0, 0, 0, 1);
    GXSetColorUpdate(0);
    if (MATERIALS) MATERIALS->DeferredRender(1, 1);
    if (MATERIALS) sym_CMaterialManager_DeferredPreRender(MATERIALS);
    SetRendered__6CActorFi(actor, 1);
    Render__6CActorFv(actor);
    if (MATERIALS) MATERIALS->DeferredRender(1, 1);
    SetRendered__6CActorFi(actor, 0);
    MATERIALS->ActivateMaterial(MATERIALS->defaultMaterial, 0, 0, 0.0f);
    GXSetColorUpdate(1);
}

int fn_801F6F68(PortalRenderer* self, SceneActor* camera) {
    self->active = 0;
    if (GetFrameStore()->isColorValid == 1) return 1;
    if (GetWorldDepth__14CPortalManagerFv(self->manager) || self->portals->size() == 0) return 1;
    SortObjects objects = EmptyAllocator();
    fn_80243FC8(&objects, self->portals->last - self->portals->first);
    int i;
    for (i = 0; i < self->portals->size(); i++) {
        WorldMatrix matrix;
        Vector3 position;
        matrix = MulAffine(camera->Inverse(), (*self->portals)[i]->Inverse());
        position = matrix.Transform(*reinterpret_cast<Vector3*>((*self->portals)[i]->position));
        SortObject object;
        object.portal = i;
        object.key = static_cast<int>(position.z * 10000.0f + 10000000.0f);
        fn_80244464(&objects, object);
    }
    fn_800E6FFC(self, objects);
    int numOpen = 0;
    IncrementWorldDepth__14CPortalManagerFv(self->manager);
    for (i = objects.size(); i != 0; i--) {
        SceneActor* portal = (*self->portals)[objects[i - 1].portal];
        if (fn_800E75C4(portal)) {
            if (numOpen > 0) {
                x_printf__FPCce("**************************\n");
                x_printf__FPCce("*** WARNING *** PORTAL ***\n");
                x_printf__FPCce("**************************\n");
                x_printf__FPCce("More than one portal WillRender(). Only one may be active at a time on this platform.\n");
                x_printf__FPCce("Active portals are:\n");
                for (int j = objects.size(); j > 0; j--) {
                    SceneActor* other = (*self->portals)[objects[j - 1].portal];
                    if (fn_800E75C4(other)) x_printf__FPCce(" '%s'\n", other->name);
                }
                x_printf__FPCce("**************************\n");
            }
            if (!fn_800E7664(portal)) numOpen++;
            if (fn_800E3998(portal, camera) == 1) {
                if (!fn_800E7664(portal)) {
                    fn_800E3468(portal, camera, GetWorldDepth__14CPortalManagerFv(self->manager));
                    fn_800E35E8(portal, camera, GetWorldDepth__14CPortalManagerFv(self->manager));
                }
                portal->RenderPass(camera, GetWorldDepth__14CPortalManagerFv(self->manager));
                if (!fn_800E7664(portal)) {
                    portal->Slot105();
                    RenderCrossPortalActors__14CPortalManagerFv(self->manager);
                    portal->Slot106();
                    fn_800E7464(portal, camera, GetWorldDepth__14CPortalManagerFv(self->manager));
                    self->active = portal;
                }
            }
        }
    }
    DecrementWorldDepth__14CPortalManagerFv(self->manager);
    fn_80244404(&objects);
    return 0;
}

void __dt__10CPS2PortalFv(Enemy* self, int argument1) {
    self->field608 = reinterpret_cast<int>(&__vt__10CPS2Portal);
    __dt__7CPortalFv(self, argument1);
}

// INFERRED: a debug string of a shared header. The code that used it is gone, but retail keeps one copy for each source file.
extern const char lbl_80288644[] = "Blocking on an async load for CRC=%x.\n";

void fn_801F75D4() {
    if (_g_pFogManager) FOG->Slot3();
    fn_800137F8(1, 1, 0, 1.0f, 1.0f, 0, 1, 0, 0, 0, 1);
}

void fn_801F7650() {
}

void RigForCrossPortalActors__10CPS2PortalFv() {
}

void fn_801F7658() {
}

void fn_801F765C() {
}

int __ct__23CPS2PortalManagerHelperFP14CPortalManagerP6CLevel(Argument0_fn_801F7660* argument0, int argument1, int argument2) {
    __ct__20CPortalManagerHelperFP14CPortalManagerP6CLevel(argument0, argument1, argument2);
    argument0->field56 = 0;
    argument0->field96 = 0;
    argument0->field136 = 0;
    argument0->field16 = reinterpret_cast<int>(&__vt__23CPS2PortalManagerHelper);
    return reinterpret_cast<int>(argument0);
}

void __dt__23CPS2PortalManagerHelperFv(Argument0_fn_801F76AC* argument0, int argument1) {
    argument0->field16 = reinterpret_cast<int>(&__vt__23CPS2PortalManagerHelper);
    __dt__20CPortalManagerHelperFv(argument0, 0);
    if ((argument1 & 1) != 0) {
        sym_dl__19CGameClassAllocatorPv(argument0);
    }
}

int fn_801F76FC(Argument0_fn_801F76FC* argument0, int argument1) {
    int value18 = argument0->field12;
    if (GetWorldDepth__14CPortalManagerFv(value18) == 0) {
        int value28 = argument0->field140;
        if (value28 != 0) {
            int value34 = argument0->field12;
            fn_800E73B8(value28, argument1, GetWorldDepth__14CPortalManagerFv(value34));
        }
    }
    return 0;
}

int fn_801F7760() {
    return 0;
}

int fn_801F7768(Argument0_fn_801F7768* argument0, int argument1) {
    int value18 = argument0->field12;
    if (GetWorldDepth__14CPortalManagerFv(value18) == 0) {
        Argument0_fn_801F7768_140* value28 = argument0->field140;
        if (value28 != 0) {
            int value34 = argument0->field12;
            fn_800E7514(value28, argument1, GetWorldDepth__14CPortalManagerFv(value34));
            argument0->field140->Slot105();
            RenderCrossPortalActors__14CPortalManagerFv(argument0->field12);
            argument0->field140->Slot106();
        }
    }
    return 0;
}

int CreatePortalActor__20CPortalManagerHelperFPCcPCcPCc(Argument0_fn_801F780C* argument0, int argument1, int argument2, int argument3) {
    Result___nw__FUi* value24 = static_cast<Result___nw__FUi*>(operator new(904));
    __ct__7CPortalFPCcPCcPCcP14CPortalManager(value24, argument1, argument2, argument3, argument0->field12);
    value24->field888 = 0;
    value24->field608 = reinterpret_cast<int>(&__vt__10CPS2Portal);
    value24->field896 = reinterpret_cast<int>(argument0);
    return reinterpret_cast<int>(value24);
}
}
