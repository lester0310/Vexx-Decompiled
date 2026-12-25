// Vexx (GJXP51) - Span Area 1: fn_801991e4
// Address: 0x801991E4 - 0x80199248 (size 0x64)
// Symbol: MonkeyBarIdleAdvance__13CPlayerObjectFR6CActorf

extern "C" {
int CheckForDropFromWall__13CPlayerObjectFv(void* self);
void fn_8018988C(void* self, float f);
void MonkeyBarIdleAdvance__12CPlayerClimbFv(void* sub);

void MonkeyBarIdleAdvance__13CPlayerObjectFR6CActorf(char* self, float f)
{
    short pad; (void)&pad;
    if (CheckForDropFromWall__13CPlayerObjectFv(self) == 0)
    {
        if (*(int*)(self + 0xBDC) != 0)
        {
            fn_8018988C(self, f);
        }
        else
        {
            MonkeyBarIdleAdvance__12CPlayerClimbFv(self + 0xF68);
        }
    }
}
}
