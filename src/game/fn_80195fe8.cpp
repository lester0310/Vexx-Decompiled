extern "C" {
void GivePowerup__13CPlayerObjectFQ213CPlayerObject17PlayerPowerupType(void*, int);

void GetStonePowerupExit__13CPlayerObjectFR6CActor(void* self)
{
    *reinterpret_cast<int*>(static_cast<char*>(self) + 0x8AC) = 2;
    GivePowerup__13CPlayerObjectFQ213CPlayerObject17PlayerPowerupType(self, 2);
}
}
