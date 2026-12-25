extern "C" {
bool AttemptToHandleJumpButtonPress__13CPlayerObjectFv(void*);
bool AttemptToHandleActionButtonPress__13CPlayerObjectFv(void*);
bool AttemptToHandleUppercut__13CPlayerObjectFv(void*);
bool AttemptToHandlePulseJump__13CPlayerObjectFv(void*);
bool AttemptToHandleCrouchButtonPress__13CPlayerObjectFv(void*);
bool AttemptToHandleFlareKick__13CPlayerObjectFv(void*);
bool AttemptToHandleSwanDive__13CPlayerObjectFv(void*);
void fn_80180E90(void*);
}

extern "C" {
bool AttemptToHandleMightyGauntlets__13CPlayerObject(void* self);
bool AttemptToHandleButtonPress__13CPlayerObjectFi(void* self, int action) {
    bool ret = false;
    bool enabled = (*(unsigned int*)((char*)self + 0xA5C) & (1 << action)) != 0;
    if (enabled) {
        switch (action) {
        case 0:
            ret = AttemptToHandleJumpButtonPress__13CPlayerObjectFv(self);
            break;
        case 1:
            ret = AttemptToHandleActionButtonPress__13CPlayerObjectFv(self);
            break;
        case 2:
            ret = AttemptToHandleUppercut__13CPlayerObjectFv(self);
            break;
        case 3:
            ret = AttemptToHandlePulseJump__13CPlayerObjectFv(self);
            break;
        case 7:
            ret = AttemptToHandleCrouchButtonPress__13CPlayerObjectFv(self);
            break;
        case 9:
            ret = AttemptToHandleFlareKick__13CPlayerObjectFv(self);
            break;
        case 10:
            ret = AttemptToHandleSwanDive__13CPlayerObjectFv(self);
            break;
        case 13:
            ret = AttemptToHandleMightyGauntlets__13CPlayerObject(self);
            break;
        case 11:
            fn_80180E90(self);
            ret = true;
            break;
        }
    }
    return ret;
}
}
