extern "C" {
void* __nw__19CGameClassAllocatorUi(unsigned int);
void* __ct__13CBasicPhysicsFv(void*);

void AddPhysics__6CActorFv(void* this_ptr) {
    char* self = (char*)this_ptr;
    void* phys = *(void**)(self + 0x114);
    if (phys == 0) {
        void* mem = __nw__19CGameClassAllocatorUi(0x40);
        *(void**)(self + 0x114) = __ct__13CBasicPhysicsFv(mem);
    }
}
}
