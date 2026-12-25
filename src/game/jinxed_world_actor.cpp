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
void fn_80158BF4(int, int);
void fn_8015938C(CWorldActor*, CActor*);
void DismissCounters__8CGameHUDFv(CActor*, int);
void RemoveRenderGridPlacement__6CActorFv(CActor*);
void CActor__RemoveUpdateGridPlacement(CActor*);
void SetRenderGridPlacement__6CActorFv(CActor*);
void SetUpdateGridPlacement__6CActorFv(CActor*);
void HideLetterBoxBars__8CGameHUD(CActor*);
int x_sprintf__FPcPCce(char*, const char*, ...);
void* x_memcpy__FPvPCvi(void*, const void*, int);
extern const char lbl_80274E40[];  // "Jan 21 2003"
extern const char lbl_80274E4C[];  // "Jan Feb Mar Apr May Jun Jul Aug Sep Oct Nov Dec "
extern const char lbl_80274E80[];  // "%02i"
extern const char lbl_80274E88[];  // "16:36:07"
extern const char lbl_80274E94[];  // "<mmdd>"
extern const char lbl_80274E9C[];  // "<hh:mm>"
extern const char* lbl_802A79D0;   // the version text with its placeholders
extern const char* lbl_802A79D4;   // the debug version text
extern char lbl_8031D018[];        // "mmdd"
extern char lbl_8031D020[];        // "hh:mm"
extern char lbl_8031D02C[];        // the finished version text
}

extern "C" {

// Runs the static initializers of the CMascotSavedGame unit.
void fn_801591C4() { fn_80158BF4(1, 65535); }

// Moves the world actor to a level; creates it on the first call.
CActor* fn_801591F0(CWorldActor* self, CLevel* level) {
    if (self->actor.IsNull()) fn_8015938C(self, new CWorldActorObject(0));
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
CWorldActor::CWorldActor() { exists = 0; }

// 0x80159328
CWorldActor::~CWorldActor() {}

extern "C" {

// The actor itself.
CActor* fn_8015936C(CWorldActor* self) { return self->actor; }

// Replaces the actor. The old one is deleted if no level owns it.
void fn_8015938C(CWorldActor* self, CActor* actor) {
    if (self->actor != actor) {
        if (self->actor.Exists() && !self->actor->level) delete static_cast<CActor*>(self->actor);
        self->actor.link(actor);
        self->exists = actor != 0;
    }
}
}

// The build date as "mmdd" in a static buffer.
static inline const char* BuildDate() {
    const char* date = lbl_80274E40;
    const char* months = lbl_80274E4C;
    char month[5];
    x_strncpy(month, date, 4);
    month[4] = 0;
    const char* found = x_strstr(months, month);
    if (!found) return date;
    x_sprintf__FPcPCce(lbl_8031D018, lbl_80274E80, (found - months) / 4 + 1);
    x_strncpy(lbl_8031D018 + 2, date + 4, 2);
    if (lbl_8031D018[2] == ' ') lbl_8031D018[2] = '0';
    lbl_8031D018[4] = 0;
    return lbl_8031D018;
}
// The build time as "hh:mm" in a static buffer.
static inline const char* BuildTime() {
    x_strcpy(lbl_8031D020, lbl_80274E88);
    lbl_8031D020[5] = 0;
    return lbl_8031D020;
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

// 0x8015944C: the version text, with the build date and time filled in.
extern "C" const char* CJinxedGame__Version(CJinxedGame*) {
    if (*lbl_802A79D4 == 0) return lbl_802A79D4;
    x_strcpy(lbl_8031D02C, lbl_802A79D0);
    Replace(lbl_8031D02C, lbl_80274E94, BuildDate());
    Replace(lbl_8031D02C, lbl_80274E9C, BuildTime());
    return lbl_8031D02C;
}
