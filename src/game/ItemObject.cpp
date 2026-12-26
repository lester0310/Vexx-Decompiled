// Vexx (GJXP51) - ItemObject: the loaded data of a sound, and the lists of other sounds
// INFERRED: the file name, from the class.
// Range: 0x80144098 - 0x80145330 (4760 bytes, 9 functions)

#pragma implementation "sound_parms.hpp"
#include "game/audio_driver.hpp"

// Retail has no separate copies of these functions
#pragma interface "sound_parms_inlines"
// Copies the parameters word by word from the file data.
inline SL_Parms::SL_Parms(const char* buffer) {
    const int* word = reinterpret_cast<const int*>(buffer);
    x_memcpy_pointer(&priority, word, 4);
    word++;
    x_memcpy_pointer(&volume, word, 4);
    word++;
    x_memcpy_pointer(&volumeVariance, word, 4);
    word++;
    x_memcpy_pointer(&pitch, word, 4);
    word++;
    x_memcpy_pointer(&pitchVariance, word, 4);
    word++;
    x_memcpy_pointer(&pitchStep, word, 4);
    word++;
    x_memcpy_pointer(&pan, word, 4);
    word++;
    x_memcpy_pointer(&panVariance, word, 4);
    word++;
    x_memcpy_pointer(&panPosition, word, 4);
    word++;
    x_memcpy_pointer(&panPositionVariance, word, 4);
    word++;
    x_memcpy_pointer(&parm11, word, 4);
    word++;
    x_memcpy_pointer(&parm12, word, 4);
    word++;
    x_memcpy_pointer(&field52, word, 4);
    parms3D = 0;
}

inline SL_3DParms* New3DParms(const char* buffer) {
    SL_3DParms* parms = new SL_3DParms;
    parms->Load3DParmsFromBuffer(buffer);
    return parms;
}

inline SL_StreamParms::SL_StreamParms(const char* buffer, bool is3D, const char* buffer3D) : SL_Parms(buffer) {
    x_memcpy_pointer(&parms64[0], buffer + 52, 4);
    x_memcpy_pointer(&parms64[1], buffer + 56, 4);
    if (is3D) parms3D = New3DParms(buffer3D);
    sampleRate = 0;
    interleave = 0;
}

inline SL_DigitalParms::SL_DigitalParms(const char* buffer, bool is3D, const char* buffer3D) : SL_Parms(buffer) {
    x_memcpy_pointer(&parms64[0], buffer + 52, 4);
    x_memcpy_pointer(&parms64[1], buffer + 56, 4);
    x_memcpy_pointer(&parms64[2], buffer + 60, 4);
    x_memcpy_pointer(&parms64[3], buffer + 64, 4);
    x_memcpy_pointer(&parms64[4], buffer + 68, 4);
    x_memcpy_pointer(&parms64[5], buffer + 72, 4);
    if (is3D) parms3D = New3DParms(buffer3D);
    sampleRate = 0;
    interleave = 0;
}

inline SL_SequenceParms::SL_SequenceParms(const char* buffer) : SL_Parms(buffer) {
    x_memcpy_pointer(&parms64[0], buffer + 52, 4);
    x_memcpy_pointer(&parms64[1], buffer + 56, 4);
    x_memcpy_pointer(&parms64[2], buffer + 60, 4);
}

inline SL_ListParms::SL_ListParms(const char* buffer) : SL_Parms(buffer) {
    x_memcpy_pointer(&numberOfItems, buffer + 52, 4);
    x_memcpy_pointer(&numberOfVariances, buffer + 56, 4);
    x_memcpy_pointer(&parms72[0], buffer + 60, 4);
    x_memcpy_pointer(&parms72[1], buffer + 64, 4);
    x_memcpy_pointer(&parms72[2], buffer + 68, 4);
}

