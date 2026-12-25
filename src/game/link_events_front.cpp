// Vexx (GJXP51) - link events, first part: timer, sound, mode, counter, time of day, channel
// Range: 0x800614B8 - 0x80063790 (10 functions). Owns .rodata 0x8025D470-0x8025DFB8; the order of the constants must stay.
#include "game/link_event_parameters_types.hpp"

extern "C" {
// Strings and parameter tables of all link events, in the order of retail. Most of them are read by the later parts of the original file: scene_particles_link_events_suite,
// link_events_tail and link_events_part2. The first three are strings of the shared headers.
extern const char lbl_8025D470[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_8025D49C[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_8025D4B8[] = "Filename not saved in release builds.";
extern const char lbl_8025D4E0[] = "";
extern const char lbl_8025D4E4[] = "Special level name %s was specified but there was no fingered level.";
extern const char lbl_8025D52C[] = "P1F";
extern const CProperty m_MemberProperties__24CLinkEventToCallFunction[] = {
    {lbl_8025D52C, 13, 60, 0}, {0, 0, 0, 0},
};
extern const char lbl_8025D550[] = "F";
extern const CProperty lbl_8025D554[] = {
    {lbl_8025D550, 4, 44, 0}, {0, 0, 0, 0},
};
extern const char lbl_8025D574[] = "Remove";
extern const char lbl_8025D57C[] = "You must not remove a portal from a level: %s";
extern const char lbl_8025D5AC[] = "Remove (particle)";
extern const char lbl_8025D5C0[] = "Introduce from %s";
extern const char lbl_8025D5D4[] = "Start timer: %6.3fS";
extern const char lbl_8025D5E8[] = "Stop timer";
extern const char lbl_8025D5F4[] = "A";
extern const char lbl_8025D5F8[] = "T";
extern const CProperty m_MemberProperties__15CTimerLinkEvent[] = {
    {lbl_8025D5F4, 14, 44, 0}, {lbl_8025D5F8, 13, 48, 0}, {0, 0, 0, 0},
};
}

extern "C" {
struct ViewStatus;
ViewStatus* Player__6CLevelCFi(const CLevel*, int);

// 0x800614B8 (420 bytes): Apply__15CTimerLinkEventCFP6CActorP6CActorP6CActor
struct CLinkEventToSetTimer : CLinkEvent {
    int action;                     // 0x2C
    float seconds;                  // 0x30
};

static inline float RemainingTime(const CauseTarget* actor) { return actor->timer ? actor->timer->remaining : 0.0f; }

// CTimerLinkEvent::Apply
void Apply__15CTimerLinkEventCFP6CActorP6CActorP6CActor(const CLinkEventToSetTimer* self, CActor*, CActor*, CActor* target) {
    const CauseTarget* actor = reinterpret_cast<const CauseTarget*>(target);
    const float shortest = 0.0001f;     // `float(...)` below gives each call its own copy, as in retail
    float current = RemainingTime(actor);
    float seconds = current;
    switch (self->action) {
    case 0:
        seconds = max__H1Zf_5x_stdRCX01T1_RCX01(self->seconds, float(shortest));
        NarrateLink__5CGameFP6CActorPCce(_g_Game, target, "Timer set-> %6.2f", seconds);
        break;
    case 1:
        seconds = 0.0f;
        NarrateLink__5CGameFP6CActorPCce(_g_Game, target, "Timer reset-> %6.2f", seconds);
        break;
    case 2:
        seconds += self->seconds;
        NarrateLink__5CGameFP6CActorPCce(_g_Game, target, "Timer add-> %6.2f", seconds);
        break;
    case 3:
        seconds = max__H1Zf_5x_stdRCX01T1_RCX01(seconds - self->seconds, float(shortest));
        NarrateLink__5CGameFP6CActorPCce(_g_Game, target, "Timer sub.-> %6.2f", seconds);
        break;
    case 4:
        seconds = max__H1Zf_5x_stdRCX01T1_RCX01(current, self->seconds);
        NarrateLink__5CGameFP6CActorPCce(_g_Game, target, "Timer at least-> %6.2f", seconds);
        break;
    case 5:
        seconds = fn_0x8022DBB4(current, self->seconds);
        NarrateLink__5CGameFP6CActorPCce(_g_Game, target, "Timer at most-> %6.2f", seconds);
        break;
    }
    SetTimer__6CActorFf(target, seconds);
}
}

extern "C" {
extern const CProperty m_MemberProperties__20CLinkEventToActivate[] = {
    {lbl_8025D5F8, 13, 48, 0}, {lbl_8025D550, 4, 52, 0}, {0, 0, 0, 0},
};
extern const char lbl_8025D6E4[] = "Hide event has 'continue with pending events' flag - this is no longer supported.";
extern const char lbl_8025D738[] = "Unhide";
extern const char lbl_8025D740[] = "Hide";
extern const char lbl_8025D748[] = "Visible on";
extern const char lbl_8025D754[] = "Visible off";
extern const char lbl_8025D760[] = "Collision on";
extern const char lbl_8025D770[] = "Collision off";
extern const char lbl_8025D780[] = "On";
extern const char lbl_8025D784[] = "Off";
extern const char lbl_8025D788[] = "Reset";
extern const char lbl_8025D790[] = "Play animation %i";
extern const char lbl_8025D7A4[] = "Animation";
}

extern "C" {
// 0x8006165C (212 bytes): __ct__21CLinkEventToPlaySoundFv
// A sound: what to play, where, and which properties to change.
struct CSoundLinkEvent : CLinkEvent {
    unsigned int placement;         // 0x2C
    unsigned int actions;           // 0x30
    int slot;                       // 0x34: 0 selects the sound by its description
    int owner;                      // 0x38: 0 the target, 1 the level, 2 the game
    float fadeIn;                   // 0x3C
    float fadeOut;                  // 0x40
    float volume;                   // 0x44
    float pitch;                    // 0x48
    float pan;                      // 0x4C
    int volumeMode;                 // 0x50
    int pitchMode;                  // 0x54
    int panMode;                    // 0x58
    LinkString hotPoint;            // 0x5C
    vector3 offset;             // 0x60
    int distance;                   // 0x6C
    SoundInfo sound;                // 0x70
};
extern const char __vt__21CLinkEventToPlaySound[];

static inline void SetVector(vector3& v, float x, float y, float z) {
    v.x = x;
    v.y = y;
    v.z = z;
}

void* __ct__21CLinkEventToPlaySoundFv(void* memory) {
    CSoundLinkEvent* self = static_cast<CSoundLinkEvent*>(memory);
    __ct__10CLinkEventFv(static_cast<char*>(memory));
    char* empty = m_EmptyData__Q25x_std6string;
    self->vtable = __vt__21CLinkEventToPlaySound;
    self->hotPoint.data = empty;
    __ct__10CSoundInfoFv(&self->sound);
    ++m_TotalSoundEvents__21CLinkEventToPlaySound[0];
    if (m_TotalSoundEvents__21CLinkEventToPlaySound[0] > m_TotalSoundEvents__21CLinkEventToPlaySound[1])
        m_TotalSoundEvents__21CLinkEventToPlaySound[1] = m_TotalSoundEvents__21CLinkEventToPlaySound[0];
    self->placement = 0;
    self->actions = 1;
    self->slot = 0;
    self->owner = 0;
    self->fadeIn = 0.0f;
    self->fadeOut = -1.0f;
    self->volume = 0.0f;
    self->pitch = 0.0f;
    self->pan = 0.0f;
    self->volumeMode = 0;
    self->pitchMode = 0;
    self->panMode = 0;
    SetVector(self->offset, 0.0f, 0.0f, 0.0f);
    self->distance = 30;
    return self;
}
}

extern "C" {
// 0x80061730 (2832 bytes): Apply__21CLinkEventToPlaySoundCFP6CActorP6CActorP6CActor
struct SoundSwitch {
    int unknown00;
    int disabled;
};
struct SoundManager {
    void* sounds;
};
struct SoundGame {
    char unknown00[0xD0];
    SoundManager* sounds;           // 0xD0
};
struct LinkMatrix {
    float m[3][4];
    vector3 position;           // 0x30
    float w;
};
extern SoundSwitch SubsystemControl__13DebugSettings;

void SuppressSound__7CSoundsFQ27CSounds19eSoundSuppressState(void* sounds, int);                                     // CSounds::SuppressSound
void CSounds_UnSuppressSound(void* sounds);
void CSoundManager_PauseAll(SoundManager*);
void CSoundManager_ResumeAll(SoundManager*);
void fn_80080DC0(void* sounds);                                          // stops every sound
int PlayASound__7CSoundsFRC10CSoundInfoP6CLevel(void* sounds, const SoundInfo*, void* level);
int PlayASound__7CSoundsFiP6CLevel(void* sounds, int slot, void* level);
int SetMaterialType__7CSoundsFPUiUi(void* sounds, int handle, int listener);
int SetMaterialType__7CSoundsFRC10CSoundInfoUi(void* sounds, const SoundInfo*, int listener);
int SetMaterialType__7CSoundsFiUi(void* sounds, int slot, int listener);
int SetHotPoint__7CSoundsFRC10CSoundInfoi(void* sounds, const SoundInfo*, int hotPoint);
int SetHotPoint__7CSoundsFii(void* sounds, int slot, int hotPoint);
int SetOffset__7CSoundsFPUiRC7vector3(void* sounds, int handle, const vector3* offset);
int SetOffset__7CSoundsFRC10CSoundInfoRC7vector3(void* sounds, const SoundInfo*, const vector3* offset);
int SetOffset__7CSoundsFiRC7vector3(void* sounds, int slot, const vector3* offset);
int SetPosition__7CSoundsFPUiRC7vector3(void* sounds, int handle, const vector3* position);
int SetPosition__7CSoundsFRC10CSoundInfoRC7vector3(void* sounds, const SoundInfo*, const vector3* position);
int SetPosition__7CSoundsFiRC7vector3(void* sounds, int slot, const vector3* position);
int SetSoundDistance__7CSoundsFRC10CSoundInfoii(void* sounds, const SoundInfo*, int distance, int special);
int SetSoundDistance__7CSoundsFiii(void* sounds, int slot, int distance, int special);
int LoadSound__7CSoundsFRC10CSoundInfoii(void* sounds, const SoundInfo*, int slot, int);
int LoadSound__6CActorFRC10CSoundInfoi(CActor*, const SoundInfo*, int slot);
int FindHotPointIndex__14CActorTypeInfoCFPCc(const void*, const char*);
void GetHotPoint__6CActorCFiR7matrix4(const CActor*, int, LinkMatrix*);
void fn_802256C0(CActor**);                                              // CActorTree::CDeepIterator::operator++
void DoApply__21CLinkEventToPlaySoundCFP7CSoundsP6CLevelP6CActor(const CSoundLinkEvent*, void* sounds, CLevel*, CActor*);

// Walks over all actors of a level, children included.
struct LinkActorIterator {
    CActor* actor;
    LinkActorIterator(const CLevel* level) {
        actor = level->m_actors->First();
    }
    bool HasMore() const { return actor != 0; }
    void operator++() { fn_802256C0(&actor); }
};
struct LinkOffset : vector3 {
    LinkOffset(float x_, float y_, float z_) { x = x_; y = y_; z = z_; }
};
static inline LinkOffset operator-(const vector3& a, const vector3& b) { return LinkOffset(a.x - b.x, a.y - b.y, a.z - b.z); }
static inline void* GlobalSounds() { return reinterpret_cast<SoundGame*>(_g_Game)->sounds->sounds; }

#define PLACE_SOUND(sounds, where) \
    if (self->slot == 0) \
        SetPosition__7CSoundsFRC10CSoundInfoRC7vector3(sounds, &self->sound, where); \
    else \
        SetPosition__7CSoundsFiRC7vector3(sounds, self->slot, where);
#define SET_SOUND_DISTANCE(sounds, special) \
    if (self->slot == 0) \
        SetSoundDistance__7CSoundsFRC10CSoundInfoii(sounds, &self->sound, self->distance, special); \
    else \
        SetSoundDistance__7CSoundsFiii(sounds, self->slot, self->distance, special);
#define SET_SOUND_OFFSET(sounds, vector) \
    if (self->slot == 0) \
        SetOffset__7CSoundsFRC10CSoundInfoRC7vector3(sounds, &self->sound, vector); \
    else \
        SetOffset__7CSoundsFiRC7vector3(sounds, self->slot, vector);
#define SET_SOUND_MATERIAL(sounds, value) \
    if (self->slot == 0) \
        SetMaterialType__7CSoundsFRC10CSoundInfoUi(sounds, &self->sound, value); \
    else \
        SetMaterialType__7CSoundsFiUi(sounds, self->slot, value);

static inline int CanPlay(CActor* actor, const SoundInfo& sound) { return actor->CanPlaySound(sound.id); }

// CSoundLinkEvent::Apply
void Apply__21CLinkEventToPlaySoundCFP6CActorP6CActorP6CActor(const CSoundLinkEvent* self, CActor*, CActor*, CActor* target) {
    vector3 position = target->position;
    int special = 0;
    if (self->placement & 8)
        special = 1;
    if (SubsystemControl__13DebugSettings.disabled || self->actions == 0)
        return;
    if (self->actions & 0x100) {
        if (target->sounds)
            SuppressSound__7CSoundsFQ27CSounds19eSoundSuppressState(target->sounds, 1);
    } else if (self->actions & 0x200) {
        if (target->sounds)
            CSounds_UnSuppressSound(target->sounds);
    } else if (self->actions & 0x400) {
        CSoundManager_PauseAll(reinterpret_cast<SoundGame*>(_g_Game)->sounds);
    } else if (self->actions & 0x800) {
        CSoundManager_ResumeAll(reinterpret_cast<SoundGame*>(_g_Game)->sounds);
    } else if (self->actions & 0x4000) {
        if (target->level) {
            for (LinkActorIterator it(target->level); it.HasMore(); ++it) {
                if (it.actor->sounds)
                    fn_80080DC0(it.actor->sounds);
            }
            if (target->level->m_sounds)
                fn_80080DC0(target->level->m_sounds);
        }
    }
    switch (self->owner) {
    case 0: {
        if ((self->actions & 0x1001) && !SubsystemControl__13DebugSettings.disabled) {
            LoadSound__6CActorFRC10CSoundInfoi(target, &self->sound, self->slot);
            if (!CanPlay(target, self->sound))
                return;
            PLACE_SOUND(target->sounds, &position)
            SET_SOUND_DISTANCE(target->sounds, special)
            if (self->placement & 1) {
                const CCollision* collision = target->level->m_collision;
                if (!collision)
                    return;
                LinkOffset offset = collision->m_contact.m_touchPoint - position;
                SET_SOUND_OFFSET(target->sounds, &offset)
            }
            if (self->placement & 2) {
                const CCollision* collision = target->level->m_collision;
                if (!collision)
                    return;
                SET_SOUND_MATERIAL(target->sounds, collision->m_materialTypes)
            }
            if (self->placement & 4) {
                int listener = 0;
                LinkOffset offset(0.0f, 0.0f, 0.0f);
                if (!target->SoundPosition(reinterpret_cast<void**>(&listener), &offset, &self->sound))
                    return;
                if (self->slot == 0) {
                    SetMaterialType__7CSoundsFRC10CSoundInfoUi(target->sounds, &self->sound, listener);
                    SetOffset__7CSoundsFRC10CSoundInfoRC7vector3(target->sounds, &self->sound, &offset);
                } else {
                    SetMaterialType__7CSoundsFiUi(target->sounds, self->slot, listener);
                    SetOffset__7CSoundsFiRC7vector3(target->sounds, self->slot, &offset);
                }
            }
        }
        if (!self->hotPoint.IsEmpty()) {
            int hotPoint = FindHotPointIndex__14CActorTypeInfoCFPCc(target->typeInfo, self->hotPoint.data);
            if (hotPoint != -1) {
                LinkMatrix matrix;
                GetHotPoint__6CActorCFiR7matrix4(target, hotPoint, &matrix);
                LinkOffset at(matrix.position.x, matrix.position.y, matrix.position.z);
                if (target->sounds) {
                    if (self->slot == 0) {
                        SetPosition__7CSoundsFRC10CSoundInfoRC7vector3(target->sounds, &self->sound, &at);
                        SetHotPoint__7CSoundsFRC10CSoundInfoi(target->sounds, &self->sound, hotPoint);
                    } else {
                        SetPosition__7CSoundsFiRC7vector3(target->sounds, self->slot, &at);
                        SetHotPoint__7CSoundsFii(target->sounds, self->slot, hotPoint);
                    }
                } else {
                    LogWarning__5CGameFPCce(_g_Game,
                        "Sound on hot point index '%d' (?) but actor '%s' does not have sounds pointer. offset(%5.3f, %5.3f, %5.3f)",
                        hotPoint, CActor_IdText(target), at.x, at.y, at.z);
                }
            } else {
                LogWarning__5CGameFPCce(_g_Game, "Sound hotpoint '%s' on %s not found!", self->hotPoint.data, CActor_IdText(target));
            }
        } else if (target->sounds && !(self->placement & 5)) {
            SET_SOUND_OFFSET(target->sounds, &self->offset)
        }
        DoApply__21CLinkEventToPlaySoundCFP7CSoundsP6CLevelP6CActor(self, target->sounds, target->level, target);
        break;
    }
    case 1: {
        CLevel* level = target->level;
        if (!level)
            return;
        if ((self->actions & 0x1001) && !SubsystemControl__13DebugSettings.disabled) {
            LoadSound__7CSoundsFRC10CSoundInfoii(level->m_sounds, &self->sound, self->slot, 1);
            if (!CanPlay(target, self->sound))
                return;
            PLACE_SOUND(level->m_sounds, &position)
            SET_SOUND_DISTANCE(level->m_sounds, special)
            if (self->placement) {
                if (self->placement & 1) {
                    if (!level->m_collision)
                        return;
                    LinkOffset offset = level->m_collision->m_contact.m_touchPoint - position;
                    SET_SOUND_OFFSET(level->m_sounds, &offset)
                }
                if (self->placement & 2) {
                    if (!level->m_collision)
                        return;
                    SET_SOUND_MATERIAL(level->m_sounds, level->m_collision->m_materialTypes)
                }
                if ((self->placement & 4) && target->Carrier()) {
                    if (!target->Carrier()->active)
                        return;
                    LinkOffset offset = target->Carrier()->Position() - position;
                    if (self->slot == 0) {
                        SetMaterialType__7CSoundsFRC10CSoundInfoUi(level->m_sounds, &self->sound, target->Carrier()->listener);
                        SetOffset__7CSoundsFRC10CSoundInfoRC7vector3(level->m_sounds, &self->sound, &offset);
                    } else {
                        SetMaterialType__7CSoundsFiUi(level->m_sounds, self->slot, target->Carrier()->listener);
                        SetOffset__7CSoundsFiRC7vector3(level->m_sounds, self->slot, &offset);
                    }
                }
            }
        }
        DoApply__21CLinkEventToPlaySoundCFP7CSoundsP6CLevelP6CActor(self, level->m_sounds, level, 0);
        break;
    }
    case 2: {
        CLevel* level = target->level;
        if (!level)
            return;
        if ((self->actions & 0x1001) && !SubsystemControl__13DebugSettings.disabled) {
            LoadSound__7CSoundsFRC10CSoundInfoii(GlobalSounds(), &self->sound, self->slot, 1);
            if (!CanPlay(target, self->sound))
                return;
            PLACE_SOUND(GlobalSounds(), &position)
            SET_SOUND_DISTANCE(GlobalSounds(), special)
            if (self->placement) {
                if (self->placement & 1) {
                    if (!level->m_collision)
                        return;
                    LinkOffset offset = level->m_collision->m_contact.m_touchPoint - position;
                    SET_SOUND_OFFSET(GlobalSounds(), &offset)
                }
                if (self->placement & 2) {
                    if (!level->m_collision)
                        return;
                    SET_SOUND_MATERIAL(GlobalSounds(), level->m_collision->m_materialTypes)
                }
                if ((self->placement & 4) && target->Carrier()) {
                    if (!target->Carrier()->active)
                        return;
                    LinkOffset offset = target->Carrier()->Position() - position;
                    if (self->slot == 0) {
                        SetMaterialType__7CSoundsFRC10CSoundInfoUi(GlobalSounds(), &self->sound, target->Carrier()->listener);
                        SetOffset__7CSoundsFRC10CSoundInfoRC7vector3(GlobalSounds(), &self->sound, &offset);
                    } else {
                        SetMaterialType__7CSoundsFiUi(GlobalSounds(), self->slot, target->Carrier()->listener);
                        SetOffset__7CSoundsFiRC7vector3(GlobalSounds(), self->slot, &offset);
                    }
                }
            }
        }
        DoApply__21CLinkEventToPlaySoundCFP7CSoundsP6CLevelP6CActor(self, GlobalSounds(), level, 0);
        break;
    }
    }
}
}

extern "C" {
// 0x80062240 (1824 bytes): Apply__21CLinkEventToPlaySoundCFP9CParticle
class LinkParticle {
public:
    char unknown000[0x10];
    vector3 position;           // 0x010
    char unknown01C[0x1A0];
    void* sounds;                   // 0x1BC
    char unknown1C0[4];
    virtual void reserved01(); virtual void reserved02(); virtual void reserved03(); virtual void reserved04();
    virtual void reserved05(); virtual void reserved06(); virtual void reserved07(); virtual void reserved08();
    virtual void reserved09(); virtual void reserved10(); virtual void reserved11(); virtual void reserved12();
    virtual void reserved13(); virtual void reserved14(); virtual void reserved15(); virtual void reserved16();
    virtual void reserved17(); virtual void reserved18(); virtual void reserved19();
    virtual void PlaySound(const SoundInfo*, int slot);
    vector3 Position() const { return position; }
};
CLevel* Level__9CParticle(const LinkParticle*);
void SuppressSounds__6CLevelFi(CLevel*, int suppress);

static inline const vector3& TouchPointOf(const CCollision* collision) { return collision->m_contact.m_touchPoint; }

// CSoundLinkEvent::Apply for a particle
void Apply__21CLinkEventToPlaySoundCFP9CParticle(const CSoundLinkEvent* self, LinkParticle* particle) {
    vector3 position = particle->Position();
    int special = 0;
    if (self->placement & 8)
        special = 1;
    if (!particle || self->actions == 0 || SubsystemControl__13DebugSettings.disabled)
        return;
    if (self->actions & 0x100) {
        if (particle->sounds)
            SuppressSound__7CSoundsFQ27CSounds19eSoundSuppressState(particle->sounds, 1);
    } else if (self->actions & 0x200) {
        if (particle->sounds)
            CSounds_UnSuppressSound(particle->sounds);
    } else if (self->actions & 0x400) {
        if (Level__9CParticle(particle))
            SuppressSounds__6CLevelFi(Level__9CParticle(particle), 1);
    } else if (self->actions & 0x800) {
        if (Level__9CParticle(particle))
            SuppressSounds__6CLevelFi(Level__9CParticle(particle), 0);
    } else if (self->actions & 0x4000) {
        if (Level__9CParticle(particle)) {
            for (LinkActorIterator it(Level__9CParticle(particle)); it.HasMore(); ++it) {
                if (it.actor->sounds)
                    fn_80080DC0(it.actor->sounds);
            }
            if (Level__9CParticle(particle)->m_sounds)
                fn_80080DC0(Level__9CParticle(particle)->m_sounds);
        }
    }
    switch (self->owner) {
    case 0:
        if ((self->actions & 0x1001) && !SubsystemControl__13DebugSettings.disabled) {
            particle->PlaySound(&self->sound, self->slot);
            PLACE_SOUND(particle->sounds, &position)
            SET_SOUND_DISTANCE(particle->sounds, special)
            if (self->placement & 1) {
                const CCollision* collision = Level__9CParticle(particle)->m_collision;
                if (!collision)
                    return;
                LinkOffset offset = TouchPointOf(collision) - position;
                SET_SOUND_OFFSET(particle->sounds, &offset)
            }
            if (self->placement & 2) {
                const CCollision* collision = Level__9CParticle(particle)->m_collision;
                if (!collision)
                    return;
                SET_SOUND_MATERIAL(particle->sounds, collision->m_materialTypes)
            }
        }
        if ((self->placement & 1) == 0) {
            SET_SOUND_OFFSET(particle->sounds, &self->offset)
        }
        DoApply__21CLinkEventToPlaySoundCFP7CSoundsP6CLevelP6CActor(self, particle->sounds, Level__9CParticle(particle), 0);
        break;
    case 1: {
        CLevel* level = Level__9CParticle(particle);
        if (!level)
            return;
        if ((self->actions & 0x1001) && !SubsystemControl__13DebugSettings.disabled) {
            int handle = LoadSound__7CSoundsFRC10CSoundInfoii(level->m_sounds, &self->sound, self->slot, 1);
            if (self->slot == 0)
                SetPosition__7CSoundsFPUiRC7vector3(level->m_sounds, handle, &position);
            else
                SetPosition__7CSoundsFiRC7vector3(level->m_sounds, self->slot, &position);
            SET_SOUND_DISTANCE(level->m_sounds, special)
            if (self->placement) {
                if (self->placement & 1) {
                    if (!level->m_collision)
                        return;
                    LinkOffset offset = TouchPointOf(level->m_collision) - position;
                    if (self->slot == 0)
                        SetOffset__7CSoundsFPUiRC7vector3(level->m_sounds, handle, &offset);
                    else
                        SetOffset__7CSoundsFiRC7vector3(level->m_sounds, self->slot, &offset);
                }
                if (self->placement & 2) {
                    if (!level->m_collision)
                        return;
                    if (self->slot == 0)
                        SetMaterialType__7CSoundsFPUiUi(level->m_sounds, handle, level->m_collision->m_materialTypes);
                    else
                        SetMaterialType__7CSoundsFiUi(level->m_sounds, self->slot, level->m_collision->m_materialTypes);
                }
            }
        }
        DoApply__21CLinkEventToPlaySoundCFP7CSoundsP6CLevelP6CActor(self, level->m_sounds, level, 0);
        break;
    }
    case 2: {
        CLevel* level = Level__9CParticle(particle);
        if (!level)
            return;
        if ((self->actions & 0x1001) && !SubsystemControl__13DebugSettings.disabled) {
            LoadSound__7CSoundsFRC10CSoundInfoii(GlobalSounds(), &self->sound, self->slot, 1);
            PLACE_SOUND(GlobalSounds(), &position)
            SET_SOUND_DISTANCE(GlobalSounds(), special)
            if (self->placement) {
                if (self->placement & 1) {
                    if (!level->m_collision)
                        return;
                    LinkOffset offset = TouchPointOf(level->m_collision) - position;
                    SET_SOUND_OFFSET(GlobalSounds(), &offset)
                }
                if (self->placement & 2) {
                    if (!level->m_collision)
                        return;
                    SET_SOUND_MATERIAL(GlobalSounds(), level->m_collision->m_materialTypes)
                }
            }
        }
        DoApply__21CLinkEventToPlaySoundCFP7CSoundsP6CLevelP6CActor(self, GlobalSounds(), level, 0);
        break;
    }
    }
}
}

extern "C" {
// 0x80062960 (932 bytes): DoApply__21CLinkEventToPlaySoundCFP7CSoundsP6CLevelP6CActor
int StopSound__7CSoundsFRC10CSoundInfof(void* sounds, const SoundInfo*, float fadeOut);
int StopSound__7CSoundsFif(void* sounds, int slot, float fadeOut);
int PauseSound__7CSoundsFRC10CSoundInfo(void* sounds, const SoundInfo*);
int PauseSound__7CSoundsFi(void* sounds, int slot);
int ResumeSound__7CSoundsFRC10CSoundInfo(void* sounds, const SoundInfo*);
int ResumeSound__7CSoundsFi(void* sounds, int slot);
int RemoveSound__7CSoundsFRC10CSoundInfof(void* sounds, const SoundInfo*, float fadeOut);
int RemoveSound__7CSoundsFif(void* sounds, int slot, float fadeOut);
int ChangeVolume__7CSoundsFRC10CSoundInfofif(void* sounds, const SoundInfo*, float volume, float seconds, int absolute);
int ChangeVolume__7CSoundsFifif(void* sounds, int slot, float volume, float seconds, int absolute);
int ChangePan__7CSoundsFRC10CSoundInfofif(void* sounds, const SoundInfo*, float pan, float seconds, int absolute);
int ChangePan__7CSoundsFifif(void* sounds, int slot, float pan, float seconds, int absolute);
int ChangePitch__7CSoundsFRC10CSoundInfofif(void* sounds, const SoundInfo*, int absolute, float pitch, float seconds);
int ChangePitch__7CSoundsFifif(void* sounds, int slot, int absolute, float pitch, float seconds);

void DoApply__21CLinkEventToPlaySoundCFP7CSoundsP6CLevelP6CActor(const CSoundLinkEvent* self, void* sounds, CLevel* level, CActor* actor) {
    int special = (self->placement & 8) != 0;
    if (!sounds)
        return;
    if (self->slot == 0) {
        if (self->actions & 2)
            StopSound__7CSoundsFRC10CSoundInfof(sounds, &self->sound, self->fadeOut);
        else if (self->actions & 4)
            PauseSound__7CSoundsFRC10CSoundInfo(sounds, &self->sound);
        else if (self->actions & 8)
            ResumeSound__7CSoundsFRC10CSoundInfo(sounds, &self->sound);
        else if (self->actions & 0x10)
            RemoveSound__7CSoundsFRC10CSoundInfof(sounds, &self->sound, self->fadeOut);
        if (self->actions & 0x20) {
            if (self->volumeMode == 0)
                ChangeVolume__7CSoundsFRC10CSoundInfofif(sounds, &self->sound, self->volume, 0.0f, 1);
            else
                ChangeVolume__7CSoundsFRC10CSoundInfofif(sounds, &self->sound, self->volume, 0.0f, 0);
        }
        if (self->actions & 0x80) {
            if (self->panMode == 0)
                ChangePan__7CSoundsFRC10CSoundInfofif(sounds, &self->sound, self->pan, 0.0f, 1);
            else
                ChangePan__7CSoundsFRC10CSoundInfofif(sounds, &self->sound, self->pan, 0.0f, 0);
        }
        if (self->actions & 0x40) {
            if (self->pitchMode == 0)
                ChangePitch__7CSoundsFRC10CSoundInfofif(sounds, &self->sound, 1, self->pitch, 0.0f);
            else
                ChangePitch__7CSoundsFRC10CSoundInfofif(sounds, &self->sound, 0, self->pitch, 0.0f);
        }
        if (self->actions & 0x2001) {
            PlayASound__7CSoundsFRC10CSoundInfoP6CLevel(sounds, &self->sound, level);
            if (actor)
                actor->SoundPlayed(&self->sound, self->slot, self->distance, special);
        }
    } else {
        if (self->actions & 2)
            StopSound__7CSoundsFif(sounds, self->slot, self->fadeOut);
        else if (self->actions & 4)
            PauseSound__7CSoundsFi(sounds, self->slot);
        else if (self->actions & 8)
            ResumeSound__7CSoundsFi(sounds, self->slot);
        else if (self->actions & 0x10)
            RemoveSound__7CSoundsFif(sounds, self->slot, self->fadeOut);
        if (self->actions & 0x20) {
            if (self->volumeMode == 0)
                ChangeVolume__7CSoundsFifif(sounds, self->slot, self->volume, 0.0f, 1);
            else
                ChangeVolume__7CSoundsFifif(sounds, self->slot, self->volume, 0.0f, 0);
        }
        if (self->actions & 0x80) {
            if (self->panMode == 0)
                ChangePan__7CSoundsFifif(sounds, self->slot, self->pan, 0.0f, 1);
            else
                ChangePan__7CSoundsFifif(sounds, self->slot, self->pan, 0.0f, 0);
        }
        if (self->actions & 0x40) {
            if (self->pitchMode == 0)
                ChangePitch__7CSoundsFifif(sounds, self->slot, 1, self->pitch, 0.0f);
            else
                ChangePitch__7CSoundsFifif(sounds, self->slot, 0, self->pitch, 0.0f);
        }
        if (self->actions & 0x2001) {
            PlayASound__7CSoundsFiP6CLevel(sounds, self->slot, level);
            if (actor)
                actor->SoundPlayed(&self->sound, self->slot, self->distance, special);
        }
    }
}
}

extern "C" {
extern const char lbl_8025D854[] = "SC";
extern const char lbl_8025D858[] = "LG";
extern const char lbl_8025D85C[] = "FI";
extern const char lbl_8025D860[] = "FO";
extern const char lbl_8025D864[] = "VV";
extern const char lbl_8025D868[] = "VT";
extern const char lbl_8025D86C[] = "PiP";
extern const char lbl_8025D870[] = "PiT";
extern const char lbl_8025D874[] = "PaP";
extern const char lbl_8025D878[] = "PaT";
extern const char lbl_8025D87C[] = "HPN";
extern const char lbl_8025D880[] = "OX";
extern const char lbl_8025D884[] = "OY";
extern const char lbl_8025D888[] = "OZ";
extern const char lbl_8025D88C[] = "DV";
extern const CProperty m_MemberProperties__21CLinkEventToPlaySound[] = {
    {lbl_8025D550, 4, 44, 0}, {lbl_8025D5F4, 4, 48, 0}, {lbl_8025D854, 4, 52, 0}, {lbl_8025D858, 4, 56, 0},
    {lbl_8025D85C, 13, 60, 0}, {lbl_8025D860, 13, 64, 0}, {lbl_8025D864, 13, 68, 0}, {lbl_8025D868, 4, 80, 0},
    {lbl_8025D86C, 13, 72, 0}, {lbl_8025D870, 4, 84, 0}, {lbl_8025D874, 13, 76, 0}, {lbl_8025D878, 4, 88, 0},
    {lbl_8025D87C, 15, 92, 0}, {lbl_8025D880, 13, 96, 0}, {lbl_8025D884, 13, 100, 0}, {lbl_8025D888, 13, 104, 0},
    {lbl_8025D88C, 4, 108, 0}, {0, 0, 0, 0},
};
}

extern "C" {
// 0x80062D04 (380 bytes): ParseProperty__21CLinkEventToPlaySoundFR15CTextFileParser
int CSoundInfo_Parse(SoundInfo*, const char*);

int ParseProperty__21CLinkEventToPlaySoundFR15CTextFileParser(CSoundLinkEvent* self, CTextFileParser* parser) {
    int result = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, m_MemberProperties__21CLinkEventToPlaySound)) {
        result = 1;
        if (parser->IsProperty(&lbl_8025D88C[0])) {
            if (self->distance == 0)
                self->distance = _g_Game->DefaultSoundDistance();
            else if (self->distance < 0)
                self->distance = 0;
        } else if (parser->IsProperty(&lbl_8025D860[0])) {
            if (self->fadeOut == 0.0f)
                self->fadeOut = -1.0f;
        }
    } else if (parser->IsProperty("SoundFile")) {
        if (CSoundInfo_Parse(&self->sound, parser->Value()))
            result = 1;
    } else {
        result = ParseProperty__10CLinkEventFR15CTextFileParser(self, parser);
    }
    return result;
}
}

