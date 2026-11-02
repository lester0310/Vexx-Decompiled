#include "game/actor_internal.hpp"

extern "C" {
void* __nw__FUi(unsigned int size);
void __ct__16CTumblingPhysicsFv(void* self);
void __builtin_delete(void* p);
}

void CActor::AddTumblingPhysics()
{
    void* pSpec = *(void**)((char*)this + 0x20C);
    if (pSpec == 0)
    {
        AddSpecialties();
        pSpec = *(void**)((char*)this + 0x20C);
    }

    if (pSpec != 0)
    {
        void* oldPhys = *(void**)((char*)pSpec + 0x20);
        if (oldPhys == 0)
        {
            void* mem = __nw__FUi(0x10);
            if (mem != 0)
            {
                __ct__16CTumblingPhysicsFv(mem);
                if (oldPhys != 0)
                {
                    __builtin_delete(oldPhys);
                }
                *(void**)((char*)pSpec + 0x20) = mem;
            }
        }
    }
}
