// Vexx (GJXP51) - Span Area 1: fn_801a32f8
// Address: 0x801A32F8 - 0x801A330C (size 0x14)
// Symbol: InputButtonCanRespond__16CVexxTextMessageFi (InputButtonCanRespond__16CVexxTextMessageFi)



struct Foo {
    char pad[0x2F0];
    int arr[1];
};

extern "C" {
int InputButtonCanRespond__16CVexxTextMessageFi(Foo *object, int index) {
    index--;
    return object->arr[index];
}
}
