// Makes a link event of this game from its name in a level file. It stands right before GameEvents.cpp and has its own copies of the header
// texts, so it was a file of its own. The name of that file is not known. Owns .rodata 0x80275E08-0x80275EE8.
#include "game/creature_respawner.hpp"
#include "game/player.hpp"
#include "game/game_events.hpp"

// Texts of a debug header that every file has. Nothing reads them here.
extern const char lbl_80275E08[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_80275E34[] = "OS HALTED in DebugHalt()\n";

extern "C" int x_stricmp__FPCcT0(const char*, const char*);

class CGameEvent {
public:
    static CLinkEvent* CreateLinkEvent(const char* name);
};

// 0x801600E0 (860 bytes). Returns 0 for a name that is not of this game; the engine has its own events.
CLinkEvent* CGameEvent::CreateLinkEvent(const char* name) {
    CLinkEvent* event = 0;
    if (x_stricmp__FPCcT0(name, "jatd") == 0) {
        event = new CLinkEventToApplyJinxAttackDamage;
        event->SetType(88);
    } else if (x_stricmp__FPCcT0(name, "jimpulse") == 0) {
        event = new CLinkEventToApplyJinxImpulse;
        event->SetType(89);
    } else if (x_stricmp__FPCcT0(name, "jmsg") == 0) {
        event = new CLinkEventToDisplayJinxMessage;
        event->SetType(90);
    } else if (x_stricmp__FPCcT0(name, "jacl") == 0) {
        event = new CLinkEventToLockoutJinxAirControl;
        event->SetType(91);
    } else if (x_stricmp__FPCcT0(name, "jhud") == 0) {
        event = new CHudLinkEvent;
        event->SetType(99);
    } else if (x_stricmp__FPCcT0(name, "jnote") == 0) {
        event = new CJinxNotificationLinkEvent;
        event->SetType(93);
    } else if (x_stricmp__FPCcT0(name, "jscase") == 0) {
        event = new CSpecialCaseLinkEvent;
        event->SetType(92);
    } else if (x_stricmp__FPCcT0(name, "jtimer") == 0) {
        event = new CVexxTimerLinkEvent;
        event->SetType(94);
    } else if (x_stricmp__FPCcT0(name, "jcnstr") == 0) {
        event = new CVexxConstraintLinkEvent;
        event->SetType(95);
    } else if (x_stricmp__FPCcT0(name, "jfeat") == 0) {
        event = new CVexxFeaturesLinkEvent;
        event->SetType(96);
    } else if (x_stricmp__FPCcT0(name, "jcntdwn.") == 0) {
        event = new CVexxCountdownLinkEvent;
        event->SetType(97);
    } else if (x_stricmp__FPCcT0(name, "jcrespawn.") == 0) {
        event = new CRespawnGameLinkEvent;
        event->SetType(98);
    } else if (x_stricmp__FPCcT0(name, "XBOX:DASH") == 0) {
        event = new CLinkEventXBOXDashboard;
        event->SetType(100);
    } else if (x_stricmp__FPCcT0(name, "jlspawn") == 0) {
        event = new CSpawnOnLevelReloadLinkEvent;
        event->SetType(101);
    } else if (x_stricmp__FPCcT0(name, "vcsh") == 0) {
        event = new CLinkEventToCheckSavedHearts;
        event->SetType(102);
    } else if (x_stricmp__FPCcT0(name, "jcmd") == 0) {
        event = new CCommandLinkEvent;
        event->SetType(103);
    } else if (x_stricmp__FPCcT0(name, "jlvl") == 0) {
        event = new CVexxLevelEvent;
        event->SetType(104);
    }
    return event;
}
