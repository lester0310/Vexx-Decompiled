// Vexx (GJXP51) - link_event_names: the table of predefined link events.
// Owns .rodata 0x8025BCBC-0x8025C3E4, no code. In the original it stands in the same file as link_event. It is a separate unit because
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
CLinkEvent* fn_8005A81C();
CLinkEvent* fn_8005A844();
CLinkEvent* fn_8005A86C();
CLinkEvent* fn_8005A894();
CLinkEvent* fn_8005A8BC();
CLinkEvent* fn_8005A8E4();
CLinkEvent* fn_8006AFD8();
CLinkEvent* fn_8006B01C();
CLinkEvent* fn_8006B060();
CLinkEvent* fn_8006B088();
CLinkEvent* fn_8006B0B0();
CLinkEvent* fn_8006B0D8();
CLinkEvent* fn_8006B104();
CLinkEvent* fn_8006B12C();
CLinkEvent* fn_8006B154();
CLinkEvent* fn_8006B17C();
CLinkEvent* fn_8006B1A4();
CLinkEvent* fn_8006B1CC();
CLinkEvent* fn_8006B1F8();
CLinkEvent* fn_8006B220();
CLinkEvent* fn_8006B248();
CLinkEvent* fn_8006B270();
CLinkEvent* fn_8006B298();
CLinkEvent* fn_8006B2C0();
CLinkEvent* fn_8006B2E8();
CLinkEvent* fn_8006B310();
CLinkEvent* fn_8006B338();
CLinkEvent* fn_8006B360();
CLinkEvent* fn_8006B388();
CLinkEvent* fn_8006B3B0();
CLinkEvent* fn_8006B3D8();
CLinkEvent* fn_8006B400();
CLinkEvent* fn_8006B428();
CLinkEvent* fn_8006B450();
CLinkEvent* fn_8006B478();
CLinkEvent* fn_8006B4A0();
CLinkEvent* fn_8006B4C8();
CLinkEvent* fn_8006B4F0();
CLinkEvent* fn_8006B518();
CLinkEvent* fn_8006B540();
CLinkEvent* fn_8006B568();
CLinkEvent* fn_8006B590();
CLinkEvent* fn_8006B5B8();
CLinkEvent* fn_8006B5E0();
CLinkEvent* fn_8006B608();
CLinkEvent* fn_8006B630();
CLinkEvent* fn_8006B658();
CLinkEvent* fn_8006B680();
CLinkEvent* fn_8006B6A8();
CLinkEvent* fn_8006B6D0();
CLinkEvent* fn_8006B6F8();
CLinkEvent* fn_8006B720();
CLinkEvent* fn_8006B748();
CLinkEvent* fn_8006B770();
CLinkEvent* fn_8006B798();
CLinkEvent* fn_8006B7C0();
CLinkEvent* fn_8006B7E8();
CLinkEvent* fn_8006B810();
CLinkEvent* fn_8006B838();
CLinkEvent* fn_8006B860();
CLinkEvent* fn_8006B888();
CLinkEvent* fn_8006B8B0();
CLinkEvent* fn_8006B8D8();
CLinkEvent* fn_8006B900();
CLinkEvent* fn_8006B928();
CLinkEvent* fn_8006B950();
CLinkEvent* fn_8006B978();
CLinkEvent* fn_8006B9A0();
CLinkEvent* fn_8006B9C8();
CLinkEvent* Make__25CLinkEventLightningStrikeFv();

typedef CPredefined<CLinkEvent, unsigned char> PredefinedEvent;