extern "C" {
// 0x80062E80 (568 bytes): Apply__22CLinkEventToChangeModeCFP6CActorP6CActorP6CActor
struct CModeLinkEvent : CLinkEvent {
    int who;                        // 0x2C: 2 selects the first player
    LinkString oldMode;             // 0x30
    LinkString newMode;             // 0x34
    int useChild;                   // 0x38
    LinkString defaultMode;         // 0x3C
};
extern int lbl_802A4AC0;            // how many more times each warning appears
extern int lbl_802A4AC4;
extern int lbl_802A4AC8;
void* DrivingMachinePart__6CActorCFv(CActor*);
void* ModeInfo__6CActorCFPCc(CActor*, const char*);

static inline void* DefaultMode(const CActor* actor) {
    void* mode = 0;
    if (actor->defaultMode)
        mode = *actor->defaultMode;
    return mode;
}
static inline bool HasMode(CActor* actor, const char* name) { return ModeInfo__6CActorCFPCc(actor, name) != 0; }

// CModeLinkEvent::Apply
void Apply__22CLinkEventToChangeModeCFP6CActorP6CActorP6CActor(const CModeLinkEvent* self, CActor*, CActor*, CActor* target) {
    switch (self->who) {
    case 0:
    case 1:
        break;
    case 2:
        target = reinterpret_cast<CActor*>(Player__6CLevelCFi(target->level, 0));
        break;
    }
    if (self->useChild == 0) {
        if (target) {
            const char* old = self->oldMode.data;
            if (self->oldMode.IsEmpty() || x_stricmp__FPCcT0(ModeName__6CActorCFv(target), old) == 0) {
                if (self->newMode.IsEmpty()) {
                    if (DefaultMode(target))
                        target->ResetMode();
                } else {
                    target->SetMode(self->newMode.data);
                }
            }
        }
    } else {
        NarrateLink__5CGameFP6CActorPCce(_g_Game, target, "Change mode");
        void* child = DrivingMachinePart__6CActorCFv(target);
        if (child) {
            const char* mode = self->defaultMode.data;
            if (HasMode(target, ModeName__6CActorCFv(child)))
                mode = ModeName__6CActorCFv(child);
            if (mode && *mode) {
                if (!target->SetMode(mode) && lbl_802A4AC0 > 0) {
                    lbl_802A4AC0--;
                    LogWarning__5CGameFPCce(_g_Game, "Could not set the child's mode to '%s' (for actor '%s').", mode, target->name);
                }
            } else if (lbl_802A4AC4 > 0) {
                lbl_802A4AC4--;
                LogWarning__5CGameFPCce(_g_Game, "Could not find a valid parent or child mode to change to (for actor '%s').",
                                        target->name);
            }
        } else if (lbl_802A4AC8 > 0) {
            lbl_802A4AC8--;
            LogWarning__5CGameFPCce(_g_Game, "This child does NOT appear to have a parent (for actor '%s').", target->name);
        }
    }
}
}

