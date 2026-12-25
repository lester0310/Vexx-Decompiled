// Vexx (GJXP51) - Span Area 1: fn_80193c78
// Address: 0x80193C78 - 0x80193CC4 (size 0x4C)
// Symbol: FirstPersonWaterExit__13CPlayerObjectFR6CActor (FirstPersonWaterExit__13CPlayerObjectFR6CActor)

extern "C" {
extern const float lbl_8027CD00;
extern const float lbl_8027CD04;

void *GetJinxedCamera__13CPlayerObjectFv(void *self);
void fn_801AB574(void *camera);
float x_ModAngle2__Ff(float angle);

void FirstPersonWaterExit__13CPlayerObjectFR6CActor(void *self) {
    void *camera = GetJinxedCamera__13CPlayerObjectFv(self);

    fn_801AB574(camera);
    *(float *)((char *)self + 0x59C) = lbl_8027CD00;
    *(float *)((char *)self + 0xE30) = x_ModAngle2__Ff(lbl_8027CD04);
}
}
