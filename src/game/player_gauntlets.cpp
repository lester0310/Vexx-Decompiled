// 0x80180578: AttemptToHandleMightyGauntlets__13CPlayerObjectFv
extern "C" int AttemptToHandleMightyGauntlets__13CPlayerObjectFv(void* player)
{
    char* p = static_cast<char*>(player);
    int gauntletState = *reinterpret_cast<int*>(p + 0x8D8);
    if (gauntletState != 0)
    {
        *reinterpret_cast<int*>(p + 0x8DC) = 1;
        return 1;
    }
    return 0;
}