extern "C" {
extern const char lbl_8025DA98[] = "Old";
extern const char lbl_8025DA9C[] = "New";
extern const char lbl_8025DAA0[] = "SpTa";
extern const char lbl_8025DAA8[] = "UseP";
extern const char lbl_8025DAB0[] = "DefM";
extern const CProperty m_MemberProperties__22CLinkEventToChangeMode[] = {
    {lbl_8025DA98, 15, 48, 0}, {lbl_8025DA9C, 15, 52, 0}, {lbl_8025DAA0, 14, 44, 0}, {lbl_8025DAA8, 8, 56, 0},
    {lbl_8025DAB0, 15, 60, 0}, {0, 0, 0, 0},
};
extern const char lbl_8025DB18[] = "Name: '%s'";
extern const char lbl_8025DB24[] = "Name";
extern const CProperty lbl_8025DB2C[] = {
    {lbl_8025DB24, 15, 44, 0}, {0, 0, 0, 0},
};
extern const char lbl_8025DB4C[] = "ShadowParams Set";
extern const char lbl_8025DB60[] = "ShadowParams Reset";
extern const char lbl_8025DB74[] = "Shadows On";
extern const char lbl_8025DB80[] = "Shadows Off";
extern const char lbl_8025DB8C[] = "UL";
extern const char lbl_8025DB90[] = "LL";
extern const CProperty m_MemberProperties__31CLinkEventToSetShadowParameters[] = {
    {lbl_8025D5F4, 14, 44, 0}, {lbl_8025DB8C, 13, 48, 0}, {lbl_8025DB90, 13, 52, 0}, {0, 0, 0, 0},
};
extern const char lbl_8025DBD4[] = "Display message for %5.2fS: '%s'";
extern const char lbl_8025DBF8[] = "Display particle message for %5.2fS: '%s'";
extern const char lbl_8025DC24[] = "Text";
extern const char lbl_8025DC2C[] = "Time";
extern const char lbl_8025DC34[] = "Scale";
extern const char lbl_8025DC3C[] = "ScrX";
extern const char lbl_8025DC44[] = "ScrY";
extern const char lbl_8025DC4C[] = "Horz";
extern const char lbl_8025DC54[] = "Vert";
extern const CProperty m_MemberProperties__26CLinkEventToDisplayMessage[] = {
    {lbl_8025DC24, 15, 44, 0}, {lbl_8025DC2C, 13, 48, 0}, {lbl_8025DC34, 13, 52, 0}, {lbl_8025DC3C, 13, 60, 0},
    {lbl_8025DC44, 13, 64, 0}, {lbl_8025DC4C, 1, 68, 0}, {lbl_8025DC54, 1, 72, 0}, {0, 0, 0, 0},
};
extern const char lbl_8025DCDC[] = "Font";
extern const char lbl_8025DCE4[] = "Change mesh to %s";
extern const char lbl_8025DCF8[] = "Mesh change to %s ignored, target mode locked.";
extern const char lbl_8025DD28[] = "Fi";
}

