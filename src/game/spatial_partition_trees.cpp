// Vexx (GJXP51) - destructors and container members
#include "game/x_vector.hpp"
#include "game/x_text.hpp"

struct Pair { int first, second; };

extern "C" {
void __dt__10CLinkCauseFv(char*, int);
void __dl__19CGameClassAllocatorPv(void*);
void __dt__16CLinkConditionalFv(char*, int);
void __dt__10CLinkEventFv(char*, int);
void __dt__4CFogFv(char*, int);

void fn_8022C39C(char* self, int flags) {
    textAt(self, 20).Free();
    __dt__10CLinkCauseFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

void fn_8022C400(char* self, int flags) {
    __dt__10CLinkCauseFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

void fn_8022C444(char* self, int flags) {
    __dt__10CLinkCauseFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

void fn_8022C488(char* self, int flags) {
    textAt(self, 20).Free();
    __dt__10CLinkCauseFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

void fn_8022C4EC(char* self, int flags) {
    textAt(self, 32).Free();
    __dt__16CLinkConditionalFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

void fn_8022C550(char* self, int flags) {
    __dt__16CLinkConditionalFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

void fn_8022C594(char* self, int flags) {
    __dt__16CLinkConditionalFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

void fn_8022C5D8(char* self, int flags) {
    __dt__16CLinkConditionalFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

void fn_8022C61C(char* self, int flags) {
    __dt__16CLinkConditionalFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

void fn_8022C660(char* self, int flags) {
    __dt__16CLinkConditionalFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

void fn_8022C6A4(char* self, int flags) {
    __dt__16CLinkConditionalFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

void fn_8022C6E8(char* self, int flags) {
    __dt__16CLinkConditionalFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

void fn_8022C72C(char* self, int flags) {
    __dt__16CLinkConditionalFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

void fn_8022C770(char* self, int flags) {
    __dt__16CLinkConditionalFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

void fn_8022C7B4(char* self, int flags) {
    __dt__16CLinkConditionalFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

void fn_8022C7F8(char* self, int flags) {
    textAt(self, 32).Free();
    __dt__16CLinkConditionalFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

void reserve__Q25x_std64vector_15CMaterialChange_Q25x_std28allocator_15CMaterialChange__FUi(x_std::vector<Pair>* self, unsigned int count) { self->reserve(count); }

void fn_8022C988(char* self, int flags) {
    __dt__10CLinkEventFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

void fn_8022C9CC(char* self, int flags) {
    __dt__10CLinkEventFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

void fn_8022CA10(char* self, int flags) {
    __dt__10CLinkEventFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

void fn_8022CA54(char* self, int flags) {
    __dt__10CLinkEventFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

void fn_8022CA98(char* self, int flags) {
    __dt__10CLinkEventFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

void fn_8022CADC(char* self, int flags) {
    __dt__10CLinkEventFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

void fn_8022CB20(char* self, int flags) {
    __dt__10CLinkEventFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

void fn_8022CB64(char* self, int flags) {
    __dt__10CLinkEventFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

void fn_8022CBA8(char* self, int flags) {
    __dt__10CLinkEventFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

void fn_8022CBEC(char* self, int flags) {
    __dt__10CLinkEventFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

void fn_8022CC30(char* self, int flags) {
    __dt__10CLinkEventFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

void fn_8022CC74(char* self, int flags) {
    __dt__10CLinkEventFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

void fn_8022CCB8(char* self, int flags) {
    textAt(self, 60).Free();
    textAt(self, 52).Free();
    textAt(self, 48).Free();
    __dt__10CLinkEventFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

void fn_8022CD4C(char* self, int flags) {
    textAt(self, 44).Free();
    __dt__10CLinkEventFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

void fn_8022CDB0(char* self, int flags) {
    __dt__10CLinkEventFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

void fn_8022CDF4(char* self, int flags) {
    textAt(self, 44).Free();
    __dt__10CLinkEventFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

void fn_8022CE58(char* self, int flags) {
    textAt(self, 44).Free();
    __dt__10CLinkEventFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

void fn_8022CEBC(char* self, int flags) {
    __dt__10CLinkEventFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

void fn_8022CF00(char* self, int flags) {
    __dt__10CLinkEventFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

void fn_8022CF44(char* self, int flags) {
    __dt__10CLinkEventFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

void fn_8022CF88(char* self, int flags) {
    __dt__10CLinkEventFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

void fn_8022CFCC(char* self, int flags) {
    __dt__10CLinkEventFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

void fn_8022D010(char* self, int flags) {
    __dt__10CLinkEventFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

void fn_8022D054(char* self, int flags) {
    textAt(self, 52).Free();
    textAt(self, 48).Free();
    __dt__10CLinkEventFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

void fn_8022D0D0(char* self, int flags) {
    textAt(self, 52).Free();
    textAt(self, 48).Free();
    textAt(self, 44).Free();
    __dt__10CLinkEventFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

void fn_8022D164(char* self, int flags) {
    __dt__10CLinkEventFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

void fn_8022D1A8(char* self, int flags) {
    textAt(self, 96).Free();
    textAt(self, 92).Free();
    __dt__10CLinkEventFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

void fn_8022D224(char* self, int flags) {
    textAt(self, 100).Free();
    textAt(self, 96).Free();
    textAt(self, 92).Free();
    __dt__10CLinkEventFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

void fn_8022D2B8(char* self, int flags) {
    __dt__10CLinkEventFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

void fn_8022D2FC(char* self, int flags) {
    __dt__10CLinkEventFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

void fn_8022D340(char* self, int flags) {
    __dt__10CLinkEventFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

void fn_8022D384(char* self, int flags) {
    __dt__10CLinkEventFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

void fn_8022D3C8(char* self, int flags) {
    textAt(self, 68).Free();
    __dt__10CLinkEventFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

void fn_8022D42C(char* self, int flags) {
    __dt__10CLinkEventFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

void fn_8022D470(char* self, int flags) {
    __dt__10CLinkEventFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

void fn_8022D4B4(char* self, int flags) {
    textAt(self, 48).Free();
    __dt__10CLinkEventFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

void fn_8022D518(char* self, int flags) {
    __dt__10CLinkEventFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

void fn_8022D55C(char* self, int flags) {
    __dt__10CLinkEventFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

void fn_8022D5A0(char* self, int flags) {
    __dt__10CLinkEventFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

void fn_8022D5E4(char* self, int flags) {
    __dt__10CLinkEventFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

void fn_8022D628(char* self, int flags) {
    __dt__10CLinkEventFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

void fn_8022D66C(char* self, int flags) {
    __dt__10CLinkEventFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

void fn_8022D6B0(char* self, int flags) {
    textAt(self, 44).Free();
    __dt__10CLinkEventFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

void fn_8022D714(char* self, int flags) {
    __dt__4CFogFv(self + 48, 2);
    __dt__10CLinkEventFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

void fn_8022D768(char* self, int flags) {
    __dt__10CLinkEventFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

void fn_8022D7AC(char* self, int flags) {
    __dt__10CLinkEventFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

void fn_8022D7F0(char* self, int flags) {
    textAt(self, 48).Free();
    __dt__10CLinkEventFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

void fn_8022D854(char* self, int flags) {
    __dt__10CLinkEventFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

void fn_8022D898(char* self, int flags) {
    textAt(self, 48).Free();
    __dt__10CLinkEventFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

void fn_8022D8FC(char* self, int flags) {
    textAt(self, 44).Free();
    __dt__10CLinkEventFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

void fn_8022D960(char* self, int flags) {
    textAt(self, 84).Free();
    textAt(self, 44).Free();
    __dt__10CLinkEventFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

void fn_8022D9DC(char* self, int flags) {
    textAt(self, 56).Free();
    textAt(self, 52).Free();
    __dt__10CLinkEventFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

void fn_8022DA58(char* self, int flags) {
    textAt(self, 64).Free();
    __dt__10CLinkEventFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

void fn_8022DABC(char* self, int flags) {
    __dt__10CLinkEventFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

void fn_8022DB00(char* self, int flags) {
    textAt(self, 48).Free();
    __dt__10CLinkEventFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

void fn_8022DB64(char* self, int flags) {
    __dt__10CLinkEventFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}
}
