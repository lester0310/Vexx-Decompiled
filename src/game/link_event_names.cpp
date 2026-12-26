// Vexx (GJXP51) - link_event_names: the table of predefined link events.
// Owns .rodata 0x8025BCBC-0x8025C3E8, no code. In the original it stands in the same file as link_event. It is a separate unit because
// retail has a constant before it that no code reads, and the compiler cannot put a named one at that place in link_event.
#include "game/link_types.hpp"

extern "C" {
// INFERRED: a constant of an inline function whose separate copy the original linker removed. Nothing reads it.
extern const float lbl_8025BCBC = 0.0f;

CLinkEvent* MakeEventToFall__Fv();
CLinkEvent* MakeEventToHide__Fv();
CLinkEvent* MakeEventToHold__Fv();
CLinkEvent* MakeEventToRelease__Fv();
CLinkEvent* MakeEventToStartTimer__Fv();
CLinkEvent* MakeEventToStopTimer__Fv();
CLinkEvent* MakeEventToTurnInvisible__Fv();
CLinkEvent* MakeEventToTurnOffCollision__Fv();
CLinkEvent* MakeEventToTurnOff__Fv();
CLinkEvent* MakeEventToTurnOnCollision__Fv();
CLinkEvent* MakeEventToTurnOn__Fv();
CLinkEvent* MakeEventToTurnVisible__Fv();
CLinkEvent* MakeEventToUnhide__Fv();
CLinkEvent* MakeEventToChangeHistory__Fv();
CLinkEvent* Make__30CRadialBlurPostEffectLinkEventFv();
CLinkEvent* Make__34CPrismEdgedBlurPostEffectLinkEventFv();
CLinkEvent* Make__30CMotionBlurPostEffectLinkEventFv();
CLinkEvent* Make__34CGaussianFilterPostEffectLinkEventFv();
CLinkEvent* Make__29CWaterWarpPostEffectLinkEventFv();
CLinkEvent* Make__28CSuckHolePostEffectLinkEventFv();
CLinkEvent* Make__19CLinkEventToDestroyFv();
CLinkEvent* Make__21CLinkEventToIntroduceFv();
CLinkEvent* Make__14CTextLinkEventFv();
CLinkEvent* Make__15CTimerLinkEventFv();
CLinkEvent* Make__17CLinkEventToResetFv();
CLinkEvent* Make__25CLinkEventToPlayAnimationFv();
CLinkEvent* Make__21CLinkEventToPlaySoundFv();
CLinkEvent* Make__22CLinkEventToChangeModeFv();
CLinkEvent* Make__23CLinkEventToTriggerNameFv();
CLinkEvent* Make__31CLinkEventToSetShadowParametersFv();
CLinkEvent* Make__26CLinkEventToDisplayMessageFv();
CLinkEvent* Make__22CLinkEventToChangeMeshFv();
CLinkEvent* Make__25CLinkEventToChangeCounterFv();
CLinkEvent* Make__23CInstanceValueLinkEventFv();
CLinkEvent* Make__27CLinkEventToChangeTimeOfDayFv();
CLinkEvent* Make__17CLinkEventToMergeFv();
CLinkEvent* Make__27CLinkEventToConnectChannelsFv();
CLinkEvent* Make__30CLinkEventToDisconnectChannelsFv();
CLinkEvent* Make__18CLinkEventToAttachFv();
CLinkEvent* Make__25CLinkEventToChangeChannelFv();
CLinkEvent* Make__22CLinkEventToSpawnActorFv();
CLinkEvent* Make__25CLinkEventToSpawnParticleFv();
CLinkEvent* Make__26CLinkEventToBounceParticleFv();
CLinkEvent* Make__23CLinkEventToShakeScreenFv();
CLinkEvent* Make__18CLinkEventToRumbleFv();
CLinkEvent* Make__27CLinkEventToActivateRumblesFv();
CLinkEvent* Make__18CLinkEventToDamageFv();
CLinkEvent* Make__23CLinkEventToFlashScreenFv();
CLinkEvent* Make__24CLinkEventToForceImpulseFv();
CLinkEvent* Make__23CLinkEventToSetHotPointFv();
CLinkEvent* Make__25CLinkEventToChangeTextureFv();
CLinkEvent* Make__21CCopyHistoryLinkEventFv();
CLinkEvent* Make__30CLinkEventToGotoAnimationFrameFv();
CLinkEvent* Make__26CPerformanceGroupLinkEventFv();
CLinkEvent* Make__18CLinkEventToFingerFv();
CLinkEvent* Make__18CLinkEventToNotifyFv();
CLinkEvent* Make__22CLinkEventToChangePathFv();
CLinkEvent* Make__24CLinkEventToChangeCameraFv();
CLinkEvent* Make__16CPortalLinkEventFv();
CLinkEvent* Make__23CLinkEventToChangeLevelFv();
CLinkEvent* Make__20CActorGroupLinkEventFv();
CLinkEvent* Make__18CTimeWarpLinkEventFv();
CLinkEvent* Make__28CLinkEventToChangeControllerFv();
CLinkEvent* Make__15CFocusLinkEventFv();
CLinkEvent* Make__16CLinkEventToMoveFv();
CLinkEvent* Make__16CLinkEventToTurnFv();
CLinkEvent* Make__24CPublicSettingsLinkEventFv();
CLinkEvent* Make__18CMaterialLinkEventFv();
CLinkEvent* Make__21CLinkEventToChangeFogFv();
CLinkEvent* Make__24CLinkEventToProcessSoundFv();
CLinkEvent* Make__33CLinkEventToChangeSoundPropertiesFv();
CLinkEvent* Make__29CLinkEventToChangeKeySequenceFv();
CLinkEvent* Make__33CLinkEventRegisterToSpringManagerFv();
CLinkEvent* Make__21CVideoStreamLinkEventFv();
CLinkEvent* Make__20CCalculatorLinkEventFv();
CLinkEvent* Make__18CVelocityLinkEventFv();
CLinkEvent* Make__16CWidgetLinkEventFv();
CLinkEvent* Make__28CWidgetSubstitutionLinkEventFv();
CLinkEvent* Make__20CMemoryUnitLinkEventFv();
CLinkEvent* Make__18CLanguageLinkEventFv();
CLinkEvent* Make__24CLinkEventToSetSoundModeFv();
CLinkEvent* Make__25CLinkEventMorphExpressionFv();
CLinkEvent* Make__28CFollowingParticlesLinkEventFv();
CLinkEvent* Make__25CLinkEventLightningStrikeFv();

typedef CPredefined<CLinkEvent, unsigned char> PredefinedEvent;

// The events by name, in alphabetical order
extern const PredefinedEvent PredefinedEvents[84] = {
    {"Calc.", 3, Make__20CCalculatorLinkEventFv},
    {"Camera", 4, Make__24CLinkEventToChangeCameraFv},
    {"Change mode", 5, Make__22CLinkEventToChangeModeFv},
    {"ChCh", 6, Make__25CLinkEventToChangeChannelFv},
    {"CoCh", 7, Make__27CLinkEventToConnectChannelsFv},
    {"Controller", 9, Make__28CLinkEventToChangeControllerFv},
    {"CounterE", 10, Make__25CLinkEventToChangeCounterFv},
    {"Damage", 12, Make__18CLinkEventToDamageFv},
    {"DiscCh", 8, Make__30CLinkEventToDisconnectChannelsFv},
    {"Display message", 13, Make__26CLinkEventToDisplayMessageFv},
    {"Fall", 16, MakeEventToFall__Fv},
    {"Finger", 17, Make__18CLinkEventToFingerFv},
    {"Focus.", 18, Make__15CFocusLinkEventFv},
    {"Fog", 19, Make__21CLinkEventToChangeFogFv},
    {"Force impulse", 20, Make__24CLinkEventToForceImpulseFv},
    {"Group.", 22, Make__20CActorGroupLinkEventFv},
    {"GTFr", 21, Make__30CLinkEventToGotoAnimationFrameFv},
    {"Hey", 23, Make__18CLinkEventToNotifyFv},
    {"Hide", 14, MakeEventToHide__Fv},
    {"Hist", 24, MakeEventToChangeHistory__Fv},
    {"HistCopy", 25, Make__21CCopyHistoryLinkEventFv},
    {"Hold", 26, MakeEventToHold__Fv},
    {"Hotpoint", 15, Make__23CLinkEventToSetHotPointFv},
    {"InstV.", 27, Make__23CInstanceValueLinkEventFv},
    {"Intr", 28, Make__21CLinkEventToIntroduceFv},
    {"KeySeq.", 29, Make__29CLinkEventToChangeKeySequenceFv},
    {"Language.", 30, Make__18CLanguageLinkEventFv},
    {"Level", 31, Make__23CLinkEventToChangeLevelFv},
    {"LtngTrig", 32, Make__25CLinkEventLightningStrikeFv},
    {"MachConn", 1, Make__18CLinkEventToAttachFv},
    {"Mat", 33, Make__18CMaterialLinkEventFv},
    {"MemU.", 34, Make__20CMemoryUnitLinkEventFv},
    {"MergeRegion", 35, Make__17CLinkEventToMergeFv},
    {"Mesh", 36, Make__22CLinkEventToChangeMeshFv},
    {"MorphExpr", 37, Make__25CLinkEventMorphExpressionFv},
    {"Move", 38, Make__16CLinkEventToMoveFv},
    {"Name.", 39, Make__23CLinkEventToTriggerNameFv},
    {"ParR", 41, Make__28CFollowingParticlesLinkEventFv},
    {"ParticleB", 40, Make__26CLinkEventToBounceParticleFv},
    {"Path", 42, Make__22CLinkEventToChangePathFv},
    {"Play sound", 45, Make__21CLinkEventToPlaySoundFv},
    {"PlayAnim", 43, Make__25CLinkEventToPlayAnimationFv},
    {"PlayPG", 44, Make__26CPerformanceGroupLinkEventFv},
    {"Portal", 46, Make__16CPortalLinkEventFv},
    {"PostGF", 53, Make__34CGaussianFilterPostEffectLinkEventFv},
    {"PostMB", 52, Make__30CMotionBlurPostEffectLinkEventFv},
    {"PostPEB", 51, Make__34CPrismEdgedBlurPostEffectLinkEventFv},
    {"PostRB", 47, Make__30CRadialBlurPostEffectLinkEventFv},
    {"PostSH", 54, Make__28CSuckHolePostEffectLinkEventFv},
    {"PostWW", 50, Make__29CWaterWarpPostEffectLinkEventFv},
    {"RegSrng", 68, Make__33CLinkEventRegisterToSpringManagerFv},
    {"Release", 56, MakeEventToRelease__Fv},
    {"Remove", 11, Make__19CLinkEventToDestroyFv},
    {"Reset", 57, Make__17CLinkEventToResetFv},
    {"RmblAD", 59, Make__27CLinkEventToActivateRumblesFv},
    {"Rumble", 58, Make__18CLinkEventToRumbleFv},
    {"Screen flash", 60, Make__23CLinkEventToFlashScreenFv},
    {"Screen shake", 61, Make__23CLinkEventToShakeScreenFv},
    {"Set", 2, Make__24CPublicSettingsLinkEventFv},
    {"Shadow", 63, Make__31CLinkEventToSetShadowParametersFv},
    {"Snd", 64, Make__24CLinkEventToProcessSoundFv},
    {"SndChgProp", 65, Make__33CLinkEventToChangeSoundPropertiesFv},
    {"SndMode", 62, Make__24CLinkEventToSetSoundModeFv},
    {"SpawnActor", 66, Make__22CLinkEventToSpawnActorFv},
    {"SpawnParticle", 67, Make__25CLinkEventToSpawnParticleFv},
    {"Start timer", 69, MakeEventToStartTimer__Fv},
    {"Stop timer", 70, MakeEventToStopTimer__Fv},
    {"Text.", 71, Make__14CTextLinkEventFv},
    {"Texture change", 72, Make__25CLinkEventToChangeTextureFv},
    {"Timer", 73, Make__15CTimerLinkEventFv},
    {"TimeWarp", 75, Make__18CTimeWarpLinkEventFv},
    {"tod.", 74, Make__27CLinkEventToChangeTimeOfDayFv},
    {"Turn", 76, Make__16CLinkEventToTurnFv},
    {"Turn invisible", 77, MakeEventToTurnInvisible__Fv},
    {"Turn off", 78, MakeEventToTurnOff__Fv},
    {"Turn off collision", 80, MakeEventToTurnOffCollision__Fv},
    {"Turn on", 79, MakeEventToTurnOn__Fv},
    {"Turn on collision", 81, MakeEventToTurnOnCollision__Fv},
    {"Turn visible", 82, MakeEventToTurnVisible__Fv},
    {"Unhide", 83, MakeEventToUnhide__Fv},
    {"Vel.", 85, Make__18CVelocityLinkEventFv},
    {"VidStr.", 84, Make__21CVideoStreamLinkEventFv},
    {"Wdgt.", 86, Make__16CWidgetLinkEventFv},
    {"WidText.", 87, Make__28CWidgetSubstitutionLinkEventFv},
};
}
