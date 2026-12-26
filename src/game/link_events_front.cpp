// Vexx (GJXP51) - link events, first part: timer, sound, mode, counter, time of day, channel
// Range: 0x800614B8 - 0x80063790 (10 functions). Owns .rodata 0x8025D470-0x8025DFB8; the order of the constants must stay.
#include "game/predefined_link_events.hpp"
#include "game/x_string.hpp"

class CGame {
public:
    char unknown0[208];
    struct CSoundManager* m_sounds;  // 208
    char unknown212[48];
    // 260: the method table
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual int DefaultSoundDistance();
};
class CCalculator {
public:
    float m_channels[6];
};

extern "C" {
extern CGame* _g_Game;
void NarrateLink__5CGameFP6CActorPCce(CGame*, CActor*, const char*, ...);
void LogWarning__5CGameFPCce(CGame*, const char*, ...);
}
const float& LargestFloat(const float& a, const float& b) __asm__("max__H1Zf_5x_stdRCX01T1_RCX01");
const float& SmallestFloat(const float& a, const float& b) __asm__("fn_0x8022DBB4");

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

static inline float RemainingTime(const CActor& actor) { return actor.m_timers.Get() ? actor.m_timers->m_time : 0.0f; }

// 0x800614B8 (420 bytes)
void CTimerLinkEvent::Apply(CActor*, CActor*, CActor* target) const {
    const float shortest = 0.0001f;     // `float(...)` below gives each call its own copy, as in retail
    float current = RemainingTime(*target);
    float seconds = current;
    switch (m_action) {
    case kSet:
        seconds = LargestFloat(m_seconds, float(shortest));
        NarrateLink__5CGameFP6CActorPCce(_g_Game, target, "Timer set-> %6.2f", seconds);
        break;
    case kStop:
        seconds = 0.0f;
        NarrateLink__5CGameFP6CActorPCce(_g_Game, target, "Timer reset-> %6.2f", seconds);
        break;
    case kAdd:
        seconds += m_seconds;
        NarrateLink__5CGameFP6CActorPCce(_g_Game, target, "Timer add-> %6.2f", seconds);
        break;
    case kSubtract:
        seconds = LargestFloat(seconds - m_seconds, float(shortest));
        NarrateLink__5CGameFP6CActorPCce(_g_Game, target, "Timer sub.-> %6.2f", seconds);
        break;
    case kAtLeast:
        seconds = LargestFloat(current, m_seconds);
        NarrateLink__5CGameFP6CActorPCce(_g_Game, target, "Timer at least-> %6.2f", seconds);
        break;
    case kAtMost:
        seconds = SmallestFloat(current, m_seconds);
        NarrateLink__5CGameFP6CActorPCce(_g_Game, target, "Timer at most-> %6.2f", seconds);
        break;
    }
    target->SetTimer(seconds);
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

static inline void SetVector(vector3& v, float x, float y, float z) {
    v.x = x;
    v.y = y;
    v.z = z;
}

// 0x8006165C (212 bytes)
CLinkEventToPlaySound::CLinkEventToPlaySound() {
    ++m_TotalSoundEvents[0];
    if (m_TotalSoundEvents[0] > m_TotalSoundEvents[1]) m_TotalSoundEvents[1] = m_TotalSoundEvents[0];
    m_placement = 0;
    m_actions = kPlay;
    m_slot = 0;
    m_owner = kTarget;
    m_fadeIn = 0.0f;
    m_fadeOut = -1.0f;
    m_volume = 0.0f;
    m_pitch = 0.0f;
    m_pan = 0.0f;
    m_volumeMode = 0;
    m_pitchMode = 0;
    m_panMode = 0;
    SetVector(m_offset, 0.0f, 0.0f, 0.0f);
    m_distance = 30;
}

// 0x80061730 (2832 bytes): Apply__21CLinkEventToPlaySoundCFP6CActorP6CActorP6CActor
struct SoundSwitch {
    int unknown00;
    int disabled;
};
struct CSoundManager {
    CSounds* m_sounds;  // of the whole game
};
extern SoundSwitch SubsystemControl__13DebugSettings;

void CSoundManager_PauseAll(CSoundManager*);
void CSoundManager_ResumeAll(CSoundManager*);
void fn_80080DC0(CSounds* sounds);                                          // stops every sound
int FindHotPointIndex__14CActorTypeInfoCFPCc(const void*, const char*);
void fn_802256C0(CActor**);                                              // CActorTree::CDeepIterator::operator++

// Walks over all actors of a level, children included.
static inline CActor* FirstOf(const CActorSiblings* actors) {
    CActor* first = 0;
    if (actors->m_count) first = actors->m_first;
    return first;
}
struct LinkActorIterator {
    CActor* actor;
    LinkActorIterator(const CLevel* level) { actor = FirstOf(reinterpret_cast<const CActorSiblings*>(level->m_actors)); }
    bool HasMore() const { return actor != 0; }
    void operator++() { fn_802256C0(&actor); }
};
struct LinkOffset : vector3 {
    LinkOffset(float x_, float y_, float z_) { x = x_; y = y_; z = z_; }
};
static inline CSounds* GlobalSounds() { return _g_Game->m_sounds->m_sounds; }

#define PLACE_SOUND(sounds, where) \
    if (m_slot == 0) \
        sounds->SetPosition(m_sound, where); \
    else \
        sounds->SetPosition(m_slot, where);
#define SET_SOUND_DISTANCE(sounds, special) \
    if (m_slot == 0) \
        sounds->SetSoundDistance(m_sound, m_distance, special); \
    else \
        sounds->SetSoundDistance(m_slot, m_distance, special);
#define SET_SOUND_OFFSET(sounds, vector) \
    if (m_slot == 0) \
        sounds->SetOffset(m_sound, vector); \
    else \
        sounds->SetOffset(m_slot, vector);
#define SET_SOUND_MATERIAL(sounds, value) \
    if (m_slot == 0) \
        sounds->SetMaterialType(m_sound, value); \
    else \
        sounds->SetMaterialType(m_slot, value);

// The ground under the actor: it decides about the sound of the steps, for example
static inline CGroundInfo* GroundOf(const CActor* actor) { return actor->m_specialties.IsNull() ? 0 : actor->m_specialties->m_groundInfo; }

static inline int CanPlay(const CActor* actor, const CSoundInfo& sound) { return actor->ShouldPlaySound(sound.m_number); }

void CLinkEventToPlaySound::Apply(CActor*, CActor*, CActor* target) const {
    vector3 position = target->m_position;
    int special = 0;
    if (m_placement & 8)
        special = 1;
    if (SubsystemControl__13DebugSettings.disabled || m_actions == 0)
        return;
    if (m_actions & 0x100) {
        if (target->m_sounds.Get())
            target->m_sounds->SuppressSound(CSounds::kSuppressedByEvent);
    } else if (m_actions & 0x200) {
        if (target->m_sounds.Get())
            target->m_sounds->UnSuppressSound();
    } else if (m_actions & 0x400) {
        CSoundManager_PauseAll(_g_Game->m_sounds);
    } else if (m_actions & 0x800) {
        CSoundManager_ResumeAll(_g_Game->m_sounds);
    } else if (m_actions & 0x4000) {
        if (target->m_level) {
            for (LinkActorIterator it(target->m_level); it.HasMore(); ++it) {
                if (it.actor->m_sounds.Get())
                    fn_80080DC0(it.actor->m_sounds.Get());
            }
            if (target->m_level->m_sounds)
                fn_80080DC0(target->m_level->m_sounds);
        }
    }
    switch (m_owner) {
    case 0: {
        if ((m_actions & 0x1001) && !SubsystemControl__13DebugSettings.disabled) {
            target->LoadSound(m_sound, m_slot);
            if (!CanPlay(target, m_sound))
                return;
            PLACE_SOUND(target->m_sounds.Get(), position)
            SET_SOUND_DISTANCE(target->m_sounds.Get(), special)
            if (m_placement & 1) {
                const CCollision* collision = target->m_level->m_collision;
                if (!collision)
                    return;
                vector3 offset = collision->m_contact.m_touchPoint - position;
                SET_SOUND_OFFSET(target->m_sounds.Get(), offset)
            }
            if (m_placement & 2) {
                const CCollision* collision = target->m_level->m_collision;
                if (!collision)
                    return;
                SET_SOUND_MATERIAL(target->m_sounds.Get(), collision->m_materialTypes)
            }
            if (m_placement & 4) {
                unsigned int kind = 0;
                LinkOffset offset(0.0f, 0.0f, 0.0f);
                if (!target->GetInformationAboutSoundToBePlayed(kind, offset, m_sound))
                    return;
                if (m_slot == 0) {
                    target->m_sounds->SetMaterialType(m_sound, kind);
                    target->m_sounds->SetOffset(m_sound, offset);
                } else {
                    target->m_sounds->SetMaterialType(m_slot, kind);
                    target->m_sounds->SetOffset(m_slot, offset);
                }
            }
        }
        if (!m_hotPoint.length() == 0) {
            int hotPoint = FindHotPointIndex__14CActorTypeInfoCFPCc(target->m_typeInfo, m_hotPoint.c_str());
            if (hotPoint != -1) {
                matrix4 matrix;
                target->GetHotPoint(hotPoint, matrix);
                LinkOffset at(matrix.M[3][0], matrix.M[3][1], matrix.M[3][2]);
                if (target->m_sounds.Get()) {
                    if (m_slot == 0) {
                        target->m_sounds->SetPosition(m_sound, at);
                        target->m_sounds->SetHotPoint(m_sound, hotPoint);
                    } else {
                        target->m_sounds->SetPosition(m_slot, at);
                        target->m_sounds->SetHotPoint(m_slot, hotPoint);
                    }
                } else {
                    LogWarning__5CGameFPCce(_g_Game,
                        "Sound on hot point index '%d' (?) but actor '%s' does not have sounds pointer. offset(%5.3f, %5.3f, %5.3f)",
                        hotPoint, target->IdText(), at.x, at.y, at.z);
                }
            } else {
                LogWarning__5CGameFPCce(_g_Game, "Sound hotpoint '%s' on %s not found!", m_hotPoint.c_str(), target->IdText());
            }
        } else if (target->m_sounds.Get() && !(m_placement & 5)) {
            SET_SOUND_OFFSET(target->m_sounds.Get(), m_offset)
        }
        DoApply(target->m_sounds.Get(), target->m_level, target);
        break;
    }
    case 1: {
        CLevel* level = target->m_level;
        if (!level)
            return;
        if ((m_actions & 0x1001) && !SubsystemControl__13DebugSettings.disabled) {
            level->m_sounds->LoadSound(m_sound, m_slot, 1);
            if (!CanPlay(target, m_sound))
                return;
            PLACE_SOUND(level->m_sounds, position)
            SET_SOUND_DISTANCE(level->m_sounds, special)
            if (m_placement) {
                if (m_placement & 1) {
                    if (!level->m_collision)
                        return;
                    vector3 offset = level->m_collision->m_contact.m_touchPoint - position;
                    SET_SOUND_OFFSET(level->m_sounds, offset)
                }
                if (m_placement & 2) {
                    if (!level->m_collision)
                        return;
                    SET_SOUND_MATERIAL(level->m_sounds, level->m_collision->m_materialTypes)
                }
                if ((m_placement & 4) && GroundOf(target)) {
                    if (!GroundOf(target)->m_isValid)
                        return;
                    vector3 offset = GroundOf(target)->TouchPoint() - position;
                    if (m_slot == 0) {
                        level->m_sounds->SetMaterialType(m_sound, GroundOf(target)->m_soundKind);
                        level->m_sounds->SetOffset(m_sound, offset);
                    } else {
                        level->m_sounds->SetMaterialType(m_slot, GroundOf(target)->m_soundKind);
                        level->m_sounds->SetOffset(m_slot, offset);
                    }
                }
            }
        }
        DoApply(level->m_sounds, level, 0);
        break;
    }
    case 2: {
        CLevel* level = target->m_level;
        if (!level)
            return;
        if ((m_actions & 0x1001) && !SubsystemControl__13DebugSettings.disabled) {
            GlobalSounds()->LoadSound(m_sound, m_slot, 1);
            if (!CanPlay(target, m_sound))
                return;
            PLACE_SOUND(GlobalSounds(), position)
            SET_SOUND_DISTANCE(GlobalSounds(), special)
            if (m_placement) {
                if (m_placement & 1) {
                    if (!level->m_collision)
                        return;
                    vector3 offset = level->m_collision->m_contact.m_touchPoint - position;
                    SET_SOUND_OFFSET(GlobalSounds(), offset)
                }
                if (m_placement & 2) {
                    if (!level->m_collision)
                        return;
                    SET_SOUND_MATERIAL(GlobalSounds(), level->m_collision->m_materialTypes)
                }
                if ((m_placement & 4) && GroundOf(target)) {
                    if (!GroundOf(target)->m_isValid)
                        return;
                    vector3 offset = GroundOf(target)->TouchPoint() - position;
                    if (m_slot == 0) {
                        GlobalSounds()->SetMaterialType(m_sound, GroundOf(target)->m_soundKind);
                        GlobalSounds()->SetOffset(m_sound, offset);
                    } else {
                        GlobalSounds()->SetMaterialType(m_slot, GroundOf(target)->m_soundKind);
                        GlobalSounds()->SetOffset(m_slot, offset);
                    }
                }
            }
        }
        DoApply(GlobalSounds(), level, 0);
        break;
    }
    }
}

// 0x80062240 (1824 bytes): Apply__21CLinkEventToPlaySoundCFP9CParticle
// The parts of CParticle that this file uses. Its own header (particle_types.hpp) has other forms of the shared classes.
class CParticle {
public:
    char unknown0[16];
    vector3 m_position;  // 16
    char unknown28[416];
    CSounds* sounds;     // 444
    char unknown448[4];
    // 452: the method table
#define SLOTS(a, b, c, d, e) virtual void Slot##a(); virtual void Slot##b(); virtual void Slot##c(); virtual void Slot##d(); virtual void Slot##e();
    SLOTS(1, 2, 3, 4, 5) SLOTS(6, 7, 8, 9, 10) SLOTS(11, 12, 13, 14, 15)
#undef SLOTS
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void PlaySound(const CSoundInfo& sound, int slot);  // 20
    CLevel* Level() const;
    vector3 Position() const { return m_position; }
};
void SuppressSounds__6CLevelFi(CLevel*, int suppress);

static inline const vector3& TouchPointOf(const CCollision* collision) { return collision->m_contact.m_touchPoint; }

void CLinkEventToPlaySound::Apply(CParticle* particle) const {
    vector3 position = particle->Position();
    int special = 0;
    if (m_placement & 8)
        special = 1;
    if (!particle || m_actions == 0 || SubsystemControl__13DebugSettings.disabled)
        return;
    if (m_actions & 0x100) {
        if (particle->sounds)
            particle->sounds->SuppressSound(CSounds::kSuppressedByEvent);
    } else if (m_actions & 0x200) {
        if (particle->sounds)
            particle->sounds->UnSuppressSound();
    } else if (m_actions & 0x400) {
        if (particle->Level())
            SuppressSounds__6CLevelFi(particle->Level(), 1);
    } else if (m_actions & 0x800) {
        if (particle->Level())
            SuppressSounds__6CLevelFi(particle->Level(), 0);
    } else if (m_actions & 0x4000) {
        if (particle->Level()) {
            for (LinkActorIterator it(particle->Level()); it.HasMore(); ++it) {
                if (it.actor->m_sounds.Get())
                    fn_80080DC0(it.actor->m_sounds.Get());
            }
            if (particle->Level()->m_sounds)
                fn_80080DC0(particle->Level()->m_sounds);
        }
    }
    switch (m_owner) {
    case 0:
        if ((m_actions & 0x1001) && !SubsystemControl__13DebugSettings.disabled) {
            particle->PlaySound(m_sound, m_slot);
            PLACE_SOUND(particle->sounds, position)
            SET_SOUND_DISTANCE(particle->sounds, special)
            if (m_placement & 1) {
                const CCollision* collision = particle->Level()->m_collision;
                if (!collision)
                    return;
                vector3 offset = TouchPointOf(collision) - position;
                SET_SOUND_OFFSET(particle->sounds, offset)
            }
            if (m_placement & 2) {
                const CCollision* collision = particle->Level()->m_collision;
                if (!collision)
                    return;
                SET_SOUND_MATERIAL(particle->sounds, collision->m_materialTypes)
            }
        }
        if ((m_placement & 1) == 0) {
            SET_SOUND_OFFSET(particle->sounds, m_offset)
        }
        DoApply(particle->sounds, particle->Level(), 0);
        break;
    case 1: {
        CLevel* level = particle->Level();
        if (!level)
            return;
        if ((m_actions & 0x1001) && !SubsystemControl__13DebugSettings.disabled) {
            unsigned int* handle = level->m_sounds->LoadSound(m_sound, m_slot, 1);
            if (m_slot == 0)
                level->m_sounds->SetPosition(handle, position);
            else
                level->m_sounds->SetPosition(m_slot, position);
            SET_SOUND_DISTANCE(level->m_sounds, special)
            if (m_placement) {
                if (m_placement & 1) {
                    if (!level->m_collision)
                        return;
                    vector3 offset = TouchPointOf(level->m_collision) - position;
                    if (m_slot == 0)
                        level->m_sounds->SetOffset(handle, offset);
                    else
                        level->m_sounds->SetOffset(m_slot, offset);
                }
                if (m_placement & 2) {
                    if (!level->m_collision)
                        return;
                    if (m_slot == 0)
                        level->m_sounds->SetMaterialType(handle, level->m_collision->m_materialTypes);
                    else
                        level->m_sounds->SetMaterialType(m_slot, level->m_collision->m_materialTypes);
                }
            }
        }
        DoApply(level->m_sounds, level, 0);
        break;
    }
    case 2: {
        CLevel* level = particle->Level();
        if (!level)
            return;
        if ((m_actions & 0x1001) && !SubsystemControl__13DebugSettings.disabled) {
            GlobalSounds()->LoadSound(m_sound, m_slot, 1);
            PLACE_SOUND(GlobalSounds(), position)
            SET_SOUND_DISTANCE(GlobalSounds(), special)
            if (m_placement) {
                if (m_placement & 1) {
                    if (!level->m_collision)
                        return;
                    vector3 offset = TouchPointOf(level->m_collision) - position;
                    SET_SOUND_OFFSET(GlobalSounds(), offset)
                }
                if (m_placement & 2) {
                    if (!level->m_collision)
                        return;
                    SET_SOUND_MATERIAL(GlobalSounds(), level->m_collision->m_materialTypes)
                }
            }
        }
        DoApply(GlobalSounds(), level, 0);
        break;
    }
    }
}

extern "C" {
// 0x80062960 (932 bytes): DoApply__21CLinkEventToPlaySoundCFP7CSoundsP6CLevelP6CActor
}

void CLinkEventToPlaySound::DoApply(CSounds* sounds, CLevel* level, CActor* actor) const {
    int special = (m_placement & 8) != 0;
    if (!sounds)
        return;
    if (m_slot == 0) {
        if (m_actions & 2)
            sounds->StopSound(m_sound, m_fadeOut);
        else if (m_actions & 4)
            sounds->PauseSound(m_sound);
        else if (m_actions & 8)
            sounds->ResumeSound(m_sound);
        else if (m_actions & 0x10)
            sounds->RemoveSound(m_sound, m_fadeOut);
        if (m_actions & 0x20) {
            if (m_volumeMode == 0)
                sounds->ChangeVolume(m_sound, m_volume, 0.0f, 1);
            else
                sounds->ChangeVolume(m_sound, m_volume, 0.0f, 0);
        }
        if (m_actions & 0x80) {
            if (m_panMode == 0)
                sounds->ChangePan(m_sound, m_pan, 0.0f, 1);
            else
                sounds->ChangePan(m_sound, m_pan, 0.0f, 0);
        }
        if (m_actions & 0x40) {
            if (m_pitchMode == 0)
                sounds->ChangePitch(m_sound, 1, m_pitch, 0.0f);
            else
                sounds->ChangePitch(m_sound, 0, m_pitch, 0.0f);
        }
        if (m_actions & 0x2001) {
            sounds->PlayASound(m_sound, level);
            if (actor)
                actor->HandlePlayedSound(m_sound, m_slot, m_distance, special);
        }
    } else {
        if (m_actions & 2)
            sounds->StopSound(m_slot, m_fadeOut);
        else if (m_actions & 4)
            sounds->PauseSound(m_slot);
        else if (m_actions & 8)
            sounds->ResumeSound(m_slot);
        else if (m_actions & 0x10)
            sounds->RemoveSound(m_slot, m_fadeOut);
        if (m_actions & 0x20) {
            if (m_volumeMode == 0)
                sounds->ChangeVolume(m_slot, m_volume, 0.0f, 1);
            else
                sounds->ChangeVolume(m_slot, m_volume, 0.0f, 0);
        }
        if (m_actions & 0x80) {
            if (m_panMode == 0)
                sounds->ChangePan(m_slot, m_pan, 0.0f, 1);
            else
                sounds->ChangePan(m_slot, m_pan, 0.0f, 0);
        }
        if (m_actions & 0x40) {
            if (m_pitchMode == 0)
                sounds->ChangePitch(m_slot, 1, m_pitch, 0.0f);
            else
                sounds->ChangePitch(m_slot, 0, m_pitch, 0.0f);
        }
        if (m_actions & 0x2001) {
            sounds->PlayASound(m_slot, level);
            if (actor)
                actor->HandlePlayedSound(m_sound, m_slot, m_distance, special);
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

// 0x80062D04 (380 bytes): ParseProperty__21CLinkEventToPlaySoundFR15CTextFileParser
int CLinkEventToPlaySound::ParseProperty(CTextFileParser& parser) {
    int result = 0;
    if (parser.GetProperty(this, m_MemberProperties__21CLinkEventToPlaySound)) {
        result = 1;
        if (parser == &lbl_8025D88C[0]) {
            if (m_distance == 0)
                m_distance = _g_Game->DefaultSoundDistance();
            else if (m_distance < 0)
                m_distance = 0;
        } else if (parser == &lbl_8025D860[0]) {
            if (m_fadeOut == 0.0f)
                m_fadeOut = -1.0f;
        }
    } else if (parser == "SoundFile") {
        if (m_sound.Parse(parser.Value()))
            result = 1;
    } else {
        result = CLinkEvent::ParseProperty(parser);
    }
    return result;
}

extern "C" {
// 0x80062E80 (568 bytes): Apply__22CLinkEventToChangeModeCFP6CActorP6CActorP6CActor
extern int lbl_802A4AC0;            // how many more times each warning appears
extern int lbl_802A4AC4;
extern int lbl_802A4AC8;
}

static inline int ModeOf(const CActor* actor) { return actor->m_mode.Get() ? actor->m_mode->m_current : 0; }
static inline bool HasMode(const CActor* actor, const char* name) { return actor->ModeInfo(name) != 0; }

void CLinkEventToChangeMode::Apply(CActor*, CActor*, CActor* target) const {
    switch (m_who) {
    case 0:
    case 1:
        break;
    case 2:
        target = target->m_level->Player(0);
        break;
    }
    if (m_usesParent == 0) {
        if (target) {
            const char* old = m_oldMode.c_str();
            if (m_oldMode.length() == 0 || x_stricmp(target->ModeName(), old) == 0) {
                if (m_newMode.length() == 0) {
                    if (ModeOf(target))
                        target->PlayAnyModeAnimation();
                } else {
                    target->SetMode(m_newMode.c_str());
                }
            }
        }
    } else {
        NarrateLink__5CGameFP6CActorPCce(_g_Game, target, "Change mode");
        CActor* child = target->DrivingMachinePart();
        if (child) {
            const char* mode = m_defaultMode.c_str();
            if (HasMode(target, child->ModeName()))
                mode = child->ModeName();
            if (mode && *mode) {
                if (!target->SetMode(mode) && lbl_802A4AC0 > 0) {
                    lbl_802A4AC0--;
                    LogWarning__5CGameFPCce(_g_Game, "Could not set the child's mode to '%s' (for actor '%s').", mode, target->m_name);
                }
            } else if (lbl_802A4AC4 > 0) {
                lbl_802A4AC4--;
                LogWarning__5CGameFPCce(_g_Game, "Could not find a valid parent or child mode to change to (for actor '%s').",
                                        target->m_name);
            }
        } else if (lbl_802A4AC8 > 0) {
            lbl_802A4AC8--;
            LogWarning__5CGameFPCce(_g_Game, "This child does NOT appear to have a parent (for actor '%s').", target->m_name);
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

// 0x800630B8 (772 bytes): Apply__25CLinkEventToChangeCounterCFP6CActorP6CActorP6CActor
static inline CCounters* CountersOf(const CActor* actor) { return actor->m_specialties.IsNull() ? 0 : actor->m_specialties->m_counters; }
static inline int RoundToInt(float value) { return static_cast<int>(value < 0.0f ? value - 0.5f : value + 0.5f); }

void CLinkEventToChangeCounter::Apply(CActor*, CActor*, CActor* target) const {
    if (!CountersOf(target))
        return;
    const CCounters* counters = CountersOf(target);
    int number = m_counter;
    int first = number ? number : 1;
    int last = number;
    if (last == 0)
        last = counters->m_counters.Size();
    switch (m_action) {
    case 1:
        NarrateLink__5CGameFP6CActorPCce(_g_Game, target, "Counter %i: set to %i", number, m_value);
        for (int i = first; i <= last; i++)
            target->SetCounter(i, m_value);
        break;
    case 2:
        NarrateLink__5CGameFP6CActorPCce(_g_Game, target, "Counter %i: add %i", number, m_value);
        for (int i = first; i <= last; i++)
            target->AddToCounter(i, m_value);
        break;
    case 3:
        NarrateLink__5CGameFP6CActorPCce(_g_Game, target, "Counter %i: toggle", number);
        for (int i = first; i <= last; i++)
            target->ToggleCounter(i);
        break;
    case 4:
        NarrateLink__5CGameFP6CActorPCce(_g_Game, target, "Counter %i: hold", number);
        target->HoldCounter(m_counter);
        break;
    case 5:
        NarrateLink__5CGameFP6CActorPCce(_g_Game, target, "Counter %i: release %i", number);
        target->ReleaseCounter(m_counter);
        break;
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
        if (first == last) {
            NarrateLink__5CGameFP6CActorPCce(_g_Game, target, "Counter %i: copy into m1..m5", number);
            int channel = m_action - 5;
            target->m_level->m_calculator->m_channels[channel] = counters->At(m_counter).m_value;
        }
        break;
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
        if (first == last) {
            NarrateLink__5CGameFP6CActorPCce(_g_Game, target, "Counter %i: copy from m1..m5", m_counter);
            int channel = m_action - 10;
            int value = RoundToInt(target->m_level->m_calculator->m_channels[channel]);
            target->SetCounter(m_counter, value);
        }
        break;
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
void TriggerClockEvents__6CLevelFPC17CGeneralClockTime(CLevel*, const CGeneralClockTime*);
}

void CLinkEventToChangeTimeOfDay::Apply(CActor*, CActor* source, CActor*) const {
    CLevel* level = source->m_level;
    CGeneralClock* clock = level->m_clock;
    CGeneralClockTime before = clock->m_time;
    switch (m_action) {
    case 0:
        NarrateLink__5CGameFP6CActorPCce(_g_Game, 0, "Time of day: add");
        if (m_days)
            clock->AddDays(m_days);
        if (m_hours)
            clock->AddHours(m_hours);
        if (m_minutes)
            clock->AddMinutes(m_minutes);
        if (m_seconds != 0.0f)
            clock->AddSeconds(m_seconds);
        TriggerClockEvents__6CLevelFPC17CGeneralClockTime(level, &before);
        break;
    case 1:
        NarrateLink__5CGameFP6CActorPCce(_g_Game, 0, "Time of day: set");
        if (m_days > 0)
            clock->SetDays(m_days);
        if (m_hours > 0)
            clock->SetHours(m_hours);
        if (m_minutes > 0)
            clock->SetMinutes(m_minutes);
        if (m_seconds > 0.0f)
            clock->SetSeconds(m_seconds);
        TriggerClockEvents__6CLevelFPC17CGeneralClockTime(level, &before);
        break;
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

// 0x80063530 (608 bytes): RemoveChannelConnections__FR6CActorP6CActorQ219CMachinePartFormula17OutputChannelType
static inline void RemoveConnections(CActor* from, CActor* to, int channel) {
    for (int i = 0; i < from->ChannelConnectionCount(); i++) {
        CMachineConnection* connection = from->ChannelConnection(i);
        if ((to == 0 || connection->m_actor.Get() == to) &&
            (channel == 0 || connection->m_formula.m_channel == channel)) {
            from->RemoveChannelConnection(i);
            i--;
        }
    }
}

void CLinkEventToDisconnectChannels::Apply(CActor*, CActor* source, CActor* target) const {
    NarrateLink__5CGameFP6CActorPCce(_g_Game, target, "Channel: Disconnect");
    if (m_actions & 1)
        RemoveConnections(source, target, m_channel);
    if (m_actions & 2)
        RemoveConnections(target, source, m_channel);
    if (m_actions & 4) {
        for (int i = 0; i < target->ChannelDriverCount(); i++)
            RemoveConnections(target->ChannelDriver(i), target, m_channel);
    }
    if (m_actions & 8)
        RemoveConnections(target, 0, m_channel);
}

extern "C" {
extern const char lbl_8025DF60[] = "Shp";
extern const char lbl_8025DF64[] = "Thp";
extern const CProperty m_MemberProperties__18CLinkEventToAttach[] = {
    {lbl_8025DF60, 15, 48, 0}, {lbl_8025DF64, 15, 52, 0}, {lbl_8025D550, 4, 56, 0}, {lbl_8025D5F4, 14, 60, 0},
    {0, 0, 0, 0},
};
}
