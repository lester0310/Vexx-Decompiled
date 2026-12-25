// Vexx (GJXP51)
extern "C" {
void AddFloatingPhysics__6CActor(void*);

void WaterBurstLeapExit__13CPlayerObjectFR6CActor(char* self) {
    if (*(void**)(self + 0x118) == 0) {
        AddFloatingPhysics__6CActor(self);
    }
    *(float*)(*(char**)(self + 0x118) + 4) = *(float*)(self + 0x8c0);
}
}
