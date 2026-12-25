// Vexx (GJXP51) - 0x80162088 - 0x80162398 (size 0x310)
// CVexxCountdownLinkEvent::Apply(CActor*, CActor*, CActor*) const
// (name suggested by the PS2 build)
//
// Built with -mps-float. Owns .rodata 0x8027668C-0x8027673C (the narration strings, 0, 100), so those
// constants must stay literals.

namespace x_std {
class string {
    char* m_data;

public:
    const char* c_str() const { return m_data; }
    int length() const { return ((int*)m_data)[-2]; }
    bool empty() const { return length() == 0; }
};
}

struct CHistoryItem;
struct CPlayer;

struct CSounds {
    char pad0[24];
    CHistoryItem* m_countdown; // 24
};

struct CActor {
    char pad0[88];
    CPlayer* m_player;         // 88
    char pad5C[524 - 92];
    CSounds* m_sounds;         // 524

    CHistoryItem* CountdownSound() const { return m_sounds ? m_sounds->m_countdown : 0; }
};

struct CCountdownTimer {
    char pad0[656];
    float m_duration;  // 656
    float m_remaining; // 660
    char pad298[676 - 664];
    float m_running;   // 676

    bool IsRunning() const { return m_running > 0.0f; }
};

struct CGame;
extern CGame* _g_JinxedGame;

struct CVexxCountdownLinkEvent {
    char pad0[48];
    unsigned int m_flags;  // 48
    char pad34[4];
    float m_seconds;       // 56
    x_std::string m_name;  // 60
    char pad40[8];
    CHistoryItem* m_sound; // 72
};

extern "C" {
void NarrateLink__5CGameFP6CActorPCce(CGame*, CActor*, const char*, ...);
void CVexxCountdownLinkEvent_StartTimer(const CVexxCountdownLinkEvent*, CPlayer*, CActor*);
void Kill__17CCountdownDisplayFPCcPC6CLevel(const char* name, CPlayer*);
CCountdownTimer* Find__17CCountdownDisplayFPCcPC6CLevel(const char* name, CPlayer*);
void SetStartTime__17CCountdownDisplayFf(CCountdownTimer*, float);
void fn_801E7E7C(CCountdownTimer*, float);
void Pause__17CCountdownDisplayFi(CCountdownTimer*, int);
void SetHistoryItem__5CGameFUiiiiiP6CLevel(CGame*, CHistoryItem*, int, int, int, int, int);

void Apply__23CVexxCountdownLinkEventCFP6CActorP6CActorP6CActor(const CVexxCountdownLinkEvent* self, CActor*, CActor*, CActor* actor) {
    CGame* game = _g_JinxedGame;
    CPlayer* player = actor->m_player;

    NarrateLink__5CGameFP6CActorPCce(game, actor, "Countdown");
    if (self->m_flags & 16) {
        NarrateLink__5CGameFP6CActorPCce(game, actor, "Vexx countdown: cancel all");
        Kill__17CCountdownDisplayFPCcPC6CLevel(0, player);
    } else if (self->m_flags & 8) {
        NarrateLink__5CGameFP6CActorPCce(game, actor, "Vexx countdown: cancel '%s'", self->m_name.c_str());
        Kill__17CCountdownDisplayFPCcPC6CLevel(self->m_name.empty() ? 0 : self->m_name.c_str(), player);
    }
    if (self->m_flags & 1) {
        NarrateLink__5CGameFP6CActorPCce(game, actor, "Vexx countdown: start '%s' %fs", self->m_name.c_str(), self->m_seconds);
        Kill__17CCountdownDisplayFPCcPC6CLevel(self->m_name.c_str(), player);
        CVexxCountdownLinkEvent_StartTimer(self, player, actor);
    }
    if (self->m_flags & 2) {
        NarrateLink__5CGameFP6CActorPCce(game, actor, "Vexx countdown: restart '%s' %fs", self->m_name.c_str(), self->m_seconds);
        CCountdownTimer* timer = Find__17CCountdownDisplayFPCcPC6CLevel(self->m_name.c_str(), player);
        if (timer == 0) {
            CVexxCountdownLinkEvent_StartTimer(self, player, actor);
        } else {
            float seconds = self->m_seconds == 0.0f ? timer->m_duration : self->m_seconds;
            SetStartTime__17CCountdownDisplayFf(timer, seconds);
            if (timer->IsRunning()) {
                fn_801E7E7C(timer, seconds);
            } else {
                fn_801E7E7C(timer, 0.0f);
            }
        }
    }
    if (self->m_flags & 4) {
        NarrateLink__5CGameFP6CActorPCce(game, actor, "Vexx countdown: add '%s' %fs", self->m_name.c_str(), self->m_seconds);
        CCountdownTimer* timer = Find__17CCountdownDisplayFPCcPC6CLevel(self->m_name.c_str(), player);
        if (timer) {
            float seconds = timer->m_remaining + self->m_seconds;
            if (timer->m_duration != 0.0f && seconds > timer->m_duration) {
                seconds = timer->m_duration;
            }
            fn_801E7E7C(timer, seconds);
        }
    }
    if (self->m_flags & 32) {
        CCountdownTimer* timer = Find__17CCountdownDisplayFPCcPC6CLevel(self->m_name.c_str(), player);
        if (timer) {
            Pause__17CCountdownDisplayFi(timer, 1);
        }
    }
    if (self->m_flags & 64) {
        CCountdownTimer* timer = Find__17CCountdownDisplayFPCcPC6CLevel(self->m_name.c_str(), player);
        if (timer) {
            Pause__17CCountdownDisplayFi(timer, 0);
        }
    }
    if (self->m_flags & 128) {
        CCountdownTimer* timer = Find__17CCountdownDisplayFPCcPC6CLevel(self->m_name.c_str(), player);
        if (timer) {
            CHistoryItem* sound = self->m_sound;
            if (sound == 0) {
                sound = actor->CountdownSound();
            }
            int percent = (int)(timer->m_remaining * 100.0f);
            if (sound) {
                SetHistoryItem__5CGameFUiiiiiP6CLevel(game, sound, percent, 0, 0, 1, 0);
            }
        }
    }
}
}
