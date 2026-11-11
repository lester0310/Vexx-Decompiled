// Vexx (GJXP51) - Span Area 1: fn_80167504
// Address: 0x80167504 - 0x80167510 (size 0xC)
// Symbol: fn_80167504 (fn_80167504)



extern "C" {
void fn_80167504(void* object, unsigned int value) {
    char* bytes = (char*)object;
    *(volatile unsigned int*)(bytes + 0x5C) = value;
    *(volatile unsigned int*)(bytes + 0x3C) = value;
}
}
