// Vexx (GJXP51) - Span Area 1: fn_801a32c8
// Address: 0x801A32C8 - 0x801A32E0 (size 0x18)
// Symbol: ClearInputButtonCanRespond__16CVexxTextMessageFi (ClearInputButtonCanRespond__16CVexxTextMessageFi)



struct Foo {
    char pad[0x2F0];
    int arr[1];
};

extern "C" {
void ClearInputButtonCanRespond__16CVexxTextMessageFi(Foo *object, int index) {
    index--;
    object->arr[index] = 0;
}
}
