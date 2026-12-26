// Vexx (GJXP51) - CTracker, CAutoAdmin, CPlayerProxy and the follower of the sounds: small actors that wait for sounds
// INFERRED: the file name, from the class.
// Range: 0x801E5B20 - 0x801E610C.
#include "game/creature_helper_types.hpp"

class CSound;

extern "C" {
CLevel* TopmostLevel__5CGameCFUiii(CGame*, unsigned int, int, int);
CSound* fn_80081104(CSounds*, int kind);
void SetMode__6CActorFii(CActor*);
int fn_8013B95C(void*, void*);
extern CGame* _g_Game;
extern const void* const lbl_802CF898[];  // CSoundFollower
extern const void* const __vt__8CTracker[];  // CTracker
extern const void* const lbl_802CF268[];  // CPlayerProxy
extern const CProperty lbl_80286FBC[];
extern const CProperty m_MemberProperties__8CTracker[];
extern const CProperty lbl_80286FDC[];
extern const char text_80286FEC[] __asm__("lbl_80286FEC");

void __t8safe_ptr1Z6CActor(ActorRef*);
void destroy_actor_ptr(ActorRef*, int);

// 0x801E5B20: the destructor of CSoundFollower
void fn_801E5B20(CSoundFollower* self, int flags) {
    SetMethodTable(self, lbl_802CF898);
    destroy_actor_ptr(&self->m_source, 2);
    __dt__6CActorFv(self, flags);
}

// 0x801E5B70: Make
CSoundFollower* fn_801E5B70(const char* name, const char* className, const char* geometryFileName) {
    CSoundFollower* self = static_cast<CSoundFollower*>(operator new(632));
    __ct__6CActorFPCcPCcPCc_800BA2D4(self, name, className, geometryFileName);
    SetMethodTable(self, lbl_802CF898);
    __t8safe_ptr1Z6CActor(&self->m_source);
    self->fn_801E5BDC();
    return self;
}
}

// 0x801E5BDC
void CSoundFollower::fn_801E5BDC() {
    m_isPlaying = 0;
}

// 0x801E5BE8: slot 78 of the method table, SetMode. Gives its arguments on.
extern "C" void fn_801E5BE8(CActor* self) {
    SetMode__6CActorFii(self);
}

int CSoundFollower::fn_801E5C08(CTextFileParser& parser) { return ParseOwnOrActorProperty(this, parser, lbl_80286FBC); }

// INFERRED: the names
class CSound {
public:
    char unknown0[20];
    void* m_stream;  // 20
};
static inline void* StreamOf(CSounds* sounds, int kind) {
    CSound* sound = sounds ? fn_80081104(sounds, kind) : 0;
    return sound ? sound->m_stream : 0;
}
static inline bool IsEmpty(const ActorRef& ref) { return reinterpret_cast<void* const*>(&ref)[2] == 0; }

extern "C" {
extern const char lbl_80286F48[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_80286F74[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_80286F90[] = "Filename not saved in release builds.";
extern const float lbl_80286FB8 = 0.0f;
extern const CProperty lbl_80286FBC[] = {
    {0, 0, 0, 0},
};
extern const CProperty m_MemberProperties__8CTracker[] = {
    {0, 0, 0, 0},
};
extern const CProperty lbl_80286FDC[] = {
    {0, 0, 0, 0},
};
extern const char lbl_80286FEC[] = "DarbyHead";
extern const char lbl_80286FF8[] = "Blocking on an async load for CRC=%x.\n";
}

// 0x801E5C70: the time stands still while the sound plays.
void CSoundFollower::fn_801E5C70(float time) {
    ActorRef* source = &m_source;
    CSounds* sounds;
    if (IsEmpty(*source))
        sounds = 0;
    else
        sounds = (*source)->m_sounds.Get();
    CSound* sound = sounds ? fn_80081104(sounds, 5) : 0;
    int advances = 0;
    if (m_isPlaying) {
        void* stream = sound ? sound->m_stream : 0;
        unsigned int state[4];
        if (stream && !fn_8013B95C(stream, state)) {
            m_isPlaying = 0;
            advances = 1;
        }
        if (!advances)
            CActor::Update(0.001f);
    } else {
        advances = 1;
    }
    if (advances)
        CActor::Update(time);
}

extern "C" {
void __dt__8CTrackerFv(CTracker* self, int flags) {
    SetMethodTable(self, __vt__8CTracker);
    __dt__6CActorFv(self, flags);
}

// 0x801E5D84: Make
CTracker* __8CTracker(const char* name, const char* className, const char* geometryFileName) {
    CTracker* self = static_cast<CTracker*>(operator new(624));
    __ct__6CActorFPCcPCcPCc_800BA2D4(self, name, className, geometryFileName);
    SetMethodTable(self, __vt__8CTracker);
    self->Initialize();
    return self;
}
}

// 0x801E5DE8
void CTracker::Initialize() {
    m_isPlaying = 0;
}

// 0x801E5DF4: slot 78, as above
extern "C" void fn_801E5DF4(CActor* self) {
    SetMode__6CActorFii(self);
}

int CTracker::ParseProperty(CTextFileParser& parser) { return ParseOwnOrActorProperty(this, parser, m_MemberProperties__8CTracker); }

void CTracker::Update(float time) {
    int advances = 0;
    if (m_isPlaying) {
        void* stream = StreamOf(m_sounds.Get(), 5);
        unsigned int state[4];
        if (stream && !fn_8013B95C(stream, state)) {
            m_isPlaying = 0;
            advances = 1;
        }
        if (!advances)
            CActor::Update(0.001f);
    } else {
        advances = 1;
    }
    if (advances)
        CActor::Update(time);
}

void CTracker::fn_801E5F44(const CSoundInfo& sound, int kind, int count, int isEnabled) {
    if (kind == 5)
        m_isPlaying = 1;
    CActor::HandlePlayedSound(sound, kind, count, isEnabled);
}

extern "C" {
// Name INFERRED (not recovered): describes what the code does.
void __dt__10CAutoAdminFv(CPlayerProxy* self, int flags) {
    SetMethodTable(self, lbl_802CF268);
    __dt__6CActorFv(self, flags);
}

// 0x801E5FA4: Make
CPlayerProxy* __12CPlayerProxy(const char* name, const char* className, const char* geometryFileName) {
    CPlayerProxy* self = static_cast<CPlayerProxy*>(operator new(616));
    __ct__6CActorFPCcPCcPCc_800BA2D4(self, name, className, geometryFileName);
    SetMethodTable(self, lbl_802CF268);
    self->Initialize();
    return self;
}
}

// 0x801E6008
void CPlayerProxy::Initialize() {}

// 0x801E600C
int CPlayerProxy::fn_801E600C(CTextFileParser& parser) { return ParseOwnOrActorProperty(this, parser, lbl_80286FDC); }

// 0x801E6074: the follower of the sounds waits for this one.
void CPlayerProxy::fn_801E6074(const CSoundInfo& sound, int kind, int count, int isEnabled) {
    CActor::HandlePlayedSound(sound, kind, count, isEnabled);
    if (kind == 5) {
        CLevel* level = TopmostLevel__5CGameCFUiii(_g_Game, 2, 0, 0);
        CSoundFollower* follower;
        if (level) {
            CActor* found;
            FirstActorByName__10CActorTreeCFPCc(&found, ActorTreeOf(level), text_80286FEC);
            follower = static_cast<CSoundFollower*>(found);
        } else {
            follower = 0;
        }
        if (follower) {
            follower->m_source.Link(this);
            follower->m_isPlaying = 1;
        }
    }
}
