// Vexx (GJXP51) - CSounds: the sounds of an actor, a particle or a level
// Range: 0x8007F0F4 - 0x80082434 (13120 bytes, 65 functions). INFERRED: the file name, from the class.
// Built with -mps-float. Owns .rodata 0x80261DE0-0x80262148, so the constants must stay literals.
#include "game/actor.hpp"

// Strings of the inline functions in x_debug.hpp, not used in this build
extern const char lbl_80261DE0[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_80261E0C[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_80261E28[] = "Filename not saved in release builds.";

// Which sound to play, and how. sound_info.hpp has a shorter form.
struct SoundVariance {
    signed char m_id;
    signed char m_value;
};
class CSoundInfo {
public:
    CSoundInfo();
    void Copy(const CSoundInfo& other);
    void SetPosition(const vector3& position);

    int unknown0;
    vector3 m_position;            // 4
    short m_number;                // 16: -1 for none
    SoundVariance m_variances[4];  // 18
    signed char m_varianceCount;   // 26
};

struct CSounds::CSoundList {
    enum { StatePlaying = 1, StateStopped = 2, StateWaiting = 3, StateTooFar = 4 };
    CSoundList() {
        m_slot = -1;
        m_hotPoint = -1;
        m_handle = 0;
        m_state = 0;
        m_offset.x = 0.0f;
        m_offset.y = 0.0f;
        m_offset.z = 0.0f;
        m_distance = 20;
        m_isLooped = 0;
    }
    bool IsLooped() const { return m_isLooped == 1; }

    vector3 m_offset;              // 0: from the actor
    short m_hotPoint;              // 12: -1 for none
    short m_distance;              // 14: it is silent when it is farther away; 0 for no limit
    signed char m_slot;            // 16: chosen by the owner, 0 for none
    unsigned char m_state;         // 17
    unsigned char m_isLooped;      // 18
    unsigned int* m_handle;        // 20: of the audio driver
    CSoundInfo m_info;             // 24
};
inline unsigned int CSounds::CSoundVector::size() const { return static_cast<unsigned int>(m_last - m_first); }

// Structures of the audio driver. audio_driver.hpp has more.
struct AAA_PARM_NAME {
    int m_name;
};
struct AAA_VECTOR {                // INFERRED: the name. Without a constructor, as in C
    float x, y, z;
};
struct AAA_SOURCE_3D_INFO {
    AAA_VECTOR position;
    AAA_VECTOR velocity;
    char unknown24[80];
};
struct AAA_LISTENER_3D_INFO {
    AAA_VECTOR position;
    char unknown12[100];
};
struct AAA_OBJECTSTATUS {
    int isStopped;
    int flags;                     // 4: 2: can be freed. INFERRED
    int type;                      // 8
    int category;                  // 12
};

class CSoundManager {
public:
    unsigned int* LoadAudioObject(int number, int);
    int PlayAudioObject(void* handle, int);
    void StopAudioObject(void* handle, float fadeOut);
    void FreeAudioObject(void* handle);
    void PauseAudioObject(void* handle);
    void ResumeAudioObject(void* handle);

    CSounds* m_sounds;             // 0
    signed char m_frame;           // 4: counts from 0 to 3
    unsigned char m_isEnabled;     // 5
};
// The levels of the game; the last one is the current one
struct LevelList {
    int empty() const { return m_last <= m_first; }
    CLevel*& back() { return *(m_last - 1); }
    CLevel* top() { return empty() ? 0 : back(); }

    int m_allocator;
    CLevel **m_first, **m_last, **m_end;
};
class CGame {
public:
    char unknown0[8];
    LevelList m_levels;            // 8
    char unknown24[184];
    CSoundManager* m_soundManager; // 208
    int unknown212;
    int m_language;                // 216. INFERRED
};

class CMicrophone : public CActor {
public:
    void MakeLocal(vector3& v);
};
class CParticle {
public:
    vector3 Position() const { return m_position; }
    const vector3& Velocity() const { return m_velocity; }

    char unknown0[16];
    vector3 m_position;            // 16
    char unknown28[8];
    vector3 m_velocity;            // 36
};
class CActorTree {
public:
    // CActorTree::CConstDeepIterator
    struct iterator {
        iterator(const CActorTree* tree) : m_actor(tree->m_count ? tree->m_first : 0) {}
        int valid() const { return m_actor != 0; }
        CActor* operator*() const { return m_actor; }
        void operator++() __asm__("__pp__Q210CActorTree18CConstDeepIteratorFv");

        CActor* m_actor;
    };
    CActor* m_first;
    int unknown4;
    int m_count;                   // 8
};

// The data of a message to an actor. INFERRED: the base class; the loops of CSounds::Update need its nested constructor.
struct Message {
    int m_type;
    Message(int type) : m_type(type) {}
};
struct SoundMessage : Message {
    int m_slot;
    int m_kind;
    SoundMessage(int type, int slot, int kind) : Message(type), m_slot(slot), m_kind(kind) {}
};

extern "C" {
extern CGame* _g_Game;
// The original tools aligned each data section to 8 bytes, ours only to 4; the attribute gives the retail address. A port can drop it.
int s_FailedSoundReportsLeft __attribute__((aligned(8))) = 3;  // how many more failed sounds are reported
extern int SubsystemControl__13DebugSettings[];
void LogWarning__5CGameFPCce(CGame*, const char*, ...);
int AAA_CategorySetModulatorValue(int category, int name, float value);
int AAA_GetAudioObjectStatus(unsigned int*, AAA_OBJECTSTATUS*);
int AAA_SetInstanceVariance(unsigned int*, int name, int value);
int AAA_SetParameterModulatorValue(unsigned int*, int name, float value, float time);
int AAA_GetParameterModulatorValue(unsigned int*, int name, float* value);
int AAA_Set3DParameterModulatorValue(unsigned int*, int name, void* value);   // 0: the place of the sound, 1: its velocity
int AAA_Get3DParameterModulatorValue(unsigned int*, int name, void* value);
void AAA_Get3dListenerValue(AAA_LISTENER_3D_INFO*);
}

inline float DistanceSquared(const vector3& a, const vector3& b) {
    vector3 offset = a - b;
    return offset.x * offset.x + offset.y * offset.y + offset.z * offset.z;
}
inline void Transform(const matrix4& m, vector3& v) {
    vector3 result(m.M[0][0] * v.x + m.M[1][0] * v.y + m.M[2][0] * v.z + m.M[3][0],
                   m.M[0][1] * v.x + m.M[1][1] * v.y + m.M[2][1] * v.z + m.M[3][1],
                   m.M[0][2] * v.x + m.M[1][2] * v.y + m.M[2][2] * v.z + m.M[3][2]);
    v = result;
}
inline void CMicrophone::MakeLocal(vector3& v) {
    if (m_oldParts != 0) {
        RecomputeMatrices(m_parent ? m_parent->Refresh() : 0);
        m_oldParts = 0;
    }
    Transform(m_worldToObject, v);
}
inline vector3 Translation(const matrix4& m) { return vector3(m.M[3][0], m.M[3][1], m.M[3][2]); }
inline const vector3& Velocity(const CActor& actor) { return actor.m_physics ? actor.m_physics->m_velocity : CActor::m_ZeroVector; }
inline void SetVariance(CSounds::CSoundList* sound, int index, int value) { AAA_SetInstanceVariance(sound->m_handle, sound->m_info.m_variances[index].m_id, value); }
inline void StopAndErase(CSounds::CSoundVector& sounds, CSounds::CSoundList*& sound, float fadeOut) {
    if (sound != sounds.end()) {
        _g_Game->m_soundManager->StopAudioObject(sound->m_handle, fadeOut);
        _g_Game->m_soundManager->FreeAudioObject(sound->m_handle);
        sound = sounds.erase(sound);
    }
}

// The searches; they give the end of the list when nothing is found
inline CSounds::CSoundList* CSounds::FindByInfo(const CSoundInfo& info) const {
    const CSoundVector& sounds = m_sounds;
    for (CSoundList* sound = sounds.begin(); sound != sounds.end(); ++sound) {
        if (sound->m_info.m_number == info.m_number)
            return sound;
    }
    return m_sounds.end();
}
inline CSounds::CSoundList* CSounds::FindBySlot(int slot) const {
    const CSoundVector& sounds = m_sounds;
    for (CSoundList* sound = sounds.begin(); sound != sounds.end(); ++sound) {
        if (sound->m_slot == slot)
            return sound;
    }
    return m_sounds.end();
}
inline CSounds::CSoundList* CSounds::FindByHandle(const unsigned int* handle) const {
    const CSoundVector& sounds = m_sounds;
    for (CSoundList* sound = sounds.begin(); sound != sounds.end(); ++sound) {
        if (sound->m_handle == handle)
            return sound;
    }
    return m_sounds.end();
}

// 0x8007F0F4: LoadSound
unsigned int* CSounds::LoadSound(const CSoundInfo& info, CSoundList*& sound, int slot, int always) {
    if (!_g_Game->m_soundManager->m_isEnabled)
        return 0;
    if (info.m_number == -1) {
        LogWarning__5CGameFPCce(_g_Game, "LoadSound: Invalid SoundId = -1");
        return 0;
    }
    if (slot == 0)
        sound = FindSound(info);
    else
        sound = FindSound(slot);
    unsigned int* audio;
    if (sound == m_sounds.end() || always == 0) {
        CSoundList entry;
        entry.m_info.Copy(info);
        audio = SetModulatorValues(info);
        entry.m_slot = slot;
        entry.m_handle = audio;
        if (!audio) {
            if (s_FailedSoundReportsLeft > 0) {
                --s_FailedSoundReportsLeft;
                LogWarning__5CGameFPCce(_g_Game, "LoadSound couldn't load sound");
            }
        } else {
            m_sounds.push_back(entry);
            sound = m_sounds.end() - 1;
            AAA_OBJECTSTATUS status;
            AAA_GetAudioObjectStatus(entry.m_handle, &status);
            if (status.category == 2)
                AAA_SetInstanceVariance(entry.m_handle, 2, _g_Game->m_language);
        }
    } else {
        audio = sound->m_handle;
    }
    return audio;
}

// 0x8007F2B4: LoadSound
unsigned int* CSounds::LoadSound(const CSoundInfo& info, int slot, int always) {
    CSoundList* sound = m_sounds.end();
    if (!_g_Game->m_soundManager->m_isEnabled)
        return 0;
    if (slot == 0)
        sound = FindSound(info);
    else
        sound = FindSound(slot);
    if (sound != m_sounds.end()) {
        AAA_OBJECTSTATUS status;
        AAA_GetAudioObjectStatus(sound->m_handle, &status);
        if (status.type == 32) {
            StopAndFreeSound(sound, -1.0f);
            if (slot == 0)
                sound = FindSound(info);
            else
                sound = FindSound(slot);
        }
    }
    if (slot != 0 && sound != m_sounds.end()) {
        _g_Game->m_soundManager->StopAudioObject(sound->m_handle, 0.0f);
        _g_Game->m_soundManager->FreeAudioObject(sound->m_handle);
        m_sounds.erase(sound);
    }
    return LoadSound(info, sound, slot, always);
}

// 0x8007F418
int CSounds::PlayASound(CSoundList*& sound, CLevel* level) {
    int found = 0;
    if (!_g_Game->m_soundManager->m_isEnabled)
        return 0;
    if (sound != m_sounds.end()) {
        if (m_suppressed == 1 || (m_suppressed == 2 && sound->m_distance > 0)) {
            if (sound->m_isLooped == 1)
                sound->m_state = CSoundList::StateWaiting;
        } else {
            if (!level)
                level = _g_Game->m_levels.top();
            if (sound->m_distance <= 0) {
                int result = _g_Game->m_soundManager->PlayAudioObject(sound->m_handle, -200);
                if (result < 0)
                    LogWarning__5CGameFPCce(_g_Game, "failed to play sound. err:%d  Sound %d", result, sound->m_info.m_number);
                sound->m_state = CSoundList::StatePlaying;
            } else if (IsSoundWithinDistance(sound, level) == 1) {
                sound->m_state = CSoundList::StateTooFar;
            } else if (sound->m_isLooped == 1) {
                sound->m_state = CSoundList::StateWaiting;
            } else {
                sound->m_state = CSoundList::StatePlaying;
            }
        }
        found = 1;
    } else {
        LogWarning__5CGameFPCce(_g_Game, "Trying to play sound %d that wasn't loaded.", sound->m_info.m_number);
    }
    return found;
}

// 0x8007F598: SetMaterialType
int CSounds::SetMaterialType(CSoundList* sound, unsigned int material) {
    int found = 0;
    if (sound != m_sounds.end()) {
        if (material) {
            int low = 0;
            int high = 0;
            GetCollisionMaterialTypeAndModifierSoundIndex(material, low, high);
            SetVariance(sound, 0, low);
            SetVariance(sound, 1, high);
            found = 1;
        } else {
            LogWarning__5CGameFPCce(_g_Game, "no material type for SetMaterialType for sound: %d", sound->m_info.m_number);
            SetVariance(sound, 0, 1);
            SetVariance(sound, 1, 1);
            found = 1;
        }
    }
    return found;
}

// Texts of removed functions; nothing here reads them.
extern const char lbl_80261F24[] = "Failed to get volume: %d.";
extern const char lbl_80261F40[] = "Failed to get pitch: %d.";
extern const char lbl_80261F5C[] = "Failed to get pan: %d.";

// 0x8007F668
void CSounds::Update(CGame*, CLevel* level) {
    CSoundList* sound = m_sounds.begin();
    if (IsSoundSuppressed() == 1)
        return;
    if (_g_Game->m_soundManager->m_isEnabled != 1)
        return;
    while (sound != m_sounds.end()) {
        switch (sound->m_state) {
        case CSoundList::StateTooFar:
            if (IsSoundWithinDistance(sound, level) == 1) {
                int result = _g_Game->m_soundManager->PlayAudioObject(sound->m_handle, -200);
                if (result < 0)
                    LogWarning__5CGameFPCce(_g_Game, "failed to play sound. err:%d  Sound %d", result, sound->m_info.m_number);
                sound->m_state = CSoundList::StatePlaying;
            }
            ++sound;
            break;
        case CSoundList::StatePlaying: {
            AAA_OBJECTSTATUS status;
            AAA_GetAudioObjectStatus(sound->m_handle, &status);
            if (status.isStopped) {
                if (sound->IsLooped()) {
                    sound->m_state = CSoundList::StateWaiting;
                    ++sound;
                } else {
                    int slot = sound->m_slot;
                    FreeStoppedSound(sound);
                    if (slot) {
                        SoundMessage message(0, slot, 2);
                        for (CActorTree::iterator it(level->m_actors); it.valid(); ++it)
                            (*it)->HandleCause(40, 0, &message);
                    }
                }
            } else {
                if (sound->IsLooped() && _g_Game->m_soundManager->m_frame == 0
                    && IsSoundWithinDistance(sound, level) == 0) {
                    _g_Game->m_soundManager->StopAudioObject(sound->m_handle, -1.0f);
                    sound->m_state = CSoundList::StateWaiting;
                }
                if (level->MicrophoneCount() > 1) {
                    vector3 position = sound->m_info.m_position;
                    AAA_SOURCE_3D_INFO source;
                    source.position.x = position.x;
                    source.position.y = position.y;
                    source.position.z = position.z;
                    source.velocity.x = 0.0f;
                    source.velocity.y = 0.0f;
                    source.velocity.z = 0.0f;
                    FindSoundVirtualMicrophone(level, source);
                    AAA_Set3DParameterModulatorValue(sound->m_handle, 0, &source.position);
                }
                ++sound;
            }
            break;
        }
        case CSoundList::StateWaiting:
            if (sound->IsLooped() && _g_Game->m_soundManager->m_frame == 0
                && IsSoundWithinDistance(sound, level) == 1)
                PlayASound(sound, level);
            ++sound;
            break;
        default:
            ++sound;
            break;
        }
    }
}

// 0x8007F9A8: Update
void CSounds::Update(CLevel* level) {
    if (IsSoundSuppressed() == 1)
        return;
    CSoundList* sound = m_sounds.begin();
    if (_g_Game->m_soundManager->m_isEnabled != 1)
        return;
    while (sound != m_sounds.end()) {
        switch (sound->m_state) {
        case CSoundList::StateTooFar:
            if (IsSoundWithinDistance(sound, level) == 1) {
                int result = _g_Game->m_soundManager->PlayAudioObject(sound->m_handle, -200);
                if (result < 0)
                    LogWarning__5CGameFPCce(_g_Game, "failed to play sound. err:%d  Sound %d", result, sound->m_info.m_number);
                sound->m_state = CSoundList::StatePlaying;
            }
            ++sound;
            break;
        case CSoundList::StatePlaying: {
            AAA_OBJECTSTATUS status;
            AAA_GetAudioObjectStatus(sound->m_handle, &status);
            if (status.isStopped) {
                if (sound->IsLooped()) {
                    sound->m_state = CSoundList::StateWaiting;
                    ++sound;
                } else {
                    int slot = sound->m_slot;
                    FreeStoppedSound(sound);
                    if (slot) {
                        SoundMessage message(0, slot, 1);
                        for (CActorTree::iterator it(level->m_actors); it.valid(); ++it)
                            (*it)->HandleCause(40, 0, &message);
                    }
                }
            } else {
                if (sound->IsLooped() && _g_Game->m_soundManager->m_frame == 0
                    && IsSoundWithinDistance(sound, level) == 0) {
                    _g_Game->m_soundManager->StopAudioObject(sound->m_handle, 1.0f);
                    sound->m_state = CSoundList::StateWaiting;
                }
                if (level->MicrophoneCount() > 1) {
                    vector3 position = sound->m_info.m_position;
                    AAA_SOURCE_3D_INFO source;
                    source.position.x = position.x;
                    source.position.y = position.y;
                    source.position.z = position.z;
                    source.velocity.x = 0.0f;
                    source.velocity.y = 0.0f;
                    source.velocity.z = 0.0f;
                    FindSoundVirtualMicrophone(level, source);
                    AAA_Set3DParameterModulatorValue(sound->m_handle, 0, &source.position);
                }
                ++sound;
            }
            break;
        }
        case CSoundList::StateWaiting:
            if (sound->IsLooped() && _g_Game->m_soundManager->m_frame == 0
                && IsSoundWithinDistance(sound, level) == 1)
                PlayASound(sound, level);
            ++sound;
            break;
        default:
            ++sound;
            break;
        }
    }
}

// 0x8007FCD4
void CSounds::Update(const CMicrophone*, CActor* actor) {
    if (m_sounds.size() == 0)
        return;
    if (IsSoundSuppressed() == 1)
        return;
    if (_g_Game->m_soundManager->m_isEnabled != 1)
        return;
    CSoundList* sound = m_sounds.begin();
    while (sound != m_sounds.end()) {
        switch (sound->m_state) {
        case CSoundList::StateTooFar:
            if (IsSoundWithinDistance(sound, actor->m_level) == 1) {
                int result = _g_Game->m_soundManager->PlayAudioObject(sound->m_handle, -200);
                if (result < 0)
                    LogWarning__5CGameFPCce(_g_Game, "failed to play sound. err:%d  Sound %d", result, sound->m_info.m_number);
                sound->m_state = CSoundList::StatePlaying;
            }
            ++sound;
            break;
        case CSoundList::StatePlaying: {
            AAA_SOURCE_3D_INFO source;
            AAA_OBJECTSTATUS status;
            AAA_GetAudioObjectStatus(sound->m_handle, &status);
            if (status.isStopped) {
                if (sound->m_isLooped == 1) {
                    sound->m_state = CSoundList::StateWaiting;
                    ++sound;
                } else {
                    int slot = sound->m_slot;
                    FreeStoppedSound(sound);
                    if (slot) {
                        SoundMessage message(0, slot, 0);
                        actor->HandleCause(40, 0, &message);
                    }
                }
            } else if (sound->m_isLooped == 1 && _g_Game->m_soundManager->m_frame == 0
                       && IsSoundWithinDistance(sound, actor->m_level) == 0) {
                _g_Game->m_soundManager->StopAudioObject(sound->m_handle, -1.0f);
                sound->m_state = CSoundList::StateWaiting;
                ++sound;
            } else {
                if (sound->m_hotPoint != -1) {
                    matrix4 place;
                    actor->GetHotPoint(sound->m_hotPoint, place);
                    vector3 position = Translation(place);
                    source.position.x = position.x;
                    source.position.y = position.y;
                    source.position.z = position.z;
                } else {
                    const vector3& position = actor->m_position;
                    source.position.x = position.x + sound->m_offset.x;
                    source.position.y = position.y + sound->m_offset.y;
                    source.position.z = position.z + sound->m_offset.z;
                }
                source.velocity.x = Velocity(*actor).x;
                source.velocity.y = Velocity(*actor).y;
                source.velocity.z = Velocity(*actor).z;
                if (actor->m_level->MicrophoneCount() > 1)
                    FindSoundVirtualMicrophone(actor->m_level, source);
                AAA_Set3DParameterModulatorValue(sound->m_handle, 0, &source.position);
                AAA_Set3DParameterModulatorValue(sound->m_handle, 1, &source.velocity);
                ++sound;
            }
            break;
        }
        case CSoundList::StateWaiting:
            if (sound->m_isLooped == 1 && _g_Game->m_soundManager->m_frame == 0
                && IsSoundWithinDistance(sound, actor->m_level) == 1)
                PlayASound(sound, actor->m_level);
            ++sound;
            break;
        default:
            ++sound;
            break;
        }
    }
}

// 0x8008004C: Update
void CSounds::Update(const CMicrophone* microphone, const CParticle* particle) {
    if (m_sounds.size() == 0)
        return;
    if (!microphone)
        return;
    if (IsSoundSuppressed() == 1)
        return;
    if (_g_Game->m_soundManager->m_isEnabled != 1)
        return;
    CSoundList* sound = m_sounds.begin();
    while (sound != m_sounds.end()) {
        switch (sound->m_state) {
        case CSoundList::StateTooFar:
            if (IsSoundWithinDistance(sound, microphone->m_level) == 1) {
                int result = _g_Game->m_soundManager->PlayAudioObject(sound->m_handle, -200);
                if (result < 0)
                    LogWarning__5CGameFPCce(_g_Game, "failed to play sound. err:%d  Sound %d", result, sound->m_info.m_number);
                sound->m_state = CSoundList::StatePlaying;
            }
            ++sound;
            break;
        case CSoundList::StatePlaying: {
            AAA_SOURCE_3D_INFO source;
            AAA_OBJECTSTATUS status;
            AAA_GetAudioObjectStatus(sound->m_handle, &status);
            if (status.isStopped) {
                if (sound->m_isLooped == 1) {
                    sound->m_state = CSoundList::StateWaiting;
                    ++sound;
                } else if (status.flags & 2) {
                    StopAndErase(m_sounds, sound, -1.0f);
                } else {
                    sound->m_state = CSoundList::StateStopped;
                    ++sound;
                }
            } else {
                if (sound->m_isLooped == 1 && _g_Game->m_soundManager->m_frame == 0
                    && IsSoundWithinDistance(sound, microphone->m_level) == 0) {
                    _g_Game->m_soundManager->StopAudioObject(sound->m_handle, -1.0f);
                    sound->m_state = CSoundList::StateWaiting;
                }
                source.position.x = particle->Position().x + sound->m_offset.x;
                source.position.y = particle->Position().y + sound->m_offset.y;
                source.position.z = particle->Position().z + sound->m_offset.z;
                source.velocity.x = particle->Velocity().x;
                source.velocity.y = particle->Velocity().y;
                source.velocity.z = particle->Velocity().z;
                AAA_Set3DParameterModulatorValue(sound->m_handle, 0, &source.position);
                AAA_Set3DParameterModulatorValue(sound->m_handle, 1, &source.velocity);
                ++sound;
            }
            break;
        }
        case CSoundList::StateWaiting:
            if (sound->m_isLooped == 1 && _g_Game->m_soundManager->m_frame == 0
                && IsSoundWithinDistance(sound, microphone->m_level) == 1)
                PlayASound(sound, microphone->m_level);
            ++sound;
            break;
        default:
            ++sound;
            break;
        }
    }
}

// 0x80080388: Volume
int CSounds::Volume(CSoundList* sound, float volume, int isRelative, float time) {
    float value;
    if (isRelative == 1) {
        if (AAA_GetParameterModulatorValue(sound->m_handle, 0, &value) == 0) {
            value += volume;
            if (value > 1.0f)
                value = 1.0f;
            else if (value < -1.0f)
                value = -1.0f;
            if (AAA_SetParameterModulatorValue(sound->m_handle, 0, value, time) != 0)
                LogWarning__5CGameFPCce(_g_Game, "Volume failed to set modulator.");
        } else {
            LogWarning__5CGameFPCce(_g_Game, "Volume failed to get modulator.");
        }
    } else {
        value = volume;
        if (value > 1.0f)
            value = 1.0f;
        else if (value < 0.0f)
            value = 0.0f;
        if (AAA_SetParameterModulatorValue(sound->m_handle, 0, value, time) != 0)
            LogWarning__5CGameFPCce(_g_Game, "Volume failed to set modulator.");
    }
    return 1;
}

// 0x800804CC: Pan
int CSounds::Pan(CSoundList* sound, float pan, int isRelative, float time) {
    float value;
    if (isRelative == 1) {
        if (AAA_GetParameterModulatorValue(sound->m_handle, 1, &value) == 0) {
            value += pan;
            if (value > 1.0f)
                value = 1.0f;
            else if (value < -1.0f)
                value = -1.0f;
            if (AAA_SetParameterModulatorValue(sound->m_handle, 1, value, time) != 0)
                LogWarning__5CGameFPCce(_g_Game, "Pan failed to set modulator.");
        } else {
            LogWarning__5CGameFPCce(_g_Game, "Pan failed to get modulator.");
        }
    } else {
        value = pan;
        if (value > 1.0f)
            value = 1.0f;
        else if (value < -1.0f)
            value = -1.0f;
        if (AAA_SetParameterModulatorValue(sound->m_handle, 1, value, time) != 0)
            LogWarning__5CGameFPCce(_g_Game, "Pan failed to set modulator.");
    }
    return 1;
}

// 0x80080610
int CSounds::Pitch(CSoundList* sound, float pitch, int isRelative, float time) {
    float value;
    if (isRelative == 1) {
        if (AAA_GetParameterModulatorValue(sound->m_handle, 3, &value) == 0) {
            value += pitch;
            if (value > 4800.0f)
                value = 4800.0f;
            else if (value < -4800.0f)
                value = -4800.0f;
            if (AAA_SetParameterModulatorValue(sound->m_handle, 3, value, time) != 0)
                LogWarning__5CGameFPCce(_g_Game, "Pitch failed to set modulator.");
        } else {
            LogWarning__5CGameFPCce(_g_Game, "Pitch failed to get modulator.");
        }
    } else {
        value = pitch;
        if (value > 4800.0f)
            value = 4800.0f;
        else if (value < -4800.0f)
            value = -4800.0f;
        if (AAA_SetParameterModulatorValue(sound->m_handle, 3, value, time) != 0)
            LogWarning__5CGameFPCce(_g_Game, "Pitch failed to set modulator.");
    }
    return 1;
}

// 0x80080754
unsigned int* CSounds::SetModulatorValues(const CSoundInfo& info) {
    unsigned int* audioObj = 0;
    if (_g_Game->m_soundManager->m_isEnabled == 1)
        audioObj = _g_Game->m_soundManager->LoadAudioObject(info.m_number, 0);
    if (audioObj != 0) {
        for (int i = 0; i < info.m_varianceCount; ++i) {
            if (AAA_SetInstanceVariance(audioObj, info.m_variances[i].m_id, info.m_variances[i].m_value) != 0)
                LogWarning__5CGameFPCce(_g_Game, "LoadAudioObject failed to set variance.");
        }
    }
    return audioObj;
}

// The text of SetCategoryValue, which was an inline function here
extern const char lbl_80262090[] = "SetCategoryValue failed";

// 0x8008081C: moves a source from the place of the nearest microphone to the first one, which the driver knows
void CSounds::FindSoundVirtualMicrophone(const CLevel* level, AAA_SOURCE_3D_INFO& source) {
    if (level->MicrophoneCount() <= 1)
        return;
    vector3 position;
    position.Set(source.position.x, source.position.y, source.position.z);
    float nearestSquare = 1e9f;
    CMicrophone* nearest = 0;
    for (int i = 1; i < level->MicrophoneCount(); ++i) {
        CMicrophone* microphone = level->Microphone(i);
        float square = DistanceSquared(microphone->m_position, position);
        if (square < nearestSquare) {
            nearestSquare = square;
            nearest = microphone;
        }
    }
    if (nearest != 0) {
        nearest->MakeLocal(position);
        source.position.x = position.x;
        source.position.y = position.y;
        source.position.z = position.z;
    }
}

// 0x80080A08
int CSounds::IsSoundWithinDistance(CSoundList*& sound, CLevel* level) {
    int isNear = 0;
    if (sound != m_sounds.end()) {
        if (sound->m_distance <= 0)
            return 1;
        if (level == 0)
            return 1;
        int count = level->MicrophoneCount();
        if (count > 1)
            return 1;
        if (count <= 0)
            return 0;
        vector3 listener;
        vector3 place;
        listener = GetListenerPosition();
        AAA_SOURCE_3D_INFO source;
        if (AAA_Get3DParameterModulatorValue(sound->m_handle, 0, &source) != -320) {
            place.x = source.position.x;
            place.y = source.position.y;
            place.z = source.position.z;
        } else {
            place = sound->m_info.m_position + sound->m_offset;
        }
        const vector3& from = listener;
        float distance = sound->m_distance;
        float limit = distance * distance;
        float x = from.x - place.x;
        float square = x * x;
        if (square > limit)
            return 0;
        float z = from.z - place.z;
        square += z * z;
        if (square > limit)
            return 0;
        float y = from.y - place.y;
        square += y * y;
        isNear = square <= limit;
    }
    return isNear;
}

inline int IsSuppressed(const CSounds& sounds) {
    int result = 1;
    if (sounds.m_suppressed == 0)
        result = 0;
    return result;
}

// 0x80080BC0
void CSounds::SuppressSound(eSoundSuppressState state) {
    if (IsSuppressed(*this) == 1)
        return;
    m_suppressed = state;
    if (m_sounds.size() == 0)
        return;
    if (_g_Game->m_soundManager->m_isEnabled != 1)
        return;
    CSoundList* sound = m_sounds.begin();
    while (sound != m_sounds.end()) {
        if (sound->m_state == CSoundList::StatePlaying && (m_suppressed == 1 || (m_suppressed == 2 && sound->m_distance > 0))) {
            AAA_OBJECTSTATUS status;
            AAA_GetAudioObjectStatus(sound->m_handle, &status);
            if (status.flags & 2) {
                StopAndErase(m_sounds, sound, -1.0f);
            } else {
                _g_Game->m_soundManager->StopAudioObject(sound->m_handle, -1.0f);
                if (sound->m_isLooped == 1)
                    sound->m_state = CSoundList::StateWaiting;
                else
                    sound->m_state = CSoundList::StateStopped;
                ++sound;
            }
        } else {
            ++sound;
        }
    }
}

// 0x80080D24
CSounds::CSounds() : m_suppressed(0) { m_sounds.reserve(32); }

// 0x80080D74
CSounds::~CSounds() { RemoveAllSounds(); }

// No code of the game reads these
extern const float lbl_802620BC = -1.0f;
extern const char lbl_802620C0[] = "Blocking on an async load for CRC=%x.\n";

// 0x80080DC0
// Name INFERRED (not recovered): describes what the code does.
void CSounds::RemoveAllSounds() {
    CSoundList* sound = m_sounds.begin();
    while (sound != m_sounds.end())
        StopAndFreeSound(sound, 0.25f);
}

// 0x80080E28
int CSounds::PlayASound(const CSoundInfo& info, CLevel* level) {
    int ret = 0;
    if (SubsystemControl__13DebugSettings[1] == 0) {
        if (_g_Game->m_soundManager->m_isEnabled == 0)
            return 0;
        CSoundList* it = FindSound(info);
        if (it != m_sounds.end())
            ret = PlayASound(it, level);
    }
    return ret;
}

// 0x80080EB4
int CSounds::PlayASound(int slot, CLevel* level) {
    int ret = 0;
    if (SubsystemControl__13DebugSettings[1] == 0) {
        if (_g_Game->m_soundManager->m_isEnabled == 0)
            return 0;
        CSoundList* it = FindSound(slot);
        if (it != m_sounds.end())
            ret = PlayASound(it, level);
    }
    return ret;
}

// 0x80080F40
int CSounds::SetMaterialType(unsigned int* handle, unsigned int type) {
    int ret = 0;
    CSoundList* it = FindSound(handle);
    if (it != m_sounds.end())
        ret = SetMaterialType(it, type);
    return ret;
}

// 0x80080F98
int CSounds::SetMaterialType(const CSoundInfo& info, unsigned int type) {
    int ret = 0;
    if (_g_Game->m_soundManager->m_isEnabled == 0)
        return 0;
    CSoundList* it = FindSound(info);
    if (it != m_sounds.end())
        ret = SetMaterialType(it, type);
    return ret;
}

// 0x80081010
int CSounds::SetMaterialType(int slot, unsigned int type) {
    int ret = 0;
    if (_g_Game->m_soundManager->m_isEnabled == 0)
        return 0;
    CSoundList* it = FindSound(slot);
    if (it != m_sounds.end())
        ret = SetMaterialType(it, type);
    return ret;
}

// 0x80081088
void CSounds::GetCollisionMaterialTypeAndModifierSoundIndex(unsigned int val, int& outLow, int& outHigh) {
    unsigned int low = 0;
    unsigned int high = 0;
    if (val != 0) {
        high = val >> 16;
        low = val & 0xFFFF;
    }
    unsigned int bits = low;
    outLow = 0;
    while (bits != 0) {
        outLow++;
        bits >>= 1;
    }
    outLow++;
    bits = high;
    outHigh = 0;
    while (bits != 0) {
        outHigh++;
        bits >>= 1;
    }
    outHigh++;
}

// 0x80081104
// Name INFERRED (not recovered): describes what the code does.
CSounds::CSoundList* CSounds::FindLoadedSound(int slot) const {
    CSoundList* ret = 0;
    CSoundList* it = FindSound(slot);
    if (it != m_sounds.end())
        ret = it;
    return ret;
}

// 0x80081148
CSounds::CSoundList* CSounds::FindSound(unsigned int* handle) {
    CSoundVector& v = m_sounds;
    CSoundList* it = v.begin();
    for (; it != v.end(); ++it) {
        if (it->m_handle == handle)
            return it;
    }
    return m_sounds.end();
}

// 0x80081184
CSounds::CSoundList* CSounds::FindSound(const CSoundInfo& info) {
    return FindByInfo(info);
}

// 0x800811C4
CSounds::CSoundList* CSounds::FindSound(int slot) {
    return FindBySlot(slot);
}

// 0x80081204
CSounds::CSoundList* CSounds::FindSound(int slot) const {
    return FindBySlot(slot);
}

// 0x80081244
int CSounds::RemoveSound(const CSoundInfo& info, float fade) {
    CSoundList* it = FindByInfo(info);
    return StopAndFreeSound(it, fade);
}

// 0x800812B0
int CSounds::RemoveSound(int slot, float fade) {
    CSoundList* it = FindBySlot(slot);
    return StopAndFreeSound(it, fade);
}

// 0x8008131C
int CSounds::StopAndFreeSound(CSoundList*& sound, float fadeOut) {
    int found = 0;
    if (sound != m_sounds.end()) {
        _g_Game->m_soundManager->StopAudioObject(sound->m_handle, fadeOut);
        _g_Game->m_soundManager->FreeAudioObject(sound->m_handle);
        sound = m_sounds.erase(sound);
        found = 1;
    }
    return found;
}

// 0x80081398
int CSounds::StopSound(const CSoundInfo& info, float fade) {
    int ret = 0;
    CSoundList* it = FindByInfo(info);
    if (it != m_sounds.end()) {
        _g_Game->m_soundManager->StopAudioObject(it->m_handle, fade);
        FreeStoppedSound(it);
        ret = 1;
    }
    return ret;
}

// 0x80081440
int CSounds::StopSound(int slot, float fade) {
    int ret = 0;
    CSoundList* it = FindBySlot(slot);
    if (it != m_sounds.end()) {
        _g_Game->m_soundManager->StopAudioObject(it->m_handle, fade);
        FreeStoppedSound(it);
        ret = 1;
    }
    return ret;
}

// 0x800814E8
int CSounds::PauseSound(const CSoundInfo& info) {
    int ret = 0;
    CSoundList* it = FindByInfo(info);
    if (it != m_sounds.end()) {
        _g_Game->m_soundManager->PauseAudioObject(it->m_handle);
        ret = 1;
    }
    return ret;
}

// 0x80081578
int CSounds::PauseSound(int slot) {
    int ret = 0;
    CSoundList* it = FindBySlot(slot);
    if (it != m_sounds.end()) {
        _g_Game->m_soundManager->PauseAudioObject(it->m_handle);
        ret = 1;
    }
    return ret;
}

// 0x80081608
int CSounds::ResumeSound(const CSoundInfo& info) {
    int ret = 0;
    CSoundList* it = FindByInfo(info);
    if (it != m_sounds.end()) {
        _g_Game->m_soundManager->ResumeAudioObject(it->m_handle);
        ret = 1;
    }
    return ret;
}

// 0x80081698
int CSounds::ResumeSound(int slot) {
    int ret = 0;
    CSoundList* it = FindBySlot(slot);
    if (it != m_sounds.end()) {
        _g_Game->m_soundManager->ResumeAudioObject(it->m_handle);
        ret = 1;
    }
    return ret;
}

// 0x80081728
int CSounds::ChangeVolume(const CSoundInfo& info, float value, int isRelative, float time) {
    int ret = 0;
    if (_g_Game->m_soundManager->m_isEnabled == 0)
        return 0;
    CSoundList* it = FindByInfo(info);
    if (it != m_sounds.end())
        ret = Volume(it, value, isRelative, time);
    return ret;
}

// 0x800817C0
int CSounds::ChangeVolume(int slot, float value, int isRelative, float time) {
    int ret = 0;
    if (_g_Game->m_soundManager->m_isEnabled == 0)
        return 0;
    CSoundList* it = FindBySlot(slot);
    if (it != m_sounds.end())
        ret = Volume(it, value, isRelative, time);
    return ret;
}

// 0x80081858
int CSounds::ChangePan(const CSoundInfo& info, float value, int isRelative, float time) {
    int ret = 0;
    if (_g_Game->m_soundManager->m_isEnabled == 0)
        return 0;
    CSoundList* it = FindByInfo(info);
    if (it != m_sounds.end())
        ret = Pan(it, value, isRelative, time);
    return ret;
}

// 0x800818F0
int CSounds::ChangePan(int slot, float value, int isRelative, float time) {
    int ret = 0;
    if (_g_Game->m_soundManager->m_isEnabled == 0)
        return 0;
    CSoundList* it = FindBySlot(slot);
    if (it != m_sounds.end())
        ret = Pan(it, value, isRelative, time);
    return ret;
}

// 0x80081988
int CSounds::ChangePitch(const CSoundInfo& info, float value, int isRelative, float time) {
    int ret = 0;
    CSoundList* it = FindByInfo(info);
    if (it != m_sounds.end())
        ret = Pitch(it, value, isRelative, time);
    return ret;
}

// 0x80081A08
int CSounds::ChangePitch(int slot, float value, int isRelative, float time) {
    int ret = 0;
    CSoundList* it = FindBySlot(slot);
    if (it != m_sounds.end())
        ret = Pitch(it, value, isRelative, time);
    return ret;
}

// 0x80081A88
float CSounds::GetVolume(int slot) const {
    float val = 0.0f;
    CSoundList* it = FindBySlot(slot);
    if (it != m_sounds.end()) {
        int err = AAA_GetParameterModulatorValue(it->m_handle, 0, &val);
        if (err != 0) {
            LogWarning__5CGameFPCce(_g_Game, lbl_80261F24, err);
            val = 0.0f;
        }
    }
    return val;
}

// 0x80081B44
float CSounds::GetPitch(int slot) const {
    float val = 0.0f;
    CSoundList* it = FindBySlot(slot);
    if (it != m_sounds.end()) {
        int err = AAA_GetParameterModulatorValue(it->m_handle, 3, &val);
        if (err != 0) {
            LogWarning__5CGameFPCce(_g_Game, lbl_80261F40, err);
            val = 0.0f;
        }
    }
    return val;
}

// 0x80081C00
int CSounds::SetHotPoint(const CSoundInfo& info, int hotPoint) {
    int ret = 0;
    CSoundList* it = FindByInfo(info);
    if (it != m_sounds.end())
        ret = SetHotPoint(it, hotPoint);
    return ret;
}

// 0x80081C80
int CSounds::SetHotPoint(int slot, int hotPoint) {
    int ret = 0;
    CSoundList* it = FindBySlot(slot);
    if (it != m_sounds.end())
        ret = SetHotPoint(it, hotPoint);
    return ret;
}

// 0x80081D00
int CSounds::SetHotPoint(CSoundList* it, int hotPoint) {
    int ret = 0;
    if (it != m_sounds.end()) {
        it->m_hotPoint = hotPoint;
        ret = 1;
    }
    return ret;
}

// 0x80081D1C
int CSounds::SetOffset(unsigned int* handle, const vector3& offset) {
    int ret = 0;
    if (_g_Game->m_soundManager->m_isEnabled == 0)
        return 0;
    CSoundList* it = FindByHandle(handle);
    if (it != m_sounds.end())
        ret = SetOffset(it, offset);
    return ret;
}

// 0x80081DB0
int CSounds::SetOffset(const CSoundInfo& info, const vector3& offset) {
    int ret = 0;
    if (_g_Game->m_soundManager->m_isEnabled == 0)
        return 0;
    CSoundList* it = FindByInfo(info);
    if (it != m_sounds.end())
        ret = SetOffset(it, offset);
    return ret;
}

// 0x80081E48
int CSounds::SetOffset(int slot, const vector3& offset) {
    int ret = 0;
    CSoundList* it = FindBySlot(slot);
    if (it != m_sounds.end())
        ret = SetOffset(it, offset);
    return ret;
}

// 0x80081EC8
int CSounds::SetOffset(CSoundList* it, const vector3& offset) {
    int ret = 0;
    if (it != m_sounds.end()) {
        AAA_SOURCE_3D_INFO source;
        it->m_offset = offset;
        AAA_Get3DParameterModulatorValue(it->m_handle, 0, &source);
        source.position.x += offset.x;
        source.position.y += offset.y;
        source.position.z += offset.z;
        AAA_Set3DParameterModulatorValue(it->m_handle, 0, &source);
        ret = 1;
    }
    return ret;
}

// 0x80081F70
int CSounds::SetPosition(unsigned int* handle, const vector3& position) {
    int ret = 0;
    CSoundList* it = FindByHandle(handle);
    if (it != m_sounds.end())
        ret = SetPosition(it, position);
    return ret;
}

// 0x80081FEC
int CSounds::SetPosition(const CSoundInfo& info, const vector3& position) {
    int ret = 0;
    if (_g_Game->m_soundManager->m_isEnabled == 0)
        return 0;
    CSoundList* it = FindByInfo(info);
    if (it != m_sounds.end())
        ret = SetPosition(it, position);
    return ret;
}

// 0x80082084
int CSounds::SetPosition(int slot, const vector3& position) {
    int ret = 0;
    if (_g_Game->m_soundManager->m_isEnabled == 0)
        return 0;
    CSoundList* it = FindBySlot(slot);
    if (it != m_sounds.end())
        ret = SetPosition(it, position);
    return ret;
}

// 0x8008211C
int CSounds::SetPosition(CSoundList* it, const vector3& position) {
    int ret = 0;
    if (it != m_sounds.end()) {
        AAA_SOURCE_3D_INFO source;
        it->m_info.SetPosition(position);
        source.position.x = position.x;
        source.position.y = position.y;
        source.position.z = position.z;
        AAA_Set3DParameterModulatorValue(it->m_handle, 0, &source);
        ret = 1;
    }
    return ret;
}

// 0x80082190
int CSounds::SetSoundDistance(const CSoundInfo& info, int distance, int isLooped) {
    int ret = 0;
    if (_g_Game->m_soundManager->m_isEnabled == 0)
        return 0;
    CSoundList* it = FindByInfo(info);
    if (it != m_sounds.end())
        ret = SetSoundDistance(it, distance, isLooped);
    return ret;
}

// 0x80082228
int CSounds::SetSoundDistance(int slot, int distance, int isLooped) {
    int ret = 0;
    CSoundList* it = FindBySlot(slot);
    if (it != m_sounds.end())
        ret = SetSoundDistance(it, distance, isLooped);
    return ret;
}

// 0x800822A8
int CSounds::SetSoundDistance(CSoundList* it, int distance, int isLooped) {
    int ret = 0;
    if (it != m_sounds.end()) {
        it->m_distance = distance;
        it->m_isLooped = isLooped;
        ret = 1;
    }
    return ret;
}

// No code of the game reads these
extern const float lbl_802620F4 = 0.0f;

// 0x800822C8
// Name INFERRED (not recovered): describes what the code does.
void CSounds::FreeStoppedSound(CSoundList* sound) {
    AAA_OBJECTSTATUS status;
    AAA_GetAudioObjectStatus(sound->m_handle, &status);
    if (status.flags & 2)
        StopAndErase(m_sounds, sound, -1.0f);
    else
        sound->m_state = CSoundList::StateStopped;
}

// 0x80082360
void CSounds::SetCategoryValue(eCategoryIndex category, const AAA_PARM_NAME& parameter, float value) {
    if (AAA_CategorySetModulatorValue(category, parameter.m_name, value) != 0)
        LogWarning__5CGameFPCce(_g_Game, lbl_80262090);
}

// 0x800823A8
vector3 CSounds::GetListenerPosition() {
    vector3 pos;
    AAA_LISTENER_3D_INFO info;
    AAA_Get3dListenerValue(&info);
    pos.Set(info.position.x, info.position.y, info.position.z);
    return pos;
}

// 0x80082410
int CSounds::IsSoundSuppressed() {
    int ret = 0;
    if (m_suppressed != 0)
        ret = 1;
    return ret;
}

// 0x80082428
void CSounds::UnSuppressSound() {
    m_suppressed = 0;
}

// Strings of the inline functions in x_debug.hpp, not used in this build
extern const float lbl_802620FC = 0.0f;
extern const char lbl_80262100[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_8026212C[] = "OS HALTED in DebugHalt()\n";