inline SL_ParmsMic::SL_ParmsMic(const char* buffer) {
    const int* word = reinterpret_cast<const int*>(buffer);
    x_memcpy_pointer(&parms[0], word, 4);
    word++;
    x_memcpy_pointer(&parms[1], word, 4);
    word++;
    x_memcpy_pointer(&parms[2], word, 4);
    word++;
    x_memcpy_pointer(&parms[3], word, 4);
    word++;
    x_memcpy_pointer(&parms[4], word, 4);
    word++;
    x_memcpy_pointer(&parms[5], word, 4);
    word++;
    x_memcpy_pointer(&parms[6], word, 4);
    word++;
    x_memcpy_pointer(&parms[7], word, 4);
    word++;
    x_memcpy_pointer(&parms[8], word, 4);
    word++;
    x_memcpy_pointer(&parms[9], word, 4);
    word++;
    x_memcpy_pointer(&parms[10], word, 4);
    word++;
    x_memcpy_pointer(&parms[11], word, 4);
    word++;
    x_memcpy_pointer(&parms[12], word, 4);
    word++;
    x_memcpy_pointer(&parms[13], word, 4);
    word++;
    x_memcpy_pointer(&parms[14], word, 4);
}
#pragma interface

// Rejects an object that does not fit in sound memory or that has an unknown type or no data.
inline void ItemObject::CheckHeader() {
    if (Info()->type != ITEM_INVALID) {
        unsigned int needed = 0;
        if (Info()->type == ITEM_SAMPLE) needed = Info()->size;
        if (!AudioDriver::DriverPointer->RoomForSoundMemory(needed)) state = ITEM_NOT_LOADED;
    } else {
        state = ITEM_LOADED;
    }
    switch (Info()->type) {
    case ITEM_SAMPLE:
    case ITEM_STREAM:
    case ITEM_LIST_128:
    case ITEM_LIST_129:
    case ITEM_LIST_130:
    case ITEM_LIST_131:
    case ITEM_TYPE_135:
    case ITEM_LIST_137:
    case ITEM_LIST_138:
        if (Info()->size) break;
    default:
        Info()->type = ITEM_INVALID;
        state = ITEM_LOADED;
        break;
    case ITEM_TYPE_136: break;
    }
}

// 0x80144098 (404 bytes): reads the header, and checks that the driver can play the object
void ItemObject::LoadItemInfo(const char* buffer, int newID) {
    const int* word = reinterpret_cast<const int*>(buffer);
    ItemHeader* info = &header;
    id = newID;
    x_memcpy_pointer(&info->linkedID, word, 4);
    word++;
    x_memcpy_pointer(&info->type, word, 4);
    word++;
    x_memcpy_pointer(&info->format, word, 4);
    word++;
    x_memcpy_pointer(&info->size, word, 4);
    word++;
    x_memcpy_pointer(&info->category, word, 4);
    word++;
    x_memcpy_pointer(&info->flags, word, 4);
    unsigned int flags = info->flags;
    if (info->NumberOfChannels() > 1 && (flags & (ITEM_IS_3D | ITEM_HAS_PAN))) info->flags = flags & ~(ITEM_IS_3D | ITEM_HAS_PAN);
    CheckHeader();
}

// Size of the parameters in the file, or -1 for an unknown type.
inline int ParmsSize(unsigned int type, bool is3D) {
    int size;
    switch (type) {
    case ITEM_STREAM:
        size = 60;
        if (is3D) size = 112;
        break;
    case ITEM_SAMPLE:
        size = 76;
        if (is3D) size = 128;
        break;
    case ITEM_TYPE_64: size = 64; break;
    case ITEM_LIST_128:
    case ITEM_LIST_129:
    case ITEM_LIST_130:
    case ITEM_LIST_131:
    case ITEM_TYPE_135:
    case ITEM_LIST_137:
    case ITEM_LIST_138: size = 72; break;
    case ITEM_TYPE_136: size = 60; break;
    default: size = -1; break;
    }
    return size;
}

