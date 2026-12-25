extern "C" {
extern const float lbl_802A7A3C;

void SetStepping__13CPlayerObjectFiff(void*, int, float, float);

void SkidToStopSetup__13CPlayerObjectFR6CActor(void* actor)
{
    *reinterpret_cast<int*>(static_cast<char*>(actor) + 0xA3C) = 0xE0;
    float value = lbl_802A7A3C;
    SetStepping__13CPlayerObjectFiff(actor, 1, value, value);
}
}
