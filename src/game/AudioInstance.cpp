// AudioInstance: one playing (or ready to play) sound of the AAA audio library.
//
// The class is in audio_driver.hpp, with the other classes of the library. The functions are in the order of the retail code.
// A TODO line stands for each function that is not written yet. See analysis-notes/units/audioinstance/index.md.

#include "game/audio_driver.hpp"

extern "C" {
int x_rand__Fv();
void PlatformFreeStreamCaches__FP13AudioInstance(AudioInstance*);
void PlatformSetSampleModulatorValue__FP13AudioInstance13AAA_PARM_NAMEfb(AudioInstance*, AAA_PARM_NAME, float, bool);
void PlatformSet3DSampleModulatorValue__FP13AudioInstance15AAA_3DPARM_NAMEPv(AudioInstance*, int, void*);
void fn_8014D750(AudioInstance*, AAA_PARM_NAME, float*);  // PlatformGetSampleModulatorValue
int fn_8014D05C(AudioInstance*, void*);
int fn_8014A50C(AudioInstance*);
void fn_8014C6D0(AudioInstance*, AudioInstance*);
void PlatformSwapStreamSegments__FP13AudioInstanceP13AudioInstance(AudioInstance*, AudioInstance*);
void PlatformResetStreamState__FP13AudioInstance(AudioInstance*);
}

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

// TODO 0x8013C0D4 (776 bytes): Play__13AudioInstanceFib

// TODO 0x8013C3DC (4040 bytes): StartPlayback__13AudioInstanceFb

// TODO 0x8013D3A4 (536 bytes): PausePlayback__13AudioInstanceFv

// TODO 0x8013D5BC (496 bytes): ResumePlayback__13AudioInstanceFv

// TODO 0x8013D7AC (808 bytes): StopPlayback__13AudioInstanceFfb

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

// TODO 0x8013DBBC (772 bytes): PurgePlaybackStatus__13AudioInstanceFv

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
            if (proxy != this) fn_8014C6D0(proxy, this);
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

// TODO 0x8013F3FC (6752 bytes): UpdateInstancePlayStatus__13AudioInstanceFv

// TODO 0x80140E5C (592 bytes): PlayQueuedInstance__13AudioInstanceFv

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
                    fn_8014D750(this, PARM_5, value);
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
