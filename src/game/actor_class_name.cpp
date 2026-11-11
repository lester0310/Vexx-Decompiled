extern "C" {
extern const char lbl_80267608[] __asm__("@15384");

const char* ClassName__6CActorCFv(const char* self) {
    if ((*(const unsigned int*)(self + 0x44) & 0x00010000) != 0) {
        const char* pTypeInfo = *(const char**)(self + 0x1FC);
        if (pTypeInfo != 0) {
            return *(const char**)(pTypeInfo + 0x18);
        }
        return lbl_80267608;
    }
    return *(const char**)(self + 0x78);
}

const char* GeometryFileName__6CActorCFv(const char* self) {
    if ((*(const unsigned int*)(self + 0x44) & 0x00020000) != 0) {
        const char* pTypeInfo = *(const char**)(self + 0x1FC);
        if (pTypeInfo != 0) {
            return *(const char**)(pTypeInfo + 0x14);
        }
        return lbl_80267608;
    }
    return *(const char**)(self + 0xA0);
}
}
