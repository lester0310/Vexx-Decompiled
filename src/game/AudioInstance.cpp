// AudioInstance: one playing (or ready to play) sound of the AAA audio library.
// INFERRED: the file name, from the class.
//
// The class is in audio_driver.hpp, with the other classes of the library. The functions are in the order of the retail code.

#include "game/audio_driver.hpp"

// Strings of the inline functions in x_debug.hpp, not used in this build
extern "C" {
extern const char lbl_80272380[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_802723AC[] = "OS HALTED in DebugHalt()\n";
}

// The platform layer (audio_platform.cpp).
extern "C" {
int PlatformPauseSound__FP13AudioInstance(AudioInstance*);  // PlatformPauseSound
int PlatformResumeSound__FP13AudioInstance(AudioInstance*);  // PlatformResumeSound
int PlatformAbortPlayBack__FP13AudioInstance(AudioInstance*);
int x_rand__Fv();
int PlatformPlaySound__FP13AudioInstancei(AudioInstance*, int copy);  // PlatformPlaySound
int PlatformStreamIsReadyToPlay__FP13AudioInstance(AudioInstance*);            // PlatformStreamIsReadyToPlay
void PlatformResetStreamState__FP13AudioInstance(AudioInstance*);
void SetListenerProperties(ItemObject*);
int PlatformIsSamplePlaying__FP13AudioInstance(AudioInstance*);  // does the sound play?
int PlatformHasSampleStarted__FP13AudioInstance(AudioInstance*);
int PlatformIsStreamReady__FP13AudioInstance(AudioInstance*);
void fn_8014D9A0(AudioInstance*);
int PlatformPumpStreamingSound__FP13AudioInstance(AudioInstance*);
void PlatformEndStream__FP13AudioInstance(AudioInstance*);
void PlatformSwapStreamSegments__FP13AudioInstanceP13AudioInstance(AudioInstance*, AudioInstance*);
void PlatformFreeStreamCaches__FP13AudioInstance(AudioInstance*);
void PlatformSetSampleModulatorValue__FP13AudioInstance13AAA_PARM_NAMEfb(AudioInstance*, AAA_PARM_NAME, float, bool);
void PlatformSet3DSampleModulatorValue__FP13AudioInstance15AAA_3DPARM_NAMEPv(AudioInstance*, int, void*);
void PlatformGetSampleModulatorValue__FP13AudioInstance13AAA_PARM_NAMEPf(AudioInstance*, AAA_PARM_NAME, float*);  // PlatformGetSampleModulatorValue
int fn_8014D05C(AudioInstance*, void*);
int fn_8014A50C(AudioInstance*);
void PlatformShareStreamInterface__FP13AudioInstanceP13AudioInstance(AudioInstance*, AudioInstance*);
}

enum { PLAY_ANY_COPY = -200 };

// 0x8013B9A8 (644 bytes)
AudioInstance::AudioInstance(int id, void* newParent) {
    time.SetSeconds(0.0f);
    flags = INSTANCE_VALID;
    voices = 0;
    ownVolume = 1.0f;
    ownPan = 0.0f;
    ownPitch = 0.0f;
    parm11 = 0.0f;
    parm12 = 0.0f;
    channel = AUDIO_NO_CHANNEL;
    table = 0;
    playState = PLAY_STOPPED;
    parent = static_cast<AudioInstance*>(newParent);
    fadeTarget = 0.0f;
    fadeStep = 0.0f;
    parm7 = 1.0f;
    parm8 = 0.0f;
    parm9 = 0.0f;
    field104 = 0;
    copies = 0;
    parms3D = 0;
    object = AudioDriver::DriverPointer->items.FindItemObjectPtrByID(id);
    if (!object) {
        object = new ItemObject(id);
        object->references++;
        object->Info()->type = AudioDriver::DriverPointer->GetTypeFromCache(id);
        object->Info()->flags = AudioDriver::DriverPointer->GetFlagsFromCache(id);
    } else {
        object->references++;
    }
    if (object->header.flags & ITEM_IS_3D) {
        Instance3DParms* parms = parms3D = static_cast<Instance3DParms*>(GAME_NEW_BYTES(sizeof(Instance3DParms)));
        x_memset__FPvii(parms, 0, sizeof(Instance3DParms));
        parms->maximumDistance = 1000.0f;
        parms->minimumDistance = 1.0f;
    } else if (object->header.flags & ITEM_HAS_PAN) {
        parms3D = static_cast<Instance3DParms*>(GAME_NEW_BYTES(8));
        x_memset__FPvii(parms3D, 0, 8);
    }
    if (object->header.type == ITEM_INVALID) {
        object->state = ITEM_LOADED;
    } else if (object->state == ITEM_LOADED) {
        PostLoadOperations(false);
    }
}

// 0x8013BC2C (940 bytes): stops the instance and releases what it owns
int AudioInstance::Destroy(bool deleteThis) {
    bool playing = IsPlaying();
    if (flags & INSTANCE_FLAG_1024) {
        StopPlayback(0.0f, true);
        flags &= ~INSTANCE_FLAG_1024;
        return AUDIO_OK;
    }
    if (parent) {
        if (BaseParentInstance()->flags & INSTANCE_VALID) return AUDIO_HAS_PARENT;
    } else if (!AudioDriver::DriverPointer->aborting && playState != PLAY_STOPPED) {
        StopPlayback(-0.5f, true);
        if (playState != PLAY_STOPPED && playState != PLAY_STATE_8) {
            flags |= INSTANCE_DESTROY_AT_END;
            return AUDIO_STILL_PLAYING;
        }
    }
    if (flags & INSTANCE_VALID) {
        flags &= ~INSTANCE_VALID;
        AudioDriver::DriverPointer->RemoveInstanceFromPlaybackQueue(this);
        PurgePlaybackStatus();
        if (!AudioDriver::DriverPointer->items.ValidateObject(object)) {
            AudioDriver::DriverPointer->items.RemoveInstance(this);
        } else {
            switch (object->Info()->type) {
            case ITEM_STREAM: PlatformFreeStreamCaches__FP13AudioInstance(this);
            case ITEM_SAMPLE: PlatformReleaseInstanceInterface__FP13AudioInstance(this, 0); break;
            case ITEM_LIST_137: object->UnloadChildObjects(!object->Info()->Flag2(), false); break;
            case ITEM_LIST_131: {
                ListSelection* lists = selection;
                if (lists) {
                    if (lists->playing) lists->playing->clear();
                    if (lists->eligible) lists->eligible->clear();
                }
            }
            case ITEM_LIST_128:
            case ITEM_LIST_129:
            case ITEM_LIST_130:
            case ITEM_TYPE_135:
            case ITEM_LIST_138: {
                DigitalParms* parms = object->parms;
                char* numbers = reinterpret_cast<char*>(table);
                int items = parms->NumberOfItems();
                int variances = parms->NumberOfVariances();
                int offset = variances * sizeof(VARIANCE_IDVAL);
                int stride = variances + 1;
                if (object->Info()->type == ITEM_LIST_129 || object->Info()->type == ITEM_LIST_130 || object->Info()->type == ITEM_TYPE_135) stride++;
                stride *= sizeof(int);
                int position = offset;
                for (int i = 0; i < items; i++) {
                    AudioInstance* instance = *reinterpret_cast<AudioInstance**>(numbers + position);
                    if (instance) {
                        if (object->Info()->type == ITEM_TYPE_135) instance->list = 0;
                        instance->Destroy(deleteThis);
                    }
                    position += stride;
                }
            }
            }
            if (playing) object->users--;
            AudioDriver::DriverPointer->AudioInstance_CancelPendingDiskTransactions(this);
            AudioDriver::DriverPointer->items.RemoveInstance(this);
            if (object->Info()->type == ITEM_LIST_131) {
                ListSelection* lists = selection;
                delete lists->eligible;
                delete lists->playing;
            }
            object->ItemObjectDestroyer(deleteThis);
        }
        delete this;
        return AUDIO_OK;
    }
    return AUDIO_NOT_VALID;
}

// 0x8013BFD8 (252 bytes)
AudioInstance::~AudioInstance() {
    GAME_DELETE_BYTES(parms3D);
    GAME_DELETE_BYTES(table);
    GAME_DELETE_BYTES(voices);
}

// 0x8013C0D4 (776 bytes): plays the sound on a channel, or on a free one. When its data is not in memory, it starts after the load.
// Returns the channel, or an error.
int AudioInstance::Play(int newChannel, bool force) {
    ItemHeader* header = object->Info();
    if (header->type == ITEM_INVALID) return AUDIO_INVALID_OBJECT;
    if (object->state != ITEM_LOADED) {
        if (object->state == ITEM_NOT_LOADED) {
            if (header->type == ITEM_SAMPLE) {
                if (!AudioDriver::DriverPointer->RoomForSoundMemory(header->size) || !PlatformCheckRoom__FUi(object->header.size)) {
                    return AUDIO_NO_SOUND_MEMORY;
                }
            }
            object->state = ITEM_FIND_DATA;
            AudioDriver::DriverPointer->AddRequest(DiskRequest(this));
        }
        flags |= INSTANCE_FLAG_8;
        channel = newChannel;
        return AUDIO_LOADING;
    }
    if (header->type != ITEM_TYPE_136 && object->parms->slot34() && object->Users() >= object->parms->slot34()) return AUDIO_TOO_MANY_USERS;
    switch (object->header.type) {
    case ITEM_SAMPLE:
    case ITEM_TYPE_16:
    case ITEM_STREAM:
    case ITEM_TYPE_64:
        if (!voices) return AUDIO_NOT_LOADED;
    }
    if (playState != PLAY_STOPPED) {
        switch (object->header.type) {
        case ITEM_SAMPLE:
            if (!object->parms->slot31()) return AUDIO_STILL_PLAYING;
            StartPlayback(false);
            return channel;
        case ITEM_LIST_128:
        case ITEM_LIST_129:
        case ITEM_LIST_130:
        case ITEM_LIST_131:
            if (!object->parms->slot31()) return AUDIO_STILL_PLAYING;
            QueueInstance(channel, false, 0);
            StartPlayback(true);
            return channel;
        case ITEM_STREAM:
        case ITEM_TYPE_135:
        case ITEM_LIST_138:
        default: return AUDIO_STILL_PLAYING;
        }
    }
    if (newChannel != AUDIO_NO_CHANNEL) {
        if (!force && !AudioDriver::DriverPointer->IsChannelOpen(newChannel)) return AUDIO_CHANNEL_IN_USE;
    } else {
        newChannel = AudioDriver::DriverPointer->FindOpenChannel(this);
    }
    if (newChannel == AUDIO_NO_CHANNEL) return AUDIO_NO_FREE_CHANNEL;
    bool open = AudioDriver::DriverPointer->IsChannelOpen(newChannel);
    QueueInstance(newChannel, false, 0);
    AudioDriver::DriverPointer->AddInstanceToChannelQueue(this, newChannel);
    if (open) AudioDriver::DriverPointer->KickStartQueue(newChannel);
    return newChannel;
}

// A random value in value +- variance (steps of 0.01) that stays between lowest and highest.
inline float RandomValue(float value, float variance, float highest, float lowest) {
    if (variance < 0.01f) return value;
    int range = static_cast<int>(variance * 100.0f);
    float result = 0.0f;
    value *= 100.0f;
    int random = x_rand__Fv();
    float top = value + range;
    float bottom = value - range;
    if (top <= highest && bottom >= lowest) {
        if (x_rand__Fv() & 1)
            result = value - random % range;
        else
            result = value + random % range;
    } else if (top > highest) {
        if (x_rand__Fv() & 1) {
            if (random & 1) {
                if (highest != value) result = value + random % static_cast<int>(highest - value);
            } else {
                result = value - random % range;
            }
        } else {
            result = lowest + random % static_cast<int>(top - highest);
        }
    } else {
        if (x_rand__Fv() & 1) {
            if (random & 1) {
                if (lowest != value) result = value + random % static_cast<int>(lowest - value);
            } else {
                result = value + random % range;
            }
        } else {
            result = highest - random % static_cast<int>(bottom - lowest);
        }
    }
    return result / 100.0f;
}

// A random value in middle +- half of spread.
inline float RandomAround(float middle, float spread) { return x_rand__Fv() * 4.656613e-10f * spread - spread * 0.5f + middle; }

// 0x8013C3DC (4040 bytes): starts the voices of a sound, or the items of a list. The volume, pitch and pan can have a random part.
// Returns 1 when the sound, or an item of the list, is started or will start.
int AudioInstance::StartPlayback(bool force) {
    int result = 0;
    if (object->state != ITEM_LOADED || object->header.type == ITEM_INVALID) return 0;
    if (object->header.type != ITEM_TYPE_136) {
        DigitalParms* volumeParms = object->parms;
        if (volumeParms->volumeVariance != 0.0f) {
            float value = volumeParms->volume;
            if (volumeParms->volumeVariance >= 0.02f) {
                float change = x_rand__Fv() % (static_cast<int>(volumeParms->volumeVariance * 100.0f) / 2) / 100.0f;
                if (x_rand__Fv() & 1) {
                    value = volumeParms->volume - change;
                } else {
                    value = volumeParms->volume + change >= 1.0f ? 1.0f : volumeParms->volume + change;
                }
            }
            SetModulatorValue(PARM_VOLUME, value, true);
        }
        DigitalParms* pitchParms = object->parms;
        if (pitchParms->pitchVariance != 0.0f) {
            float value = pitchParms->pitch;
            if (pitchParms->pitchVariance >= 2.0f && pitchParms->pitchStep > 1.0f) {
                int random = x_rand__Fv();
                int steps = static_cast<int>(pitchParms->pitchVariance / pitchParms->pitchStep + 1.0);
                value = (random % steps) * pitchParms->pitchStep + (pitchParms->pitch - (steps / 2) * pitchParms->pitchStep);
            }
            SetModulatorValue(PARM_PITCH, value, true);
        }
        DigitalParms* panParms = object->parms;
        if (panParms->panVariance != 0.0f) {
            SetModulatorValue(PARM_PAN, RandomValue(panParms->pan, panParms->panVariance, 100.0f, -100.0f), true);
        }
        DigitalParms* positionParms = object->parms;
        if (positionParms->panPositionVariance != 0.0f) {
            SetModulatorValue(PARM_2, RandomValue(positionParms->panPosition, positionParms->panPositionVariance, 100.0f, -100.0f), true);
        }
    }
    bool isNew = State() == PLAY_STOPPED || State() == PLAY_QUEUED;
    switch (object->header.type) {
    case ITEM_TYPE_136: SetListenerProperties(object); break;
    case ITEM_SAMPLE:
    case ITEM_TYPE_16:
    case ITEM_TYPE_64:
        loopsLeft = loops;
        if (parm8 <= 0.001f) {
            time.SetSeconds(0.0f);
            if (isNew || playState > PLAY_PAUSED) {
                float start = 0.0f;
                if (playState > PLAY_PAUSED) start = ownVolume;
                if (isNew) object->users++;
                fadeStep = 0.0f;
                if (parm11 > 0.0f) {
                    int updates = static_cast<int>(AudioDriver::DriverPointer->updateRate * parm11);
                    if (updates) {
                        if (playState <= PLAY_PAUSED)
                            fadeTarget = fadeStep = ownVolume;
                        else
                            fadeTarget = fadeStep = startVolume;
                        SetModulatorValue(PARM_VOLUME, start, true);
                        fadeStep /= updates;
                    }
                } else if (playState > PLAY_PAUSED) {
                    SetModulatorValue(PARM_VOLUME, startVolume, true);
                }
            }
            if (PlatformPlaySound__FP13AudioInstancei(this, PLAY_ANY_COPY) == 0) {
                playState = PLAY_PLAYING;
                AudioDriver::DriverPointer->CallBack_Started(this);
            } else {
                playState = PLAY_STATE_8;
            }
        } else {
            float delay = RandomAround(parm8, parm9);
            time = AudioDriver::m_FrameTime + delay;
            if (isNew) object->users++;
            playState = PLAY_STATE_3;
        }
        result = 1;
        break;
    case ITEM_STREAM:
        if (State() != PLAY_STATE_3 && State() != PLAY_PLAYING && State() != PLAY_STATE_5) {
            if (PlatformStreamIsReadyToPlay__FP13AudioInstance(this) && PlatformPlaySound__FP13AudioInstancei(this, PLAY_ANY_COPY) == 0) {
                playState = PLAY_PLAYING;
                AudioDriver::DriverPointer->CallBack_Started(this);
                if (isNew) object->users++;
            } else {
                playState = PLAY_STATE_3;
            }
            loopsLeft = loops;
        }
        result = 1;
        break;
    case ITEM_LIST_128:
    case ITEM_LIST_129:
    case ITEM_LIST_130: {
        InstanceList* list = children;
        loopsLeft = loops;
        if (list && !list->empty()) {
            InstanceList::iterator entry = list->begin();
            do {
                AudioInstance* instance = *entry;
                ItemHeader* header = instance->object->Info();
                if (!(header->flags & ITEM_FLAG_16)) {
                    if (instance->object->state == ITEM_NOT_LOADED) {
                        if (AudioDriver::DriverPointer->RoomForSoundMemory(header->size) &&
                            PlatformCheckRoom__FUi(instance->object->header.size)) {
                            instance->object->SetState(ITEM_FIND_DATA);
                            DiskRequest request(REQUEST_INSTANCE, instance);
                            AudioDriver::DriverPointer->AddRequest(request);
                            result = 1;
                        } else {
                            result = 0;
                        }
                    } else if (instance->object->state != ITEM_LOADED) {
                        result = 1;
                    } else if (instance->State() == PLAY_QUEUED || instance->State() == PLAY_QUEUED_AGAIN) {
                        result = instance->StartPlayback(force);
                    }
                }
                ++entry;
            } while (entry != list->end());
        }
        if (isNew) object->users++;
        playState = PLAY_STATE_5;
        AudioDriver::DriverPointer->CallBack_Started(this);
        break;
    }
    case ITEM_LIST_131: {
        InstanceList* list = selection->playing;
        loopsLeft = loops;
        if (list && !list->empty()) {
            InstanceList::iterator entry = list->begin();
            do {
                AudioInstance* instance = *entry;
                ItemHeader* header = instance->object->Info();
                if (!(header->flags & ITEM_FLAG_16)) {
                    if (instance->object->state == ITEM_NOT_LOADED) {
                        if (AudioDriver::DriverPointer->RoomForSoundMemory(header->size) &&
                            PlatformCheckRoom__FUi(instance->object->header.size)) {
                            instance->object->SetState(ITEM_FIND_DATA);
                            DiskRequest request(REQUEST_INSTANCE, instance);
                            AudioDriver::DriverPointer->AddRequest(request);
                            result = 1;
                        } else {
                            result = 0;
                        }
                    } else if (instance->object->state != ITEM_LOADED) {
                        result = 1;
                    } else if (instance->State() == PLAY_QUEUED || instance->State() == PLAY_QUEUED_AGAIN) {
                        result = instance->StartPlayback(force);
                    }
                }
                ++entry;
            } while (!result && entry != list->end());
        }
        if (isNew) object->users++;
        playState = PLAY_STATE_5;
        AudioDriver::DriverPointer->CallBack_Started(this);
        break;
    }
    case ITEM_LIST_138:
        if (AllPartsLoaded()) {
            InstanceList* list = children;
            if (list && !list->empty()) {
                AudioInstance* instance = *list->begin();
                PlatformResetStreamState__FP13AudioInstance(instance);
                instance->StartPlayback(false);
            }
            playState = PLAY_STATE_5;
            AudioDriver::DriverPointer->CallBack_Started(this);
            if (isNew) object->users++;
        } else {
            playState = PLAY_STATE_3;
        }
        break;
    case ITEM_TYPE_135:
        if (AllPartsLoaded()) {
            sequence->instance->StartPlayback(false);
            if (isNew) object->users++;
            playState = PLAY_STATE_5;
            AudioDriver::DriverPointer->CallBack_Started(this);
        } else {
            playState = PLAY_STATE_3;
        }
        break;
    }
    return result;
}

// 0x8013D3A4 (536 bytes): lets a paused sound go on, with the items of a list.
int AudioInstance::ResumePlayback() {
    int result = AUDIO_FAILED;
    if (playState == PLAY_STOPPED || playState == PLAY_STATE_8 || playState == PLAY_FADING) {
        result = AUDIO_NOT_PLAYING;
    } else {
        switch (object->header.type) {
        case ITEM_SAMPLE:
        case ITEM_TYPE_16:
        case ITEM_STREAM:
        case ITEM_TYPE_64:
            if (playState == PLAY_PAUSED) {
                playState = PLAY_STATE_5;
                result = AUDIO_OK;
                PlatformResumeSound__FP13AudioInstance(this);
                AudioDriver::DriverPointer->CallBack_Resumed(this);
            }
            break;
        case ITEM_LIST_128:
        case ITEM_LIST_129:
        case ITEM_LIST_130:
        case ITEM_LIST_131: {
            InstanceList* list = PlayingItems();
            if (list && !list->empty()) {
                for (InstanceList::iterator entry = list->begin(); entry != list->end(); ++entry) {
                    if ((*entry)->ResumePlayback() == AUDIO_OK) result = AUDIO_OK;
                }
                AudioDriver::DriverPointer->CallBack_Resumed(this);
            }
            playState = PLAY_STATE_5;
            break;
        }
        case ITEM_LIST_138: {
            InstanceList* list = children;
            if (list && !list->empty()) (*list->begin())->ResumePlayback();
            AudioDriver::DriverPointer->CallBack_Resumed(this);
            playState = PLAY_STATE_5;
            break;
        }
        case ITEM_TYPE_135:
            if (sequence && sequence->instance) sequence->instance->ResumePlayback();
            AudioDriver::DriverPointer->CallBack_Resumed(this);
            playState = PLAY_STATE_5;
            break;
        }
    }
    return result;
}

// 0x8013D5BC (496 bytes): pauses a sound, with the items of a list.
int AudioInstance::PausePlayback() {
    int result = AUDIO_OK;
    if (State() != PLAY_PLAYING && State() != PLAY_STATE_5) {
        result = AUDIO_NOT_PLAYING;
    } else {
        switch (object->header.type) {
        case ITEM_SAMPLE:
        case ITEM_TYPE_16:
        case ITEM_STREAM:
        case ITEM_TYPE_64: PlatformPauseSound__FP13AudioInstance(this); break;
        case ITEM_LIST_128:
        case ITEM_LIST_129:
        case ITEM_LIST_130:
        case ITEM_LIST_131: {
            InstanceList* list = PlayingItems();
            if (list && !list->empty()) {
                for (InstanceList::iterator entry = list->begin(); entry != list->end(); ++entry) (*entry)->PausePlayback();
            }
            AudioDriver::DriverPointer->CallBack_Paused(this);
            break;
        }
        case ITEM_LIST_138: {
            InstanceList* list = children;
            if (list && !list->empty()) (*list->begin())->PausePlayback();
            AudioDriver::DriverPointer->CallBack_Paused(this);
            break;
        }
        case ITEM_TYPE_135:
            if (sequence && sequence->instance) sequence->instance->PausePlayback();
            AudioDriver::DriverPointer->CallBack_Paused(this);
            break;
        }
        playState = PLAY_PAUSED;
        AudioDriver::DriverPointer->CallBack_Paused(this);
    }
    return result;
}

// 0x8013D7AC (808 bytes): lets the sound fade out and stop. A time below 0 is the time of the object.
int AudioInstance::StopPlayback(float fadeTime, bool now) {
    int result;
    bool fading = true;
    if (playState == PLAY_STOPPED || playState == PLAY_STATE_8 || playState == PLAY_FADING) {
        result = AUDIO_NOT_PLAYING;
        fading = false;
    } else if (State() == PLAY_QUEUED || State() == PLAY_QUEUED_AGAIN || State() == PLAY_STATE_3) {
        startVolume = ownVolume;
        fading = false;
        result = AUDIO_NOT_PLAYING;
        playState = PLAY_STOPPED;
    } else {
        if (fadeStep == 0.0f)
            startVolume = ownVolume;
        else
            startVolume = fadeTarget;
        result = AudioDriver::DriverPointer->QueueClearPastInstance(channel, this);
        if (!now) PlayInstancesAtStop();
        switch (object->header.type) {
        case ITEM_SAMPLE:
        case ITEM_TYPE_16:
        case ITEM_STREAM:
        case ITEM_TYPE_64:
            if (State() == PLAY_PLAYING || State() == PLAY_STATE_5 || State() == PLAY_PAUSED) {
                if (fadeTime < 0.0f) fadeTime = parm12;
                fadeStep = -ownVolume;
                if (fadeTime > 0.0f) {
                    int updates = static_cast<int>(AudioDriver::DriverPointer->updateRate * fadeTime);
                    if (updates) fadeStep = -ownVolume / updates;
                }
                fadeTarget = 0.0f;
            } else {
                playState = PLAY_STOPPED;
                result = AUDIO_NOT_PLAYING;
                fading = false;
            }
            break;
        case ITEM_LIST_128:
        case ITEM_LIST_129:
        case ITEM_LIST_130:
        case ITEM_LIST_131: {
            InstanceList* list = PlayingItems();
            if (list && !list->empty()) {
                for (InstanceList::iterator entry = list->begin(); entry != list->end(); ++entry) (*entry)->StopPlayback(fadeTime, false);
            }
            break;
        }
        case ITEM_LIST_138: {
            InstanceList* list = children;
            if (list && !list->empty()) (*list->begin())->StopPlayback(fadeTime, false);
            break;
        }
        case ITEM_TYPE_135:
            if (sequence && sequence->instance) sequence->instance->StopPlayback(fadeTime, false);
            break;
        }
    }
    if (fading) playState = PLAY_FADING;
    return result;
}

// 0x8013DAD4 (232 bytes): starts the items of a list that must play when the list stops
void AudioInstance::PlayInstancesAtStop() {
    switch (object->header.type) {
    case ITEM_LIST_128:
    case ITEM_LIST_129:
    case ITEM_LIST_130:
    case ITEM_LIST_131: {
        DigitalParms* parms = object->parms;
        char* numbers = reinterpret_cast<char*>(table);
        int items = parms->NumberOfItems();
        int variances = parms->NumberOfVariances();
        int offset = variances * sizeof(VARIANCE_IDVAL);
        int stride = variances + 1;
        if (object->Info()->type == ITEM_LIST_129 || object->Info()->type == ITEM_LIST_130) stride++;
        stride *= sizeof(int);
        int position = offset;
        for (int i = 0; i < items; i++) {
            AudioInstance* instance = *reinterpret_cast<AudioInstance**>(numbers + position);
            if (instance && (instance->object->header.flags & ITEM_FLAG_16)) instance->Play(AUDIO_NO_CHANNEL, false);
            position += stride;
        }
    }
    }
}

// 0x8013DBBC (772 bytes): stops a sound at once, with the items of a list, and forgets what was chosen to play
void AudioInstance::PurgePlaybackStatus() {
    bool playing = IsPlaying();
    switch (object->header.type) {
    case ITEM_TYPE_135:
        if (sequence) sequence->instance->PurgePlaybackStatus();
        break;
    case ITEM_LIST_138: {
        InstanceList* list = children;
        AudioInstance* proxy = GetProxyInstance();
        if (list) {
            if (!list->empty()) {
                bool first = true;
                for (InstanceList::iterator entry = list->begin(); entry != list->end(); ++entry) {
                    AudioInstance* instance = *entry;
                    if (first) {
                        instance->PurgePlaybackStatus();
                        if (proxy != instance) {
                            PlatformSwapStreamSegments__FP13AudioInstanceP13AudioInstance(instance, proxy);
                            proxy->PurgePlaybackStatus();
                        }
                        first = false;
                    }
                    instance->playState = PLAY_STOPPED;
                }
                list->clear();
            }
            delete list;
        }
        children = 0;
        break;
    }
    case ITEM_LIST_128:
    case ITEM_LIST_129:
    case ITEM_LIST_130:
    case ITEM_LIST_131: {
        InstanceList* list = 0;
        if (object->Info()->type == ITEM_LIST_131) {
            if (selection) list = selection->playing;
        } else {
            list = children;
        }
        if (list && !list->empty()) {
            for (InstanceList::iterator entry = list->begin(); entry != list->end(); ++entry) (*entry)->PurgePlaybackStatus();
            list->clear();
        }
        if (object->header.type != ITEM_LIST_131) {
            delete list;
            children = 0;
        }
        break;
    }
    case ITEM_STREAM: AudioDriver::DriverPointer->AudioInstance_CancelPendingDiskTransactions(this);
    case ITEM_SAMPLE:
    case ITEM_TYPE_16:
    case ITEM_TYPE_64:
        if (playing) PlatformAbortPlayBack__FP13AudioInstance(this);
        break;
    }
    if (playing) object->users--;
    playState = PLAY_STOPPED;
}

// 0x8013DEC0 (3872 bytes): makes the instance ready to play. A list chooses the items that play now; they go to `started`, or to its own list.
void AudioInstance::QueueInstance(int newChannel, bool again, void* started) {
    channel = newChannel;
    switch (object->Info()->type) {
    case ITEM_SAMPLE:
    case ITEM_TYPE_16:
    case ITEM_STREAM:
    case ITEM_TYPE_64:
        if (!again)
            playState = PLAY_QUEUED;
        else
            playState = PLAY_QUEUED_AGAIN;
        break;
    case ITEM_TYPE_135: {
        DigitalParms* parms = object->parms;
        SequencePosition* current = 0;
        char* numbers = reinterpret_cast<char*>(table);
        int items = parms->NumberOfItems();
        int variances = parms->NumberOfVariances();
        VARIANCE_IDVAL* wanted = reinterpret_cast<VARIANCE_IDVAL*>(table);
        int stride = (variances + 2) * sizeof(int);
        int offset = variances * sizeof(VARIANCE_IDVAL);
        if (AllPartsLoaded()) {
            bool fits = false;
            for (int i = 0; i < items && !fits; i++) {
                fits = true;
                int* item = reinterpret_cast<int*>(numbers + offset);
                for (int j = 0; j < variances && fits; j++) {
                    int number = item[j + 2];
                    if (number && wanted[j].value && wanted[j].value != number) fits = false;
                }
                if (fits) {
                    SequenceEntry* entry = reinterpret_cast<SequenceEntry*>(item);
                    current = sequence;
                    if (!current) {
                        current = static_cast<SequencePosition*>(GAME_NEW_BYTES(sizeof(SequencePosition)));
                        sequence = current;
                        current->instance = entry->instance;
                        current->next = entry->next;
                    }
                    if (current->instance != entry->instance) {
                        PlatformSwapStreamSegments__FP13AudioInstanceP13AudioInstance(current->instance, entry->instance);
                        current->next = entry->next;
                        current->instance = entry->instance;
                    }
                }
                offset += stride;
            }
        }
        if (current) {
            current->instance->loopsLeft = current->instance->loops;
            current->instance->QueueInstance(newChannel, false, 0);
            playState = PLAY_QUEUED;
        } else if (!AllPartsLoaded()) {
            playState = PLAY_QUEUED;
        }
        break;
    }
    case ITEM_LIST_138: {
        InstanceList* list = new InstanceList;
        children = list;
        DigitalParms* parms = object->parms;
        char* numbers = reinterpret_cast<char*>(table);
        int items = parms->NumberOfItems();
        int variances = parms->NumberOfVariances();
        int stride = (variances + 1) * sizeof(int);
        if (items > 0) {
            int offset = variances * sizeof(VARIANCE_IDVAL);
            AudioInstance* instance;
            for (int i = 0; i < items; i++) {
                instance = *reinterpret_cast<AudioInstance**>(numbers + offset);
                if (instance) {
                    instance->field104 = field104 + 1;
                    instance->loopsLeft = instance->loops;
                    list->push_back(instance);
                    instance->QueueInstance(AUDIO_NO_CHANNEL, false, list);
                }
                offset += stride;
            }
            bool onlyStreams = false;
            while (!list->empty() && !onlyStreams) {
                InstanceList::iterator entry;
                entry = list->begin();
                onlyStreams = true;
                while (entry != list->end() && onlyStreams) {
                    instance = *entry;
                    if (instance->object->Info()->type != ITEM_STREAM) {
                        instance->playState = PLAY_STOPPED;
                        list->erase(entry);
                        onlyStreams = false;
                    } else {
                        instance->flags |= INSTANCE_IN_STREAM_LIST;
                        ++entry;
                    }
                }
            }
            if (list->empty()) {
                delete list;
                children = 0;
            }
            if (playState != PLAY_STOPPED)
                playState = PLAY_QUEUED_AGAIN;
            else
                playState = PLAY_QUEUED;
            playState = PLAY_QUEUED;
        }
        break;
    }
    case ITEM_LIST_131:
        FillPlayingList(newChannel, started);
        if (playState != PLAY_STOPPED)
            playState = PLAY_QUEUED_AGAIN;
        else
            playState = PLAY_QUEUED;
        break;
    case ITEM_LIST_128: {
        DigitalParms* parms = object->parms;
        char* numbers = reinterpret_cast<char*>(table);
        if (parms) {
            int items = parms->NumberOfItems();
            int variances = parms->NumberOfVariances();
            int stride = (variances + 1) * sizeof(int);
            if (items > 0) {
                VARIANCE_IDVAL* wanted = reinterpret_cast<VARIANCE_IDVAL*>(numbers);
                int offset = variances * sizeof(VARIANCE_IDVAL);
                InstanceList* list;
                if (!started) {
                    if (!children) {
                        list = new InstanceList;
                        children = list;
                    } else {
                        list = children;
                    }
                } else {
                    list = static_cast<InstanceList*>(started);
                }
                int position = offset;
                AudioInstance* instance;
                for (int i = 0; i < items; i++) {
                    bool fits = true;
                    int* item = reinterpret_cast<int*>(numbers + position);
                    instance = *reinterpret_cast<AudioInstance**>(numbers + position);
                    if (!instance || (instance->object->Info()->flags & ITEM_FLAG_16)) {
                        fits = false;
                    } else {
                        for (int j = 0; j < variances && fits; j++) {
                            int number = item[j + 1];
                            if (number && wanted[j].value && wanted[j].value != number) fits = false;
                        }
                    }
                    if (fits) {
                        float chance = x_rand__Fv() * 4.656613e-10f;
                        instance = *reinterpret_cast<AudioInstance**>(item);
                        instance->field104 = field104 + 1;
                        if (chance <= instance->parm7 && !(instance->object->Info()->flags & ITEM_FLAG_16)) {
                            instance->loopsLeft = instance->loops;
                            if (instance->playState == PLAY_STOPPED) {
                                list->push_back(instance);
                                instance->QueueInstance(AUDIO_NO_CHANNEL, false, started);
                            } else if (instance->copies && instance->playState != PLAY_QUEUED) {
                                instance->QueueInstance(AUDIO_NO_CHANNEL, true, started);
                            }
                        }
                    }
                    position += stride;
                }
                if (playState != PLAY_STOPPED)
                    playState = PLAY_QUEUED_AGAIN;
                else
                    playState = PLAY_QUEUED;
            }
        }
        break;
    }
    case ITEM_LIST_130: {
        DigitalParms* parms = object->parms;
        char* numbers = reinterpret_cast<char*>(table);
        if (parms) {
            bool weighted = false;
            int items = parms->NumberOfItems();
            int variances = parms->NumberOfVariances();
            VARIANCE_IDVAL* wanted = reinterpret_cast<VARIANCE_IDVAL*>(table);
            int offset = variances * sizeof(VARIANCE_IDVAL);
            int stride = (variances + 2) * sizeof(int);
            AudioInstance** candidates = static_cast<AudioInstance**>(GAME_NEW_BYTES(items * sizeof(AudioInstance*)));
            int* weights = static_cast<int*>(GAME_NEW_BYTES(items * sizeof(int)));
            int count = 0;
            int total = 0;
            int firstWeight = -1;
            if (items > 0) {
                int position = offset;
                int i;
                bool fits;
                for (i = 0; i < items; i++) {
                    fits = true;
                    int* item = reinterpret_cast<int*>(numbers + position);
                    AudioInstance* candidate = *reinterpret_cast<AudioInstance**>(numbers + position);
                    if (!candidate || (candidate->object->Info()->flags & ITEM_FLAG_16)) {
                        fits = false;
                    } else {
                        for (int j = 0; j < variances && fits; j++) {
                            int number = item[j + 2];
                            if (number && wanted[j].value && wanted[j].value != number) fits = false;
                        }
                    }
                    if (fits) {
                        weights[count] = item[1];
                        candidates[count] = *reinterpret_cast<AudioInstance**>(item);
                        count++;
                    }
                    position += stride;
                }
                if (count > 0) {
                    int unused = count;
                    for (i = 0; i < count; i++) {
                        if (candidates[i]->field104) {
                            unused--;
                        } else {
                            if (firstWeight < 0) firstWeight = weights[i];
                            if (firstWeight != weights[i]) weighted = true;
                            total += weights[i];
                        }
                    }
                    if (unused == 0) {
                        for (i = 0; i < count; i++) {
                            candidates[i]->field104 = 0;
                            if (firstWeight < 0) firstWeight = weights[i];
                            if (firstWeight != weights[i]) weighted = true;
                            total += weights[i];
                        }
                        unused = count;
                    }
                    InstanceList* list;
                    if (!started) {
                        if (!children) {
                            list = new InstanceList;
                            children = list;
                        } else {
                            list = children;
                        }
                    } else {
                        list = static_cast<InstanceList*>(started);
                    }
                    int pick;
                    if (weighted) {
                        // The original chooses an item here and then does not play it.
                        pick = x_rand__Fv() % total;
                        fits = false;
                        i = -1;
                        while (!fits) {
                            i++;
                            if (!candidates[i]->field104) {
                                pick -= weights[i];
                                if (pick <= 0) {
                                    fits = true;
                                    pick = i;
                                }
                            }
                        }
                    } else {
                        pick = x_rand__Fv() % unused;
                        if (unused != count) {
                            int index = -1;
                            i = -1;
                            do {
                                index++;
                                if (!candidates[index]->field104) i++;
                            } while (i != pick);
                            pick = index;
                        }
                        float chance = x_rand__Fv() * 4.656613e-10f;
                        AudioInstance* instance = candidates[pick];
                        instance->field104 = field104 + 1;
                        if (chance <= instance->parm7) {
                            instance->loopsLeft = instance->loops;
                            if (instance->playState == PLAY_STOPPED) {
                                instance->QueueInstance(newChannel, false, started);
                                list->push_back(instance);
                            } else if (instance->copies && instance->playState != PLAY_QUEUED) {
                                instance->QueueInstance(newChannel, true, started);
                            }
                        }
                    }
                }
                GAME_DELETE_BYTES(weights);
                GAME_DELETE_BYTES(candidates);
                if (playState != PLAY_STOPPED)
                    playState = PLAY_QUEUED_AGAIN;
                else
                    playState = PLAY_QUEUED;
            }
        }
        break;
    }
    case ITEM_LIST_129: {
        DigitalParms* parms = object->parms;
        char* numbers = reinterpret_cast<char*>(table);
        if (parms) {
            bool weighted = false;
            int items = parms->NumberOfItems();
            int variances = parms->NumberOfVariances();
            VARIANCE_IDVAL* wanted = reinterpret_cast<VARIANCE_IDVAL*>(table);
            int stride = (variances + 2) * sizeof(int);
            int offset = variances * sizeof(VARIANCE_IDVAL);
            AudioInstance** candidates = static_cast<AudioInstance**>(GAME_NEW_BYTES(items * sizeof(AudioInstance*)));
            int* weights = static_cast<int*>(GAME_NEW_BYTES(items * sizeof(int)));
            int count = 0;
            int total = 0;
            int firstWeight = -1;
            if (items > 0) {
                AudioInstance* instance;
                int i;
                bool fits;
                for (i = 0; i < items; i++) {
                    fits = true;
                    int* item = reinterpret_cast<int*>(numbers + offset);
                    instance = *reinterpret_cast<AudioInstance**>(numbers + offset);
                    if (!instance || (instance->object->Info()->flags & ITEM_FLAG_16)) {
                        fits = false;
                    } else {
                        for (int j = 0; j < variances && fits; j++) {
                            int number = item[j + 2];
                            if (number && wanted[j].value && wanted[j].value != number) fits = false;
                        }
                    }
                    if (fits) {
                        weights[count] = item[1];
                        if (firstWeight < 0) firstWeight = weights[count];
                        if (firstWeight != weights[count]) weighted = true;
                        total += weights[count];
                        candidates[count] = *reinterpret_cast<AudioInstance**>(item);
                        count++;
                    }
                    offset += stride;
                }
                if (count) {
                    int pick;
                    if (weighted) {
                        // The original chooses an item here and then does not play it.
                        pick = x_rand__Fv() % total;
                        fits = false;
                        i = -1;
                        while (!fits) {
                            i++;
                            pick -= weights[i];
                            if (pick <= 0) {
                                fits = true;
                                pick = i;
                            }
                        }
                    } else {
                        pick = x_rand__Fv() % count;
                        float chance = x_rand__Fv() * 4.656613e-10f;
                        instance = candidates[pick];
                        instance->field104 = field104 + 1;
                        if (chance <= instance->parm7) {
                            InstanceList* list;
                            if (!started) {
                                if (!children) {
                                    list = new InstanceList;
                                    children = list;
                                } else {
                                    list = children;
                                }
                            } else {
                                list = static_cast<InstanceList*>(started);
                            }
                            instance->loopsLeft = instance->loops;
                            if (instance->playState == PLAY_STOPPED) {
                                instance->QueueInstance(newChannel, false, started);
                                list->push_back(instance);
                            } else if (instance->copies && instance->playState != PLAY_QUEUED) {
                                instance->QueueInstance(newChannel, true, started);
                            }
                        }
                    }
                    if (playState != PLAY_STOPPED)
                        playState = PLAY_QUEUED_AGAIN;
                    else
                        playState = PLAY_QUEUED;
                }
                GAME_DELETE_BYTES(weights);
                GAME_DELETE_BYTES(candidates);
            }
        }
        break;
    }
    }
}

// 0x8013EDE0 (1564 bytes): the object is loaded: makes the table of a list and loads its items, or prepares the playback of a sound
void AudioInstance::PostLoadOperations(bool reloaded) {
    if (object->Info()->type != ITEM_TYPE_136) copies = object->parms->slot31();
    switch (object->Info()->type) {
    case ITEM_LIST_138:
        if (!reloaded) {
            DigitalParms* parms = object->parms;
            char* numbers = object->data;
            int items = parms->NumberOfItems();
            int variances = parms->NumberOfVariances();
            int stride = variances + 1;
            int offset = variances * sizeof(VARIANCE_IDVAL);
            stride *= sizeof(int);
            volume = parms->volume;
            table = static_cast<int*>(GAME_NEW_BYTES(object->loadedSize));
            x_memcpy_pointer(table, numbers, object->loadedSize);
            numbers = reinterpret_cast<char*>(table);
            numbers += offset;
            for (int i = 0; i < items; i++) {
                AudioInstance* instance;
                int id = *reinterpret_cast<int*>(numbers);
                *reinterpret_cast<int*>(numbers) = 0;
                AudioDriver::DriverPointer->LoadAudioObject(id, &instance, this);
                *reinterpret_cast<AudioInstance**>(numbers) = instance;
                if (instance) instance->flags |= INSTANCE_IN_STREAM_LIST;
                numbers += stride;
            }
            if (object->Info()->type == ITEM_LIST_131) FillEligibleList();
            flags |= INSTANCE_LOADED;
        }
        break;
    case ITEM_TYPE_135: {
        DigitalParms* parms = object->parms;
        AudioInstance* first = 0;
        char* numbers = object->data;
        int items = parms->NumberOfItems();
        int variances = parms->NumberOfVariances();
        int stride = variances + 2;
        int offset = variances * sizeof(VARIANCE_IDVAL);
        stride *= sizeof(int);
        volume = parms->volume;
        table = static_cast<int*>(GAME_NEW_BYTES(object->loadedSize));
        x_memcpy_pointer(table, numbers, object->loadedSize);
        numbers = reinterpret_cast<char*>(table);
        numbers += offset;
        for (int i = 0; i < items; i++) {
            int id;
            AudioInstance* instance;
            x_memcpy_pointer(&id, numbers, 4);
            *reinterpret_cast<int*>(numbers) = 0;
            AudioDriver::DriverPointer->LoadAudioObject(id, &instance, this);
            x_memcpy_pointer(numbers, &instance, 4);
            instance->list = this;
            if (instance->object->state == ITEM_LOADED && !first) {
                SequencePosition* current = sequence = static_cast<SequencePosition*>(GAME_NEW_BYTES(sizeof(SequencePosition)));
                first = instance;
                current->instance = first;
                current->next = reinterpret_cast<SequenceEntry*>(numbers)->next;
            }
            numbers += stride;
        }
        flags |= INSTANCE_LOADED;
        break;
    }
    case ITEM_LIST_128:
    case ITEM_LIST_129:
    case ITEM_LIST_130:
    case ITEM_LIST_131:
        if (!reloaded) {
            DigitalParms* parms = object->parms;
            char* numbers = object->data;
            int items = parms->NumberOfItems();
            int variances = parms->NumberOfVariances();
            int offset = variances * sizeof(VARIANCE_IDVAL);
            int stride = variances + 1;
            if (object->Info()->type == ITEM_LIST_129 || object->Info()->type == ITEM_LIST_130) stride++;
            stride *= sizeof(int);
            volume = parms->volume;
            table = static_cast<int*>(GAME_NEW_BYTES(object->loadedSize));
            x_memcpy_pointer(table, numbers, object->loadedSize);
            numbers = reinterpret_cast<char*>(table);
            numbers += offset;
            VARIANCE_IDVAL* wanted = reinterpret_cast<VARIANCE_IDVAL*>(table);
            int position = offset;
            for (int i = 0; i < items; i++) {
                int id = *reinterpret_cast<int*>(numbers);
                bool fits = true;
                ItemHeader* header = object->Info();
                if (header->flags & ITEM_FLAG_1) {
                    char* start = reinterpret_cast<char*>(table);
                    if (object->Info()->type == ITEM_LIST_130 || object->Info()->type == ITEM_LIST_129)
                        fits = IsEligible(variances, wanted, reinterpret_cast<unsigned int*>(start + position + 8), header->Flag2());
                    else
                        fits = IsEligible(variances, wanted, reinterpret_cast<unsigned int*>(start + position + 4), header->Flag2());
                }
                if (fits) {
                    AudioInstance* instance;
                    AudioDriver::DriverPointer->LoadAudioObject(id, &instance, this);
                    *reinterpret_cast<AudioInstance**>(numbers) = instance;
                } else {
                    *reinterpret_cast<AudioInstance**>(numbers) = 0;
                }
                numbers += stride;
                position += stride;
            }
            if (object->Info()->type == ITEM_LIST_131) FillEligibleList();
            flags |= INSTANCE_LOADED;
        }
        break;
    case ITEM_LIST_137:
        object->QueueChildrenForObjectLoad(!object->Info()->Flag2());
        flags &= ~INSTANCE_LOADED;
        break;
    case ITEM_SAMPLE:
        fn_8014A50C(this);
        volume = object->parms->volume;
        flags |= INSTANCE_LOADED;
        break;
    case ITEM_STREAM: {
        AudioInstance* proxy = GetProxyInstance();
        if (proxy) {
            if (proxy != this) PlatformShareStreamInterface__FP13AudioInstanceP13AudioInstance(proxy, this);
            flags |= INSTANCE_IN_STREAM_LIST;
        }
        volume = object->parms->volume;
        flags |= INSTANCE_LOADED;
        break;
    }
    case ITEM_TYPE_64:
        volume = object->parms->volume;
        flags |= INSTANCE_LOADED;
        break;
    }
    RestoreDefaultModulatorValue(PARM_ALL);
    Restore3DDefaultModulatorValue(PARM_3D_ALL);
    if (flags & INSTANCE_FLAG_8) {
        flags &= ~INSTANCE_FLAG_8;
        if (channel == AUDIO_NO_CHANNEL)
            Play(AUDIO_NO_CHANNEL, false);
        else
            StartPlayback(false);
    }
}

// The next step of a volume ramp. `current` is the volume that the ramp changes.
inline void AudioInstance::UpdateFade(const float& current) {
    if (fadeStep != 0.0f) {
        float rest = current - fadeTarget;
        if (rest < 0.0f) rest = -rest;
        float step = fadeStep;
        if (step < 0.0f) step = -step;
        if (rest < step) {
            SetModulatorValue(PARM_VOLUME, fadeTarget, true);
            fadeStep = 0.0f;
        } else {
            SetModulatorValue(PARM_VOLUME, current + fadeStep, true);
        }
    }
}

// Sets the time of the next start: now, and a delay with a random part.
inline void AudioInstance::SetNextStart() {
    float delay = RandomAround(parm8, parm9);
    time = AudioDriver::m_FrameTime + delay;
}

// 0x8013F3FC (6752 bytes): moves the playback on, one call for each update of the driver. Returns 0 when the instance has stopped.
int AudioInstance::UpdateInstancePlayStatus() {
    switch (object->header.type) {
    case ITEM_SAMPLE:
    case ITEM_TYPE_16:
    case ITEM_TYPE_64:
        switch (playState) {
        case PLAY_STATE_3:
            if (AudioDriver::m_FrameTime >= time) {
                if (PlatformPlaySound__FP13AudioInstancei(this, PLAY_ANY_COPY) == 0)
                    playState = PLAY_PLAYING;
                else
                    playState = PLAY_STATE_8;
            }
            break;
        case PLAY_PLAYING:
            if (PlatformHasSampleStarted__FP13AudioInstance(this)) playState = PLAY_STATE_5;
            break;
        case PLAY_STATE_5:
            if (!PlatformIsSamplePlaying__FP13AudioInstance(this)) {
                playState = PLAY_STATE_8;
                PlatformAbortPlayBack__FP13AudioInstance(this);
                AudioDriver::DriverPointer->CallBack_Ended(this);
                if (fadeStep != 0.0f) {
                    fadeStep = 0.0f;
                    SetModulatorValue(PARM_VOLUME, fadeTarget, true);
                }
            } else {
                UpdateFade(ownVolume);
            }
            break;
        case PLAY_FADING:
            if (PlatformIsSamplePlaying__FP13AudioInstance(this)) {
                UpdateFade(ownVolume);
                if (fadeStep == 0.0f) {
                    playState = PLAY_STATE_8;
                    PlatformAbortPlayBack__FP13AudioInstance(this);
                    AudioDriver::DriverPointer->CallBack_Stopped(this);
                    SetModulatorValue(PARM_VOLUME, startVolume, true);
                }
            } else {
                playState = PLAY_STATE_8;
                PlatformAbortPlayBack__FP13AudioInstance(this);
                AudioDriver::DriverPointer->CallBack_Stopped(this);
                fadeStep = 0.0f;
                SetModulatorValue(PARM_VOLUME, startVolume, true);
            }
            break;
        }
        break;
    case ITEM_STREAM:
        switch (playState) {
        case PLAY_STATE_3:
            if (PlatformIsStreamReady__FP13AudioInstance(this)) {
                bool isNew = State() == PLAY_STOPPED || State() == PLAY_QUEUED;
                if (PlatformPlaySound__FP13AudioInstancei(this, PLAY_ANY_COPY) == 0) {
                    playState = PLAY_PLAYING;
                    if (isNew) object->users++;
                }
            } else {
                PlatformPumpStreamingSound__FP13AudioInstance(this);
            }
            break;
        case PLAY_PLAYING:
            if (PlatformIsSamplePlaying__FP13AudioInstance(this)) playState = PLAY_STATE_5;
            break;
        case PLAY_STATE_5:
            if (!PlatformIsSamplePlaying__FP13AudioInstance(this)) {
                playState = PLAY_STATE_8;
                PlatformAbortPlayBack__FP13AudioInstance(this);
                if (fadeStep != 0.0f) {
                    fadeStep = 0.0f;
                    SetModulatorValue(PARM_VOLUME, fadeTarget, true);
                }
                AudioDriver::DriverPointer->CallBack_Ended(this);
            } else {
                UpdateFade(ownVolume);
                if (!PlatformPumpStreamingSound__FP13AudioInstance(this)) {
                    if (loops == 0) {
                        PlatformSetStreamReadFlags__FP13AudioInstance(this);
                        DiskRequest request(this);
                        AudioDriver::DriverPointer->AddRequest(request);
                    } else if (loopsLeft && --loopsLeft) {
                        PlatformSetStreamReadFlags__FP13AudioInstance(this);
                        DiskRequest request(this);
                        AudioDriver::DriverPointer->AddRequest(request);
                    } else {
                        PlatformEndStream__FP13AudioInstance(this);
                    }
                }
            }
            break;
        case PLAY_FADING:
            if (PlatformIsSamplePlaying__FP13AudioInstance(this)) {
                UpdateFade(ownVolume);
                if (fadeStep == 0.0f) {
                    playState = PLAY_STATE_8;
                    PlatformAbortPlayBack__FP13AudioInstance(this);
                    SetModulatorValue(PARM_VOLUME, startVolume, true);
                }
                if (playState != PLAY_STATE_8) PlatformPumpStreamingSound__FP13AudioInstance(this);
            } else {
                playState = PLAY_STATE_8;
                PlatformAbortPlayBack__FP13AudioInstance(this);
                AudioDriver::DriverPointer->CallBack_Stopped(this);
                SetModulatorValue(PARM_VOLUME, startVolume, true);
                AudioDriver::DriverPointer->AudioInstance_CancelPendingDiskTransactions(this);
                fadeStep = 0.0f;
            }
            break;
        }
        break;
    case ITEM_LIST_138:
        switch (playState) {
        case PLAY_STATE_3:
            if (AllPartsLoaded()) StartPlayback(false);
            break;
        case PLAY_STATE_5: {
            UpdateFade(volume);
            InstanceList* list = children;
            if (!list || list->empty()) {
                playState = PLAY_STATE_8;
                AudioDriver::DriverPointer->CallBack_Ended(this);
                if (list) {
                    delete list;
                    children = 0;
                }
            } else {
                InstanceList::iterator entry = list->begin();
                AudioInstance* instance = *entry;
                if (!instance->UpdateInstancePlayStatus()) {
                    if (instance->flags & INSTANCE_FLAG_8) {
                        fn_8014D9A0(instance);
                        instance->StartPlayback(false);
                        instance->flags &= ~INSTANCE_FLAG_8;
                    } else {
                        list = children;
                        if (list->size() == 1) {
                            entry = list->begin();
                            instance = *entry;
                            if (instance->State() == PLAY_STOPPED || instance->State() == PLAY_STATE_8) list->clear();
                        }
                        if (list->empty()) {
                            AudioInstance* proxy = GetProxyInstance();
                            if (proxy != instance) PlatformSwapStreamSegments__FP13AudioInstanceP13AudioInstance(instance, proxy);
                            instance->PurgePlaybackStatus();
                            PlatformAbortPlayBack__FP13AudioInstance(proxy);
                            PlatformResetStreamState__FP13AudioInstance(proxy);
                            playState = PLAY_STOPPED;
                            delete list;
                            children = 0;
                        }
                    }
                }
            }
            break;
        }
        case PLAY_FADING: {
            InstanceList* list = children;
            InstanceList::iterator entry = list->begin();
            if (!(*entry)->UpdateInstancePlayStatus()) {
                AudioInstance* proxy = GetProxyInstance();
                entry = list->begin();
                AudioInstance* instance = *entry;
                AudioDriver::DriverPointer->AudioInstance_CancelPendingDiskTransactions(instance);
                if (proxy != instance) PlatformSwapStreamSegments__FP13AudioInstanceP13AudioInstance(instance, proxy);
                instance->PurgePlaybackStatus();
                PlatformAbortPlayBack__FP13AudioInstance(proxy);
                PlatformResetStreamState__FP13AudioInstance(proxy);
                playState = PLAY_STOPPED;
                list->clear();
                delete list;
                children = 0;
            }
            break;
        }
        }
        break;
    case ITEM_TYPE_135:
        switch (playState) {
        case PLAY_STATE_3:
            if (AudioDriver::m_FrameTime >= time && AllPartsLoaded()) {
                QueueInstance(channel, false, 0);
                time.Set(0, 0);
                playState = PLAY_STATE_5;
            }
            break;
        case PLAY_STATE_5: {
            SequencePosition* position = sequence;
            UpdateFade(volume);
            if (position->instance->playState == PLAY_QUEUED)
                position->instance->PlayQueuedInstance();
            else
                position->instance->UpdateInstancePlayStatus();
            break;
        }
        case PLAY_FADING: {
            AudioInstance* instance = sequence->instance;
            if (!instance->UpdateInstancePlayStatus()) {
                instance->playState = PLAY_STOPPED;
                PurgePlaybackStatus();
                PlatformAbortPlayBack__FP13AudioInstance(instance);
                fadeStep = 0.0f;
                SetModulatorValue(PARM_VOLUME, startVolume, true);
                AudioDriver::DriverPointer->CallBack_Stopped(this);
            }
            break;
        }
        }
        break;
    case ITEM_LIST_128:
    case ITEM_LIST_129:
    case ITEM_LIST_130:
    case ITEM_LIST_131:
        switch (playState) {
        case PLAY_STATE_3:
            if (AudioDriver::m_FrameTime >= time) {
                if (object->header.type == ITEM_LIST_128)
                    QueueInstance(AUDIO_NO_CHANNEL, false, 0);
                else
                    QueueInstance(channel, false, 0);
                if (copies == 1) time.Set(0, 0);
                playState = PLAY_STATE_5;
            }
            break;
        case PLAY_STATE_5: {
            if (copies != 1 && parm8 != 0.0f) {
                if (time != 0.0f && AudioDriver::m_FrameTime >= time) {
                    QueueInstance(AUDIO_NO_CHANNEL, false, 0);
                    if (loopsLeft > 1 || loops == 0)
                        SetNextStart();
                    else
                        time.Set(0, 0);
                    playState = PLAY_STATE_5;
                } else if (time == 0.0f) {
                    if (loopsLeft > 1 || loops == 0) SetNextStart();
                }
            }
            InstanceList* list = PlayingItems();
            UpdateFade(volume);
            if (!list || list->empty()) {
                if (object->header.type != ITEM_LIST_131) {
                    delete list;
                    children = 0;
                }
                if (loops > 1 || loops == 0) {
                    if (time == 0.0f) {
                        SetNextStart();
                        playState = PLAY_STATE_3;
                    }
                } else {
                    if ((object->Info()->flags & ITEM_FLAG_2) && (object->Info()->flags & ITEM_FLAG_1)) {
                        ResetListVariance();
                        ResetListContentsBasedOnVariance();
                    }
                    playState = PLAY_STATE_8;
                }
            } else {
                InstanceList::iterator entry = list->begin();
                bool waiting = false;
                bool active = false;
                while (!list->empty() && entry != list->end()) {
                    AudioInstance* instance = *entry;
                    if (instance->State() != PLAY_QUEUED && instance->State() != PLAY_QUEUED_AGAIN) {
                        int plays = instance->UpdateInstancePlayStatus();
                        if (!plays) {
                            instance->object->users--;
                            list->erase(entry);
                            entry = list->begin();
                            instance->playState = PLAY_STOPPED;
                            if (instance->flags & INSTANCE_DESTROY_AT_END) {
                                instance->parent = 0;
                                instance->Destroy(true);
                            }
                        } else {
                            active = true;
                            ++entry;
                        }
                    } else {
                        if (instance->object->State() != ITEM_LOADED && instance->object->State() != ITEM_NOT_LOADED) {
                            active = true;
                        } else if (object->header.type != ITEM_LIST_131) {
                            active = true;
                            instance->PlayQueuedInstance();
                        }
                        waiting = true;
                        ++entry;
                    }
                }
                if (list->empty()) {
                    if (object->header.type != ITEM_LIST_131) {
                        delete list;
                        children = 0;
                    }
                    if (loops) {
                        loopsLeft--;
                        if (loopsLeft > 0) {
                            if (time == 0.0f) {
                                SetNextStart();
                                playState = PLAY_STATE_3;
                            }
                        } else {
                            playState = PLAY_STATE_8;
                            AudioDriver::DriverPointer->CallBack_Ended(this);
                            if ((object->Info()->flags & ITEM_FLAG_2) && (object->Info()->flags & ITEM_FLAG_1)) {
                                ResetListVariance();
                                ResetListContentsBasedOnVariance();
                            }
                        }
                    } else if (time == 0.0f) {
                        SetNextStart();
                        playState = PLAY_STATE_3;
                    }
                } else if (!active && waiting) {
                    entry = list->begin();
                    AudioInstance* instance = *entry;
                    if (instance->object->state == ITEM_LOADED) {
                        instance->PlayQueuedInstance();
                    } else if (instance->object->state == ITEM_NOT_LOADED) {
                        if (AudioDriver::DriverPointer->RoomForSoundMemory(instance->object->header.size) &&
                            PlatformCheckRoom__FUi(instance->object->header.size)) {
                            instance->object->state = ITEM_FIND_DATA;
                            DiskRequest request(instance);
                            AudioDriver::DriverPointer->AddRequest(request);
                        } else {
                            instance->PlayQueuedInstance();
                        }
                    }
                }
            }
            break;
        }
        case PLAY_FADING: {
            InstanceList* list = PlayingItems();
            if (!list || list->empty()) {
                if (list && object->header.type != ITEM_LIST_131) {
                    delete list;
                    children = 0;
                }
                if (playState != PLAY_STOPPED) playState = PLAY_STATE_8;
                AudioDriver::DriverPointer->CallBack_Stopped(this);
                SetModulatorValue(PARM_VOLUME, startVolume, true);
                if ((object->Info()->flags & ITEM_FLAG_2) && (object->Info()->flags & ITEM_FLAG_1)) {
                    ResetListVariance();
                    ResetListContentsBasedOnVariance();
                }
            } else {
                InstanceList::iterator entry = list->begin();
                for (; entry != list->end(); ++entry) (*entry)->UpdateInstancePlayStatus();
                entry = list->begin();
                while (!list->empty() && entry != list->end()) {
                    AudioInstance* instance = *entry;
                    if (instance->playState == PLAY_STATE_8 || instance->playState == PLAY_STOPPED) {
                        instance->object->users--;
                        list->erase(entry);
                        entry = list->begin();
                        instance->playState = PLAY_STOPPED;
                    } else {
                        ++entry;
                    }
                }
            }
            break;
        }
        }
        break;
    }
    return playState != PLAY_STOPPED && playState != PLAY_STATE_8;
}

// 0x80140E5C (592 bytes): the instance is now the first of its channel: starts it, or loads its data first
void AudioInstance::PlayQueuedInstance() {
    switch (object->header.type) {
    case ITEM_SAMPLE:
    case ITEM_TYPE_16:
    case ITEM_STREAM:
    case ITEM_TYPE_64:
        if (parm11 > 0.0f) {
            int updates = static_cast<int>(AudioDriver::DriverPointer->updateRate * parm11);
            if (updates) {
                fadeTarget = volume;
                fadeStep = volume / updates;
                volume = 0.0f;
                ownVolume = 0.0f;
            }
        }
        if (object->state == ITEM_LOADED) {
            if (StartPlayback(false) == AUDIO_OK && playState != PLAY_STATE_3) playState = PLAY_STATE_8;
            loopsLeft = loops;
        } else if (object->state == ITEM_NOT_LOADED) {
            if (AudioDriver::DriverPointer->RoomForSoundMemory(object->header.size) && PlatformCheckRoom__FUi(object->header.size)) {
                flags |= INSTANCE_FLAG_8;
                object->state = ITEM_FIND_DATA;
                DiskRequest request(this);
                AudioDriver::DriverPointer->AddRequest(request);
            } else {
                playState = PLAY_STATE_8;
            }
        }
        break;
    case ITEM_LIST_128:
    case ITEM_LIST_129:
    case ITEM_LIST_130:
    case ITEM_LIST_131:
    case ITEM_LIST_138: {
        loopsLeft = loops;
        InstanceList* list = PlayingItems();
        if (!list) {
            playState = PLAY_STATE_8;
        } else if (list->empty()) {
            playState = PLAY_STATE_8;
        } else {
            (*list->begin())->PlayQueuedInstance();
            playState = PLAY_STATE_5;
        }
        break;
    }
    }
}

// 0x801410AC (820 bytes): sets one value, and with `now` also changes the sound that plays
int AudioInstance::SetModulatorValue(AAA_PARM_NAME parm, float value, bool now) {
    int result = AUDIO_OK;
    ItemHeader* header = object->Info();
    if (header->type == ITEM_INVALID) {
        result = AUDIO_INVALID_OBJECT;
    } else if (object->state != ITEM_LOADED) {
        result = AUDIO_NOT_LOADED;
    } else {
        switch (parm) {
        case PARM_VOLUME:
            ownVolume = value;
            volume = value * object->parms->volume;
            value = volume;
            break;
        case PARM_PAN:
            value += object->parms->pan;
            if (value > 1.0f) value = 1.0f;
            if (value < -1.0f) value = -1.0f;
            ownPan = value;
            pan = value;
            break;
        case PARM_2:
            if (header->flags & ITEM_HAS_PAN) {
                vector3* position = &parms3D->position;
                value += object->parms->panPosition;
                if (value > 1.0f) value = 1.0f;
                if (value < -1.0f) value = -1.0f;
                position->y = position->x = value;
            } else {
                result = AUDIO_UNKNOWN_PARM;
            }
            break;
        case PARM_PITCH:
            ownPitch = value;
            pitch = value + object->parms->pitch;
            value = pitch;
            break;
        case PARM_7: parm7 = value; break;
        case PARM_8: parm8 = value; break;
        case PARM_9: parm9 = value; break;
        case PARM_11: parm11 = value; break;
        case PARM_12: parm12 = value; break;
        default: result = AUDIO_BAD_PARM; break;
        }
    }
    if (now && result == AUDIO_OK) {
        switch (object->Info()->type) {
        case ITEM_LIST_128:
        case ITEM_LIST_129:
        case ITEM_LIST_130:
        case ITEM_LIST_131:
        case ITEM_TYPE_135:
        case ITEM_LIST_138: {
            if (parm == PARM_8 || parm == PARM_9) break;
            DigitalParms* parms = object->parms;
            char* numbers = reinterpret_cast<char*>(table);
            int variances = parms->NumberOfVariances();
            int stride = variances + 1;
            int items = parms->NumberOfItems();
            if (object->Info()->type == ITEM_LIST_129 || object->Info()->type == ITEM_LIST_130 || object->Info()->type == ITEM_TYPE_135) stride++;
            numbers += variances * sizeof(VARIANCE_IDVAL);
            stride *= sizeof(int);
            for (int i = 0; i < items; i++) {
                AudioInstance* instance = *reinterpret_cast<AudioInstance**>(numbers);
                if (instance) instance->SetModulatorValue(parm, value, true);
                numbers += stride;
            }
            break;
        }
        case ITEM_SAMPLE:
        case ITEM_TYPE_16:
        case ITEM_STREAM:
        case ITEM_TYPE_64:
            if (State() == PLAY_PLAYING || State() == PLAY_STATE_5 || State() == PLAY_FADING || State() == PLAY_PAUSED) PlatformSetSampleModulatorValue__FP13AudioInstance13AAA_PARM_NAMEfb(this, parm, value, false);
            break;
        }
    }
    return result;
}

// 0x801413E0 (1200 bytes): sets a variance of this list and of the lists in it, then changes the items that are loaded and the sound that plays.
// With `occurrence`, only that occurrence of the id changes.
int AudioInstance::SetVariance(int id, int value, int* occurrence, bool) {
    int result = AUDIO_OK;
    bool playing = false;
    if (playState != PLAY_STOPPED && playState != PLAY_FADING && playState != PLAY_STATE_8) playing = true;
    if (object->state != ITEM_LOADED) return AUDIO_NOT_LOADED;
    switch (object->Info()->type) {
    case ITEM_LIST_128:
    case ITEM_LIST_129:
    case ITEM_LIST_130:
    case ITEM_LIST_131:
    case ITEM_TYPE_135:
    case ITEM_LIST_138: {
        DigitalParms* parms = object->parms;
        bool changed = false;
        char* numbers = reinterpret_cast<char*>(table);
        int variances = parms->NumberOfVariances();
        int stride = variances + 1;
        int items = parms->NumberOfItems();
        bool found = false;
        if (object->Info()->type == ITEM_LIST_129 || object->Info()->type == ITEM_LIST_130 || object->Info()->type == ITEM_TYPE_135) stride++;
        stride *= sizeof(int);
        int offset = variances * sizeof(VARIANCE_IDVAL);
        VARIANCE_IDVAL* wanted = reinterpret_cast<VARIANCE_IDVAL*>(table);
        int i;
        for (i = 0; i < variances && !found; i++) {
            if (wanted[i].id == id) {
                if (!occurrence || --*occurrence == 0) {
                    found = true;
                    if (wanted[i].value != value) changed = true;
                    wanted[i].value = value;
                }
            }
        }
        if (changed) ResetListContentsBasedOnVariance();
        int position = offset;
        bool foundInItem = false;
        for (i = 0; i < items; i++) {
            if (*reinterpret_cast<AudioInstance**>(numbers + position)) {
                if ((*reinterpret_cast<AudioInstance**>(numbers + position))->SetVariance(id, value, occurrence, false) == AUDIO_OK) foundInItem = true;
                if (found) (*reinterpret_cast<AudioInstance**>(numbers + position))->field104 = 0;
            }
            position += stride;
        }
        if (!found && !foundInItem) result = AUDIO_NO_VARIANCE;
        if (result == AUDIO_OK && object->Info()->type == ITEM_TYPE_135) {
            SequencePosition* current = sequence;
            if (current && changed) {
                VARIANCE_IDVAL* variance = reinterpret_cast<VARIANCE_IDVAL*>(table);
                bool fits = false;
                position = offset;
                for (i = 0; i < items && !fits; i++) {
                    fits = true;
                    int* item = reinterpret_cast<int*>(numbers + position);
                    for (int j = 0; j < variances && fits; j++) {
                        int number = item[j + 2];
                        if (number && variance[j].value && variance[j].value != number) fits = false;
                    }
                    if (fits) {
                        SequenceEntry* entry = reinterpret_cast<SequenceEntry*>(item);
                        if (current->instance->playState != PLAY_STOPPED) {
                            current->next = i;
                        } else if (entry->instance != current->instance) {
                            PlatformSwapStreamSegments__FP13AudioInstanceP13AudioInstance(current->instance, entry->instance);
                            current->instance = entry->instance;
                            current->next = entry->next;
                            PlatformResetStreamState__FP13AudioInstance(current->instance);
                        }
                    }
                    position += stride;
                }
            }
        }
        if (object->Info()->type == ITEM_LIST_131) FillEligibleList();
        if (changed && playing && result == AUDIO_OK && object->Info()->type != ITEM_TYPE_135) {
            bool restart = false;
            numbers = reinterpret_cast<char*>(table);
            position = offset;
            for (i = 0; i < items && !restart; i++) {
                if (object->Info()->type == ITEM_LIST_129 || object->Info()->type == ITEM_LIST_130) {
                    if (*reinterpret_cast<AudioInstance**>(numbers + position) &&
                        !IsEligible(variances, wanted, reinterpret_cast<unsigned int*>(numbers + position + 8), false) &&
                        (*reinterpret_cast<AudioInstance**>(numbers + position))->InstanceWillLoopForever()) {
                        StopPlayback(0.0f, true);
                        restart = true;
                    }
                } else {
                    if (*reinterpret_cast<AudioInstance**>(numbers + position) &&
                        !IsEligible(variances, wanted, reinterpret_cast<unsigned int*>(numbers + position + 4), false) &&
                        (*reinterpret_cast<AudioInstance**>(numbers + position))->InstanceWillLoopForever()) {
                        StopPlayback(-0.5f, true);
                        restart = true;
                    }
                }
                position += stride;
            }
            if (restart == true) {
                QueueInstance(AUDIO_NO_CHANNEL, false, 0);
                StartPlayback(true);
            }
        }
        break;
    }
    case ITEM_SAMPLE:
    case ITEM_TYPE_16:
    case ITEM_STREAM:
    case ITEM_TYPE_64:
    default: result = AUDIO_UNKNOWN_PARM; break;
    }
    return result;
}

// 0x80141890 (448 bytes)
int AudioInstance::GetModulatorValue(AAA_PARM_NAME parm, float* value) {
    int result = AUDIO_OK;
    ItemHeader* header = object->Info();
    if (header->type == ITEM_INVALID) {
        result = AUDIO_INVALID_OBJECT;
    } else if (object->state != ITEM_LOADED) {
        result = AUDIO_NOT_LOADED;
    } else {
        switch (parm) {
        case PARM_VOLUME: *value = ownVolume; break;
        case PARM_PAN: *value = ownPan; break;
        case PARM_PITCH: *value = ownPitch; break;
        case PARM_LOOPS: *value = loops; break;
        case PARM_11: *value = parm11; break;
        case PARM_12: *value = parm12; break;
        case PARM_5:
            switch (header->type) {
            case ITEM_SAMPLE:
            case ITEM_TYPE_16:
            case ITEM_STREAM:
            case ITEM_TYPE_64:
                if (State() == PLAY_PLAYING || State() == PLAY_STATE_5 || State() == PLAY_FADING || State() == PLAY_PAUSED)
                    PlatformGetSampleModulatorValue__FP13AudioInstance13AAA_PARM_NAMEPf(this, PARM_5, value);
                else
                    *value = 0.0f;
                break;
            default: *value = loopsLeft; break;
            }
            break;
        case PARM_8: *value = parm8; break;
        case PARM_9: *value = parm9; break;
        default:
            *value = 0.0f;
            result = AUDIO_BAD_PARM;
            break;
        }
    }
    return result;
}

// 0x80141A50 (824 bytes): sets one part of the 3D parameters, or all of them, to the values of the object
int AudioInstance::Restore3DDefaultModulatorValue(AAA_3DPARM_NAME parm) {
    ItemHeader* header = object->Info();
    if (header->type == ITEM_INVALID) return AUDIO_INVALID_OBJECT;
    if (!(header->flags & ITEM_IS_3D) || !parms3D) return AUDIO_NOT_3D;
    if (object->state != ITEM_LOADED) return AUDIO_NOT_LOADED;
    switch (header->type) {
    case ITEM_SAMPLE:
    case ITEM_STREAM:
        switch (parm) {
        case PARM_3D_DISTANCE: {
            float values[4];
            x_memset__FPvii(values, 0, sizeof(values));
            values[0] = object->parms->parms3D->parms[3];
            values[1] = object->parms->parms3D->parms[4];
            values[2] = object->parms->parms3D->parms[5];
            values[3] = object->parms->parms3D->parms[6];
            Set3DParameterModulatorValue(PARM_3D_DISTANCE, values, false);
            break;
        }
        case PARM_3D_CONE: {
            float values[6];
            x_memset__FPvii(values, 0, sizeof(values));
            values[0] = object->parms->parms3D->parms[0];
            values[1] = object->parms->parms3D->parms[1];
            values[5] = object->parms->parms3D->parms[2];
            Set3DParameterModulatorValue(PARM_3D_CONE, values, false);
            break;
        }
        case PARM_3D_4: {
            float value = object->parms->parms3D->parms[7];
            Set3DParameterModulatorValue(PARM_3D_4, &value, false);
            break;
        }
        case PARM_3D_REVERB: {
            float values[9];
            x_memset__FPvii(values, 0, sizeof(values));
            values[0] = object->parms->parms3D->parms[8];
            values[1] = object->parms->parms3D->parms[9];
            values[2] = object->parms->parms3D->parms[10];
            values[3] = object->parms->parms3D->parms[11];
            values[4] = object->parms->parms3D->parms[6];
            values[8] = 0.25f;
            Set3DParameterModulatorValue(PARM_3D_REVERB, values, false);
            break;
        }
        case PARM_3D_ALL:
            Restore3DDefaultModulatorValue(PARM_3D_DISTANCE);
            Restore3DDefaultModulatorValue(PARM_3D_CONE);
            Restore3DDefaultModulatorValue(PARM_3D_4);
            Restore3DDefaultModulatorValue(PARM_3D_REVERB);
            break;
        }
        break;
    case ITEM_LIST_128:
    case ITEM_LIST_129:
    case ITEM_LIST_130:
    case ITEM_LIST_131:
    case ITEM_TYPE_135: {
        DigitalParms* parms = object->parms;
        char* numbers = reinterpret_cast<char*>(table);
        int items = parms->NumberOfItems();
        int variances = parms->NumberOfVariances();
        int offset = variances * sizeof(VARIANCE_IDVAL);
        int stride = variances + 1;
        if (object->Info()->type == ITEM_LIST_129 || object->Info()->type == ITEM_LIST_130 || object->Info()->type == ITEM_TYPE_135) stride++;
        stride *= sizeof(int);
        int position = offset;
        for (int i = 0; i < items; i++) {
            AudioInstance* instance = *reinterpret_cast<AudioInstance**>(numbers + position);
            if (instance) instance->Restore3DDefaultModulatorValue(parm);
            position += stride;
        }
    }
    }
    return AUDIO_OK;
}

inline void SetItemFlag2(ItemObject* object, int value) {
    ItemHeader* header = object->Info();
    if (header->type != ITEM_INVALID && object->state == ITEM_LOADED) {
        int bit = value ? 1 : 0;
        header->flags = (header->flags & ~ITEM_FLAG_2) | (bit << 1);
    }
}

// 0x80141D88 (1276 bytes): sets one value, or all of them, to the value of the object
int AudioInstance::RestoreDefaultModulatorValue(AAA_PARM_NAME parm) {
    int result = AUDIO_OK;
    if (object->state != ITEM_LOADED) {
        result = AUDIO_NOT_LOADED;
    } else if (object->Info()->type == ITEM_INVALID) {
        result = AUDIO_INVALID_OBJECT;
    } else if (object->Info()->type == ITEM_TYPE_136) {
        result = AUDIO_FAILED;
    } else {
        switch (object->Info()->type) {
        case ITEM_LIST_128:
        case ITEM_LIST_129:
        case ITEM_LIST_130:
        case ITEM_LIST_131: {
            DigitalParms* parms = object->parms;
            char* numbers = reinterpret_cast<char*>(table);
            int variances = parms->NumberOfVariances();
            int stride = variances + 1;
            int items = parms->NumberOfItems();
            if (object->Info()->type == ITEM_LIST_129 || object->Info()->type == ITEM_LIST_130) stride++;
            numbers += variances * sizeof(VARIANCE_IDVAL);
            stride *= sizeof(int);
            for (int i = 0; i < items; i++) {
                AudioInstance* instance = *reinterpret_cast<AudioInstance**>(numbers);
                if (instance) instance->RestoreDefaultModulatorValue(parm);
                numbers += stride;
            }
        }
        }
        switch (parm) {
        case PARM_VOLUME: SetModulatorValue(PARM_VOLUME, 1.0f, true); break;
        case PARM_PAN: SetModulatorValue(PARM_PAN, 0.0f, true); break;
        case PARM_2:
            if (object->header.flags & ITEM_HAS_PAN) SetModulatorValue(PARM_2, 0.0f, true);
            break;
        case PARM_PITCH: SetModulatorValue(PARM_PITCH, 0.0f, true); break;
        case PARM_LOOPS: SetLoops(object->parms->Loops()); break;
        case PARM_6: SetItemFlag2(object, object->Info()->flags & ITEM_FLAG_2); break;
        case PARM_7: SetModulatorValue(PARM_7, object->parms->Parm7(), false); break;
        case PARM_8: SetModulatorValue(PARM_8, object->parms->Parm8(), false); break;
        // The original sets parameter 8 here, not 9.
        case PARM_9: SetModulatorValue(PARM_8, object->parms->Parm9(), false); break;
        case PARM_11: SetModulatorValue(PARM_11, object->parms->parm11, false); break;
        case PARM_ALL:
            SetModulatorValue(PARM_VOLUME, 1.0f, true);
            SetModulatorValue(PARM_PAN, 0.0f, true);
            if (object->header.flags & ITEM_HAS_PAN) SetModulatorValue(PARM_2, 0.0f, true);
            SetModulatorValue(PARM_PITCH, 0.0f, true);
            SetLoops(object->parms->Loops());
            SetItemFlag2(object, object->Info()->flags & ITEM_FLAG_2);
            SetModulatorValue(PARM_7, object->parms->Parm7(), false);
            SetModulatorValue(PARM_8, object->parms->Parm8(), false);
            SetModulatorValue(PARM_9, object->parms->Parm9(), false);
            SetModulatorValue(PARM_11, object->parms->parm11, false);
            SetModulatorValue(PARM_12, object->parms->parm12, false);
            break;
        case PARM_12: SetModulatorValue(PARM_12, object->parms->parm12, false); break;
        default: result = AUDIO_BAD_PARM; break;
        }
    }
    return result;
}

// 0x80142284 (880 bytes): sets one part of the 3D parameters, or all of them. The sound changes only when a value is new, or with `now`.
int AudioInstance::Set3DParameterModulatorValue(AAA_3DPARM_NAME parm, void* values, bool now) {
    bool changed = now;
    ItemHeader* header = object->Info();
    if (header->type == ITEM_INVALID) return AUDIO_INVALID_OBJECT;
    if (header->type == ITEM_TYPE_136 || !(header->flags & ITEM_IS_3D) || !parms3D) return AUDIO_NOT_3D;
    switch (parm) {
    case PARM_3D_CONE: {
        float* target = parms3D->fields40;
        if (!now) changed |= x_memcmp__FPCvT0i(target, values, 24) != 0;
        x_memcpy_pointer(target, values, 24);
        break;
    }
    case PARM_3D_4: {
        float* target = &parms3D->field64;
        if (!now) changed |= x_memcmp__FPCvT0i(values, target, 4) != 0;
        x_memcpy_pointer(target, values, 4);
        break;
    }
    case PARM_3D_REVERB: {
        float* target = &parms3D->reverb;
        if (!now) changed |= x_memcmp__FPCvT0i(values, target, 36) != 0;
        x_memcpy_pointer(target, values, 36);
        break;
    }
    case PARM_3D_DISTANCE: {
        float* target = &parms3D->minimumDistance;
        if (!now) changed |= x_memcmp__FPCvT0i(target, values, 16) != 0;
        x_memcpy_pointer(target, values, 16);
        break;
    }
    case PARM_3D_VELOCITY: {
        vector3* target = &parms3D->velocity;
        if (!now) changed |= x_memcmp__FPCvT0i(target, values, 12) != 0;
        x_memcpy_pointer(target, values, 12);
        break;
    }
    case PARM_3D_POSITION: {
        vector3* target = &parms3D->position;
        if (!now) changed |= x_memcmp__FPCvT0i(target, values, 12) != 0;
        x_memcpy_pointer(target, values, 12);
        break;
    }
    case PARM_3D_ALL: {
        Instance3DParms* target = parms3D;
        if (!now) changed |= x_memcmp__FPCvT0i(target, values, 104) != 0;
        x_memcpy_pointer(target, values, 104);
        break;
    }
    case PARM_3D_6: changed = true; break;
    }
    if (changed) {
        switch (object->Info()->type) {
        case ITEM_LIST_128:
        case ITEM_LIST_129:
        case ITEM_LIST_130:
        case ITEM_LIST_131: {
            DigitalParms* parms = object->parms;
            char* numbers = reinterpret_cast<char*>(table);
            int variances = parms->NumberOfVariances();
            int stride = variances + 1;
            int items = parms->NumberOfItems();
            if (object->Info()->type == ITEM_LIST_129 || object->Info()->type == ITEM_LIST_130) stride++;
            numbers += variances * sizeof(VARIANCE_IDVAL);
            stride *= sizeof(int);
            for (int i = 0; i < items; i++) {
                AudioInstance* instance = *reinterpret_cast<AudioInstance**>(numbers);
                if (instance) instance->Set3DParameterModulatorValue(parm, values, now);
                numbers += stride;
            }
            break;
        }
        case ITEM_SAMPLE:
        case ITEM_TYPE_16:
        case ITEM_STREAM:
        case ITEM_TYPE_64:
            if (State() == PLAY_PLAYING || State() == PLAY_STATE_5 || State() == PLAY_FADING || State() == PLAY_PAUSED) PlatformSet3DSampleModulatorValue__FP13AudioInstance15AAA_3DPARM_NAMEPv(this, parm, values);
            break;
        }
    }
    return AUDIO_OK;
}

// 0x801425F4 (272 bytes): copies one part of the 3D parameters, or all of them
int AudioInstance::Get3DParameterModulatorValue(AAA_3DPARM_NAME parm, void* values) {
    int result = AUDIO_OK;
    ItemHeader* header = object->Info();
    if (header->type == ITEM_INVALID) return AUDIO_INVALID_OBJECT;
    if (!header->Is3D() || !parms3D) return AUDIO_NOT_3D;
    switch (parm) {
    // The original exchanges the two parts, compared with Set3DParameterModulatorValue.
    case PARM_3D_DISTANCE: x_memcpy_pointer(values, parms3D->fields40, 24); break;
    case PARM_3D_REVERB: x_memcpy_pointer(values, &parms3D->reverb, 36); break;
    case PARM_3D_4: x_memcpy_pointer(values, &parms3D->field64, 4); break;
    case PARM_3D_CONE: x_memcpy_pointer(values, &parms3D->minimumDistance, 16); break;
    case PARM_3D_VELOCITY: x_memcpy_pointer(values, &parms3D->velocity, 12); break;
    case PARM_3D_POSITION: x_memcpy_pointer(values, &parms3D->position, 12); break;
    case PARM_3D_ALL: x_memcpy_pointer(values, parms3D, 104); break;
    default: result = AUDIO_UNKNOWN_PARM; break;
    }
    return result;
}

// 0x80142704 (468 bytes): collects the items of a random list whose values fit the variances
int AudioInstance::FillEligibleList() {
    ListSelection* lists = selection;
    if (!lists) {
        lists = static_cast<ListSelection*>(GAME_NEW_BYTES(sizeof(ListSelection)));
        selection = lists;
        x_memset__FPvii(lists, 0, sizeof(ListSelection));
        lists->eligible = new InstanceList;
    }
    InstanceList* eligible = lists->eligible;
    if (object->Info()->type == ITEM_LIST_131) {
        DigitalParms* parms = object->parms;
        char* numbers = reinterpret_cast<char*>(table);
        int items = parms->NumberOfItems();
        int variances = parms->NumberOfVariances();
        int offset = variances * sizeof(VARIANCE_IDVAL);
        int stride = (variances + 1) * sizeof(int);
        eligible->clear();
        if (items > 0) {
            int position = offset;
            for (int i = 0; i < items; i++) {
                bool fits = true;
                int* item = reinterpret_cast<int*>(numbers + position);
                AudioInstance* instance = *reinterpret_cast<AudioInstance**>(numbers + position);
                if (!instance || (instance->object->Info()->flags & ITEM_FLAG_16)) {
                    fits = false;
                } else {
                    VARIANCE_IDVAL* variance = reinterpret_cast<VARIANCE_IDVAL*>(numbers);
                    for (int j = 0; j < variances && fits; j++) {
                        int value = item[j + 1];
                        if (value && variance[j].value && variance[j].value != value) fits = false;
                    }
                }
                if (fits) eligible->push_back(instance);
                position += stride;
            }
        }
    }
    return AUDIO_OK;
}

// 0x801428D8 (712 bytes): starts items of a random list. parm7 of an item is its chance, field104 the number of times that it was used.
int AudioInstance::FillPlayingList(int channel, void* started) {
    ListSelection* lists = selection;
    if (!lists) {
        selection = new ListSelection;
        x_memset__FPvii(selection, 0, sizeof(ListSelection));
        // The original sets the pointer back to null and writes through it, so FillEligibleList must have run before.
        selection = lists;
        lists->eligible = new InstanceList;
    }
    if (!lists->playing) lists->playing = new InstanceList;
    if (object->Info()->type == ITEM_LIST_131) {
        InstanceList* eligible = lists->eligible;
        if (!eligible->empty()) {
            InstanceList* playing = lists->playing;
            InstanceList::iterator entry = eligible->begin();
            AudioInstance* instance;
            if (started) playing = static_cast<InstanceList*>(started);
            int count = eligible->size();
            if (copies) {
                bool allUsed = true;
                for (int i = 0; i < count; i++) {
                    instance = *entry;
                    if (instance->field104 == 0) {
                        i = count;
                        allUsed = false;
                    }
                    ++entry;
                }
                if (allUsed) {
                    entry = eligible->begin();
                    for (int i = 0; i < count; i++) {
                        instance = *entry;
                        instance->field104 = 0;
                        ++entry;
                    }
                }
            }
            entry = eligible->begin();
            for (int i = 0; i < count; i++) {
                instance = *entry;
                float chance = x_rand__Fv();
                chance *= 4.656613e-10f;
                if (copies) {
                    if (instance->field104 == 0) {
                        if (chance <= instance->parm7) {
                            playing->push_back(instance);
                            instance->loopsLeft = instance->loops;
                            instance->QueueInstance(channel, false, started);
                        }
                        i = count;
                        instance->field104++;
                    }
                } else {
                    if (chance <= instance->parm7) {
                        playing->push_back(instance);
                        instance->loopsLeft = instance->loops;
                        instance->QueueInstance(channel, false, started);
                    }
                    instance->field104++;
                }
                ++entry;
            }
        }
    }
    return AUDIO_OK;
}

// 0x80142BA0 (584 bytes): unloads the items that do not fit the variances and loads those that do
void AudioInstance::ResetListContentsBasedOnVariance() {
    char* numbers = reinterpret_cast<char*>(table);
    DigitalParms* parms = object->parms;
    int variances = parms->NumberOfVariances();
    int stride = variances + 1;
    int items = parms->NumberOfItems();
    if (object->Info()->type == ITEM_LIST_129 || object->Info()->type == ITEM_LIST_130 || object->Info()->type == ITEM_TYPE_135) stride++;
    stride *= sizeof(int);
    int offset = variances * sizeof(VARIANCE_IDVAL);
    VARIANCE_IDVAL* wanted = reinterpret_cast<VARIANCE_IDVAL*>(table);
    ItemHeader* header = object->Info();
    if (header->type == ITEM_TYPE_135 || header->NoFlag1()) return;
    int position = offset;
    int i;
    for (i = 0; i < items; i++) {
        AudioInstance*& instance = *reinterpret_cast<AudioInstance**>(numbers + position);
        if (object->Info()->type == ITEM_LIST_129 || object->Info()->type == ITEM_LIST_130) {
            if (instance && !IsEligible(variances, wanted, reinterpret_cast<unsigned int*>(numbers + position + 8), true)) {
                instance->parent = 0;
                instance->Destroy(true);
                instance = 0;
            }
        } else {
            if (instance && !IsEligible(variances, wanted, reinterpret_cast<unsigned int*>(numbers + position + 4), true)) {
                instance->parent = 0;
                instance->Destroy(true);
                instance = 0;
            }
        }
        position += stride;
    }
    position = offset;
    char* ids = object->data;
    for (i = 0; i < items; i++) {
        bool load;
        if (object->Info()->type == ITEM_LIST_129 || object->Info()->type == ITEM_LIST_130)
            load = *reinterpret_cast<AudioInstance**>(numbers + position)
                       ? false
                       : IsEligible(variances, wanted, reinterpret_cast<unsigned int*>(numbers + position + 8), true);
        else
            load = *reinterpret_cast<AudioInstance**>(numbers + position)
                       ? false
                       : IsEligible(variances, wanted, reinterpret_cast<unsigned int*>(numbers + position + 4), true);
        if (load) {
            AudioInstance* loaded;
            AudioDriver::DriverPointer->LoadAudioObject(*reinterpret_cast<unsigned int*>(ids + position), &loaded, this);
            if (loaded) *reinterpret_cast<AudioInstance**>(numbers + position) = loaded;
        }
        position += stride;
    }
}

// 0x80142DE8 (284 bytes): are the object and all items of a list loaded?
bool AudioInstance::AllPartsLoaded() {
    if (object->state != ITEM_LOADED) return false;
    switch (object->header.type) {
    case ITEM_LIST_128:
    case ITEM_LIST_129:
    case ITEM_LIST_130:
    case ITEM_LIST_131:
    case ITEM_TYPE_135:
    case ITEM_LIST_138: {
        char* numbers = reinterpret_cast<char*>(table);
        DigitalParms* parms = object->parms;
        int variances = parms->NumberOfVariances();
        int stride = variances + 1;
        int items = parms->NumberOfItems();
        if (object->Info()->type == ITEM_LIST_129 || object->Info()->type == ITEM_LIST_130 || object->Info()->type == ITEM_TYPE_135) stride++;
        int offset = variances * sizeof(VARIANCE_IDVAL);
        stride *= sizeof(int);
        for (int i = 0; i < items; i++) {
            AudioInstance* instance = *reinterpret_cast<AudioInstance**>(numbers + offset);
            if (instance && !instance->AllPartsLoaded()) return false;
            offset += stride;
        }
    }
    }
    return true;
}

// 0x80142F04 (260 bytes)
bool AudioInstance::InstanceWillLoopForever() {
    if (loops == 0) return true;
    switch (object->header.type) {
    case ITEM_LIST_128:
    case ITEM_LIST_129:
    case ITEM_LIST_130:
    case ITEM_LIST_131:
    case ITEM_TYPE_135: {
        DigitalParms* parms = object->parms;
        char* numbers = reinterpret_cast<char*>(table);
        int variances = parms->NumberOfVariances();
        int stride = variances + 1;
        int items = parms->NumberOfItems();
        if (object->Info()->type == ITEM_LIST_129 || object->Info()->type == ITEM_LIST_130 || object->Info()->type == ITEM_TYPE_135) stride++;
        int offset = variances * sizeof(VARIANCE_IDVAL);
        stride *= sizeof(int);
        for (int i = 0; i < items; i++) {
            AudioInstance* instance = *reinterpret_cast<AudioInstance**>(numbers + offset);
            if (instance && instance->InstanceWillLoopForever()) return true;
            offset += stride;
        }
    }
    }
    return false;
}

// 0x80143008 (256 bytes): a stream, or a list with a stream, cannot be loaded before it plays
int AudioInstance::IsNOTPrecacheCandidate() {
    switch (object->header.type) {
    case ITEM_STREAM: return AUDIO_IS_STREAM;
    case ITEM_LIST_128:
    case ITEM_LIST_129:
    case ITEM_LIST_130:
    case ITEM_LIST_131: {
        DigitalParms* parms = object->parms;
        char* numbers = reinterpret_cast<char*>(table);
        int variances = parms->NumberOfVariances();
        int stride = variances + 1;
        int items = parms->NumberOfItems();
        if (object->Info()->type == ITEM_LIST_129 || object->Info()->type == ITEM_LIST_130 || object->Info()->type == ITEM_TYPE_135) stride++;
        int offset = variances * sizeof(VARIANCE_IDVAL);
        stride *= sizeof(int);
        for (int i = 0; i < items; i++) {
            AudioInstance* instance = *reinterpret_cast<AudioInstance**>(numbers + offset);
            if (instance && instance->IsNOTPrecacheCandidate()) return AUDIO_IS_STREAM;
            offset += stride;
        }
    }
    }
    return AUDIO_OK;
}

// 0x80143108 (120 bytes): the first item of the list at the top, for a list that plays its items one after the other
AudioInstance* AudioInstance::GetProxyInstance() {
    AudioInstance* base = BaseParentInstance();
    if (base->object->header.type != ITEM_LIST_138 && base->object->header.type != ITEM_TYPE_135) return 0;
    int* numbers = base->table;
    DigitalParms* parms = base->object->parms;
    int variances = parms->NumberOfVariances();
    int stride = variances + 1;
    switch (base->object->header.type) {
    case ITEM_LIST_129:
    case ITEM_LIST_130:
    case ITEM_TYPE_135: stride++;
    }
    return reinterpret_cast<AudioInstance*>(numbers[variances * 2 + 0 * stride]);
}

// 0x80143180 (420 bytes): the position of the first stream that plays in this instance
int AudioInstance::fn_80143180(void* status) {
    int result = AUDIO_NOT_FOUND;
    x_memset__FPvii(status, 0, 12);
    if (playState == PLAY_STOPPED || playState == PLAY_STATE_8) return AUDIO_NOT_PLAYING;
    switch (object->Info()->type) {
    case ITEM_SAMPLE:
    case ITEM_TYPE_16:
    case ITEM_TYPE_64: return AUDIO_UNKNOWN_PARM;
    case ITEM_LIST_128:
    case ITEM_LIST_129:
    case ITEM_LIST_130:
    case ITEM_LIST_131:
    case ITEM_TYPE_135:
    case ITEM_LIST_138: {
        DigitalParms* parms = object->parms;
        char* numbers = reinterpret_cast<char*>(table);
        int variances = parms->NumberOfVariances();
        int stride = variances + 1;
        int items = parms->NumberOfItems();
        if (object->Info()->type == ITEM_LIST_129 || object->Info()->type == ITEM_LIST_130) stride++;
        int offset = variances * sizeof(VARIANCE_IDVAL);
        stride *= sizeof(int);
        for (int i = 0; i < items && result == AUDIO_NOT_FOUND; i++) {
            AudioInstance* instance = *reinterpret_cast<AudioInstance**>(numbers + offset);
            if (instance && instance->fn_80143180(status) == AUDIO_OK) result = AUDIO_OK;
            offset += stride;
        }
        break;
    }
    case ITEM_STREAM: return fn_8014D05C(this, status);
    }
    return result;
}

// 0x80143324 (76 bytes)
AudioInstance* ItemInstancePairManager::FindInstancePtrByID(int id) {
    AudioInstance* instance = 0;
    int index = FindItemOccurrenceIndex(id);
    if (index >= 0) instance = pairs[index].Instance();
    return instance;
}

// 0x80143370 (196 bytes): changes the volume to `value` in `time` seconds
int AudioInstance::RampModulatorValue(AAA_PARM_NAME parm, float value, float time, bool) {
    int result = AUDIO_OK;
    if (time < 0.0f) time = 0.0f;
    if (object->header.type == ITEM_INVALID) {
        result = AUDIO_INVALID_OBJECT;
    } else if (object->state != ITEM_LOADED) {
        result = AUDIO_NOT_LOADED;
    } else if (parm == PARM_VOLUME) {
        fadeTarget = value;
        fadeStep = value - ownVolume;
        int updates = static_cast<int>(AudioDriver::DriverPointer->updateRate * time);
        if (updates) fadeStep = (value - ownVolume) / updates;
    } else {
        result = AUDIO_BAD_PARM;
    }
    return result;
}

// 0x80143434 (84 bytes)
int AudioInstance::GetObjectStauts(AAA_OBJECTSTATUS* status) {
    status->isStopped = playState == PLAY_STOPPED && !(flags & INSTANCE_FLAG_8);
    status->flags = object->header.flags;
    status->type = object->header.type;
    status->category = object->header.category;
    return AUDIO_OK;
}

// 0x80143488 (108 bytes): after this, all items of the list fit
void AudioInstance::ResetListVariance() {
    int variances = object->parms->NumberOfVariances();
    VARIANCE_IDVAL* variance = reinterpret_cast<VARIANCE_IDVAL*>(table);
    for (int i = 0; i < variances; i++) variance[i].value = 0;
}

// 0x801434F4 (132 bytes): does an item with these values fit the variances? 0 fits every value, but not when `exact` is set.
bool AudioInstance::IsEligible(int count, VARIANCE_IDVAL* variances, unsigned int* values, bool exact) {
    if (count == 0 && exact) return false;
    for (int i = 0; i < count; i++) {
        if (!exact) {
            if (variances[i].value != 0 && values[i] != 0 && variances[i].value != values[i]) return false;
        } else {
            if (variances[i].value == 0 || variances[i].value != values[i]) return false;
        }
    }
    return true;
}

// 0x80143578 (20 bytes): the instance at the top
AudioInstance* AudioInstance::BaseParentInstance() {
    if (parent) return parent->BaseParentInstance();
    return this;
}
