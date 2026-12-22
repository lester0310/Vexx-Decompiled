// Vexx (GJXP51) - x_init
// Address: 0x801347B0 - 0x80134800, 2 functions.

extern "C" {
extern void x_InitSTDIO();
extern void x_InitTime();
// 0x801347B0 (40 bytes): x_Init — x_MemoryInit, x_InitSTDIO, x_InitTime.
extern void x_MemoryInit();

void x_Init() {
    x_MemoryInit();
    x_InitSTDIO();
    x_InitTime();
}
extern void x_KillSTDIO();
extern void fn_8013ACB4();
extern void x_MemoryKill__Fv();

// 0x801347D8 (40 bytes): x_Kill — x_KillSTDIO, x_MemoryKill, fn_8013ACB4.
void x_Kill() {
    x_KillSTDIO();
    x_MemoryKill__Fv();
    fn_8013ACB4();
}
}
