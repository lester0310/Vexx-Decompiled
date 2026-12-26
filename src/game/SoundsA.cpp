// Vexx (GJXP51) - SoundsA
// Range: 0x8007F0F4 - 0x80080610.
#include "game/post_effect_and_sound_types.hpp"

#pragma interface

// Strings of the inline functions in x_debug.hpp, not used in this build
extern const char lbl_80261DE0[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_80261E0C[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_80261E28[] = "Filename not saved in release builds.";

extern "C" {
// 0x8007F0F4: LoadSound
AudioInstance* LoadSound__7CSoundsFRC10CSoundInfoRPQ27CSounds10CSoundListii(CSoundsData* self, const CSoundInfo& info, CSoundList*& sound, int slot, int always) {
    if (!_g_Game->soundManager->enabled)
        return 0;
    if (info.id == -1) {
        LogWarning__5CGameFPCce(_g_Game, "LoadSound: Invalid SoundId = -1");
        return 0;
    }
    if (slot == 0)
        sound = FindSound__7CSoundsFRC10CSoundInfo(self, info);
    else
        sound = FindSound__7CSoundsFi(self, slot);
    AudioInstance* audio;
    if (sound == self->sounds.end() || always == 0) {
        CSoundList entry;
        Copy__10CSoundInfoFRC10CSoundInfo(&entry.info, info);
        audio = SetModulatorValues__7CSoundsFRC10CSoundInfoPUi(self, info);
        entry.slot = slot;
        entry.audio = audio;
        if (!audio) {
            if (lbl_802A4B28 > 0) {
                --lbl_802A4B28;
                LogWarning__5CGameFPCce(_g_Game, "LoadSound couldn't load sound");
            }
        } else {
            fn_80231134(&self->sounds, entry);
            sound = self->sounds.end() - 1;
            AAA_OBJECTSTATUS status;
            AAA_GetAudioObjectStatus(entry.audio, &status);
            if (status.category == 2)
                AAA_SetInstanceVariance(entry.audio, 2, _g_Game->language);
        }
    } else {
        audio = sound->audio;
    }
    return audio;
}

// 0x8007F2B4: LoadSound
AudioInstance* LoadSound__7CSoundsFRC10CSoundInfoii(CSoundsData* self, const CSoundInfo& info, int slot, int always) {
    CSoundList* sound = self->sounds.end();
    if (!_g_Game->soundManager->enabled)
        return 0;
    if (slot == 0)
        sound = FindSound__7CSoundsFRC10CSoundInfo(self, info);
    else
        sound = FindSound__7CSoundsFi(self, slot);
    if (sound != self->sounds.end()) {
        AAA_OBJECTSTATUS status;
        AAA_GetAudioObjectStatus(sound->audio, &status);
        if (status.type == 32) {
            StopAndFreeSound__7CSoundsFRPQ27CSounds10CSoundListf(self, sound, -1.0f);
            if (slot == 0)
                sound = FindSound__7CSoundsFRC10CSoundInfo(self, info);
            else
                sound = FindSound__7CSoundsFi(self, slot);
        }
    }
    if (slot != 0 && sound != self->sounds.end()) {
        sym_CSoundManager_StopAudioObject(_g_Game->soundManager, sound->audio, 0.0f);
        FreeAudioObject__13CSoundManagerFPv(_g_Game->soundManager, sound->audio);
        fn_80231024(&self->sounds, sound);
    }
    return LoadSound__7CSoundsFRC10CSoundInfoRPQ27CSounds10CSoundListii(self, info, sound, slot, always);
}

// 0x8007F418
int PlayASound__7CSoundsFRPQ27CSounds10CSoundListP6CLevel(CSoundsData* self, CSoundList*& sound, CLevel* level) {
    int found = 0;
    if (!_g_Game->soundManager->enabled)
        return 0;
    if (sound != self->sounds.end()) {
        if (self->suppressed == 1 || (self->suppressed == 2 && sound->distance > 0)) {
            if (sound->looped == 1)
                sound->state = CSoundList::StateWaiting;
        } else {
            if (!level)
                level = _g_Game->levels.top();
            if (sound->distance <= 0) {
                int result = PlayAudioObject__13CSoundManagerFPvi(_g_Game->soundManager, sound->audio, -200);
                if (result < 0)
                    LogWarning__5CGameFPCce(_g_Game, "failed to play sound. err:%d  Sound %d", result, sound->info.id);
                sound->state = CSoundList::StatePlaying;
            } else if (IsSoundWithinDistance__7CSoundsFRPQ27CSounds10CSoundListP6CLevel(self, sound, level) == 1) {
                sound->state = CSoundList::StateTooFar;
            } else if (sound->looped == 1) {
                sound->state = CSoundList::StateWaiting;
            } else {
                sound->state = CSoundList::StatePlaying;
            }
        }
        found = 1;
    } else {
        LogWarning__5CGameFPCce(_g_Game, "Trying to play sound %d that wasn't loaded.", sound->info.id);
    }
    return found;
}

// 0x8007F598: SetMaterialType
int SetMaterialType__7CSoundsFPQ27CSounds10CSoundListUi(CSoundsData* self, CSoundList* sound, unsigned int material) {
    int found = 0;
    if (sound != self->sounds.end()) {
        if (material) {
            int low = 0;
            int high = 0;
            GetCollisionMaterialTypeAndModifierSoundIndex__7CSoundsFUiRiRi(self, material, low, high);
            SetVariance(sound, 0, low);
            SetVariance(sound, 1, high);
            found = 1;
        } else {
            LogWarning__5CGameFPCce(_g_Game, "no material type for SetMaterialType for sound: %d", sound->info.id);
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
void Update__7CSoundsFP5CGameP6CLevel(CSoundsData* self, CGame*, CLevel* level) {
    CSoundList* sound = self->sounds.begin();
    if (IsSoundSuppressed__7CSoundsFv(self) == 1)
        return;
    if (_g_Game->soundManager->enabled != 1)
        return;
    while (sound != self->sounds.end()) {
        switch (sound->state) {
        case CSoundList::StateTooFar:
            if (IsSoundWithinDistance__7CSoundsFRPQ27CSounds10CSoundListP6CLevel(self, sound, level) == 1) {
                int result = PlayAudioObject__13CSoundManagerFPvi(_g_Game->soundManager, sound->audio, -200);
                if (result < 0)
                    LogWarning__5CGameFPCce(_g_Game, "failed to play sound. err:%d  Sound %d", result, sound->info.id);
                sound->state = CSoundList::StatePlaying;
            }
            ++sound;
            break;
        case CSoundList::StatePlaying: {
            AAA_OBJECTSTATUS status;
            AAA_GetAudioObjectStatus(sound->audio, &status);
            if (status.isStopped) {
                if (sound->isLooped()) {
                    sound->state = CSoundList::StateWaiting;
                    ++sound;
                } else {
                    int slot = sound->slot;
                    fn_800822C8(self, sound);
                    if (slot) {
                        SoundMessage message(0, slot, 2);
                        for (ActorIterator it(level->m_actors); it.valid(); ++it)
                            (*it)->HandleMessage(40, 0, &message);
                    }
                }
            } else {
                if (sound->isLooped() && _g_Game->soundManager->frame == 0
                    && IsSoundWithinDistance__7CSoundsFRPQ27CSounds10CSoundListP6CLevel(self, sound, level) == 0) {
                    sym_CSoundManager_StopAudioObject(_g_Game->soundManager, sound->audio, -1.0f);
                    sound->state = CSoundList::StateWaiting;
                }
                if (MicrophoneCount__6CLevelCFv(level) > 1) {
                    Vec3 position = sound->info.position;
                    AAA_SOURCE_3D_INFO source;
                    source.position.x = position.x;
                    source.position.y = position.y;
                    source.position.z = position.z;
                    source.velocity.x = 0.0f;
                    source.velocity.y = 0.0f;
                    source.velocity.z = 0.0f;
                    FindSoundVirtualMicrophone__7CSoundsFPC6CLevelR18AAA_SOURCE_3D_INFO(self, level, source);
                    AAA_Set3DParameterModulatorValue(sound->audio, 0, &source.position);
                }
                ++sound;
            }
            break;
        }
        case CSoundList::StateWaiting:
            if (sound->isLooped() && _g_Game->soundManager->frame == 0
                && IsSoundWithinDistance__7CSoundsFRPQ27CSounds10CSoundListP6CLevel(self, sound, level) == 1)
                PlayASound__7CSoundsFRPQ27CSounds10CSoundListP6CLevel(self, sound, level);
            ++sound;
            break;
        default:
            ++sound;
            break;
        }
    }
}

// 0x8007F9A8: Update
void Update__7CSoundsFP6CLevel(CSoundsData* self, CLevel* level) {
    if (IsSoundSuppressed__7CSoundsFv(self) == 1)
        return;
    CSoundList* sound = self->sounds.begin();
    if (_g_Game->soundManager->enabled != 1)
        return;
    while (sound != self->sounds.end()) {
        switch (sound->state) {
        case CSoundList::StateTooFar:
            if (IsSoundWithinDistance__7CSoundsFRPQ27CSounds10CSoundListP6CLevel(self, sound, level) == 1) {
                int result = PlayAudioObject__13CSoundManagerFPvi(_g_Game->soundManager, sound->audio, -200);
                if (result < 0)
                    LogWarning__5CGameFPCce(_g_Game, "failed to play sound. err:%d  Sound %d", result, sound->info.id);
                sound->state = CSoundList::StatePlaying;
            }
            ++sound;
            break;
        case CSoundList::StatePlaying: {
            AAA_OBJECTSTATUS status;
            AAA_GetAudioObjectStatus(sound->audio, &status);
            if (status.isStopped) {
                if (sound->isLooped()) {
                    sound->state = CSoundList::StateWaiting;
                    ++sound;
                } else {
                    int slot = sound->slot;
                    fn_800822C8(self, sound);
                    if (slot) {
                        SoundMessage message(0, slot, 1);
                        for (ActorIterator it(level->m_actors); it.valid(); ++it)
                            (*it)->HandleMessage(40, 0, &message);
                    }
                }
            } else {
                if (sound->isLooped() && _g_Game->soundManager->frame == 0
                    && IsSoundWithinDistance__7CSoundsFRPQ27CSounds10CSoundListP6CLevel(self, sound, level) == 0) {
                    sym_CSoundManager_StopAudioObject(_g_Game->soundManager, sound->audio, 1.0f);
                    sound->state = CSoundList::StateWaiting;
                }
                if (MicrophoneCount__6CLevelCFv(level) > 1) {
                    Vec3 position = sound->info.position;
                    AAA_SOURCE_3D_INFO source;
                    source.position.x = position.x;
                    source.position.y = position.y;
                    source.position.z = position.z;
                    source.velocity.x = 0.0f;
                    source.velocity.y = 0.0f;
                    source.velocity.z = 0.0f;
                    FindSoundVirtualMicrophone__7CSoundsFPC6CLevelR18AAA_SOURCE_3D_INFO(self, level, source);
                    AAA_Set3DParameterModulatorValue(sound->audio, 0, &source.position);
                }
                ++sound;
            }
            break;
        }
        case CSoundList::StateWaiting:
            if (sound->isLooped() && _g_Game->soundManager->frame == 0
                && IsSoundWithinDistance__7CSoundsFRPQ27CSounds10CSoundListP6CLevel(self, sound, level) == 1)
                PlayASound__7CSoundsFRPQ27CSounds10CSoundListP6CLevel(self, sound, level);
            ++sound;
            break;
        default:
            ++sound;
            break;
        }
    }
}

// 0x8007FCD4
void Update__7CSoundsFPC11CMicrophoneP6CActor(CSoundsData* self, const CMicrophone*, CActor* actor) {
    if (self->sounds.size() == 0)
        return;
    if (IsSoundSuppressed__7CSoundsFv(self) == 1)
        return;
    if (_g_Game->soundManager->enabled != 1)
        return;
    CSoundList* sound = self->sounds.begin();
    while (sound != self->sounds.end()) {
        switch (sound->state) {
        case CSoundList::StateTooFar:
            if (IsSoundWithinDistance__7CSoundsFRPQ27CSounds10CSoundListP6CLevel(self, sound, actor->level) == 1) {
                int result = PlayAudioObject__13CSoundManagerFPvi(_g_Game->soundManager, sound->audio, -200);
                if (result < 0)
                    LogWarning__5CGameFPCce(_g_Game, "failed to play sound. err:%d  Sound %d", result, sound->info.id);
                sound->state = CSoundList::StatePlaying;
            }
            ++sound;
            break;
        case CSoundList::StatePlaying: {
            AAA_SOURCE_3D_INFO source;
            AAA_OBJECTSTATUS status;
            AAA_GetAudioObjectStatus(sound->audio, &status);
            if (status.isStopped) {
                if (sound->looped == 1) {
                    sound->state = CSoundList::StateWaiting;
                    ++sound;
                } else {
                    int slot = sound->slot;
                    fn_800822C8(self, sound);
                    if (slot) {
                        SoundMessage message(0, slot, 0);
                        actor->HandleMessage(40, 0, &message);
                    }
                }
            } else if (sound->looped == 1 && _g_Game->soundManager->frame == 0
                       && IsSoundWithinDistance__7CSoundsFRPQ27CSounds10CSoundListP6CLevel(self, sound, actor->level) == 0) {
                sym_CSoundManager_StopAudioObject(_g_Game->soundManager, sound->audio, -1.0f);
                sound->state = CSoundList::StateWaiting;
                ++sound;
            } else {
                if (sound->hotPoint != -1) {
                    matrix4 place;
                    GetHotPoint__6CActorCFiR7matrix4(actor, sound->hotPoint, place);
                    Vec3 position = place.T();
                    source.position.x = position.x;
                    source.position.y = position.y;
                    source.position.z = position.z;
                } else {
                    const Vec3& position = actor->position;
                    source.position.x = position.x + sound->offset.x;
                    source.position.y = position.y + sound->offset.y;
                    source.position.z = position.z + sound->offset.z;
                }
                source.velocity.x = actor->Velocity().x;
                source.velocity.y = actor->Velocity().y;
                source.velocity.z = actor->Velocity().z;
                if (MicrophoneCount__6CLevelCFv(actor->level) > 1)
                    FindSoundVirtualMicrophone__7CSoundsFPC6CLevelR18AAA_SOURCE_3D_INFO(self, actor->level, source);
                AAA_Set3DParameterModulatorValue(sound->audio, 0, &source.position);
                AAA_Set3DParameterModulatorValue(sound->audio, 1, &source.velocity);
                ++sound;
            }
            break;
        }
        case CSoundList::StateWaiting:
            if (sound->looped == 1 && _g_Game->soundManager->frame == 0
                && IsSoundWithinDistance__7CSoundsFRPQ27CSounds10CSoundListP6CLevel(self, sound, actor->level) == 1)
                PlayASound__7CSoundsFRPQ27CSounds10CSoundListP6CLevel(self, sound, actor->level);
            ++sound;
            break;
        default:
            ++sound;
            break;
        }
    }
}

// 0x8008004C: Update
void Update__7CSoundsFPC11CMicrophonePC9CParticle(CSoundsData* self, const CActor* microphone, const CParticle* particle) {
    if (self->sounds.size() == 0)
        return;
    if (!microphone)
        return;
    if (IsSoundSuppressed__7CSoundsFv(self) == 1)
        return;
    if (_g_Game->soundManager->enabled != 1)
        return;
    CSoundList* sound = self->sounds.begin();
    while (sound != self->sounds.end()) {
        switch (sound->state) {
        case CSoundList::StateTooFar:
            if (IsSoundWithinDistance__7CSoundsFRPQ27CSounds10CSoundListP6CLevel(self, sound, microphone->level) == 1) {
                int result = PlayAudioObject__13CSoundManagerFPvi(_g_Game->soundManager, sound->audio, -200);
                if (result < 0)
                    LogWarning__5CGameFPCce(_g_Game, "failed to play sound. err:%d  Sound %d", result, sound->info.id);
                sound->state = CSoundList::StatePlaying;
            }
            ++sound;
            break;
        case CSoundList::StatePlaying: {
            AAA_SOURCE_3D_INFO source;
            AAA_OBJECTSTATUS status;
            AAA_GetAudioObjectStatus(sound->audio, &status);
            if (status.isStopped) {
                if (sound->looped == 1) {
                    sound->state = CSoundList::StateWaiting;
                    ++sound;
                } else if (status.flags & 2) {
                    StopAndErase(self, sound, -1.0f);
                } else {
                    sound->state = CSoundList::StateStopped;
                    ++sound;
                }
            } else {
                if (sound->looped == 1 && _g_Game->soundManager->frame == 0
                    && IsSoundWithinDistance__7CSoundsFRPQ27CSounds10CSoundListP6CLevel(self, sound, microphone->level) == 0) {
                    sym_CSoundManager_StopAudioObject(_g_Game->soundManager, sound->audio, -1.0f);
                    sound->state = CSoundList::StateWaiting;
                }
                source.position.x = particle->Position().x + sound->offset.x;
                source.position.y = particle->Position().y + sound->offset.y;
                source.position.z = particle->Position().z + sound->offset.z;
                source.velocity.x = particle->Velocity().x;
                source.velocity.y = particle->Velocity().y;
                source.velocity.z = particle->Velocity().z;
                AAA_Set3DParameterModulatorValue(sound->audio, 0, &source.position);
                AAA_Set3DParameterModulatorValue(sound->audio, 1, &source.velocity);
                ++sound;
            }
            break;
        }
        case CSoundList::StateWaiting:
            if (sound->looped == 1 && _g_Game->soundManager->frame == 0
                && IsSoundWithinDistance__7CSoundsFRPQ27CSounds10CSoundListP6CLevel(self, sound, microphone->level) == 1)
                PlayASound__7CSoundsFRPQ27CSounds10CSoundListP6CLevel(self, sound, microphone->level);
            ++sound;
            break;
        default:
            ++sound;
            break;
        }
    }
}

// 0x80080388: Volume
int Volume__7CSoundsFPQ27CSounds10CSoundListfif(CSoundsData*, CSoundList* sound, int relative, float volume, float time) {
    float value;
    if (relative == 1) {
        if (AAA_GetParameterModulatorValue(sound->audio, 0, &value) == 0) {
            value += volume;
            if (value > 1.0f)
                value = 1.0f;
            else if (value < -1.0f)
                value = -1.0f;
            if (AAA_SetParameterModulatorValue(sound->audio, 0, value, time) != 0)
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
        if (AAA_SetParameterModulatorValue(sound->audio, 0, value, time) != 0)
            LogWarning__5CGameFPCce(_g_Game, "Volume failed to set modulator.");
    }
    return 1;
}

// 0x800804CC: Pan
int Pan__7CSoundsFPQ27CSounds10CSoundListfif(CSoundsData*, CSoundList* sound, int relative, float pan, float time) {
    float value;
    if (relative == 1) {
        if (AAA_GetParameterModulatorValue(sound->audio, 1, &value) == 0) {
            value += pan;
            if (value > 1.0f)
                value = 1.0f;
            else if (value < -1.0f)
                value = -1.0f;
            if (AAA_SetParameterModulatorValue(sound->audio, 1, value, time) != 0)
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
        if (AAA_SetParameterModulatorValue(sound->audio, 1, value, time) != 0)
            LogWarning__5CGameFPCce(_g_Game, "Pan failed to set modulator.");
    }
    return 1;
}
}
