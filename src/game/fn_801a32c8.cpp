// Vexx (GJXP51) - Span Area 1: fn_801a32c8
// Address: 0x801A32C8 - 0x801A32E0 (size 0x18)
// Symbol: fn_801A32C8 (fn_801A32C8)



struct Foo {
    char pad[0x2F0];
    int arr[1];
};

extern "C" {
void fn_801A32C8(Foo *object, int index) {
    index--;
    object->arr[index] = 0;
}
}
