// NONMATCHING: 212/216 instructions (+16 bytes)
// BLOCKER: codegen
// NOTES: Units: fn_8015ecd8, fn_801715cc, fn_8019b570, fn_801a34c4, fn_801a359c, fn_801b05a0.

extern "C" {
extern const float lbl_8027D550;
extern const float lbl_8027D554;
extern const float lbl_8027D558;
extern char lbl_802B4860;
extern char lbl_802B51C0;
extern char lbl_802B5510;

void __ct__6CActorFv_800BA1C4(void* object);
void fn_80252578(void* vector, unsigned int count, const void* value,
                 const void* allocator);
void fn_8023F044(void* safePointer, void* actor);
void fn_802525C0(void* vector, void* allocator);

void* fn_8019B570(void* object) {
    __ct__6CActorFv_800BA1C4(object);
    unsigned int initialValue = 0;
    *(void**)((char*)object + 0x260) = &lbl_802B5510;
    *(unsigned int*)((char*)object + 0x268) = 0;
    char* vec = (char*)object + 0x274;
    *(unsigned int*)((char*)object + 0x26C) = 0;
    unsigned int* pVal = &initialValue;
    *(unsigned int*)((char*)object + 0x270) = 0;
    char allocatorStorage;
    fn_80252578(vec, 0, pVal, &allocatorStorage);

    *(void**)((char*)object + 0x260) = &lbl_802B51C0;
    *(float*)((char*)object + 0x288) = lbl_8027D550;
    *(float*)((char*)object + 0x28C) = lbl_8027D550;
    *(float*)((char*)object + 0x290) = lbl_8027D554;
    *(float*)((char*)object + 0x2A0) = lbl_8027D550;
    fn_8023F044((char*)object + 0x2A4, 0);
    char secondAllocatorStorage;
    fn_802525C0((char*)object + 0x2B0, &secondAllocatorStorage);

    *(void**)((char*)object + 0x260) = &lbl_802B4860;
    *(unsigned int*)((char*)object + 0x2D0) = 0xFFFFFFFF;
    *(unsigned int*)((char*)object + 0x2CC) = 0xFFFFFFFF;
    *(float*)((char*)object + 0x2F0) = lbl_8027D558;
    *(float*)((char*)object + 0x2E8) = lbl_8027D558;
    *(float*)((char*)object + 0x2EC) = lbl_8027D558;
    return object;
}
}