extern "C" {
// 0x800630B8 (772 bytes): Apply__25CLinkEventToChangeCounterCFP6CActorP6CActorP6CActor
struct CCounterLinkEvent : CLinkEvent {
    int action;                     // 0x2C
    int counter;                    // 0x30: 0 selects all counters
    int value;                      // 0x34
};
void SetCounter__6CActorFii(CActor*, int counter, int value);
void AddToCounter__6CActorFii(CActor*, int counter, int value);
void ToggleCounter__6CActorFi(CActor*, int counter);
void HoldCounter__6CActorFi(CActor*, int counter);
void ReleaseCounter__6CActorFi(CActor*, int counter);

static inline int RoundToInt(float value) { return static_cast<int>(value < 0.0f ? value - 0.5f : value + 0.5f); }

// CCounterLinkEvent::Apply
void Apply__25CLinkEventToChangeCounterCFP6CActorP6CActorP6CActor(const CCounterLinkEvent* self, CActor*, CActor*, CActor* target) {
    if (!target->Counters())
        return;
    const LinkTimerCounters* counters = target->Counters();
    int number = self->counter;
    int first = number ? number : 1;
    int last = number;
    if (last == 0)
        last = counters->counters.size();
    switch (self->action) {
    case 1:
        NarrateLink__5CGameFP6CActorPCce(_g_Game, target, "Counter %i: set to %i", number, self->value);
        for (int i = first; i <= last; i++)
            SetCounter__6CActorFii(target, i, self->value);
        break;
    case 2:
        NarrateLink__5CGameFP6CActorPCce(_g_Game, target, "Counter %i: add %i", number, self->value);
        for (int i = first; i <= last; i++)
            AddToCounter__6CActorFii(target, i, self->value);
        break;
    case 3:
        NarrateLink__5CGameFP6CActorPCce(_g_Game, target, "Counter %i: toggle", number);
        for (int i = first; i <= last; i++)
            ToggleCounter__6CActorFi(target, i);
        break;
    case 4:
        NarrateLink__5CGameFP6CActorPCce(_g_Game, target, "Counter %i: hold", number);
        HoldCounter__6CActorFi(target, self->counter);
        break;
    case 5:
        NarrateLink__5CGameFP6CActorPCce(_g_Game, target, "Counter %i: release %i", number);
        ReleaseCounter__6CActorFi(target, self->counter);
        break;
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
        if (first == last) {
            NarrateLink__5CGameFP6CActorPCce(_g_Game, target, "Counter %i: copy into m1..m5", number);
            int channel = self->action - 5;
            target->level->m_calculator->channels[channel] = counters->Value(self->counter);
        }
        break;
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
        if (first == last) {
            NarrateLink__5CGameFP6CActorPCce(_g_Game, target, "Counter %i: copy from m1..m5", self->counter);
            int channel = self->action - 10;
            int value = RoundToInt(target->level->m_calculator->channels[channel]);
            SetCounter__6CActorFii(target, self->counter, value);
        }
        break;
    }
}
}

