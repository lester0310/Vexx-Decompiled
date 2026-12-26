// Vexx (GJXP51) - the world actor holder of CJinxedGame, and CJinxedGame::Version
// Range: 0x801591C4 - 0x80159658 (1172 bytes, 7 functions)

#define GAME_WORLD_ACTOR_DEFINED
#include "game/jinxed_actor.hpp"
#include "game/jinxed_game.hpp"
#include "game/x_string.hpp"

// The actor that belongs to the game and moves from level to level (the game HUD).
class CWorldActorObject : public CActor {
public:
    char unknown616[64];
    CWorldActorObject(const char* name);
};
class CWorldActor {
public:
    safe_ptr<CActor> actor;
    int exists;  // 12
    CWorldActor();
    ~CWorldActor();
};

extern "C" {
void __sinit_MascotSavedGame_cpp(int, int);
void WorldActor_Set__FPvP6CActor(CWorldActor*, CActor*);
void DismissCounters__8CGameHUDFv(CActor*, int);
void RemoveRenderGridPlacement__6CActorFv(CActor*);
void CActor__RemoveUpdateGridPlacement(CActor*);
void SetRenderGridPlacement__6CActorFv(CActor*);
void SetUpdateGridPlacement__6CActorFv(CActor*);
void HideLetterBoxBars__8CGameHUD(CActor*);
int x_sprintf__FPcPCce(char*, const char*, ...);
void* x_memcpy__FPvPCvi(void*, const void*, int);
extern const char text_80274E40[] __asm__("lbl_80274E40");
extern const char text_80274E4C[] __asm__("lbl_80274E4C");
extern const char text_80274E80[] __asm__("lbl_80274E80");
extern const char text_80274E88[] __asm__("lbl_80274E88");
extern const char lbl_80274E14[], lbl_80274E28[];
const char* VersionText = lbl_80274E14;   // the version text with its placeholders
const char* TracerText = lbl_80274E28;   // the debug version text
char s_VersionDate[8];        // "mmdd"
char s_VersionTime[12];        // "hh:mm"
char s_VersionText[56];        // the finished version text
}

extern "C" {

// Runs the static initializers of the CMascotSavedGame unit.
void _GLOBAL__I_MascotSavedGame_cpp() { __sinit_MascotSavedGame_cpp(1, 65535); }

// Moves the world actor to a level; creates it on the first call.
// Name INFERRED (not recovered): describes what the code does.
CActor* WorldActor_MoveToLevel__FPvP6CLevel(CWorldActor* self, CLevel* level) {
    if (self->actor.IsNull()) WorldActor_Set__FPvP6CActor(self, new CWorldActorObject(0));
    CLevel* oldLevel = self->actor->level;
    if (oldLevel && oldLevel != level) RemoveActor__6CLevelFP6CActor(oldLevel, self->actor);
    if (level && self->actor->level != level) {
        CActor& actor = *self->actor;
        RemoveRenderGridPlacement__6CActorFv(&actor);
        CActor__RemoveUpdateGridPlacement(&actor);
        AddActor__6CLevelFP6CActorP6CActor(level, self->actor, 0);
        SetRenderGridPlacement__6CActorFv(&actor);
        SetUpdateGridPlacement__6CActorFv(&actor);
        HideLetterBoxBars__8CGameHUD(&actor);
    }
    DismissCounters__8CGameHUDFv(self->actor.get(), 1);
    return self->actor;
}
}

// 0x801592F0
// Name INFERRED (not recovered): describes what the code does.
CWorldActor::CWorldActor() { exists = 0; }

// 0x80159328
// Name INFERRED (not recovered): describes what the code does.
CWorldActor::~CWorldActor() {}

extern "C" {

// The actor itself.
// Name INFERRED (not recovered): describes what the code does.
CActor* WorldActor_Get__FPv(CWorldActor* self) { return self->actor; }

// Replaces the actor. The old one is deleted if no level owns it.
// Name INFERRED (not recovered): describes what the code does.
void WorldActor_Set__FPvP6CActor(CWorldActor* self, CActor* actor) {
    if (self->actor != actor) {
        if (self->actor.Exists() && !self->actor->level) delete static_cast<CActor*>(self->actor);
        self->actor.link(actor);
        self->exists = actor != 0;
    }
}
}

// The build date as "mmdd" in a static buffer.
static inline const char* BuildDate() {
    const char* date = text_80274E40;
    const char* months = text_80274E4C;
    char month[5];
    x_strncpy(month, date, 4);
    month[4] = 0;
    const char* found = x_strstr(months, month);
    if (!found) return date;
    x_sprintf__FPcPCce(s_VersionDate, text_80274E80, (found - months) / 4 + 1);
    x_strncpy(s_VersionDate + 2, date + 4, 2);
    if (s_VersionDate[2] == ' ') s_VersionDate[2] = '0';
    s_VersionDate[4] = 0;
    return s_VersionDate;
}
// The build time as "hh:mm" in a static buffer.
static inline const char* BuildTime() {
    x_strcpy(s_VersionTime, text_80274E88);
    s_VersionTime[5] = 0;
    return s_VersionTime;
}
// Replaces the first `from` in a text by `to`.
static inline void Replace(char* text, const char* from, const char* to) {
    char* found = const_cast<char*>(x_strstr(text, from));
    if (found) {
        int fromLength = x_strlen(from);
        int toLength = x_strlen(to);
        int size = x_strlen(text) - (found - text) + 1;
        x_memcpy__FPvPCvi(found, found + fromLength, size);
        x_memcpy__FPvPCvi(found + toLength, found, size);
        x_memcpy__FPvPCvi(found, to, toLength);
    }
}

extern "C" {
extern const char lbl_80274DA4[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_80274DD0[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_80274DEC[] = "Filename not saved in release builds.";
extern const char lbl_80274E14[] = "vexx.<mmdd>.<hh:mm>";
extern const char lbl_80274E28[] = "XXxxxxxx\001\002\003\004\005\006\007\010\t\nChuck";  // INFERRED: the mark of a tool that writes the version
extern const char lbl_80274E40[] = "Jan 21 2003";
extern const char lbl_80274E4C[] = "Jan Feb Mar Apr May Jun Jul Aug Sep Oct Nov Dec ";
extern const char lbl_80274E80[] = "%02i";
extern const char lbl_80274E88[] = "16:36:07";
}

// 0x8015944C: the version text, with the build date and time filled in.
extern "C" const char* CJinxedGame__Version(CJinxedGame*) {
    if (*TracerText == 0) return TracerText;
    x_strcpy(s_VersionText, VersionText);
    Replace(s_VersionText, "<mmdd>", BuildDate());
    Replace(s_VersionText, "<hh:mm>", BuildTime());
    return s_VersionText;
}

// Strings of the inline functions in x_debug.hpp, not used in this build
extern "C" {
extern const char lbl_80274EA4[] = "Blocking on an async load for CRC=%x.\n";
}
