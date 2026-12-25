// Vexx (GJXP51)
extern "C" {
int FollowBehavior__13CJinxedCameraCFv(void*);

void* GetMiniGameAI__13CPlayerObjectCFv(char* self) {
    if (FollowBehavior__13CJinxedCameraCFv(*(void**)(self + 0x58)) & 0x10) {
        return *(void**)(self + 0x288);
    }
    return 0;
}
}
