extern "C" {
extern const float lbl_8027CDD4;

void link__t8safe_ptr1Z6CActorP6CActor(void*, void*);

void fn_80195D54(void* self, void* linkedActor, void* storedActor)
{
    char* p = static_cast<char*>(self);
    *reinterpret_cast<float*>(p + 0xAE0) = lbl_8027CDD4;
    *reinterpret_cast<float*>(p + 0xADC) = lbl_8027CDD4;
    link__t8safe_ptr1Z6CActorP6CActor(p + 0xAE4, linkedActor);
    *reinterpret_cast<void**>(p + 0xAF0) = storedActor;
}
}
