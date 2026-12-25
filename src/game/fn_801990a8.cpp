extern "C" {
extern const float lbl_802A7AB0;

int CheckHandsAreNotTooFarApartReleaseIfTheyAre__12CPlayerClimbFv(void*);
int CheckForDropFromWall__13CPlayerObjectFv(void*);
void MonkeyBarForwardAdvance__12CPlayerClimbFv(void*);
void CalculateDesiredChangeInYawScreenRelative__13CPlayerObjectFv(void*);
void TurnPlayerWhileMonkeybarClimbing__13CPlayerObjectFf(void*, float);

void MonkeyBarForwardAdvance__13CPlayerObjectFR6CActorf(char* self, float arg) {
    char stack_pad[6];
    (void)stack_pad;
    char* sub = self + 0xf68;
    if (CheckHandsAreNotTooFarApartReleaseIfTheyAre__12CPlayerClimbFv(sub) == 0 && CheckForDropFromWall__13CPlayerObjectFv(self) == 0) {
        float val = lbl_802A7AB0;
        *(float*)(self + 0x35b4) = val;
        *(float*)(self + 0x36c0) = val;
        MonkeyBarForwardAdvance__12CPlayerClimbFv(sub);
        CalculateDesiredChangeInYawScreenRelative__13CPlayerObjectFv(self);
        TurnPlayerWhileMonkeybarClimbing__13CPlayerObjectFf(self, arg);
    }
}
}
