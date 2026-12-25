// Vexx (GJXP51)
extern "C" {
void* GetJinxedCamera__13CPlayerObjectFv(void*);
void HaltYTravel__13CJinxedCameraFv(void*);

void DeathSetup__13CPlayerObjectFR6CActor(char* self) {
    *(int*)(self + 0x840) = 1;
    int* ptr = *(int**)(self + 0x144);
    int type = ptr ? *ptr : 0;
    if (type == 0x7c) {
        HaltYTravel__13CJinxedCameraFv(GetJinxedCamera__13CPlayerObjectFv(self));
    }
}
}
