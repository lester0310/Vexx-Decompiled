// Vexx (GJXP51) - ItemInstancePairManager: the loaded item objects and the instances that own them
// INFERRED: the file name, from the class.
// Range: 0x80143C74 - 0x80144098 (1060 bytes, 8 functions)

#include "game/audio_driver.hpp"

// 0x80143C74 (192 bytes)
ItemInstancePairManager::~ItemInstancePairManager() {
    ItemInstancePair pair;
    ItemInstancePair* position = pairs.begin();
    while (!pairs.empty() && position != pairs.end()) {
        pair = *position;
        if (pair.Instance()) pair.Instance()->Destroy(false);
        ++position;
    }
}

// 0x80143D34 (200 bytes): adds a pair, or gives an existing pair its instance
void ItemInstancePairManager::InsertItem(ItemInstancePair* pair) {
    int index = FindItemOccurrenceIndex(pair->id);
    if (index == -1) {
        ItemInstancePair* position = pairs.begin();
        while (position != pairs.end() && pair->id > position->id) ++position;
        if (position == pairs.end())
            pairs.push_back(*pair);
        else
            pairs.insert(position, *pair);
    } else if (!pairs[index].instance) {
        pairs[index].instance = pair->instance;
    }
}

// 0x80143DFC (96 bytes)
void ItemInstancePairManager::RemoveInstance(AudioInstance* instance) {
    int index = FindItemOccurrenceIndex(instance->object->id);
    if (index >= 0 && pairs[index].instance == instance) pairs[index].instance = 0;
}

// 0x80143E5C (96 bytes)
bool ItemInstancePairManager::ValidateObject(ItemObject* object) {
    bool found = false;
    for (unsigned int i = 0; i < pairs.size() && !found; i++) {
        if (object == pairs[i].object) found = true;
    }
    return found;
}

// 0x80143EBC (76 bytes)
ItemObject* ItemInstancePairManager::FindItemObjectPtrByID(int id) {
    ItemObject* object = 0;
    int index = FindItemOccurrenceIndex(id);
    if (index >= 0) object = pairs[index].object;
    return object;
}

// 0x80143F08 (100 bytes)
void ItemInstancePairManager::RemoveBaseItem(int id, bool remove) {
    int index = FindItemOccurrenceIndex(id);
    if (index >= 0) {
        pairs[index].object = 0;
        if (remove) pairs.erase(pairs.begin() + index);
    }
}

// 0x80143F6C (176 bytes): binary search. Returns -1 if there is no pair with this id.
int ItemInstancePairManager::FindItemOccurrenceIndex(int id) {
    int result = -1;
    bool found = false;
    int low = 0;
    if (pairs.empty()) return -1;
    int high = pairs.size();
    int middle;
    do {
        middle = (high - low) / 2 + low;
        if (middle == low) break;
        if (pairs[middle].id < id)
            low = middle;
        else if (pairs[middle].id > id)
            high = middle;
        else
            found = true;
    } while (!found);
    if (found || pairs[middle].id == id) result = middle;
    return result;
}

// Strings of the inline functions in x_debug.hpp, not used in this build
extern "C" {
extern const char lbl_80272700[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_8027272C[] = "OS HALTED in DebugHalt()\n";
}

// 0x8014401C (124 bytes): tells if there is room for one more pair
bool ItemInstancePairManager::PreInsertTest() {
    bool room = true;
    if (pairs.size() >= pairs.capacity()) {
        x_printf__FPCce("WARNING:  IIPM() Vector Growth.  Memory Fragmentation is probable!\n");
        if (fixedSize) room = false;
    }
    return room;
}
