extern "C" {
extern const float lbl_8027CDD8;
extern const float lbl_8027CDDC;

void link__t8safe_ptr1Z6CActorP6CActor(void*, void*);

void fn_80195D9C(void* self, void* linkedActor, void* storedActor)
{
    register char* p asm("r30") = static_cast<char*>(self);
    register void* s asm("r29") = storedActor;
    *reinterpret_cast<float*>(p + 0xAE0) = lbl_8027CDD8;
    *reinterpret_cast<float*>(p + 0xADC) = lbl_8027CDD8;
    register void* sp asm("r3") = p + 0xAE4;
    link__t8safe_ptr1Z6CActorP6CActor(sp, linkedActor);
    *reinterpret_cast<void**>(p + 0xAF0) = s;
    *reinterpret_cast<int*>(p + 0xA90) = 0;
    *reinterpret_cast<float*>(p + 0xA94) = lbl_8027CDDC;

    char* vtable = *reinterpret_cast<char**>(p + 0x260);
    short thisOffset = *reinterpret_cast<short*>(vtable + 0x260);
    typedef void (*Callback)(void*, int);
    Callback callback = *reinterpret_cast<Callback*>(vtable + 0x264);
    callback(p + thisOffset, 0x36);
}
}
