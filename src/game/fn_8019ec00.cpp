// Vexx (GJXP51)
extern "C" {
void* GetMiniGameAI__13CPlayerObjectCFv(void*);
void fn_801F07E0(void*, void*);

void NotifyOfAttackToOtherPlayer__Q28MiniGame16CMiniGameRefereeFP13CPlayerObjectfiP13CPlayerObject(void* dummy, void* cam, void* dummy2, void* actor) {
    int flag = 1;
    if (*(void**)((char*)cam + 0x288) == 0) flag = 0;
    if (flag) {
        fn_801F07E0(GetMiniGameAI__13CPlayerObjectCFv(cam), actor);
    }
}
}