// The events by name, in alphabetical order
extern const PredefinedEvent PredefinedEvents[84] = {
    {"Calc.", 3, fn_8006B888},
    {"Camera", 4, fn_8006B5E0},
    {"Change mode", 5, fn_8006B12C},
    {"ChCh", 6, fn_8006B310},
    {"CoCh", 7, fn_8006B298},
    {"Controller", 9, fn_8006B6A8},
    {"CounterE", 10, fn_8006B1F8},
    {"Damage", 12, fn_8006B428},
    {"DiscCh", 8, fn_8006B2C0},
    {"Display message", 13, fn_8006B1A4},
    {"Fall", 16, MakeEventToFall__Fv},
    {"Finger", 17, fn_8006B568},
    {"Focus.", 18, fn_8006B6D0},
    {"Fog", 19, fn_8006B798},
    {"Force impulse", 20, fn_8006B478},
    {"Group.", 22, fn_8006B658},
    {"GTFr", 21, fn_8006B518},
    {"Hey", 23, fn_8006B590},
    {"Hide", 14, MakeEventToHide__Fv},
    {"Hist", 24, MakeEventToChangeHistory__Fv},
    {"HistCopy", 25, fn_8006B4F0},
    {"Hold", 26, MakeEventToHold__Fv},
    {"Hotpoint", 15, fn_8006B4A0},
    {"InstV.", 27, fn_8006B220},
    {"Intr", 28, fn_8006B01C},
    {"KeySeq.", 29, fn_8006B810},
    {"Language.", 30, fn_8006B950},
    {"Level", 31, fn_8006B630},
    {"LtngTrig", 32, Make__25CLinkEventLightningStrikeFv},
    {"MachConn", 1, fn_8006B2E8},
    {"Mat", 33, fn_8006B770},
    {"MemU.", 34, fn_8006B928},
    {"MergeRegion", 35, fn_8006B270},
    {"Mesh", 36, fn_8006B1CC},
    {"MorphExpr", 37, fn_8006B9A0},
    {"Move", 38, fn_8006B6F8},
    {"Name.", 39, fn_8006B154},
    {"ParR", 41, fn_8006B9C8},
    {"ParticleB", 40, fn_8006B388},
    {"Path", 42, fn_8006B5B8},
    {"Play sound", 45, fn_8006B104},
    {"PlayAnim", 43, fn_8006B0D8},
    {"PlayPG", 44, fn_8006B540},
    {"Portal", 46, fn_8006B608},
    {"PostGF", 53, fn_8005A894},
    {"PostMB", 52, fn_8005A86C},
    {"PostPEB", 51, fn_8005A844},
    {"PostRB", 47, fn_8005A81C},
    {"PostSH", 54, fn_8005A8E4},
    {"PostWW", 50, fn_8005A8BC},
    {"RegSrng", 68, fn_8006B838},
    {"Release", 56, MakeEventToRelease__Fv},
    {"Remove", 11, fn_8006AFD8},
    {"Reset", 57, fn_8006B0B0},
    {"RmblAD", 59, fn_8006B400},
    {"Rumble", 58, fn_8006B3D8},
    {"Screen flash", 60, fn_8006B450},
    {"Screen shake", 61, fn_8006B3B0},
    {"Set", 2, fn_8006B748},
    {"Shadow", 63, fn_8006B17C},
    {"Snd", 64, fn_8006B7C0},
    {"SndChgProp", 65, fn_8006B7E8},
    {"SndMode", 62, fn_8006B978},
    {"SpawnActor", 66, fn_8006B338},
    {"SpawnParticle", 67, fn_8006B360},
    {"Start timer", 69, MakeEventToStartTimer__Fv},
    {"Stop timer", 70, MakeEventToStopTimer__Fv},
    {"Text.", 71, fn_8006B060},
    {"Texture change", 72, fn_8006B4C8},
    {"Timer", 73, fn_8006B088},
    {"TimeWarp", 75, fn_8006B680},
    {"tod.", 74, fn_8006B248},
    {"Turn", 76, fn_8006B720},
    {"Turn invisible", 77, MakeEventToTurnInvisible__Fv},
    {"Turn off", 78, MakeEventToTurnOff__Fv},
    {"Turn off collision", 80, MakeEventToTurnOffCollision__Fv},
    {"Turn on", 79, MakeEventToTurnOn__Fv},
    {"Turn on collision", 81, MakeEventToTurnOnCollision__Fv},
    {"Turn visible", 82, MakeEventToTurnVisible__Fv},
    {"Unhide", 83, MakeEventToUnhide__Fv},
    {"Vel.", 85, fn_8006B8B0},
    {"VidStr.", 84, fn_8006B860},
    {"Wdgt.", 86, fn_8006B8D8},
    {"WidText.", 87, fn_8006B900},
};
}