// 0x8014422C (2448 bytes): makes the parameters of the object. Returns their size in the file; without a buffer only that.
int ItemObject::LoadDigitalParms(const char* buffer) {
    ItemHeader* info = Info();
    bool is3D = info->Is3D();
    int size = ParmsSize(info->type, is3D);
    if (buffer && size > 0) {
        switch (Info()->type) {
        case ITEM_STREAM:
            parms = new SL_StreamParms(buffer, is3D, buffer + 60);
            state = ITEM_FIND_DATA;
            break;
        case ITEM_SAMPLE:
            parms = new SL_DigitalParms(buffer, is3D, buffer + 76);
            if (Info()->flags & ITEM_FLAG_1)
                state = ITEM_NOT_LOADED;
            else
                state = ITEM_FIND_DATA;
            break;
        case ITEM_TYPE_64:
            parms = new SL_SequenceParms(buffer);
            state = ITEM_FIND_DATA;
            break;
        case ITEM_LIST_128:
        case ITEM_LIST_129:
        case ITEM_LIST_130:
        case ITEM_LIST_131:
        case ITEM_TYPE_135:
        case ITEM_LIST_137:
        case ITEM_LIST_138:
            parms = new SL_ListParms(buffer);
            state = ITEM_FIND_DATA;
            break;
        case ITEM_TYPE_136:
        case ITEM_INVALID:
            parms = reinterpret_cast<SL_Parms*>(new SL_ParmsMic(buffer));
            state = ITEM_LOADED;
            break;
        }
        if (Info()->type == ITEM_SAMPLE || Info()->type == ITEM_STREAM) {
            if (Info()->flags & ITEM_IS_3D) Info()->flags &= ~ITEM_HAS_VARIANCE;
            if (Info()->flags & ITEM_HAS_VARIANCE) {
                const ItemModulations* source = reinterpret_cast<const ItemModulations*>(buffer + size);
                int count = source->count;
                if (count > 0 && count <= 8) {
                    ItemModulations* copy =
                        static_cast<ItemModulations*>(GAME_NEW_BYTES((count - 1) * sizeof(ItemModulation) + sizeof(ItemModulations)));
                    x_memcpy_pointer(copy, source, count * sizeof(ItemModulation) + sizeof(int));
                    modulations = copy;
                }
            }
        }
    }
    return size;
}

// Releases the data. The instances that still use it keep it alive.
inline void ReleaseObjectData(ItemObject* object) {
    if (!object->users) {
        PlatformReleaseSoundMemory__FP10ItemObject(object);
        if (object->parms) object->ReleaseDigitalParms();
        delete[] object->data;
        object->data = 0;
        object->fileOffset = 0;
        object->loadedSize = 0;
        object->state = ITEM_NOT_LOADED;
    }
}

// 0x80144BBC (200 bytes)
ItemObject::~ItemObject() {
    users = 0;
    ReleaseObjectData(this);
    ReleaseDigitalParms();
    if (modulations) GAME_DELETE_BYTES(modulations);
}

// 0x80144C84 (236 bytes)
void ItemObject::ReleaseDigitalParms() {
    if (parms) {
        ItemHeader* info = &header;
        if (info) {
            switch (info->type) {
            case ITEM_STREAM: delete parms; break;
            case ITEM_SAMPLE: delete parms; break;
            case ITEM_TYPE_64: delete parms; break;
            case ITEM_LIST_128:
            case ITEM_LIST_129:
            case ITEM_LIST_130:
            case ITEM_LIST_131:
            case ITEM_TYPE_135:
            case ITEM_LIST_137:
            case ITEM_LIST_138: delete parms; break;
            case ITEM_TYPE_136: delete parms; break;
            case ITEM_INVALID: break;
            }
        } else {
            delete parms;
        }
    }
    parms = 0;
}

// 0x80144D70 (412 bytes): releases the objects of a list, and this object when it has no more references
void ItemObject::UnloadChildObjects(bool dereference, bool destroy) {
    ItemHeader* info = Info();
    switch (info->type) {
    case ITEM_LIST_128:
    case ITEM_LIST_129:
    case ITEM_LIST_130:
    case ITEM_LIST_131:
    case ITEM_LIST_137:
    case ITEM_LIST_138: {
        SL_Parms* list = parms;
        const char* child = data;
        int count = list->NumItems();
        int variances = list->NumVars();
        int offset = variances * sizeof(ItemModulation);
        int stride = variances + 1;
        if (Info()->type == ITEM_LIST_129 || Info()->type == ITEM_LIST_130) stride++;
        child += offset;
        stride *= sizeof(int);
        for (int i = 0; i < count; i++) {
            ItemObject* object = AudioDriver::DriverPointer->items.FindItemObjectPtrByID(*reinterpret_cast<const int*>(child));
            if (object) object->UnloadChildObjects(dereference, true);
            child += stride;
        }
        break;
    }
    }
    if (destroy) {
        if (dereference) references--;
        if (!references) {
            AudioDriver::DriverPointer->items.RemoveBaseItem(id, true);
            ReleaseObjectData(this);
            delete this;
        }
    }
}

