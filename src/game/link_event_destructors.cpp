// Vexx (GJXP51) - destructors of link event classes
// Range: 0x8022B978 - 0x8022C39C
#include "game/x_text.hpp"

extern "C" {
void __dl__19CGameClassAllocatorPv(void*);
void __dt__10CLinkEventFv(char*, int);
void __dt__10CLinkCauseFv(char*, int);

// Name INFERRED (not recovered): describes what the code does.
void __dt__30CFullScreenPostEffectLinkEventFv(char* self, int flags) {
    __dt__10CLinkEventFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

// Name INFERRED (not recovered): describes what the code does.
void __dt__30CRadialBlurPostEffectLinkEventFv(char* self, int flags) {
    __dt__10CLinkEventFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

// Name INFERRED (not recovered): describes what the code does.
void __dt__34CPrismEdgedBlurPostEffectLinkEventFv(char* self, int flags) {
    __dt__10CLinkEventFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

// Name INFERRED (not recovered): describes what the code does.
void __dt__30CMotionBlurPostEffectLinkEventFv(char* self, int flags) {
    __dt__10CLinkEventFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

// Name INFERRED (not recovered): describes what the code does.
void __dt__34CGaussianFilterPostEffectLinkEventFv(char* self, int flags) {
    __dt__10CLinkEventFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

// Name INFERRED (not recovered): describes what the code does.
void __dt__29CWaterWarpPostEffectLinkEventFv(char* self, int flags) {
    __dt__10CLinkEventFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

// Name INFERRED (not recovered): describes what the code does.
void __dt__28CSuckHolePostEffectLinkEventFv(char* self, int flags) {
    __dt__10CLinkEventFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

// Name INFERRED (not recovered): describes what the code does.
void __dt__22CCounterValueLinkCauseFv(char* self, int flags) {
    __dt__10CLinkCauseFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

// Name INFERRED (not recovered): describes what the code does.
void __dt__19CActorKindLinkCauseFv(char* self, int flags) {
    __dt__10CLinkCauseFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

// Name INFERRED (not recovered): describes what the code does.
void __dt__14CTimeLinkCauseFv(char* self, int flags) {
    __dt__10CLinkCauseFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

// Name INFERRED (not recovered): describes what the code does.
void __dt__19CTimeOfDayLinkCauseFv(char* self, int flags) {
    __dt__10CLinkCauseFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

// Name INFERRED (not recovered): describes what the code does.
void __dt__24CTimeOfDayRangeLinkCauseFv(char* self, int flags) {
    __dt__10CLinkCauseFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

// Name INFERRED (not recovered): describes what the code does.
void __dt__26CHistoryItemValueLinkCauseFv(char* self, int flags) {
    __dt__10CLinkCauseFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

// Name INFERRED (not recovered): describes what the code does.
void __dt__18CPathNodeLinkCauseFv(char* self, int flags) {
    textAt(self, 28).Free();
    __dt__10CLinkCauseFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

// Name INFERRED (not recovered): describes what the code does.
void __dt__26CPerformanceEndedLinkCauseFv(char* self, int flags) {
    textAt(self, 20).Free();
    __dt__10CLinkCauseFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

// Name INFERRED (not recovered): describes what the code does.
void __dt__26CControllerButtonLinkCauseFv(char* self, int flags) {
    __dt__10CLinkCauseFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

void __dt__20CControllerLinkCauseFv(char* self, int flags) {
    __dt__10CLinkCauseFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

// Name INFERRED (not recovered): describes what the code does.
void __dt__19CCollisionLinkCauseFv(char* self, int flags) {
    textAt(self, 28).Free();
    textAt(self, 24).Free();
    __dt__10CLinkCauseFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

// Name INFERRED (not recovered): describes what the code does.
void __dt__15CLevelLinkCauseFv(char* self, int flags) {
    __dt__10CLinkCauseFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

// Name INFERRED (not recovered): describes what the code does.
void __dt__20CModeChangeLinkCauseFv(char* self, int flags) {
    textAt(self, 24).Free();
    textAt(self, 20).Free();
    __dt__10CLinkCauseFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

// Name INFERRED (not recovered): describes what the code does.
void __dt__26CParentModeChangeLinkCauseFv(char* self, int flags) {
    textAt(self, 24).Free();
    textAt(self, 20).Free();
    __dt__10CLinkCauseFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

// Name INFERRED (not recovered): describes what the code does.
void __dt__14CNameLinkCauseFv(char* self, int flags) {
    textAt(self, 20).Free();
    __dt__10CLinkCauseFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

void __dt__17CDamagedLinkCauseFv(char* self, int flags) {
    __dt__10CLinkCauseFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

// Name INFERRED (not recovered): describes what the code does.
void __dt__27CRegionEntryOrExitLinkCauseFv(char* self, int flags) {
    textAt(self, 28).Free();
    textAt(self, 24).Free();
    __dt__10CLinkCauseFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

// Name INFERRED (not recovered): describes what the code does.
void __dt__21CEmbarkationLinkCauseFv(char* self, int flags) {
    textAt(self, 28).Free();
    textAt(self, 24).Free();
    __dt__10CLinkCauseFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

void __dt__15CFocusLinkCauseFv(char* self, int flags) {
    __dt__10CLinkCauseFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

// Name INFERRED (not recovered): describes what the code does.
void __dt__22CActorSpawnedLinkCauseFv(char* self, int flags) {
    textAt(self, 28).Free();
    textAt(self, 24).Free();
    __dt__10CLinkCauseFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

// Name INFERRED (not recovered): describes what the code does.
void __dt__14CDropLinkCauseFv(char* self, int flags) {
    textAt(self, 32).Free();
    textAt(self, 28).Free();
    __dt__10CLinkCauseFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

void __dt__21CKeySequenceLinkCauseFv(char* self, int flags) {
    __dt__10CLinkCauseFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

void __dt__18CPlatformLinkCauseFv(char* self, int flags) {
    __dt__10CLinkCauseFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

void __dt__15CSoundLinkCauseFv(char* self, int flags) {
    __dt__10CLinkCauseFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}
}