extern "C" {
extern const char lbl_8025DDE8[] = "N";
extern const char lbl_8025DDEC[] = "V";
extern const CProperty m_MemberProperties__25CLinkEventToChangeCounter[] = {
    {lbl_8025D5F4, 14, 44, 0}, {lbl_8025DDE8, 4, 48, 0}, {lbl_8025DDEC, 4, 52, 0}, {0, 0, 0, 0},
};
}

extern "C" {
// 0x800633BC (372 bytes): CLinkEventToChangeTimeOfDay::Apply
struct CTimeOfDayLinkEvent : CLinkEvent {
    int action;                     // 0x2C
    int days;                       // 0x30
    int hours;                      // 0x34
    int minutes;                    // 0x38
    float seconds;                  // 0x3C
};
void AddDays__13CGeneralClockFi(DayClock*, int days);          // CGeneralClock::AddDays
void AddHours__13CGeneralClockFi(DayClock*, int hours);         // CGeneralClock::AddHours
void AddMinutes__13CGeneralClockFi(DayClock*, int minutes);       // CGeneralClock::AddMinutes
void AddSeconds__13CGeneralClockFf(DayClock*, float seconds);     // CGeneralClock::AddSeconds
void CGeneralClock_SetDays(DayClock*, int days);
void CGeneralClock_SetHours(DayClock*, int hours);
void CGeneralClock_SetMinutes(DayClock*, int minutes);
void SetSeconds__13CGeneralClockFf(DayClock*, float seconds);     // CGeneralClock::SetSeconds
void TriggerClockEvents__6CLevelFPC17CGeneralClockTime(CLevel*, const DayTime*);      // CLevel::TriggerClockEvents

void CLinkEventToChangeTimeOfDay_Apply(const CTimeOfDayLinkEvent* self, CActor*, CActor* source) {
    CLevel* level = source->level;
    DayClock* clock = reinterpret_cast<DayClock*>(level->m_clock);
    DayTime before = clock->time;
    switch (self->action) {
    case 0:
        NarrateLink__5CGameFP6CActorPCce(_g_Game, 0, "Time of day: add");
        if (self->days)
            AddDays__13CGeneralClockFi(clock, self->days);
        if (self->hours)
            AddHours__13CGeneralClockFi(clock, self->hours);
        if (self->minutes)
            AddMinutes__13CGeneralClockFi(clock, self->minutes);
        if (self->seconds != 0.0f)
            AddSeconds__13CGeneralClockFf(clock, self->seconds);
        TriggerClockEvents__6CLevelFPC17CGeneralClockTime(level, &before);
        break;
    case 1:
        NarrateLink__5CGameFP6CActorPCce(_g_Game, 0, "Time of day: set");
        if (self->days > 0)
            CGeneralClock_SetDays(clock, self->days);
        if (self->hours > 0)
            CGeneralClock_SetHours(clock, self->hours);
        if (self->minutes > 0)
            CGeneralClock_SetMinutes(clock, self->minutes);
        if (self->seconds > 0.0f)
            SetSeconds__13CGeneralClockFf(clock, self->seconds);
        TriggerClockEvents__6CLevelFPC17CGeneralClockTime(level, &before);
        break;
    }
}
}

