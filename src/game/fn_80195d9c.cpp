// Vexx (GJXP51) - Span Area 1: fn_80195d9c
// Address: 0x80195D9C - 0x80195E14 (size 0x78)
// Symbol: BeginDangling__13CPlayerObjectFP6CActori (BeginDangling__13CPlayerObjectFP6CActori)

extern "C" {
extern const float lbl_8027CDD8;
extern const float lbl_8027CDDC;

// In GCC 2.95.3 ARM/MIPS/PPC mangling, member functions of templates do not encode
// return types. A non-void return type (`short`, as documented in fn_80197484.cpp)
// informs dataflow/scheduler analysis that r3 is clobbered/set by the call,
// preventing an artificial output-dependence between earlier r3 parameter prep
// and later r3 uses, which reproduces the retail instruction schedule.
short link__t8safe_ptr1Z6CActorP6CActor(void*, void*);

void BeginDangling__13CPlayerObjectFP6CActori(void* self, void* linkedActor, void* storedActor)
{
    char* p = static_cast<char*>(self);
    *reinterpret_cast<float*>(p + 0xAE0) = lbl_8027CDD8;
    *reinterpret_cast<float*>(p + 0xADC) = lbl_8027CDD8;
    link__t8safe_ptr1Z6CActorP6CActor(p + 0xAE4, linkedActor);
    *reinterpret_cast<void**>(p + 0xAF0) = storedActor;
    *reinterpret_cast<int*>(p + 0xA90) = 0;
    *reinterpret_cast<float*>(p + 0xA94) = lbl_8027CDDC;

    char* vtable = *reinterpret_cast<char**>(p + 0x260);
    short thisOffset = *reinterpret_cast<short*>(vtable + 0x260);
    typedef void (*Callback)(void*, int);
    Callback callback = *reinterpret_cast<Callback*>(vtable + 0x264);
    callback(p + thisOffset, 0x36);
}
}
