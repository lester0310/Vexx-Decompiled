// Vexx (GJXP51)
extern "C" {
void ClearInputButtonCanRespond__16CVexxTextMessageFi(void*, int);

void ClearAllInputButtonsCanRespond__16CVexxTextMessageFv(void* self) {
    for (int i = 1; i <= 4; ++i) {
        ClearInputButtonCanRespond__16CVexxTextMessageFi(self, i);
    }
}
}
