extern "C" {
void* __nw__FUi(unsigned int);
void* __ct__16CTumblingPhysicsFv(void*);
void __builtin_delete(void*);
void AddSpecialties__6CActorFv(void*);

void AddTumblingPhysics__6CActorFv(void* this_ptr) {
    char* self = (char*)this_ptr;
    char* spec = *(char**)(self + 0x20C);
    bool no_spec = !spec;
    void* phys = 0;
    if (!no_spec) {
        phys = *(void**)(spec + 0x20);
    }
    if (phys) return;
    if (no_spec) {
        AddSpecialties__6CActorFv(self);
    }
    char* spec2 = *(char**)(self + 0x20C);
    void* nw = __ct__16CTumblingPhysicsFv(__nw__FUi(0x10));
    __builtin_delete(*(void**)(spec2 + 0x20));
    *(void**)(spec2 + 0x20) = nw;
}
}
