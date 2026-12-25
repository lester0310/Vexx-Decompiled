extern "C" {
void* __nw__FUi(unsigned int size);
void __ct__6CActorFPCcPCcPCc_800BA2D4(void* self, const char* a, const char* b,
                                       const char* c);
void __ct__7CTextIdFv(void* p);
// The `short` return type is required for the retail scheduling; the value is
// ignored. The call target is aliased to the retail vector ctor by
// `PROVIDE (__ct__vector_uint_ui = 0x80225A0C)` in config/GJXP51/ldscript.ld.
short __ct__vector_uint_ui(void* self, const void* alloc);
void Initialize__13CTextIterator(void* self);
extern char __vt__13CTextIterator;
}

// Retail symbol is the (non-identifier) `CTextIterator::__ct`; see RESULTS.md.
extern "C" void* Make__13CTextIteratorFPCcPCcPCc(const char* a, const char* b, const char* c) {
    char* obj = (char*)__nw__FUi(0x290);
    __ct__6CActorFPCcPCcPCc_800BA2D4(obj, a, b, c);
    *(void**)(obj + 0x260) = &__vt__13CTextIterator;
    __ct__7CTextIdFv(obj + 0x26C);
    char* vec = obj + 0x27C;
    int allocator;
    __ct__vector_uint_ui(vec, &allocator);
    Initialize__13CTextIterator(obj);
    return obj;
}
