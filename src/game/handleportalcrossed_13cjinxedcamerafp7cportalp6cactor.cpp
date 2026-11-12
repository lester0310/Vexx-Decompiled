// Vexx (GJXP51) - 0x801ABD64 - 0x801ABE70 (size 0x10C)
extern "C" {
extern const float lbl_80280F8C;

void safe_base_handle_portal(void* self, void* portal);
int safe_interlevel_portal(void* portal);
void safe_add_microphone(void* level, void* camera);
int safe_follow_behavior(void* behavior);
void* fn_801ACA04(void*);
void safe_remove_actor(void* level, void* actor);
void safe_add_actor(void* level, void* actor, void* parent);
void safe_zero_previous_movements(void* behavior);

void HandlePortalCrossed__13CJinxedCameraFP7CPortalP6CActor(void* self, void* portal)
{
    safe_base_handle_portal(self, portal);
    if (safe_interlevel_portal(portal)) {
    safe_add_microphone(*(void**)((char*)self + 0x58), self);
    if (!(safe_follow_behavior(*(void**)((char*)self + 0x58)) & 0x10)) {
    if (fn_801ACA04(self) != 0) {
    safe_remove_actor(*(void**)((char*)portal + 0x58), fn_801ACA04(self));
    safe_add_actor(*(void**)((char*)self + 0x58), fn_801ACA04(self), 0);

    {
        void* x = fn_801ACA04(self);
        char* vt = *(char**)((char*)x + 0x260);
        short off = *(short*)(vt + 0x10);
        ((void (*)(void*, float))(*(void**)(vt + 0x14)))((char*)x + off, lbl_80280F8C);
    }
    {
        void* x = fn_801ACA04(self);
        char* vt = *(char**)((char*)x + 0x260);
        short off = *(short*)(vt + 0x2E8);
        ((void (*)(void*, int, int))(*(void**)(vt + 0x2EC)))((char*)x + off, 0, 0);
    }
    }
    }
    }
    if (fn_801ACA04(self) != 0) {
        safe_zero_previous_movements(fn_801ACA04(self));
    }
}
}
