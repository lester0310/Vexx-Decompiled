// Vexx (GJXP51)
extern "C" {
void* GetMiniGameAI__13CPlayerObjectCFv(void*);
void fn_801F0828(void*, void*);

void NotifyOfPlayerCollision__Q28MiniGame16CMiniGameRefereeFP13CPlayerObjectP6CActor(void* self, void* cam, void* actor) {
    int flag = 1;
    if (*(void**)((char*)cam + 0x288) == 0) flag = 0;
    if (flag) {
        fn_801F0828(GetMiniGameAI__13CPlayerObjectCFv(cam), actor);
    }
}
}
