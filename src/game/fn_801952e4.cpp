extern "C" {
extern const float fPLAYER_MAX_STEP_HEIGHT;

void SetStepping__13CPlayerObjectFiff(void*, int, float, float);

void FlinchExit__13CPlayerObjectFR6CActor(void* self)
{
    float value = fPLAYER_MAX_STEP_HEIGHT;
    SetStepping__13CPlayerObjectFiff(self, 0, value, value);
}
}
