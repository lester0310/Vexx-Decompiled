// Vexx (GJXP51) - Span Area 1: fn_80198170
// Address: 0x80198170 - 0x80198198 (size 0x28)
// Symbol: fn_80198170 (fn_80198170)



extern "C" {
void SetTwitchAnimTimer__13CPlayerObjectFv(void *self);

void fn_80198170(void *self) {
    *(unsigned int *)((char *)self + 0x26C) = 1;
    SetTwitchAnimTimer__13CPlayerObjectFv(self);
}
}
