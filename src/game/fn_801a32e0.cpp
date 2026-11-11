// Vexx (GJXP51) - Span Area 1: fn_801a32e0
// Address: 0x801A32E0 - 0x801A32F8 (size 0x18)
// Symbol: fn_801A32E0 (fn_801A32E0)



struct Foo {
    char pad[0x2F0];
    int arr[1];
};

extern "C" {
void fn_801A32E0(Foo *object, int index) {
    index--;
    object->arr[index] = 1;
}
}
