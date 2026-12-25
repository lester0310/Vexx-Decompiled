extern "C" {
extern const float fPLAYER_MAX_STEP_HEIGHT;

void SetStepping__13CPlayerObjectFiff(void*, int, float, float);

void SkidToStopSetup__13CPlayerObjectFR6CActor(void* actor)
{
    *reinterpret_cast<int*>(static_cast<char*>(actor) + 0xA3C) = 0xE0;
    float value = fPLAYER_MAX_STEP_HEIGHT;
    SetStepping__13CPlayerObjectFiff(actor, 1, value, value);
}
}
