// Vexx (GJXP51) - Span Area 1: fn_80195cac
// Address: 0x80195CAC - 0x80195D10 (size 0x64)
// Symbol: InhibitorShakeAdvance__13CPlayerObjectFR6CActorf

extern "C" {
int safe_list_empty(const void* list);

void InhibitorShakeAdvance__13CPlayerObjectFR6CActorf(char* self)
{
    float f13 = *(float*)(self + 0xAE0);
    float f0 = *(float*)(self + 0x520);
    if (f13 < f0 || safe_list_empty(self + 0xAC4) == 1)
    {
        typedef void (*Func)(char*, int);
        char* vtbl = *(char**)(self + 0x260);
        short off = *(short*)(vtbl + 0x260);
        Func fn = *(Func*)(vtbl + 0x264);
        fn(self + off, 1);
    }
}
}
