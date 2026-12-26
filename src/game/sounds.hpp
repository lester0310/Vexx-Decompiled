#ifndef GAME_SOUNDS_HPP
#define GAME_SOUNDS_HPP

// CSounds: the sounds of an actor, a particle or a level. Class and function names are from the PS2 build; member names are descriptive.
// Include it after vector3 and CGameClassAllocator, which come from actor_components.hpp.
class CActor;
class CLevel;
class CMicrophone;
class CParticle;
class CSoundInfo;
class CGame;
struct AAA_PARM_NAME;
struct AAA_SOURCE_3D_INFO;

class CSounds : public CGameClassAllocator {
public:
    enum eSoundSuppressState { kNotSuppressed, kSuppressedByEvent = 1, kSuppressedByUpdate = 2 };  // INFERRED: the names of the values
    enum eCategoryIndex { kFirstCategory };
    struct CSoundList;  // one loaded sound

    // An x_std::vector. INFERRED: the name
    struct CSoundVector {
        struct Allocator {
            Allocator() {}
        };
        CSoundVector(const Allocator& allocator = Allocator());
        ~CSoundVector();
        void reserve(unsigned int count);
        void push_back(const CSoundList& sound);
        CSoundList* erase(CSoundList* sound);
        CSoundList* begin() const { return m_first; }
        CSoundList* end() const { return m_last; }
        inline unsigned int size() const;

        int m_allocator;
        CSoundList* m_first;
        CSoundList* m_last;
        CSoundList* m_end;
    };

    CSounds();
    ~CSounds();
    void SuppressSound(eSoundSuppressState state);
    void UnSuppressSound();
    int IsSoundSuppressed();
    void Update(CGame* game, CLevel* level);
    void Update(CLevel* level);
    void Update(const CMicrophone* microphone, CActor* actor);
    void Update(const CMicrophone* microphone, const CParticle* particle);
    void RemoveAllSounds();  // INFERRED: the name

    // A sound is chosen by its slot, by its description or by its handle (which LoadSound returns).
    unsigned int* LoadSound(const CSoundInfo& sound, int slot, int keepsLoaded);
    int PlayASound(const CSoundInfo& sound, CLevel* level);
    int PlayASound(int slot, CLevel* level);
    int StopSound(const CSoundInfo& sound, float fadeOut);
    int StopSound(int slot, float fadeOut);
    int PauseSound(const CSoundInfo& sound);
    int PauseSound(int slot);
    int ResumeSound(const CSoundInfo& sound);
    int ResumeSound(int slot);
    int RemoveSound(const CSoundInfo& sound, float fadeOut);
    int RemoveSound(int slot, float fadeOut);
    int ChangeVolume(const CSoundInfo& sound, float volume, int isRelative, float seconds);
    int ChangeVolume(int slot, float volume, int isRelative, float seconds);
    int ChangePan(const CSoundInfo& sound, float pan, int isRelative, float seconds);
    int ChangePan(int slot, float pan, int isRelative, float seconds);
    int ChangePitch(const CSoundInfo& sound, float pitch, int isRelative, float seconds);
    int ChangePitch(int slot, float pitch, int isRelative, float seconds);
    float GetVolume(int slot) const;
    float GetPitch(int slot) const;
    int SetMaterialType(unsigned int* handle, unsigned int type);
    int SetMaterialType(const CSoundInfo& sound, unsigned int type);
    int SetMaterialType(int slot, unsigned int type);
    int SetHotPoint(const CSoundInfo& sound, int hotPoint);
    int SetHotPoint(int slot, int hotPoint);
    int SetOffset(unsigned int* handle, const vector3& offset);
    int SetOffset(const CSoundInfo& sound, const vector3& offset);
    int SetOffset(int slot, const vector3& offset);
    int SetPosition(unsigned int* handle, const vector3& position);
    int SetPosition(const CSoundInfo& sound, const vector3& position);
    int SetPosition(int slot, const vector3& position);
    int SetSoundDistance(const CSoundInfo& sound, int distance, int isLooped);
    int SetSoundDistance(int slot, int distance, int isLooped);
    void SetCategoryValue(eCategoryIndex category, const AAA_PARM_NAME& parameter, float value);
    void GetCollisionMaterialTypeAndModifierSoundIndex(unsigned int material, int& type, int& modifier);

    // The same for a sound that is found already. m_sounds.end() stands for none.
    CSoundList* FindSound(unsigned int* handle);
    CSoundList* FindSound(const CSoundInfo& sound);
    CSoundList* FindSound(int slot);
    CSoundList* FindSound(int slot) const;
    CSoundList* FindLoadedSound(int slot) const;  // INFERRED: the name; 0 for none
    unsigned int* LoadSound(const CSoundInfo& info, CSoundList*& sound, int slot, int keepsLoaded);
    int PlayASound(CSoundList*& sound, CLevel* level);
    int StopAndFreeSound(CSoundList*& sound, float fadeOut);
    void FreeStoppedSound(CSoundList* sound);     // INFERRED: the name; or marks it as stopped
    int Volume(CSoundList* sound, float volume, int isRelative, float seconds);
    int Pan(CSoundList* sound, float pan, int isRelative, float seconds);
    int Pitch(CSoundList* sound, float pitch, int isRelative, float seconds);
    int SetMaterialType(CSoundList* sound, unsigned int type);
    int SetHotPoint(CSoundList* sound, int hotPoint);
    int SetOffset(CSoundList* sound, const vector3& offset);
    int SetPosition(CSoundList* sound, const vector3& position);
    int SetSoundDistance(CSoundList* sound, int distance, int isLooped);
    unsigned int* SetModulatorValues(const CSoundInfo& sound);  // loads it. The PS2 name has a second argument
    void FindSoundVirtualMicrophone(const CLevel* level, AAA_SOURCE_3D_INFO& source);
    int IsSoundWithinDistance(CSoundList*& sound, CLevel* level);
    vector3 GetListenerPosition();

    // INFERRED: the names
    inline CSoundList* FindByInfo(const CSoundInfo& info) const;
    inline CSoundList* FindBySlot(int slot) const;
    inline CSoundList* FindByHandle(const unsigned int* handle) const;

    CSoundVector m_sounds;  // 4
    int m_suppressed;       // 20: eSoundSuppressState
};

#endif
