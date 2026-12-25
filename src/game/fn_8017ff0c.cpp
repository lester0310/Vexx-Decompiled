extern "C" {
bool AttemptToHandleJumpButtonPress__13CPlayerObjectFv(void*);
bool AttemptToHandleActionButtonPress__13CPlayerObjectFv(void*);
bool fn_80180020(void*);
bool fn_8018023C(void*);
bool AttemptToHandleCrouchButtonPress__13CPlayerObjectFv(void*);
bool fn_80197920(void*);
bool fn_80197980(void*);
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
            ret = fn_80180020(self);
            break;
        case 3:
            ret = fn_8018023C(self);
            break;
        case 7:
            ret = AttemptToHandleCrouchButtonPress__13CPlayerObjectFv(self);
            break;
        case 9:
            ret = fn_80197920(self);
            break;
        case 10:
            ret = fn_80197980(self);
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
