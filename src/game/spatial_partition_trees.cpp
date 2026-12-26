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

// Name INFERRED (not recovered): describes what the code does.
void __dt__21CVideoStreamLinkCauseFv(char* self, int flags) {
    textAt(self, 20).Free();
    __dt__10CLinkCauseFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

void __dt__16CMemoryUnitCauseFv(char* self, int flags) {
    __dt__10CLinkCauseFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

void __dt__22CStatusChangeLinkCauseFv(char* self, int flags) {
    __dt__10CLinkCauseFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

// Name INFERRED (not recovered): describes what the code does.
void __dt__18CTestPathLinkCauseFv(char* self, int flags) {
    textAt(self, 20).Free();
    __dt__10CLinkCauseFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

// Name INFERRED (not recovered): describes what the code does.
void __dt__25CActorModeLinkConditionalFv(char* self, int flags) {
    textAt(self, 32).Free();
    __dt__16CLinkConditionalFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

// Name INFERRED (not recovered): describes what the code does.
void __dt__27CActorGroundLinkConditionalFv(char* self, int flags) {
    __dt__16CLinkConditionalFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

// Name INFERRED (not recovered): describes what the code does.
void __dt__28CActorChannelLinkConditionalFv(char* self, int flags) {
    __dt__16CLinkConditionalFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

// Name INFERRED (not recovered): describes what the code does.
void __dt__28CActorCounterLinkConditionalFv(char* self, int flags) {
    __dt__16CLinkConditionalFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

// Name INFERRED (not recovered): describes what the code does.
void __dt__29CInstanceValueLinkConditionalFv(char* self, int flags) {
    __dt__16CLinkConditionalFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

// Name INFERRED (not recovered): describes what the code does.
void __dt__23CHistoryLinkConditionalFv(char* self, int flags) {
    __dt__16CLinkConditionalFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

// Name INFERRED (not recovered): describes what the code does.
void __dt__26CCalculatorLinkConditionalFv(char* self, int flags) {
    __dt__16CLinkConditionalFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

// Name INFERRED (not recovered): describes what the code does.
void __dt__28CSpecialValueLinkConditionalFv(char* self, int flags) {
    __dt__16CLinkConditionalFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

// Name INFERRED (not recovered): describes what the code does.
void __dt__26CControllerLinkConditionalFv(char* self, int flags) {
    __dt__16CLinkConditionalFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

// Name INFERRED (not recovered): describes what the code does.
void __dt__25CTimeOfDayLinkConditionalFv(char* self, int flags) {
    __dt__16CLinkConditionalFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

// Name INFERRED (not recovered): describes what the code does.
void __dt__24CLanguageLinkConditionalFv(char* self, int flags) {
    __dt__16CLinkConditionalFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

// Name INFERRED (not recovered): describes what the code does.
void __dt__21CLevelLinkConditionalFv(char* self, int flags) {
    textAt(self, 32).Free();
    __dt__16CLinkConditionalFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

void reserve__Q25x_std64vector_15CMaterialChange_Q25x_std28allocator_15CMaterialChange__FUi(x_std::vector<Pair>* self, unsigned int count) { self->reserve(count); }

// Name INFERRED (not recovered): describes what the code does.
void __dt__24CLinkEventToCallFunctionFv(char* self, int flags) {
    __dt__10CLinkEventFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

// Name INFERRED (not recovered): describes what the code does.
void __dt__19CLinkEventToDestroyFv(char* self, int flags) {
    __dt__10CLinkEventFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

// Name INFERRED (not recovered): describes what the code does.
void __dt__21CLinkEventToIntroduceFv(char* self, int flags) {
    __dt__10CLinkEventFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

// Name INFERRED (not recovered): describes what the code does.
void __dt__28CLinkEventToStartOrStopTimerFv(char* self, int flags) {
    __dt__10CLinkEventFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

// Name INFERRED (not recovered): describes what the code does.
void __dt__14CTextLinkEventFv(char* self, int flags) {
    __dt__10CLinkEventFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

// Name INFERRED (not recovered): describes what the code does.
void __dt__15CTimerLinkEventFv(char* self, int flags) {
    __dt__10CLinkEventFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

// Name INFERRED (not recovered): describes what the code does.
void __dt__20CLinkEventToActivateFv(char* self, int flags) {
    __dt__10CLinkEventFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

// Name INFERRED (not recovered): describes what the code does.
void __dt__28CLinkEventToChangeVisibilityFv(char* self, int flags) {
    __dt__10CLinkEventFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

// Name INFERRED (not recovered): describes what the code does.
void __dt__27CLinkEventToChangeCollisionFv(char* self, int flags) {
    __dt__10CLinkEventFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

// Name INFERRED (not recovered): describes what the code does.
void __dt__23CLinkEventToTurnOnOrOffFv(char* self, int flags) {
    __dt__10CLinkEventFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

// Name INFERRED (not recovered): describes what the code does.
void __dt__17CLinkEventToResetFv(char* self, int flags) {
    __dt__10CLinkEventFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

// Name INFERRED (not recovered): describes what the code does.
void __dt__25CLinkEventToPlayAnimationFv(char* self, int flags) {
    __dt__10CLinkEventFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

// Name INFERRED (not recovered): describes what the code does.
void __dt__22CLinkEventToChangeModeFv(char* self, int flags) {
    textAt(self, 60).Free();
    textAt(self, 52).Free();
    textAt(self, 48).Free();
    __dt__10CLinkEventFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

// Name INFERRED (not recovered): describes what the code does.
void __dt__23CLinkEventToTriggerNameFv(char* self, int flags) {
    textAt(self, 44).Free();
    __dt__10CLinkEventFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

// Name INFERRED (not recovered): describes what the code does.
void __dt__31CLinkEventToSetShadowParametersFv(char* self, int flags) {
    __dt__10CLinkEventFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

// Name INFERRED (not recovered): describes what the code does.
void __dt__26CLinkEventToDisplayMessageFv(char* self, int flags) {
    textAt(self, 44).Free();
    __dt__10CLinkEventFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

// Name INFERRED (not recovered): describes what the code does.
void __dt__22CLinkEventToChangeMeshFv(char* self, int flags) {
    textAt(self, 44).Free();
    __dt__10CLinkEventFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

// Name INFERRED (not recovered): describes what the code does.
void __dt__25CLinkEventToChangeCounterFv(char* self, int flags) {
    __dt__10CLinkEventFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

// Name INFERRED (not recovered): describes what the code does.
void __dt__23CInstanceValueLinkEventFv(char* self, int flags) {
    __dt__10CLinkEventFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

// Name INFERRED (not recovered): describes what the code does.
void __dt__27CLinkEventToChangeTimeOfDayFv(char* self, int flags) {
    __dt__10CLinkEventFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

// Name INFERRED (not recovered): describes what the code does.
void __dt__17CLinkEventToMergeFv(char* self, int flags) {
    __dt__10CLinkEventFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

// Name INFERRED (not recovered): describes what the code does.
void __dt__27CLinkEventToConnectChannelsFv(char* self, int flags) {
    __dt__10CLinkEventFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

// Name INFERRED (not recovered): describes what the code does.
void __dt__30CLinkEventToDisconnectChannelsFv(char* self, int flags) {
    __dt__10CLinkEventFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

// Name INFERRED (not recovered): describes what the code does.
void __dt__18CLinkEventToAttachFv(char* self, int flags) {
    textAt(self, 52).Free();
    textAt(self, 48).Free();
    __dt__10CLinkEventFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

// Name INFERRED (not recovered): describes what the code does.
void __dt__25CLinkEventLightningStrikeFv(char* self, int flags) {
    textAt(self, 52).Free();
    textAt(self, 48).Free();
    textAt(self, 44).Free();
    __dt__10CLinkEventFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

// Name INFERRED (not recovered): describes what the code does.
void __dt__25CLinkEventToChangeChannelFv(char* self, int flags) {
    __dt__10CLinkEventFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

// Name INFERRED (not recovered): describes what the code does.
void __dt__22CLinkEventToSpawnActorFv(char* self, int flags) {
    textAt(self, 96).Free();
    textAt(self, 92).Free();
    __dt__10CLinkEventFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

// Name INFERRED (not recovered): describes what the code does.
void __dt__25CLinkEventToSpawnParticleFv(char* self, int flags) {
    textAt(self, 100).Free();
    textAt(self, 96).Free();
    textAt(self, 92).Free();
    __dt__10CLinkEventFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

// Name INFERRED (not recovered): describes what the code does.
void __dt__26CLinkEventToBounceParticleFv(char* self, int flags) {
    __dt__10CLinkEventFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

// Name INFERRED (not recovered): describes what the code does.
void __dt__23CLinkEventToShakeScreenFv(char* self, int flags) {
    __dt__10CLinkEventFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

// Name INFERRED (not recovered): describes what the code does.
void __dt__18CLinkEventToRumbleFv(char* self, int flags) {
    __dt__10CLinkEventFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

// Name INFERRED (not recovered): describes what the code does.
void __dt__27CLinkEventToActivateRumblesFv(char* self, int flags) {
    __dt__10CLinkEventFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

// Name INFERRED (not recovered): describes what the code does.
void __dt__18CLinkEventToDamageFv(char* self, int flags) {
    textAt(self, 68).Free();
    __dt__10CLinkEventFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

// Name INFERRED (not recovered): describes what the code does.
void __dt__23CLinkEventToFlashScreenFv(char* self, int flags) {
    __dt__10CLinkEventFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

// Name INFERRED (not recovered): describes what the code does.
void __dt__24CLinkEventToForceImpulseFv(char* self, int flags) {
    __dt__10CLinkEventFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

// Name INFERRED (not recovered): describes what the code does.
void __dt__23CLinkEventToSetHotPointFv(char* self, int flags) {
    textAt(self, 48).Free();
    __dt__10CLinkEventFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

// Name INFERRED (not recovered): describes what the code does.
void __dt__25CLinkEventToChangeTextureFv(char* self, int flags) {
    __dt__10CLinkEventFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

// Name INFERRED (not recovered): describes what the code does.
void __dt__29CLinkEventToChangeHistoryItemFv(char* self, int flags) {
    __dt__10CLinkEventFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

// Name INFERRED (not recovered): describes what the code does.
void __dt__21CCopyHistoryLinkEventFv(char* self, int flags) {
    __dt__10CLinkEventFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

// Name INFERRED (not recovered): describes what the code does.
void __dt__30CLinkEventToGotoAnimationFrameFv(char* self, int flags) {
    __dt__10CLinkEventFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

// Name INFERRED (not recovered): describes what the code does.
void __dt__28CLinkEventToChangeControllerFv(char* self, int flags) {
    __dt__10CLinkEventFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

// Name INFERRED (not recovered): describes what the code does.
void __dt__15CFocusLinkEventFv(char* self, int flags) {
    __dt__10CLinkEventFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

// Name INFERRED (not recovered): describes what the code does.
void __dt__18CMaterialLinkEventFv(char* self, int flags) {
    textAt(self, 44).Free();
    __dt__10CLinkEventFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

// Name INFERRED (not recovered): describes what the code does.
void __dt__21CLinkEventToChangeFogFv(char* self, int flags) {
    __dt__4CFogFv(self + 48, 2);
    __dt__10CLinkEventFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

// Name INFERRED (not recovered): describes what the code does.
void __dt__24CLinkEventToProcessSoundFv(char* self, int flags) {
    __dt__10CLinkEventFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

// Name INFERRED (not recovered): describes what the code does.
void __dt__33CLinkEventToChangeSoundPropertiesFv(char* self, int flags) {
    __dt__10CLinkEventFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

// Name INFERRED (not recovered): describes what the code does.
void __dt__29CLinkEventToChangeKeySequenceFv(char* self, int flags) {
    textAt(self, 48).Free();
    __dt__10CLinkEventFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

// Name INFERRED (not recovered): describes what the code does.
void __dt__33CLinkEventRegisterToSpringManagerFv(char* self, int flags) {
    __dt__10CLinkEventFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

// Name INFERRED (not recovered): describes what the code does.
void __dt__21CVideoStreamLinkEventFv(char* self, int flags) {
    textAt(self, 48).Free();
    __dt__10CLinkEventFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

// Name INFERRED (not recovered): describes what the code does.
void __dt__20CCalculatorLinkEventFv(char* self, int flags) {
    textAt(self, 44).Free();
    __dt__10CLinkEventFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

// Name INFERRED (not recovered): describes what the code does.
void __dt__16CWidgetLinkEventFv(char* self, int flags) {
    textAt(self, 84).Free();
    textAt(self, 44).Free();
    __dt__10CLinkEventFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

// Name INFERRED (not recovered): describes what the code does.
void __dt__28CWidgetSubstitutionLinkEventFv(char* self, int flags) {
    textAt(self, 56).Free();
    textAt(self, 52).Free();
    __dt__10CLinkEventFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

// Name INFERRED (not recovered): describes what the code does.
void __dt__20CMemoryUnitLinkEventFv(char* self, int flags) {
    textAt(self, 64).Free();
    __dt__10CLinkEventFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

// Name INFERRED (not recovered): describes what the code does.
void __dt__24CLinkEventToSetSoundModeFv(char* self, int flags) {
    __dt__10CLinkEventFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

// Name INFERRED (not recovered): describes what the code does.
void __dt__25CLinkEventMorphExpressionFv(char* self, int flags) {
    textAt(self, 48).Free();
    __dt__10CLinkEventFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

// Name INFERRED (not recovered): describes what the code does.
void __dt__28CFollowingParticlesLinkEventFv(char* self, int flags) {
    __dt__10CLinkEventFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}
}
