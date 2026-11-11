// Vexx (GJXP51) - Span Area 1: fn_801a32f8
// Address: 0x801A32F8 - 0x801A330C (size 0x14)
// Symbol: fn_801A32F8 (fn_801A32F8)



struct Foo {
    char pad[0x2F0];
    int arr[1];
};

extern "C" {
int fn_801A32F8(Foo *object, int index) {
    index--;
    return object->arr[index];
}
}
