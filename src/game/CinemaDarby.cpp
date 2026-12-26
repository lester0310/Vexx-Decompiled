// Vexx (GJXP51) - CSynchronized, CCinemaDarby and CAutoAdmin: actors that wait for sounds, in the scenes with Darby
// INFERRED: the file name, from the class. The names of the classes are those of the actor types in the table of JinxedGame.cpp.
// Range: 0x801E5B20 - 0x801E610C.
#include "game/creature_helper_types.hpp"

class CSound;

extern "C" {
CLevel* TopmostLevel__5CGameCFUiii(CGame*, unsigned int, int, int);
CSound* FindLoadedSound__7CSoundsCFi(CSounds*, int kind);
int AAA_GetStreamPosition__FP13AudioInstance(void*, void*);
extern CGame* _g_Game;
void __t8safe_ptr1Z6CActor(ActorRef*);
// The method tables that the compiler makes in this file. The makers have the constructors written out: a constructor in the class leaves a copy of
// itself here, which the original linker removed.
extern const void* const kSynchronizedTable[] __asm__("_vt.13CSynchronized");
extern const void* const kCinemaDarbyTable[] __asm__("_vt.12CCinemaDarby");
extern const void* const kAutoAdminTable[] __asm__("_vt.10CAutoAdmin");
extern const char text_80286FEC[] __asm__("lbl_80286FEC");
}

CSynchronized::~CSynchronized() {}

// Port: use `return new CSynchronized(name, className, geometryFileName);` with the constructor : CActor(name, className, geometryFileName) { Initialize(); }
CActor* CSynchronized::Make(const char* name, const char* className, const char* geometryFileName) {
    CSynchronized* self = static_cast<CSynchronized*>(operator new(sizeof(CSynchronized)));
    __ct__6CActorFPCcPCcPCc_800BA2D4(self, name, className, geometryFileName);
    SetMethodTable(self, kSynchronizedTable);
    __t8safe_ptr1Z6CActor(&self->m_source);
    self->Initialize();
    return self;
}

void CSynchronized::Initialize() { m_isPlaying = 0; }

int CSynchronized::SetMode(int id, int option) { return CActor::SetMode(id, option); }

int CSynchronized::ParseProperty(CTextFileParser& parser) { return ParseOwnOrActorProperty(this, parser, m_MemberProperties); }

// INFERRED: the names
class CSound {
public:
    char unknown0[20];
    void* m_stream;  // 20
};
static inline void* StreamOf(CSounds* sounds, int kind) {
    CSound* sound = sounds ? FindLoadedSound__7CSoundsCFi(sounds, kind) : 0;
    return sound ? sound->m_stream : 0;
}
static inline bool IsEmpty(const ActorRef& ref) { return reinterpret_cast<void* const*>(&ref)[2] == 0; }

extern "C" {
extern const char lbl_80286F48[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_80286F74[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_80286F90[] = "Filename not saved in release builds.";
extern const float lbl_80286FB8 = 0.0f;
}

const CProperty CSynchronized::m_MemberProperties[] = {
    {0, 0, 0, 0},
};
const CProperty CCinemaDarby::m_MemberProperties[] = {
    {0, 0, 0, 0},
};
const CProperty CAutoAdmin::m_MemberProperties[] = {
    {0, 0, 0, 0},
};

extern "C" {
extern const char lbl_80286FEC[] = "DarbyHead";
extern const char lbl_80286FF8[] = "Blocking on an async load for CRC=%x.\n";
}

// 0x801E5C70: the time stands still while the sound plays.
void CSynchronized::Update(float time) {
    ActorRef* source = &m_source;
    CSounds* sounds;
    if (IsEmpty(*source))
        sounds = 0;
    else
        sounds = (*source)->m_sounds.Get();
    CSound* sound = sounds ? FindLoadedSound__7CSoundsCFi(sounds, 5) : 0;
    int advances = 0;
    if (m_isPlaying) {
        void* stream = sound ? sound->m_stream : 0;
        unsigned int state[4];
        if (stream && !AAA_GetStreamPosition__FP13AudioInstance(stream, state)) {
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

CCinemaDarby::~CCinemaDarby() {}

// Port: use `return new CCinemaDarby(name, className, geometryFileName);` with the constructor : CActor(name, className, geometryFileName) { Initialize(); }
CActor* CCinemaDarby::Make(const char* name, const char* className, const char* geometryFileName) {
    CCinemaDarby* self = static_cast<CCinemaDarby*>(operator new(sizeof(CCinemaDarby)));
    __ct__6CActorFPCcPCcPCc_800BA2D4(self, name, className, geometryFileName);
    SetMethodTable(self, kCinemaDarbyTable);
    self->Initialize();
    return self;
}

void CCinemaDarby::Initialize() { m_isPlaying = 0; }

int CCinemaDarby::SetMode(int id, int option) { return CActor::SetMode(id, option); }

int CCinemaDarby::ParseProperty(CTextFileParser& parser) { return ParseOwnOrActorProperty(this, parser, m_MemberProperties); }

void CCinemaDarby::Update(float time) {
    int advances = 0;
    if (m_isPlaying) {
        void* stream = StreamOf(m_sounds.Get(), 5);
        unsigned int state[4];
        if (stream && !AAA_GetStreamPosition__FP13AudioInstance(stream, state)) {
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

void CCinemaDarby::HandlePlayedSound(const CSoundInfo& sound, int kind, int count, int isEnabled) {
    if (kind == 5)
        m_isPlaying = 1;
    CActor::HandlePlayedSound(sound, kind, count, isEnabled);
}

// Name INFERRED (not recovered): describes what the code does.
CAutoAdmin::~CAutoAdmin() {}

// Port: use `return new CAutoAdmin(name, className, geometryFileName);` with the constructor : CActor(name, className, geometryFileName) { Initialize(); }
CActor* CAutoAdmin::Make(const char* name, const char* className, const char* geometryFileName) {
    CAutoAdmin* self = static_cast<CAutoAdmin*>(operator new(sizeof(CAutoAdmin)));
    __ct__6CActorFPCcPCcPCc_800BA2D4(self, name, className, geometryFileName);
    SetMethodTable(self, kAutoAdminTable);
    self->Initialize();
    return self;
}

void CAutoAdmin::Initialize() {}

int CAutoAdmin::ParseProperty(CTextFileParser& parser) { return ParseOwnOrActorProperty(this, parser, m_MemberProperties); }

// 0x801E6074: the follower of the sounds waits for this one.
void CAutoAdmin::HandlePlayedSound(const CSoundInfo& sound, int kind, int count, int isEnabled) {
    CActor::HandlePlayedSound(sound, kind, count, isEnabled);
    if (kind == 5) {
        CLevel* level = TopmostLevel__5CGameCFUiii(_g_Game, 2, 0, 0);
        CSynchronized* follower;
        if (level) {
            CActor* found;
            FirstActorByName__10CActorTreeCFPCc(&found, ActorTreeOf(level), text_80286FEC);
            follower = static_cast<CSynchronized*>(found);
        } else {
            follower = 0;
        }
        if (follower) {
            follower->m_source.Link(this);
            follower->m_isPlaying = 1;
        }
    }
}
