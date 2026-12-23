// AudioInstance: one playing (or ready to play) sound of the AAA audio library.
//
// The class is in audio_driver.hpp, with the other classes of the library. The functions are in the order of the retail code.
// A TODO line stands for each function that is not written yet. See analysis-notes/units/audioinstance/index.md.

#include "game/audio_driver.hpp"

// The platform layer (audio_platform.cpp).
extern "C" {
int fn_8014B1B0(AudioInstance*);  // PlatformPauseSound
int fn_8014B2F4(AudioInstance*);  // PlatformResumeSound
int PlatformAbortPlayBack__FP13AudioInstance(AudioInstance*);
int x_rand__Fv();
int fn_80149028(AudioInstance*, int copy);  // PlatformPlaySound
int fn_8014DD14(AudioInstance*);            // PlatformStreamIsReadyToPlay
void PlatformResetStreamState__FP13AudioInstance(AudioInstance*);
void SetListenerProperties(ItemObject*);
int fn_8014A250(AudioInstance*);  // does the sound play?
int fn_8014D754(AudioInstance*);
int fn_8014DD54(AudioInstance*);
void fn_8014D9A0(AudioInstance*);
int PlatformPumpStreamingSound__FP13AudioInstance(AudioInstance*);
void PlatformEndStream__FP13AudioInstance(AudioInstance*);
void PlatformSwapStreamSegments__FP13AudioInstanceP13AudioInstance(AudioInstance*, AudioInstance*);
}

enum { PLAY_ANY_COPY = -200 };

// TODO 0x8013B9A8 (644 bytes): __ct__13AudioInstanceFiPv

// TODO 0x8013BC2C (940 bytes): Destroy__13AudioInstanceFb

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
            if (fn_80149028(this, PLAY_ANY_COPY) == 0) {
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
            if (fn_8014DD14(this) && fn_80149028(this, PLAY_ANY_COPY) == 0) {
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
// The names of this function and the next one are exchanged in symbols.txt: in the PS2 build this one is ResumePlayback.
int AudioInstance::PausePlayback() {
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
                fn_8014B2F4(this);
                AudioDriver::DriverPointer->CallBack_Paused(this);
            }
            break;
        case ITEM_LIST_128:
        case ITEM_LIST_129:
        case ITEM_LIST_130:
        case ITEM_LIST_131: {
            InstanceList* list = PlayingItems();
            if (list && !list->empty()) {
                for (InstanceList::iterator entry = list->begin(); entry != list->end(); ++entry) {
                    if ((*entry)->PausePlayback() == AUDIO_OK) result = AUDIO_OK;
                }
                AudioDriver::DriverPointer->CallBack_Paused(this);
            }
            playState = PLAY_STATE_5;
            break;
        }
        case ITEM_LIST_138: {
            InstanceList* list = children;
            if (list && !list->empty()) (*list->begin())->PausePlayback();
            AudioDriver::DriverPointer->CallBack_Paused(this);
            playState = PLAY_STATE_5;
            break;
        }
        case ITEM_TYPE_135:
            if (sequence && sequence->instance) sequence->instance->PausePlayback();
            AudioDriver::DriverPointer->CallBack_Paused(this);
            playState = PLAY_STATE_5;
            break;
        }
    }
    return result;
}

