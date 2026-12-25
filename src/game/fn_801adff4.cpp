// Vexx (GJXP51)
extern "C" {
void TurnOn__15CCameraBehaviorFv(void* self);

void TurnOn__23CMiniGameCameraBehaviorFv(char* self) {
    TurnOn__15CCameraBehaviorFv(self);
    *(int*)(self + 0x2F4) = 0;
}
}
