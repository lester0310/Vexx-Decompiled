// x_files: the timer (0x8013AC50-0x8013AD14).

// The start of memory, which the boot program fills.
struct BootInfo {
    char field0[248];
    unsigned int busClock;
};

extern "C" {
// Timer ticks per second, and the inverse. The first value is a default that x_InitTime replaces.
long long g_sTimerTicksPerSecond = 0;
double g_sOneOverTimerTicksPerSecond = 1.0;

void x_InitTime() {
    // The timer runs at a quarter of the bus clock.
    g_sTimerTicksPerSecond = reinterpret_cast<BootInfo*>(0x80000000)->busClock / 4;
    g_sOneOverTimerTicksPerSecond = 1.0 / g_sTimerTicksPerSecond;
}

void x_KillTime__Fv() {}
}

extern "C" long long OSGetTime();

extern "C" long long x_GetTimerTicks__Fv() {
    return OSGetTime() & 0x00000FFFFFFFFFFFLL;
}

double x_GetTime() {
    return (OSGetTime() & 0x00000FFFFFFFFFFFLL) * g_sOneOverTimerTicksPerSecond;
}