// 0x80144F0C (644 bytes): asks the driver to load the objects of a list
void ItemObject::QueueChildrenForObjectLoad(bool reference) {
    ItemHeader* info = Info();
    DiskRequest request;
    ItemInstancePair pair;
    ItemInstancePair* newPair = &pair;
    switch (info->type) {
    case ITEM_LIST_128:
    case ITEM_LIST_129:
    case ITEM_LIST_130:
    case ITEM_LIST_131:
    case ITEM_LIST_137:
    case ITEM_LIST_138: {
        SL_Parms* list = parms;
        const char* child = data;
        int count = list->NumItems();
        int variances = list->NumVars();
        int offset = variances * sizeof(ItemModulation);
        int stride = variances + 1;
        if (Info()->type == ITEM_LIST_129 || Info()->type == ITEM_LIST_130) stride++;
        child += offset;
        stride *= sizeof(int);
        for (int i = 0; i < count; i++) {
            int childID = *reinterpret_cast<const int*>(child);
            ItemObject* object = AudioDriver::DriverPointer->items.FindItemObjectPtrByID(childID);
            if (!object) {
                if (AudioDriver::DriverPointer->items.PreInsertTest()) {
                    ItemObject* child = new ItemObject(childID);
                    newPair->instance = 0;
                    newPair->id = childID;
                    newPair->object = child;
                    AudioDriver::DriverPointer->items.InsertItem(newPair);
                    request.object = child;
                    request.type = reference ? REQUEST_OBJECT_REFERENCE : REQUEST_OBJECT;
                    AudioDriver::DriverPointer->AddRequest(request);
                }
            } else if (reference) {
                if (object->state <= ITEM_HEADER_REQUESTED) {
                    DiskRequest childRequest(object, reference);
                    AudioDriver::DriverPointer->AddRequest(childRequest);
                } else {
                    switch (object->header.type) {
                    case ITEM_SAMPLE:
                    case ITEM_STREAM:
                    case ITEM_TYPE_136: object->references++; break;
                    default:
                        if (!object->data) {
                            request.object = object;
                            request.type = reference ? REQUEST_OBJECT_REFERENCE : REQUEST_OBJECT;
                            AudioDriver::DriverPointer->AddRequest(request);
                        } else {
                            object->references++;
                            object->QueueChildrenForObjectLoad(reference);
                        }
                        break;
                    }
                }
            }
            child += stride;
        }
        break;
    }
    }
}

// 0x80145190 (112 bytes)
void ItemObject::ReleaseDataMemory() { ReleaseObjectData(this); }

// 0x80145200 (104 bytes): drops one reference, and deletes the object with the last one
void ItemObject::ItemObjectDestroyer(bool remove) {
    references--;
    if (!references) {
        AudioDriver::DriverPointer->items.RemoveBaseItem(id, remove);
        delete this;
    }
}

// 0x80145268 (200 bytes): adds a part of the data. Returns true when all of it is loaded.
bool ItemObject::LoadData(const void* buffer, int size) {
    ItemHeader* info = Info();
    bool complete = false;
    if (info->type == ITEM_STREAM) return true;
    if (!data) {
        data = new char[((info->size + 31) & ~31) + 64];
        x_memset__FPvii(data + info->size, 0, 64);
    }
    x_memcpy_pointer(data + loadedSize, buffer, size);
    loadedSize += size;
    fileOffset += size;
    if (loadedSize == info->size) complete = true;
    return complete;
}
