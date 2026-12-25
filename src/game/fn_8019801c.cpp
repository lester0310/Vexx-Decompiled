// Vexx (GJXP51)
extern "C" {
int IsActive__68CJoystickHandler_13CPlayerObject_Q213CPlayerObject13ePlayerAction_i_CFQ213CPlayerObject13ePlayerAction(void*, int);

int ModeAfterSkidComplete__13CPlayerObjectFv(void* self) {
    if (IsActive__68CJoystickHandler_13CPlayerObject_Q213CPlayerObject13ePlayerAction_i_CFQ213CPlayerObject13ePlayerAction((char*)self + 0x530, 7) == 0) {
        return 1;
    }
    return 0x18;
}
}
