extern "C" {
extern const float lbl_802A7A3C;

void SetStepping__13CPlayerObjectFiff(void*, int, float, float);

void FlinchExit__13CPlayerObjectFR6CActor(void* self)
{
    float value = lbl_802A7A3C;
    SetStepping__13CPlayerObjectFiff(self, 0, value, value);
}
}