extern "C" {
extern const char lbl_8025DE5C[] = "D";
extern const char lbl_8025DE60[] = "H";
extern const char lbl_8025DE64[] = "M";
extern const char lbl_8025DE68[] = "S";
extern const CProperty m_MemberProperties__27CLinkEventToChangeTimeOfDay[] = {
    {lbl_8025D5F4, 14, 44, 0}, {lbl_8025DE5C, 4, 48, 0}, {lbl_8025DE60, 4, 52, 0}, {lbl_8025DE64, 4, 56, 0},
    {lbl_8025DE68, 13, 60, 0}, {0, 0, 0, 0},
};
extern const char lbl_8025DECC[] = "Region merge into: %s";
extern const char lbl_8025DEE4[] = "Type";
extern const CProperty m_MemberProperties__27CLinkEventToConnectChannels[] = {{0, 0, 0, 0}};     // no parameters
extern const char lbl_8025DEFC[] = "Channel connect from %s";
extern const char lbl_8025DF14[] = "Co";
extern const char lbl_8025DF18[] = "Ch";
extern const CProperty m_MemberProperties__30CLinkEventToDisconnectChannels[] = {
    {lbl_8025DF14, 4, 44, 0}, {lbl_8025DF18, 14, 48, 0}, {0, 0, 0, 0},
};
}

