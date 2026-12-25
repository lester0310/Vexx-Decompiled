// Vexx (GJXP51)
extern "C" {
void fn_801A32C8(void*, int);

void ClearAllInputButtonsCanRespond__16CVexxTextMessageFv(void* self) {
    for (int i = 1; i <= 4; ++i) {
        fn_801A32C8(self, i);
    }
}
}
