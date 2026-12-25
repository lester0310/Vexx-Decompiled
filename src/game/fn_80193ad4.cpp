// Vexx (GJXP51) - Span Area 1: fn_80193ad4
// Address: 0x80193AD4 - 0x80193B74 (size 0xA0)
// Symbol: CrouchedIdleAdvance__13CPlayerObjectFR6CActorf (CrouchedIdleAdvance__13CPlayerObjectFR6CActorf)



extern "C" {
int IsActive__68CJoystickHandler_13CPlayerObject_Q213CPlayerObject13ePlayerAction_i_CFQ213CPlayerObject13ePlayerAction(void *subobject, int mode);
int CanStandFromCrouch__13CPlayerObjectFv(void *self);
void Fall__13CPlayerObjectFi(void *self, int enabled);
void ReduceVelocity__13CPlayerObjectFf(void *self, float elapsed);

void CrouchedIdleAdvance__13CPlayerObjectFR6CActorf(void *self, float elapsed) {
    if (IsActive__68CJoystickHandler_13CPlayerObject_Q213CPlayerObject13ePlayerAction_i_CFQ213CPlayerObject13ePlayerAction((char *)self + 0x530, 7) == 0 &&
        CanStandFromCrouch__13CPlayerObjectFv(self) != 0) {
        void *callback = *(void **)((char *)self + 0x260);
        short thisOffset = *(short *)((char *)callback + 0x260);
        ((void (*)(void *, int))(*(void **)((char *)callback + 0x264)))
            ((char *)self + thisOffset, 1);
        return;
    }

    if (*(unsigned int *)((char *)self + 0x84C) == 0)
        Fall__13CPlayerObjectFi(self, 1);
    else
        ReduceVelocity__13CPlayerObjectFf(self, elapsed);
}
}
