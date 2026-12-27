// Vexx (GJXP51) - AudioDriver: starts and plays the sounds, and loads their data from the disc
// Range: 0x80145330 - 0x80147D84 (10836 bytes, 44 functions)

#include "game/audio_driver.hpp"

// Strings of the inline functions in x_debug.hpp, not used in this build
extern const char lbl_8027278C[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_802727B8[] = "OS HALTED in DebugHalt()\n";

extern "C" {
extern const char lbl_80272840[];   // "cdrom0:"
extern const float lbl_80272848;    // 1.0
extern const float lbl_8027284C;    // 0.33
extern const float lbl_80272850;    // 0.0
extern const float lbl_80272854;    // 1.0
extern const float lbl_80272858;    // 0.016667
extern const float lbl_80272864;    // 0.0
extern const char lbl_80272868[];   // "Exclusive Load Object %d\n"
extern const char lbl_80272884[];   // ".MDF"
extern const char lbl_8027288C[];   // ".DSP"
extern const float lbl_80272894;    // 0.0
extern const float lbl_80272898;    // 0.5
extern const float lbl_8027289C;    // 0.0
int _NewItem[3];                    // static object of LoadAudioObject: the memory of an ItemInstancePair, without its constructor
int init_948;                   // is _NewItem constructed?
// The memory of AudioDriver::m_FrameTime. It has no constructor here, because the initializer below is written out.
struct AudioTimeMemory {
    unsigned int seconds;
    short milliseconds;
};
AudioTimeMemory frameTimeMemory __asm__("_m_FrameTime__11AudioDriver");
int atexit(void (*)());        // atexit
void __tcf_0_Layer2_cpp();
void __sinit_Layer2_cpp(int, int);
}

// The original tools aligned each data section to 8 bytes, ours only to 4; the attribute gives the retail address. A port can drop it.
AudioDriver* AudioDriver::DriverPointer __attribute__((aligned(8))) = 0;
extern "C" char m_IRXPath__11AudioDriver[256] = {0};  // the file list of the sound hardware
int AudioDriver::m_AudioDriverDebugLevel = 0;
extern "C" {
int lbl_802A6890 = 0;        // the number of the last asynchronous read; used in audio_platform
void* pFilePtr_1117 = 0;      // file handle and offset of the last file that was opened
int BaseFileOffset_1120 = 0;
int bBlockingRead = 0;       // static object of DiskInterface
}

enum {
    AUDIO_FILE_ID = 0x20020531,
    AUDIO_FILE_HEADER_SIZE = 16,
    MAXIMUM_CATEGORIES = 512,
    ITEM_HEADER_SIZE = 24,
    MODULATIONS_SIZE = 74,
    VARIANCE_SIZE = 110,
    READ_BLOCK_SIZE = 0x10000
};

// Kind of transfer to sound memory: 5 for an object whose parameter 52 is set, else 3.
inline char SoundMemoryTransferKind(ItemObject* object) {
    if (!object->parms->LoopCount()) return 3;
    return 5;
}

// Writes the value of one parameter of a category.
inline void SetReadSize(unsigned int* size, unsigned int remaining) {
    if (remaining <= READ_BLOCK_SIZE)
        *size = remaining;
    else
        *size = READ_BLOCK_SIZE;
}

// Takes an instance out of the list of all instances.
inline void ClearGlobalListEntry(AudioDriver* driver, AudioInstance* instance) {
    AudioPointerVector<AudioInstance*>& list = driver->instances;
    bool found = false;
    AudioInstance** entry = list.begin();
    if (!list.empty()) {
        for (; !found && entry != list.end();) {
            if (instance == *entry) {
                found = true;
                *entry = 0;
            } else {
                ++entry;
            }
        }
    }
}

// Changes a path to capital letters, but not the name of the drive.
inline char* UpperCasePath(char* path) {
    if (!x_strncmp__FPCcT0i(path, lbl_80272840, 7))
        x_strupr__FPc(path + 7);
    else
        x_strupr__FPc(path);
    return path;
}

// 0x80145330 (304 bytes): makes the driver. Returns null when it cannot start.
AudioDriver* AudioDriver::Initialize(char* name, int mode, float rate, unsigned int memory, VECTORBehavior* newBehavior) {
    AAA_THREE_D_LISTENER listener;
    char path[256];
    char* file;
    x_strcpy__FPcPCc(path, name);
    file = UpperCasePath(path);
    if (!DriverPointer) DriverPointer = new AudioDriver(file, mode, rate, memory, newBehavior);
    if (DriverPointer->error) {
        delete DriverPointer;
        DriverPointer = 0;
    } else {
        PlatformInitializeRandomizer__Fv();
        x_memset__FPvii(&listener, 0, sizeof(listener));
        listener.field52 = lbl_80272848;
        listener.field48 = lbl_80272848;
        listener.field56 = lbl_80272848;
        listener.front.z = lbl_80272848;
        listener.top.y = lbl_80272848;
        DriverPointer->Set3dListenerValue(255, &listener);
    }
    return DriverPointer;
}

// 0x80145460 (1088 bytes): reads the main file, and makes the tables with the sizes of the caller
AudioDriver::AudioDriver(const char* name, int mode, float rate, unsigned int memory, VECTORBehavior* newBehavior)
    : cache(0), readMode(READ_BLOCKING), diskState(DISK_IDLE), error(-2), aborting(0), version(lbl_8027284C), numberOfCategories(0),
      numberOfItems(0), soundMemoryLimit(memory), soundMemoryUsed(0), callbackEvents(0), callback(0), fileName(0), field556(0), voicesUsed(0),
      speakers(2) {
    updateRate = rate;
    const float& zero = lbl_80272850;
    if (updateRate > zero)
        updateTime = lbl_80272854 / updateRate;
    else
        updateTime = lbl_80272858;
    x_memset__FPvii(&listener, 0, sizeof(listener));
    x_memset__FPvii(&behavior, 0, sizeof(behavior));
    SetFileName(name);
    MyExtractPath__FPCUcPUc(name, path);
    char* header = PlatformReadFile__FPCc(name);
    if (header) {
        x_memcpy_pointer(&fileID, header, 4);
        x_memcpy_pointer(&numberOfItems, header + 4, 4);
        x_memcpy_pointer(&version, header + 8, 4);
        x_memcpy_pointer(&numberOfCategories, header + 12, 4);
        int found = fileID;
        int expected = AUDIO_FILE_ID;
        if (expected == found && static_cast<unsigned int>(numberOfCategories) <= MAXIMUM_CATEGORIES) {
            unsigned int size = numberOfItems * ITEM_CACHE_ENTRY_SIZE;
            cache = static_cast<char*>(GameAllocate(size));
            x_memcpy_pointer(cache, header + AUDIO_FILE_HEADER_SIZE, size);
            if (!numberOfCategories) numberOfCategories = 1;
            categories.resize(numberOfCategories, Category());
            for (int i = 0; i < numberOfCategories; i++) {
                categories[i].pan = lbl_80272850;
                categories[i].pitch = lbl_80272850;
                categories[i].volume = lbl_80272854;
            }
            channels.resize(PlatformGetNumberOfChannels__Fv(), 0);
            PlatformInitializeSound__FiPv(mode, m_IRXPath__11AudioDriver);
            error = 0;
        }
        GameRelease(header);
        if (!error) {
            behavior.size = sizeof(behavior);
            behavior.requests = 20;
            behavior.items = 100;
            behavior.samples = 100;
            behavior.instances = numberOfItems * 2;
            if (newBehavior) {
                if (newBehavior->size >= 28) {
                    if (newBehavior->requests) {
                        behavior.requests = newBehavior->requests;
                        behavior.requestsFixed = newBehavior->requestsFixed;
                    }
                    if (newBehavior->items) {
                        behavior.items = newBehavior->items;
                        behavior.itemsFixed = newBehavior->itemsFixed;
                    }
                    if (newBehavior->samples) {
                        behavior.samples = newBehavior->samples;
                        behavior.samplesFixed = newBehavior->samplesFixed;
                    }
                }
                if (newBehavior->size >= 36) {
                    if (newBehavior->instances) {
                        behavior.instances = newBehavior->instances;
                        behavior.instancesFixed = newBehavior->instancesFixed;
                    }
                }
            }
            requests.reserve(behavior.requests);
            items.Reserve(behavior.items, behavior.itemsFixed);
            samples.Reserve(behavior.samples, behavior.samplesFixed);
            instances.reserve(behavior.instances);
            PlatformSetMSS__F13SPEAKERCONFIG(speakers);
        }
    }
}

// 0x801458A0 (324 bytes)
AudioDriver::~AudioDriver() {
    if (DriverPointer) {
        PurgeAudioDriver(false);
        PlatformStreamReserve__Fi(0);
        PlatformAbortSound__FPv(0);
        if (fileName) GameRelease(fileName);
        if (cache) GameRelease(cache);
        DriverPointer = 0;
    }
}

// 0x801459E4 (456 bytes): stops all sounds, waits for the end and deletes the driver. The fade time is ignored.
int AudioDriver::Abort(float) {
    aborting = 1;
    InstanceList::iterator entry;
    InstanceList** channel;
    for (channel = channels.begin(); channel != channels.end(); ++channel) {
        InstanceList* list = *channel;
        if (list) {
            for (entry = list->begin(); !list->empty() && entry != list->end(); ++entry) (*entry)->StopPlayback(lbl_80272864, false);
        }
    }
    bool playing;
    do {
        playing = false;
        ManageSound();
        for (channel = channels.begin(); channel != channels.end(); ++channel) {
            InstanceList* list = *channel;
            if (list) {
                for (entry = list->begin(); !list->empty() && entry != list->end(); ++entry) {
                    if ((*entry)->playState) playing = true;
                }
            }
        }
    } while (playing);
    delete this;
    return AUDIO_OK;
}

// 0x80145BAC (300 bytes): changes a parameter of a category and of its instances
int AudioDriver::CategorySetModulatorValue(int category, AAA_PARM_NAME parm, float value) {
    int result = AUDIO_OK;
    if (category >= numberOfCategories) return AUDIO_BAD_CATEGORY;
    switch (parm) {
    case PARM_VOLUME: categories[category].volume = value; break;
    case PARM_PITCH: categories[category].pitch = value; break;
    case PARM_PAN: categories[category].pan = value; break;
    default: result = AUDIO_BAD_PARM; break;
    }
    if (result) return result;
    if (!instances.empty()) {
        for (AudioInstance** entry = instances.begin(); entry != instances.end(); ++entry) {
            AudioInstance* instance = *entry;
            if (instance && instance->object->header.category == category) {
                float current;
                instance->GetModulatorValue(parm, &current);
                instance->SetModulatorValue(parm, current, true);
            }
        }
    }
    return AUDIO_OK;
}

// 0x80145CD8 (388 bytes): removes the instances that wait behind the given one in a channel
int AudioDriver::QueueClearPastInstance(int channel, AudioInstance* instance) {
    InstanceList::iterator position;
    bool found = false;
    if (channel < 0 || channel >= PlatformGetNumberOfChannels__Fv() || channels.empty()) return AUDIO_NOT_IN_QUEUE;
    InstanceList* list = channels[channel];
    if (!list || list->empty()) return AUDIO_NOT_IN_QUEUE;
    InstanceList::iterator entry;
    entry = list->begin();
    do {
        if (*entry == instance) {
            found = true;
            position = entry;
        }
        ++entry;
    } while (entry != list->end() && !found);
    if (!found) return AUDIO_NOT_IN_QUEUE;
    bool done;
    do {
        InstanceList::iterator next = position;
        ++next;
        done = true;
        if (next != list->end()) {
            AudioInstance* waiting = *next;
            done = false;
            waiting->PurgePlaybackStatus();
            if (waiting->flags & INSTANCE_DESTROY_AT_END)
                waiting->Destroy(true);
            else
                list->erase(next);
        }
    } while (!done);
    return AUDIO_OK;
}

// 0x80145E5C (680 bytes): makes an instance of an object, and asks for its data when that is not in memory
int AudioDriver::LoadAudioObject(unsigned int id, AudioInstance** result, AudioInstance* parent) {
    int error = AUDIO_FAILED;
    // The first call constructs the static object. Its destructor is empty.
    if (!init_948) {
        reinterpret_cast<ItemInstancePair*>(_NewItem)->Set(AUDIO_FAILED, 0, 0);
        init_948 = 1;
        atexit(__tcf_0_Layer2_cpp);
    }
    const char* table = cache;
    *result = 0;
    ItemInstancePair* newItem = reinterpret_cast<ItemInstancePair*>(_NewItem);
    if (id >= static_cast<unsigned int>(numberOfItems)) return AUDIO_FAILED;
    ItemCacheEntry entry;
    x_memcpy_pointer(&entry, table + id * ITEM_CACHE_ENTRY_SIZE, ITEM_CACHE_ENTRY_SIZE);
    if (entry.type == ITEM_STREAM || entry.type == ITEM_TYPE_135 || entry.type == ITEM_LIST_138) {
        if (items.FindItemObjectPtrByID(id)) {
            if (parent || entry.type == ITEM_TYPE_135) {
                if (!parent) {
                    AudioInstance* instance = items.FindInstancePtrByID(id);
                    if (instance && !(instance->flags & INSTANCE_FLAG_1024)) {
                        instance->flags |= INSTANCE_FLAG_1024;
                        error = AUDIO_OK;
                        *result = instance;
                    } else {
                        *result = 0;
                        error = AUDIO_ALREADY_LOADED;
                    }
                } else {
                    switch (parent->object->header.type) {
                        case ITEM_LIST_128:
                        case ITEM_LIST_129:
                        case ITEM_LIST_130:
                        case ITEM_LIST_131:
                            if (parent->BaseParentInstance()->object->header.type != ITEM_LIST_138) {
                                *result = 0;
                                error = AUDIO_ALREADY_LOADED;
                            }
                            break;
                        default:
                            *result = 0;
                            error = AUDIO_ALREADY_LOADED;
                    }
                }
            } else {
                *result = parent;
                error = AUDIO_ALREADY_LOADED;
            }
        }
    }
    if (!items.PreInsertTest() && !items.FindItemObjectPtrByID(id)) error = AUDIO_NO_ROOM;
    if (error == AUDIO_FAILED) {
        AudioInstance* instance = new AudioInstance(id, parent);
        *result = instance;
        newItem->id = id;
        newItem->instance = instance;
        newItem->object = instance->object;
        items.InsertItem(newItem);
        if (entry.type == ITEM_STREAM && instance->BaseParentInstance()->object->header.type == ITEM_LIST_138)
            instance->flags |= INSTANCE_IN_STREAM_LIST;
        if (instance->object->state != ITEM_LOADED &&
            (instance->object->state != ITEM_NOT_LOADED || PlatformCheckRoom__FUi(instance->object->header.size))) {
            DiskRequest request(instance);
            DriverPointer->requests.push_back(request);
            if (!readMode) {
                if (m_AudioDriverDebugLevel > 1) x_printf__FPCce(lbl_80272868, instance->object->id);
                DiskInterface();
            }
        }
        error = AUDIO_OK;
    }
    return error;
}

// 0x80146104 (516 bytes): the work of one frame. It starts the next instance of each channel when the current one ends.
int AudioDriver::ManageSound() {
    AudioPointerVector<InstanceList*>& queues = channels;
    PlatformUpdateTime__FP11AudioDriver(this);
    PlatformProcessMessageQueue__Fv();
    for (InstanceList** channel = queues.begin(); channel != channels.end(); ++channel) {
        InstanceList* list = *channel;
        if (list && !list->empty()) {
            InstanceList::iterator entry = list->begin();
            AudioInstance* instance = *entry;
            if (!instance->UpdateInstancePlayStatus()) {
                bool playing = instance->IsPlaying();
                instance->SetState(PLAY_STOPPED);
                if (playing) instance->object->users--;
                bool destroy = (instance->flags & INSTANCE_DESTROY_AT_END) != 0;
                if (destroy) {
                    ClearGlobalListEntry(DriverPointer, instance);
                    instance->Destroy(true);
                } else {
                    list->erase(entry);
                    if (list->empty()) {
                        delete list;
                        *channel = 0;
                    }
                }
                list = *channel;
                if (list) {
                    entry = list->begin();
                    (*entry)->PlayQueuedInstance();
                }
            } else {
                Platform_Cheap3DUpdate__FP13AudioInstance(instance);
            }
        }
    }
    PlatformPumpSoundHardware__Fv();
    return AUDIO_OK;
}

// 0x80146308 (2428 bytes): reads the data of the objects in the queue, one step at a time
int AudioDriver::DiskInterface() {
    ItemObject* object = 0;
    AudioInstance* instance = 0;
    bool done = false;
    if (readMode == READ_MODE_3) return AUDIO_READING_STOPPED;
    if (!requests.empty()) {
        if (readMode == READ_BLOCKING) bBlockingRead = 1;
        DiskRequest request;
        ItemCacheEntry entry;
        unsigned int offset;
        unsigned int size;
        do {
            DiskRequest* first = requests.begin();
            request = *first;
            if (request.type == REQUEST_INSTANCE) {
                instance = request.instance;
                object = instance->object;
            } else if (request.type == REQUEST_OBJECT || request.type == REQUEST_OBJECT_REFERENCE) {
                object = request.object;
                instance = 0;
            }
            switch (diskState) {
            case DISK_DONE:
                bBlockingRead = 1;
                switch (object->state) {
                case ITEM_HEADER_REQUESTED:
                    object->LoadItemInfo(reply.data, object->id);
                    object->LoadDigitalParms(reply.data + ITEM_HEADER_SIZE);
                    if (object->header.linkedID < 0 || object->header.linkedID >= numberOfItems) object->header.linkedID = object->id;
                    PlatformReleaseFileHandleAsNeeded__FPv(object->file);
                    object->file = 0;
                    break;
                case ITEM_READ_DATA:
                case ITEM_READ_4:
                    if (object->LoadData(reply.data, reply.size)) {
                        object->state = ITEM_LOADED;
                        if (object->header.type != ITEM_INVALID) {
                            PlatformPostLoadOperation(object);
                            if (instance) instance->PostLoadOperations(false);
                        }
                    }
                    break;
                case ITEM_READ_STREAM_HEADER:
                    if (PlatformGetStreamHeader__FP13AudioInstancePvi(instance, reply.data, reply.size)) {
                        object->state = ITEM_FIND_STREAM_SEEK_SET;
                    } else {
                        object->ReleaseDataMemory();
                        PlatformReleaseInstanceInterface__FP13AudioInstance(instance, 0);
                        object->header.type = ITEM_INVALID;
                        object->state = ITEM_LOADED;
                    }
                    break;
                case ITEM_FIND_STREAM_SEEK_SET:
                    if (PlatformFindStreamSeekSet__FP13AudioInstancePvi(instance, reply.data, reply.size)) {
                        PlatformSetStreamReadFlags__FP13AudioInstance(instance);
                        object->state = ITEM_LOADED;
                        instance->PostLoadOperations(false);
                    }
                    break;
                case ITEM_READ_5:
                    if (PlatformGetSoundMemHeader__FP10ItemObjectPvi(object, reply.data, reply.size)) {
                        object->state = ITEM_READ_6;
                        reply.size = 0;
                    }
                    break;
                case ITEM_READ_6:
                    object->state = ITEM_LOADED;
                    if (instance) instance->PostLoadOperations(false);
                    break;
                case ITEM_LOADED:
                    if (PlatformGetStreamStatus__FP13AudioInstance(instance) == 12 && PlatformLoadStreamBuffer__FP13AudioInstancePvi(instance, reply.data, reply.size)) PlatformSetStreamStatus__FP13AudioInstance18INSTANCELOADSTATUS(instance, 10);
                    break;
                }
                diskState = DISK_IDLE;
                break;
            case DISK_IDLE:
                bBlockingRead = 1;
                switch (object->state) {
                case ITEM_READ_HEADER:
                    if (!PlatformGetFileHandleAndBaseOffsetByID__FiPPvPiPc(object->id, &pFilePtr_1117, &BaseFileOffset_1120, lbl_80272884)) {
                        object->file = 0;
                        object->header.type = ITEM_INVALID;
                        object->state = ITEM_LOADED;
                        object->fileOffset = -1;
                        break;
                    }
                    {
                        ItemHeader* info = object->Info();
                        object->file = pFilePtr_1117;
                        object->fileOffset = BaseFileOffset_1120;
                        ReadCache(&entry, object->id);
                        info->type = entry.type;
                        info->flags = entry.flags;
                        offset = object->fileOffset;
                        unsigned int headerSize = object->LoadDigitalParms(0) + ITEM_HEADER_SIZE;
                        if (info->flags & ITEM_HAS_VARIANCE) headerSize += VARIANCE_SIZE;
                        size = headerSize;
                        if (readMode == READ_BLOCKING) {
                            PlatformSyncReadFileBlock__FPvP16AAAIOP_ReadReplyUiUiUi(object->file, &reply, size, offset, 0);
                            bBlockingRead = 1;
                        } else {
                            PlatformAsyncReadFileBlock__FiPcP10ItemObjectP16AAAIOP_ReadReplyUiUiUi(object->id, lbl_80272884, object, &reply,
                                                                                                   size, offset, 0);
                            bBlockingRead = 0;
                        }
                        diskState = DISK_READING;
                        requestedSize = size;
                        object->fileOffset = offset + size;
                        object->state = ITEM_HEADER_REQUESTED;
                    }
                    break;
                case ITEM_FIND_DATA: {
                    switch (object->Info()->type) {
                    case ITEM_SAMPLE:
                        if (object->Info()->format & 0x03000000) break;
                        if (PlatformResolveHWInterface__FP10ItemObject(object)) {
                            object->state = ITEM_LOADED;
                            if (instance) instance->PostLoadOperations(false);
                            break;
                        }
                        if (PlatformGetFileHandleAndBaseOffsetByID__FiPPvPiPc(object->header.linkedID, &pFilePtr_1117, &BaseFileOffset_1120,
                                                                              lbl_8027288C)) {
                            object->file = pFilePtr_1117;
                            object->fileOffset = BaseFileOffset_1120;
                            object->state = ITEM_READ_DATA;
                        } else {
                            object->Info()->type = ITEM_INVALID;
                            object->file = 0;
                            object->state = ITEM_LOADED;
                            object->fileOffset = -1;
                        }
                        break;
                    case ITEM_STREAM:
                        if (object->Info()->format & 0x03000000) break;
                        if (PlatformGetFileHandleAndBaseOffsetByID__FiPPvPiPc(object->header.linkedID, &pFilePtr_1117, &BaseFileOffset_1120,
                                                                              lbl_8027288C)) {
                            object->file = pFilePtr_1117;
                            object->fileOffset = BaseFileOffset_1120;
                            object->state = ITEM_READ_STREAM_HEADER;
                        } else {
                            object->Info()->type = ITEM_INVALID;
                            object->file = 0;
                            object->state = ITEM_LOADED;
                            object->fileOffset = -1;
                        }
                        break;
                    case ITEM_LIST_128:
                    case ITEM_LIST_129:
                    case ITEM_LIST_130:
                    case ITEM_LIST_131:
                    case ITEM_TYPE_135:
                    case ITEM_LIST_137:
                    case ITEM_LIST_138:
                        if (PlatformGetFileHandleAndBaseOffsetByID__FiPPvPiPc(object->id, &pFilePtr_1117, &BaseFileOffset_1120, lbl_80272884)) {
                            object->file = pFilePtr_1117;
                            object->fileOffset = object->LoadDigitalParms(0) + BaseFileOffset_1120 + ITEM_HEADER_SIZE;
                            object->state = ITEM_READ_DATA;
                        } else {
                            object->Info()->type = ITEM_INVALID;
                            object->file = 0;
                            object->state = ITEM_LOADED;
                            object->fileOffset = -1;
                        }
                        break;
                    case ITEM_TYPE_136: object->state = ITEM_LOADED; break;
                    default:
                        object->Info()->type = ITEM_INVALID;
                        object->state = ITEM_LOADED;
                        object->file = 0;
                        object->fileOffset = -1;
                        break;
                    }
                    break;
                }
                case ITEM_READ_STREAM_HEADER:
                    if (object->file) {
                        if (!instance) {
                            if (request.type == REQUEST_OBJECT_REFERENCE) object->references++;
                            requests.erase(first);
                            break;
                        }
                        offset = object->fileOffset;
                        SetReadSize(&size, object->header.size - object->loadedSize);
                        if (readMode == READ_BLOCKING) {
                            PlatformSyncReadFileBlock__FPvP16AAAIOP_ReadReplyUiUiUi(object->file, &reply, size, offset, 0);
                            bBlockingRead = 1;
                        } else {
                            PlatformAsyncReadFileBlock__FiPcP10ItemObjectP16AAAIOP_ReadReplyUiUiUi(object->header.linkedID, lbl_8027288C, object,
                                                                                                   &reply, size, offset, 0);
                            bBlockingRead = 0;
                        }
                        requestedSize = size;
                        diskState = DISK_READING;
                    } else {
                        object->state = ITEM_LOADED;
                    }
                    break;
                case ITEM_READ_5:
                    if (object->file) {
                        offset = object->fileOffset;
                        SetReadSize(&size, object->header.size - object->loadedSize);
                        if (readMode == READ_BLOCKING) {
                            PlatformSyncReadFileBlock__FPvP16AAAIOP_ReadReplyUiUiUi(object->file, &reply, size, offset, 0);
                            bBlockingRead = 1;
                        } else {
                            PlatformAsyncReadFileBlock__FiPcP10ItemObjectP16AAAIOP_ReadReplyUiUiUi(object->header.linkedID, lbl_8027288C, object,
                                                                                                   &reply, size, offset, 0);
                            bBlockingRead = 0;
                        }
                        requestedSize = size;
                        diskState = DISK_READING;
                    } else {
                        object->state = ITEM_LOADED;
                    }
                    break;
                case ITEM_FIND_STREAM_SEEK_SET:
                    if (object->file) {
                        offset = object->fileOffset;
                        SetReadSize(&size, object->header.size - object->loadedSize);
                        if (readMode == READ_BLOCKING) {
                            PlatformSyncReadFileBlock__FPvP16AAAIOP_ReadReplyUiUiUi(object->file, &reply, size, offset, 0);
                            bBlockingRead = 1;
                        } else {
                            PlatformAsyncReadFileBlock__FiPcP10ItemObjectP16AAAIOP_ReadReplyUiUiUi(object->header.linkedID, lbl_8027288C, object,
                                                                                                   &reply, size, offset, 0);
                            bBlockingRead = 0;
                        }
                        requestedSize = size;
                        diskState = DISK_READING;
                    } else {
                        object->state = ITEM_LOADED;
                    }
                    break;
                case ITEM_READ_6: {
                    if (object->file) {
                        unsigned short target = SoundMemoryTransferKind(object);
                        if (readMode == READ_BLOCKING)
                            bBlockingRead = 1;
                        else
                            bBlockingRead = 0;
                        PlatformData0ToSoundMem__FPvP10ItemObjectP16AAAIOP_ReadReplyUi(object->file, object, &reply, target);
                        diskState = DISK_STATE_2;
                    } else {
                        object->state = ITEM_LOADED;
                    }
                    break;
                }
                case ITEM_READ_DATA: {
                    if (object->file) {
                        offset = object->fileOffset;
                        SetReadSize(&size, object->Info()->size - object->loadedSize);
                        if (readMode == READ_BLOCKING) {
                            PlatformSyncReadFileBlock__FPvP16AAAIOP_ReadReplyUiUiUi(object->file, &reply, size, offset, 0);
                            bBlockingRead = 1;
                        } else {
                            if (object->Info()->type == ITEM_SAMPLE || object->Info()->type == ITEM_STREAM)
                                PlatformAsyncReadFileBlock__FiPcP10ItemObjectP16AAAIOP_ReadReplyUiUiUi(object->header.linkedID, lbl_8027288C, object,
                                                                                                       &reply, size, offset, 0);
                            else
                                PlatformAsyncReadFileBlock__FiPcP10ItemObjectP16AAAIOP_ReadReplyUiUiUi(object->header.linkedID, lbl_80272884, object,
                                                                                                       &reply, size, offset, 0);
                            bBlockingRead = 0;
                        }
                        requestedSize = size;
                        diskState = DISK_READING;
                    } else {
                        object->state = ITEM_LOADED;
                    }
                    break;
                }
                case ITEM_READ_4:
                    if (object->file) {
                        offset = object->fileOffset;
                        SetReadSize(&size, object->header.size - object->loadedSize);
                        if (readMode == READ_BLOCKING) {
                            PlatformSyncReadFileBlock__FPvP16AAAIOP_ReadReplyUiUiUi(object->file, &reply, size, offset, 0);
                            bBlockingRead = 1;
                        } else {
                            PlatformAsyncReadFileBlock__FiPcP10ItemObjectP16AAAIOP_ReadReplyUiUiUi(object->header.linkedID, lbl_8027288C, object,
                                                                                                   &reply, size, offset, 0);
                            bBlockingRead = 0;
                        }
                        requestedSize = size;
                        diskState = DISK_READING;
                    } else {
                        object->state = ITEM_LOADED;
                    }
                    break;
                case ITEM_LOADED:
                case ITEM_NOT_LOADED:
                    if (instance && PlatformGetStreamStatus__FP13AudioInstance(instance) == 12) {
                        PlatformGetStreamReadParms__FP13AudioInstancePUiPUi(instance, reinterpret_cast<int*>(&offset), reinterpret_cast<int*>(&size));
                        PlatformAsyncReadFileBlock__FiPcP10ItemObjectP16AAAIOP_ReadReplyUiUiUi(object->header.linkedID, lbl_8027288C, object,
                                                                                               &reply, size, offset, 0);
                        requestedSize = size;
                        diskState = DISK_READING;
                        if (readMode != READ_BLOCKING) bBlockingRead = 0;
                    } else {
                        requests.erase(first);
                        PlatformReleaseFileHandleAsNeeded__FPv(object->file);
                        object->file = 0;
                        if (!instance) {
                            if (request.type == REQUEST_OBJECT_REFERENCE) object->references++;
                            object->QueueChildrenForObjectLoad(request.type == REQUEST_OBJECT_REFERENCE);
                        }
                    }
                    break;
                }
                break;
            case DISK_READING:
                done = false;
                if (PlatformBufferReady__FPvP16AAAIOP_ReadReplyb(object->file, &reply, 1)) {
                    bBlockingRead = 1;
                    done = true;
                    diskState = DISK_DONE;
                }
                break;
            case DISK_STATE_2:
                done = false;
                if (PlatformBufferReady__FPvP16AAAIOP_ReadReplyb(object->file, &reply, 0)) {
                    bBlockingRead = 1;
                    done = true;
                    diskState = DISK_DONE;
                }
                break;
            }
            if (static_cast<unsigned int>(readMode) > READ_ASYNC && !done) bBlockingRead = 0;
            if (requests.empty()) bBlockingRead = 0;
        } while (bBlockingRead);
    }
    return AUDIO_OK;
}

// 0x80146C84 (576 bytes): finds a free channel for an instance, or stops an instance with a lower priority
int AudioDriver::FindOpenChannel(AudioInstance* instance) {
    int open = AUDIO_NO_CHANNEL;
    bool is3D = instance->object->header.Is3D();
    int index = 0;
    for (InstanceList** channel = channels.begin(); channel != channels.end() && open == AUDIO_NO_CHANNEL; ++channel, ++index) {
        if (!*channel) open = index;
    }
    int voiceFree = PlatformIsThereHWRoom__FP13AudioInstance(instance);
    if (open == AUDIO_NO_CHANNEL || !voiceFree) {
        InstanceList::iterator entry;
        int best = AUDIO_NO_CHANNEL;
        AudioInstance* victim = 0;
        unsigned int lowest = instance->object->parms->priority;
        open = AUDIO_NO_CHANNEL;
        for (unsigned int i = 0; i < channels.size(); i++) {
            InstanceList* list = channels[i];
            if (list && !list->empty()) {
                entry = list->begin();
                bool replaceable = true;
                while (entry != list->end() && replaceable) {
                    victim = *entry;
                    if (victim->object->state == ITEM_LOADED && static_cast<unsigned int>(victim->object->parms->priority) > lowest) {
                        if (voiceFree) {
                            replaceable = false;
                        } else if (is3D) {
                            if (!(victim->object->header.flags & ITEM_IS_3D)) replaceable = false;
                        } else {
                            if (victim->object->header.flags & ITEM_IS_3D) replaceable = false;
                        }
                    }
                    ++entry;
                }
                if (replaceable) {
                    best = i;
                    lowest = victim->object->parms->priority;
                }
            }
        }
        if (best != AUDIO_NO_CHANNEL) {
            entry = channels[best]->begin();
            victim = *entry;
            victim->StopPlayback(lbl_80272894, true);
            QueueClearPastInstance(best, victim);
            open = best;
        }
    }
    return open;
}

// 0x80146EC4 (328 bytes)
int AudioDriver::RemoveInstanceFromPlaybackQueue(AudioInstance* instance) {
    AudioPointerVector<InstanceList*>& queues = channels;
    for (InstanceList** channel = queues.begin(); channel != queues.end(); ++channel) {
        InstanceList* list = *channel;
        if (list && !list->empty()) {
            InstanceList::iterator entry;
            entry = list->begin();
            while (entry != list->end() && *entry != instance) ++entry;
            if (entry != list->end()) list->erase(entry);
            if (list->empty()) {
                delete list;
                *channel = 0;
            }
        }
    }
    return AUDIO_OK;
}

// 0x8014700C (240 bytes): forgets the disc requests of an instance
void AudioDriver::AudioInstance_CancelPendingDiskTransactions(AudioInstance* instance) {
    DiskRequest request;
    if (!requests.empty()) {
        DiskRequest* entry = requests.begin();
        request = *entry;
        if (request.instance == instance) {
            requests.erase(entry);
            diskState = DISK_IDLE;
        }
        if (!requests.empty()) {
            entry = requests.begin();
            while (entry != requests.end()) {
                request = *entry;
                if (request.instance == instance) {
                    requests.erase(entry);
                    entry = requests.begin();
                } else {
                    ++entry;
                }
                if (requests.empty()) break;
            }
        }
        PlatformReleaseFileHandleAsNeeded__FPv(instance->object->file);
        instance->object->file = 0;
    }
}

// 0x801470FC (468 bytes): copies the listener values that the mask selects, and sends the changed ones to the hardware
int AudioDriver::Set3dListenerValue(unsigned int mask, AAA_THREE_D_LISTENER* values) {
    unsigned int changed = 0;
    if (mask & 1) {
        if (x_memcmp__FPCvT0i(&listener.position, &values->position, sizeof(vector3))) {
            x_memcpy_pointer(&listener.position, &values->position, sizeof(vector3));
            changed = 1;
        }
    }
    if (mask & 2) {
        if (x_memcmp__FPCvT0i(&listener.velocity, &values->velocity, sizeof(vector3))) {
            x_memcpy_pointer(&listener.velocity, &values->velocity, sizeof(vector3));
            changed |= 2;
        }
    }
    if (mask & 4) {
        if (x_memcmp__FPCvT0i(&listener.front, &values->front, sizeof(vector3))) {
            x_memcpy_pointer(&listener.front, &values->front, sizeof(vector3));
            changed |= 4;
        }
    }
    if (mask & 8) {
        if (x_memcmp__FPCvT0i(&listener.top, &values->top, sizeof(vector3))) {
            x_memcpy_pointer(&listener.top, &values->top, sizeof(vector3));
            changed |= 8;
        }
    }
    if ((mask & 16) && listener.field48 != values->field48) {
        listener.field48 = values->field48;
        changed |= 16;
    }
    if ((mask & 32) && listener.field52 != values->field52) {
        listener.field52 = values->field52;
        changed |= 32;
    }
    if ((mask & 64) && listener.field56 != values->field56) {
        listener.field56 = values->field56;
        changed |= 64;
    }
    if (mask & 128) {
        if (x_memcmp__FPCvT0i(listener.reverb, values->reverb, sizeof(listener.reverb))) {
            x_memcpy_pointer(listener.reverb, values->reverb, sizeof(listener.reverb));
            changed |= 128;
        }
    }
    if (changed) PlatformSet3DListenerParms__FUiP20AAA_THREE_D_LISTENER(changed, &listener);
    return AUDIO_OK;
}

// 0x801472D0 (232 bytes): puts a request before the ones that can wait
void AudioDriver::AudioInstance_RequestPriorityService(const DiskRequest& request) {
    DiskRequest current;
    if (requests.empty()) {
        requests.push_back(request);
    } else {
        bool done = false;
        DiskRequest* entry = requests.begin();
        do {
            ++entry;
            if (entry == requests.end()) {
                requests.push_back(request);
                done = true;
            } else {
                current = *entry;
                if (current.type != REQUEST_INSTANCE) {
                    requests.push_back(request);
                    done = true;
                } else if (current.instance->object->header.type != ITEM_STREAM || current.instance->object->state != ITEM_LOADED) {
                    requests.insert(entry, request);
                    done = true;
                }
            }
        } while (!done);
    }
}

// 0x801473B8 (48 bytes): static initializer of m_FrameTime
void __sinit_Layer2_cpp(int initialize, int priority) {
    if (priority == 0xFFFF && initialize) {
        AudioDriver::m_FrameTime.seconds = 0;
        AudioDriver::m_FrameTime.milliseconds = 0;
    }
}

// 0x801473E8 (100 bytes)
void AudioDriver::PauseAll() {
    AudioInstance** entry = instances.begin();
    if (!instances.empty()) {
        for (; entry != instances.end(); ++entry) {
            if (*entry) (*entry)->PausePlayback();
        }
    }
}

// 0x8014744C (100 bytes)
void AudioDriver::ResumeAll() {
    AudioInstance** entry = instances.begin();
    if (!instances.empty()) {
        for (; entry != instances.end(); ++entry) {
            if (*entry) (*entry)->ResumePlayback();
        }
    }
}

// 0x801474B0 (40 bytes)
// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
void AudioDriver::AbortAtOnce() { Abort(lbl_80272898); }

// 0x801474D8 (152 bytes)
int AudioDriver::CategoryGetModulatorValue(int category, AAA_PARM_NAME parm, float* value) {
    int result = AUDIO_OK;
    *value = lbl_8027289C;
    if (category >= numberOfCategories) return AUDIO_BAD_CATEGORY;
    switch (parm) {
    case PARM_VOLUME: *value = categories[category].volume; break;
    case PARM_PITCH: *value = categories[category].pitch; break;
    case PARM_PAN: *value = categories[category].pan; break;
    default: result = AUDIO_BAD_PARM; break;
    }
    return result;
}

// 0x80147570 (216 bytes): destroys all instances, or all that are not loaded in advance
void AudioDriver::PurgeAudioDriver(bool keepPrecached) {
    while (!instances.empty()) {
        AudioInstance** entry = instances.begin();
        bool found = false;
        while (!found && entry != instances.end()) {
            AudioInstance* instance = *entry;
            if (instance && !(keepPrecached && (instance->flags & INSTANCE_PRECACHED))) {
                RemoveInstanceFromGlobalList(instance);
                instance->Destroy(true);
                found = true;
            } else {
                ++entry;
            }
        }
        if (!found) break;
    }
}

// 0x80147648 (104 bytes): starts the first instance of a channel
void AudioDriver::KickStartQueue(int channel) {
    InstanceList* list = channels[channel];
    if (list && !list->empty()) {
        InstanceList::iterator entry = list->begin();
        (*entry)->StartPlayback(false);
    }
}

// 0x801476B0 (132 bytes): uses a free entry of the list, or adds one
void AudioDriver::AddInstanceToGlobalList(void* newInstance) {
    AudioInstance* instance = static_cast<AudioInstance*>(newInstance);
    bool added = false;
    AudioInstance** entry = instances.begin();
    if (!instances.empty()) {
        for (; entry != instances.end() && !added; ++entry) {
            if (!*entry) {
                *entry = instance;
                added = true;
            }
        }
    }
    if (!added) instances.push_back(instance);
}

// 0x80147734 (136 bytes): is there room for one more instance in the list?
int AudioDriver::GIL_PreInsert() {
    bool found = false;
    AudioInstance** entry = instances.begin();
    if (instances.size() < instances.capacity()) return true;
    for (; !found && entry != instances.end();) {
        if (!*entry)
            found = true;
        else
            ++entry;
    }
    if (found) return true;
    return behavior.instancesFixed ^ 1;
}

// 0x801477BC (88 bytes)
void AudioDriver::RemoveInstanceFromGlobalList(void* instance) { ClearGlobalListEntry(this, static_cast<AudioInstance*>(instance)); }

// 0x80147814 (4 bytes): destructor of _NewItem in LoadAudioObject
void __tcf_0_Layer2_cpp() {}

// 0x80147818 (96 bytes)
void AudioDriver::AddInstanceToChannelQueue(AudioInstance* instance, int channel) {
    InstanceList* list = channels[channel];
    if (!list) {
        list = new InstanceList;
        channels[channel] = list;
    }
    list->push_back(instance);
}

// 0x80147878 (88 bytes)
bool AudioDriver::IsChannelOpen(int channel) {
    if (channel >= 0 && channel < PlatformGetNumberOfChannels__Fv()) return channels[channel] == 0;
    return false;
}

// 0x801478D0 (52 bytes)
int AudioDriver::Get3dListenerValue(AAA_THREE_D_LISTENER* values) {
    x_memcpy_pointer(values, &listener, sizeof(listener));
    return AUDIO_OK;
}

// 0x80147904 (76 bytes)
void AudioDriver::CallBack_Started(AudioInstance* instance) {
    if ((callbackEvents & EVENT_STARTED) && callback) callback(instance, instance->object->id, EVENT_STARTED);
}

// 0x80147950 (76 bytes)
void AudioDriver::CallBack_Stopped(AudioInstance* instance) {
    if ((callbackEvents & EVENT_STOPPED) && callback) callback(instance, instance->object->id, EVENT_STOPPED);
}

// 0x8014799C (76 bytes)
void AudioDriver::CallBack_Ended(AudioInstance* instance) {
    if ((callbackEvents & EVENT_ENDED) && callback) callback(instance, instance->object->id, EVENT_ENDED);
}

// 0x801479E8 (76 bytes)
void AudioDriver::CallBack_Paused(AudioInstance* instance) {
    if ((callbackEvents & EVENT_PAUSED) && callback) callback(instance, instance->object->id, EVENT_PAUSED);
}

// 0x80147A34 (76 bytes)
void AudioDriver::CallBack_Resumed(AudioInstance* instance) {
    if ((callbackEvents & EVENT_RESUMED) && callback) callback(instance, instance->object->id, EVENT_RESUMED);
}

// 0x80147A80 (200 bytes)
void AudioDriver::SetFileName(const char* name) {
    if (fileName) GameRelease(fileName);
    fileName = static_cast<char*>(GAME_NEW_BYTES(x_strlen__FPCc(name) + 1));
    x_strcpy__FPcPCc(fileName, name);
}

// 0x80147B48 (4 bytes)
void AudioDriver::DebugValidateObject(void*) {}

// 0x80147B4C (8 bytes): only for the PS2
int AudioDriver::InitializePS2Treefile(char*) { return AUDIO_NOT_SUPPORTED; }

// 0x80147B54 (80 bytes)
int AudioDriver::SpeakerConfig(int configuration, bool headphones) {
    if (configuration != speakers) {
        SetSpeakers(configuration);
        PlatformSetMSS__F13SPEAKERCONFIG(configuration);
    }
    PlatformSetHeadPhoneState__Fb(headphones);
    return AUDIO_OK;
}

// 0x80147BA4 (8 bytes)
// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
void AudioDriver::SetSpeakers(int configuration) { speakers = configuration; }

// 0x80147BAC (148 bytes): zero when the object can be loaded in advance
int AudioDriver::IsNOTPrecacheCandidate(int id) {
    if (numberOfItems < id || id < 0) return AUDIO_BAD_ID;
    AudioInstance* instance = items.FindInstancePtrByID(id);
    if (instance) return instance->IsNOTPrecacheCandidate();
    ItemCacheEntry entry;
    ReadCache(&entry, id);
    if (entry.type == ITEM_STREAM) return AUDIO_IS_STREAM;
    return AUDIO_OK;
}

// 0x80147C40 (68 bytes)
unsigned short AudioDriver::GetTypeFromCache(int id) {
    ItemCacheEntry entry;
    ReadCache(&entry, id);
    return entry.type;
}

// 0x80147C84 (56 bytes)
// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
int AudioDriver::GetFlagsFromCache(int id) {
    ItemCacheEntry entry;
    ReadCache(&entry, id);
    return entry.flags;
}

// 0x80147CBC (112 bytes): zero when the object is a stream
// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
int AudioDriver::CheckStream(int id) {
    if (numberOfItems < id || id < 0) return AUDIO_BAD_ID;
    ItemCacheEntry entry;
    ReadCache(&entry, id);
    if (entry.type == ITEM_STREAM) return AUDIO_OK;
    return AUDIO_FAILED;
}

// 0x80147D2C (44 bytes): global constructors
void _GLOBAL__I_Layer2_cpp() { __sinit_Layer2_cpp(1, 0xFFFF); }

// 0x80147D58 (44 bytes): global destructors
void _GLOBAL__D_Layer2_cpp() { __sinit_Layer2_cpp(0, 0xFFFF); }

// The constants of this file. The types of those that nothing reads are INFERRED.
extern "C" {
extern const float lbl_802727D4 = 0.0f;
extern const float lbl_802727D8 = 0.0f;
extern const float lbl_802727DC = 0.0f;
extern const float lbl_802727E0 = 0.0f;
extern const float lbl_802727E4 = 0.0f;
extern const float lbl_802727E8 = 0.0f;
extern const float lbl_802727EC = 1.0f;
extern const float lbl_802727F0 = 0.0f;
extern const char lbl_802727F4[] = "";
extern const char lbl_802727F8[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_80272824[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_80272840[] = "cdrom0:";
extern const float lbl_80272848 = 1.0f;
extern const float lbl_8027284C = 0.33f;
extern const float lbl_80272850 = 0.0f;
extern const float lbl_80272854 = 1.0f;
extern const float lbl_80272858 = 0.016666f;
extern const float lbl_8027285C = -1.0f;
extern const float lbl_80272860 = -0.5f;
extern const float lbl_80272864 = 0.0f;
extern const char lbl_80272868[] = "Exclusive Load Object %d\n";
extern const char lbl_80272884[] = ".MDF";
extern const char lbl_8027288C[] = ".DSP";
extern const float lbl_80272894 = 0.0f;
extern const float lbl_80272898 = 0.5f;
extern const float lbl_8027289C = 0.0f;
}

// INFERRED: nothing reads it; retail leaves room for it here
int lbl_8030B3E4[7];
