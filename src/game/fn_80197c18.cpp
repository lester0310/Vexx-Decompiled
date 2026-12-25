extern "C" {
void* __opP6CActor__Ct8safe_ptr1Z6CActor(const void* safePtr);

void* CheckForSpecialCarrier__13CPlayerObjectCFv(char* self) {
    char* sub = *(char**)(self + 0x144);
    int mode = 0;
    if (sub != 0) {
        mode = *(int*)sub;
    }
    switch (mode) {
    case 0x26:
    case 0x27:
    case 0x28:
    case 0x29:
        return *(void**)(self + 0x3804);

    case 0x49:
    case 0x4a:
    case 0x4b:
        return *(void**)(self + 0xa90);

    case 0x4c:
        return *(void**)(self + 0xa90);

    case 0x50:
        return *(void**)(self + 0xa90);

    case 0x2a:
    case 0x2c:
    case 0x2d:
    case 0x2e:
    case 0x2f:
    case 0x31:
    case 0x33:
    case 0x34:
    case 0x35: {
        char* ptr = *(char**)(self + 0x9b4);
        return __opP6CActor__Ct8safe_ptr1Z6CActor(ptr + 0x28);
    }

    default:
        return 0;
    }
}
}