// 0x8013D5BC (496 bytes): pauses a sound, with the items of a list. In the PS2 build this one is PausePlayback.
int AudioInstance::ResumePlayback() {
    int result = AUDIO_OK;
    if (State() != PLAY_PLAYING && State() != PLAY_STATE_5) {
        result = AUDIO_NOT_PLAYING;
    } else {
        switch (object->header.type) {
        case ITEM_SAMPLE:
        case ITEM_TYPE_16:
        case ITEM_STREAM:
        case ITEM_TYPE_64: fn_8014B1B0(this); break;
        case ITEM_LIST_128:
        case ITEM_LIST_129:
        case ITEM_LIST_130:
        case ITEM_LIST_131: {
            InstanceList* list = PlayingItems();
            if (list && !list->empty()) {
                for (InstanceList::iterator entry = list->begin(); entry != list->end(); ++entry) (*entry)->ResumePlayback();
            }
            AudioDriver::DriverPointer->CallBack_Resumed(this);
            break;
        }
        case ITEM_LIST_138: {
            InstanceList* list = children;
            if (list && !list->empty()) (*list->begin())->ResumePlayback();
            AudioDriver::DriverPointer->CallBack_Resumed(this);
            break;
        }
        case ITEM_TYPE_135:
            if (sequence && sequence->instance) sequence->instance->ResumePlayback();
            AudioDriver::DriverPointer->CallBack_Resumed(this);
            break;
        }
        playState = PLAY_PAUSED;
        AudioDriver::DriverPointer->CallBack_Resumed(this);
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

// TODO 0x8013DEC0 (3872 bytes): QueueInstance__13AudioInstanceFibPv

// TODO 0x8013EDE0 (1564 bytes): PostLoadOperations__13AudioInstanceFb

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
                if (fn_80149028(this, PLAY_ANY_COPY) == 0)
                    playState = PLAY_PLAYING;
                else
                    playState = PLAY_STATE_8;
            }
            break;
        case PLAY_PLAYING:
            if (fn_8014D754(this)) playState = PLAY_STATE_5;
            break;
        case PLAY_STATE_5:
            if (!fn_8014A250(this)) {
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
            if (fn_8014A250(this)) {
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
            if (fn_8014DD54(this)) {
                bool isNew = State() == PLAY_STOPPED || State() == PLAY_QUEUED;
                if (fn_80149028(this, PLAY_ANY_COPY) == 0) {
                    playState = PLAY_PLAYING;
                    if (isNew) object->users++;
                }
            } else {
                PlatformPumpStreamingSound__FP13AudioInstance(this);
            }
            break;
        case PLAY_PLAYING:
            if (fn_8014A250(this)) playState = PLAY_STATE_5;
            break;
        case PLAY_STATE_5:
            if (!fn_8014A250(this)) {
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
                        fn_8014D820(this);
                        DiskRequest request(this);
                        AudioDriver::DriverPointer->AddRequest(request);
                    } else if (loopsLeft && --loopsLeft) {
                        fn_8014D820(this);
                        DiskRequest request(this);
                        AudioDriver::DriverPointer->AddRequest(request);
                    } else {
                        PlatformEndStream__FP13AudioInstance(this);
                    }
                }
            }
            break;
        case PLAY_FADING:
            if (fn_8014A250(this)) {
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

// TODO 0x801410AC (820 bytes): SetModulatorValue__13AudioInstanceF13AAA_PARM_NAMEfb

// TODO 0x801413E0 (1200 bytes): SetVariance__13AudioInstanceFiiPib

// TODO 0x80141890 (448 bytes): GetModulatorValue__13AudioInstanceF13AAA_PARM_NAMEPf

// TODO 0x80141A50 (824 bytes): Restore3DDefaultModulatorValue__13AudioInstanceF15AAA_3DPARM_NAME

// TODO 0x80141D88 (1276 bytes): RestoreDefaultModulatorValue__13AudioInstanceF13AAA_PARM_NAME

// TODO 0x80142284 (880 bytes): Set3DParameterModulatorValue__13AudioInstanceF15AAA_3DPARM_NAMEPvb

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

// TODO 0x80142704 (468 bytes): FillEligibleList__13AudioInstanceFv

// TODO 0x801428D8 (712 bytes): FillPlayingList__13AudioInstanceFiPv

// TODO 0x80142BA0 (584 bytes): ResetListContentsBasedOnVariance__13AudioInstanceFv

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

// TODO 0x80143180 (420 bytes): fn_80143180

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
