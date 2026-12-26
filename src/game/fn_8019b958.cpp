#include "safe_ptr.hpp"

extern "C" {
extern char __vt__11CBaseVexxAI;
extern char __vt__13CStateMachine;

void fn_80252660(void *list, unsigned int flags);
void fn_802525E8(void *allocator, void *begin, void *end, ...);
void fn_80252244(void *vector, unsigned int flags);
void __dt__6CActorFv(void *object, unsigned int flags);

struct AllocData {
    char alloc_byte;
    char pad[7];
    char pad_alloc[8];
};

void __dt__11CBaseVexxAIFv(void *object, unsigned int flags) {
    AllocData alloc;

    *(void **)((char *)object + 0x260) = &__vt__11CBaseVexxAI;
    void *vector = (char *)object + 0x274;
    fn_80252660((char *)object + 0x2B0, 2);
    ((safe_ptr<CActor> *)((char *)object + 0x2A4))->~safe_ptr();

    *(void **)((char *)object + 0x260) = &__vt__13CStateMachine;
    alloc.alloc_byte = 0;
    fn_802525E8(alloc.pad_alloc, *(void **)((char *)vector + 0x4),
                *(void **)((char *)vector + 0x8), &alloc.alloc_byte);
    fn_80252244(vector, 2);
    __dt__6CActorFv(object, flags);
}
}
