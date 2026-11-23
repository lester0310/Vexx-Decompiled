// Vexx (GJXP51) - Span Area 1: fn_801991e4
// Address: 0x801991E4 - 0x80199248 (size 0x64)
// Symbol: fn_801991E4

extern "C" {
int fn_8018F064(void* self);
void fn_8018988C(void* self, float f);
void fn_801EF6DC(void* sub);

void fn_801991E4(char* self, float f)
{
    short pad; (void)&pad;
    if (fn_8018F064(self) == 0)
    {
        if (*(int*)(self + 0xBDC) != 0)
        {
            fn_8018988C(self, f);
        }
        else
        {
            fn_801EF6DC(self + 0xF68);
        }
    }
}
}
