// Vexx (GJXP51) - Span Area 1: fn_801a32e0
// Address: 0x801A32E0 - 0x801A32F8 (size 0x18)
// Symbol: SetInputButtonCanRespond__16CVexxTextMessageFi (SetInputButtonCanRespond__16CVexxTextMessageFi)



struct Foo {
    char pad[0x2F0];
    int arr[1];
};

extern "C" {
void SetInputButtonCanRespond__16CVexxTextMessageFi(Foo *object, int index) {
    index--;
    object->arr[index] = 1;
}
}
