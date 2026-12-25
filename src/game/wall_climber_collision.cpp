// Vexx (GJXP51) - Countdown display: end events and list; wall climber: collision
// Range: 0x801E8308 - 0x801E87E0 (1240 bytes, 9 functions)
// Built with -mps-float.
#include "game/countdown_display.hpp"

extern "C" {
// The strings belong to countdown_display, the same original file.
extern const char lbl_80287428[];       // "Countdown '%s' expired"
extern const char lbl_80287440[];       // "Countup '%s' expired"

inline void EndCountdown(CCountdownDisplay* self) {
    float time = self->time;
    NarrateLink__5CGameFP6CActorPCce(_g_Game, 0, lbl_80287428, self->name.data);
    if (self->owner.IsSet())
        self->owner->HandleEvent(49, 0, self->name.data);
    if (self->time == time)
        self->state = 2;
}
inline void EndCountup(CCountdownDisplay* self) {
    float time = self->time;
    NarrateLink__5CGameFP6CActorPCce(_g_Game, 0, lbl_80287440, self->name.data);
    if (self->owner.IsSet())
        self->owner->HandleEvent(49, 0, self->name.data);
    if (self->time == time)
        self->state = 2;
}

// 0x801E8308 (176 bytes)
void HandleCountdownExpiration__17CCountdownDisplayFv(CCountdownDisplay* self) {
    EndCountdown(self);
}

// 0x801E83B8 (176 bytes)
void HandleCountupExpiration__17CCountdownDisplayFv(CCountdownDisplay* self) {
    EndCountup(self);
}

// 0x801E8468 (88 bytes)
void AddToGlobalList__17CCountdownDisplayFP17CCountdownDisplay(CCountdownDisplay* self) {
    if (!m_AllCountdowns__17CCountdownDisplay)
        m_AllCountdowns__17CCountdownDisplay = new CCountdownList(Allocator());
    m_AllCountdowns__17CCountdownDisplay->Add(self);
}

// 0x801E84C0 (156 bytes)
CCountdownDisplay* Find__17CCountdownDisplayFPCcPC6CLevel(const char* name, const CLevel* level) {
    CCountdownDisplay* found = 0;
    if (m_AllCountdowns__17CCountdownDisplay) {
        for (CCountdownDisplay** item = m_AllCountdowns__17CCountdownDisplay->first; !found && item != m_AllCountdowns__17CCountdownDisplay->last; ++item) {
            CCountdownDisplay* display = *item;
            if (display->level == level && x_stricmp__FPCcT0(name, display->name.data) == 0)
                found = display;
        }
    }
    return found;
}

void RemoveFromGlobalList__17CCountdownDisplayFP17CCountdownDisplay(CCountdownDisplay*);
// 0x801E855C (220 bytes)
void Kill__17CCountdownDisplayFPCcPC6CLevel(const char* name, const CLevel* level) {
    if (m_AllCountdowns__17CCountdownDisplay) {
        CCountdownDisplay** item = m_AllCountdowns__17CCountdownDisplay->first;
        const bool all = name == 0;
        while (item != m_AllCountdowns__17CCountdownDisplay->last) {
            CCountdownDisplay* display = *item;
            bool wanted = false;
            if (display->level == level && (all || x_stricmp__FPCcT0(name, display->name.data) == 0))
                wanted = true;
            if (wanted) {
                display->state = 2;
                item = m_AllCountdowns__17CCountdownDisplay->Erase(item);
            } else {
                ++item;
            }
        }
        RemoveFromGlobalList__17CCountdownDisplayFP17CCountdownDisplay(0);
    }
}

// 0x801E8638 (140 bytes)
void RemoveFromGlobalList__17CCountdownDisplayFP17CCountdownDisplay(CCountdownDisplay* self) {
    RemoveFromList(self);
}

// 0x801E86C4 (8 bytes)
void SetStartTime__17CCountdownDisplayFf(CCountdownDisplay* self, float startTime) {
    self->startTime = startTime;
}

// 0x801E86CC (8 bytes)
void Pause__17CCountdownDisplayFi(CCountdownDisplay* self, int isPaused) {
    self->isPaused = isPaused;
}

// 0x801E86D4 (268 bytes)
void sym_CWallClimber_SetCollision(CWallClimber* self, const CCollision& hit) {
    self->actor.Link(hit.m_target);
    if (self->actor.IsSet()) {
        self->position = self->actor->LocalPosition(hit.m_contact.m_touchPoint);
        self->normal = self->actor->UnscaledLocalDirection(hit.m_contact.m_normal);
        self->faceNormal = self->actor->UnscaledLocalDirection(hit.FaceNormal());
    }
}
}