extern "C" {
// 0x80063530 (608 bytes): RemoveChannelConnections__FR6CActorP6CActorQ219CMachinePartFormula17OutputChannelType
struct CChannelDisconnectLinkEvent : CLinkEvent {
    unsigned int actions;           // 0x2C
    int channel;                    // 0x30
};
struct MachineConnection {
    char unknown00[0x78];
    int channel;                    // 0x78
    char unknown7C[0x54];
    char target[4];                 // 0xD0: a safe_ptr<CActor>
};
int ChannelConnectionCount__6CActorCFv(const CActor*);                                      // how many connections
MachineConnection* ChannelConnection__6CActorFi(CActor*, int);
void RemoveChannelConnection__6CActorFi(CActor*, int);                                      // removes a connection
int ChannelDriverCount__6CActorCFv(const CActor*);                                      // how many actors connect to this one
CActor* ChannelDriver__6CActorCFi(CActor*, int);

static inline void RemoveConnections(CActor* from, CActor* to, int channel) {
    for (int i = 0; i < ChannelConnectionCount__6CActorCFv(from); i++) {
        MachineConnection* connection = ChannelConnection__6CActorFi(from, i);
        if ((to == 0 || __opP6CActor__Ct8safe_ptr1Z6CActor(connection->target) == to) &&
            (channel == 0 || connection->channel == channel)) {
            RemoveChannelConnection__6CActorFi(from, i);
            i--;
        }
    }
}

void RemoveChannelConnections__FR6CActorP6CActorQ219CMachinePartFormula17OutputChannelType(
    const CChannelDisconnectLinkEvent* self, CActor*, CActor* source, CActor* target) {
    NarrateLink__5CGameFP6CActorPCce(_g_Game, target, "Channel: Disconnect");
    if (self->actions & 1)
        RemoveConnections(source, target, self->channel);
    if (self->actions & 2)
        RemoveConnections(target, source, self->channel);
    if (self->actions & 4) {
        for (int i = 0; i < ChannelDriverCount__6CActorCFv(target); i++)
            RemoveConnections(ChannelDriver__6CActorCFi(target, i), target, self->channel);
    }
    if (self->actions & 8)
        RemoveConnections(target, 0, self->channel);
}
}

extern "C" {
extern const char lbl_8025DF60[] = "Shp";
extern const char lbl_8025DF64[] = "Thp";
extern const CProperty m_MemberProperties__18CLinkEventToAttach[] = {
    {lbl_8025DF60, 15, 48, 0}, {lbl_8025DF64, 15, 52, 0}, {lbl_8025D550, 4, 56, 0}, {lbl_8025D5F4, 14, 60, 0},
    {0, 0, 0, 0},
};
}
