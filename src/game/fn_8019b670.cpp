// Vexx (GJXP51) - Span Area 1: fn_8019b670
// Address: 0x8019B670 - 0x8019B6E4 (size 0x74)
// Symbol: fn_8019B670 (fn_8019B670)

extern "C" {
extern void* lbl_802B5510;
void fn_802525E8(void* allocator, void* begin, void* end, ...);
void fn_80252244(void* vector, unsigned int flags);
void __dt__6CActorFv(void* object, unsigned int flags);

struct AllocData {
    char alloc_byte;
    char pad_alloc[7];
};

void fn_8019B670(void* object, unsigned int flags) {
    AllocData alloc;
    register void* obj asm("r29") = object;
    *(void**)((char*)obj + 0x260) = &lbl_802B5510;
    register void* vector asm("r30") = (char*)obj + 0x274;
    alloc.alloc_byte = 0;
    register unsigned int f asm("r28") = flags;
    fn_802525E8(alloc.pad_alloc, *(void**)((char*)vector + 0x4),
                *(void**)((char*)vector + 0x8), &alloc.alloc_byte);
    fn_80252244(vector, 2);
    __dt__6CActorFv(obj, f);
}
}
