// Vexx (GJXP51) - CSoundManager: loads and plays the audio objects
// INFERRED: the file name, from the class.
// Range: 0x8007EABC - 0x8007F0F4.
#include "game/post_effect_and_sound_types.hpp"

#pragma interface

// Strings of the inline functions in x_debug.hpp, not used in this build
extern const char lbl_80261D90[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_80261DBC[] = "OS HALTED in DebugHalt()\n";

inline int HasSounds(const CSoundManager* self) { return self->sounds != 0; }
inline void UseHeap(unsigned int heap) { ignore_arena_count__FRCUi(heap); }

extern "C" {
// 0x8007EABC: constructor
CSoundManager* __ct__13CSoundManagerFv(CSoundManager* self) {
    self->sounds = 0;
    self->heap = 1;
    CSoundsData* sounds = __ct__7CSoundsFv(sym_nw__19CGameClassAllocatorUi(24));
    if (self->sounds)
        __dt__7CSoundsFv(self->sounds, 3);
    self->enabled = 0;
    self->sounds = sounds;
    self->frame = 0;
    return self;
}

// 0x8007EB28: destructor
void __dt__13CSoundManagerFv(CSoundManager* self, int flags) {
    UseHeap(self->heap);
    if (self->sounds)
        __dt__7CSoundsFv(self->sounds, 3);
    if (flags & 1)
        operator delete(self);
}

// 0x8007EB88
void ShutDown__13CSoundManagerFv() { AAA_ShutDown(); }

// INFERRED: limits of the audio driver
struct AudioSettings {
    int voices;             // 0
    int streams;            // 4
    int unknown8;
    int size12;
    int unknown16;
    int size20;
    int unknown24;
    int size28;
    int unknown32;
};
// 0x8007EBA8: Initialize
void Initialize__13CSoundManagerFPCc(CSoundManager* self, const char* path) {
    AudioSettings settings;
    settings.voices = 36;
    settings.streams = 25;
    settings.unknown8 = 0;
    settings.size12 = 4096;
    settings.unknown16 = 0;
    settings.size20 = 4096;
    settings.unknown24 = 0;
    settings.size28 = 4096;
    settings.unknown32 = 1;
    if (AAA_Initialize(path, 44100, 20.0f, 0, &settings) == 0)
        self->enabled = 1;
}

// 0x8007EC34
void InitializePS2TreeFile__13CSoundManagerFPCc(CSoundManager*, char* path) { AAA_InitializePS2Treefile(path); }

// 0x8007EC58
void InitializeHelperAppPath__13CSoundManagerFPCc(CSoundManager*, const char* path) { AAA_InitializeHelperAppPath(path); }

// 0x8007EC7C
void Tick__13CSoundManagerFv(CSoundManager* self) {
    if (self->enabled == 1) {
        UseHeap(self->heap);
        AAA_AudioDriverTick();
        UseHeap(self->heap);
        if (HasSounds(self))
            TriggerAllUniversalSoundLinks__5CGameFv(_g_Game);
        self->frame = (self->frame + 1) % 4;
    }
}

// 0x8007ED24
void Update__13CSoundManagerFP5CGameP6CLevel(CSoundManager* self, CGame* game, CLevel* level) {
    UseHeap(self->heap);
    Update__7CSoundsFP5CGameP6CLevel(self->sounds, game, level);
    UseHeap(self->heap);
}

// 0x8007ED84: CleanupAfterLevelDeletion
void CleanupAfterLevelDeletion__13CSoundManagerFv(CSoundManager* self) {
    if (self->enabled == 1) {
        UseHeap(self->heap);
        for (int i = 0; i < 100; ++i)
            AAA_AudioDriverTick();
        UseHeap(self->heap);
    }
}

// 0x8007EDEC
AudioInstance* LoadAudioObject__13CSoundManagerFi(CSoundManager* self, int id, int now) {
    UseHeap(self->heap);
    if (AAA_CheckStream__Fi(id) == 0 && now == 0)
        AAA_SetDiskConfidence(1);
    else
        AAA_SetDiskConfidence(0);
    AudioInstance* audio = AAA_LoadAudioObject(id);
    AAA_SetDiskConfidence(1);
    UseHeap(self->heap);
    return audio;
}

// 0x8007EE80
int PlayAudioObject__13CSoundManagerFPvi(CSoundManager* self, AudioInstance* audio, int count) {
    UseHeap(self->heap);
    int result = AAA_PlayAudioObject(audio, count);
    UseHeap(self->heap);
    return result;
}

// 0x8007EEE4: PauseAudioObject
void PauseAudioObject__13CSoundManagerFPv(CSoundManager* self, AudioInstance* audio) {
    UseHeap(self->heap);
    AAA_PauseAudioObject(audio);
    UseHeap(self->heap);
}

// 0x8007EF38: ResumeAudioObject
void ResumeAudioObject__13CSoundManagerFPv(CSoundManager* self, AudioInstance* audio) {
    UseHeap(self->heap);
    AAA_ResumeAudioObject(audio);
    UseHeap(self->heap);
}

// 0x8007EF8C
void sym_CSoundManager_StopAudioObject(CSoundManager* self, AudioInstance* audio, float time) {
    UseHeap(self->heap);
    AAA_StopAudioObject(audio, time);
    UseHeap(self->heap);
}

// 0x8007EFF0: FreeAudioObject
void FreeAudioObject__13CSoundManagerFPv(CSoundManager* self, AudioInstance* audio) {
    UseHeap(self->heap);
    AAA_FreeAudioObject(audio);
    UseHeap(self->heap);
}

// 0x8007F044
void sym_CSoundManager_PauseAll(CSoundManager* self) {
    UseHeap(self->heap);
    if (self->enabled == 1)
        AAA_PauseAll();
    UseHeap(self->heap);
}

// 0x8007F09C
void sym_CSoundManager_ResumeAll(CSoundManager* self) {
    UseHeap(self->heap);
    if (self->enabled == 1)
        AAA_ResumeAll();
    UseHeap(self->heap);
}
}

// No function here reads this constant: it belongs to a function that the original linker removed.
extern const float lbl_80261DDC = 0.0f;
