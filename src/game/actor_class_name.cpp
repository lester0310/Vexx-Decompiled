extern "C" {
extern const char lbl_80267608[];

const char* ClassName__6CActorCFv(const char* self) {
    unsigned int flags = *(const unsigned int*)(self + 0x44);
    int hasTypeInfo = 1;
    if ((flags & 0x00010000) == 0) {
        hasTypeInfo = 0;
    }
    if (hasTypeInfo) {
        const char* pTypeInfo = *(const char**)(self + 0x1FC);
        return pTypeInfo != 0 ? *(const char**)(pTypeInfo + 0x18) : lbl_80267608;
    }
    return *(const char**)(self + 0x78);
}

const char* GeometryFileName__6CActorCFv(const char* self) {
    unsigned int flags = *(const unsigned int*)(self + 0x44);
    int hasTypeInfo = 1;
    if ((flags & 0x00020000) == 0) {
        hasTypeInfo = 0;
    }
    if (hasTypeInfo) {
        const char* pTypeInfo = *(const char**)(self + 0x1FC);
        return pTypeInfo != 0 ? *(const char**)(pTypeInfo + 0x14) : lbl_80267608;
    }
    return *(const char**)(self + 0xA0);
}
}
