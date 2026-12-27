// Vexx (GJXP51) - SampleManager: the samples in sound memory and their users
// INFERRED: the file name, from the class.
// Range: 0x8014E178 - 0x8014E46C (756 bytes, 6 functions)

#include "game/audio_driver.hpp"

// 0x8014E178 (144 bytes)
void SampleManager::InsertSample(int id, void* data) {
    Sample sample(id, data);
    Sample* position = samples.begin();
    while (position != samples.end() && position->id < sample.id) ++position;
    if (position == samples.end())
        samples.push_back(sample);
    else
        samples.insert(position, sample);
}

// 0x8014E208 (148 bytes): removes the sample when it has no more users. Returns true if its data can be freed.
bool SampleManager::UnlockSample(int id) {
    bool unused = true;
    int index = FindSampleIndex(id);
    if (index != -1) {
        if (samples[index].locks) samples[index].locks--;
        Sample* position = samples.begin();
        if (samples[index].locks) {
            unused = false;
        } else {
            for (int i = 0; i < index; i++) ++position;
            samples.erase(position);
        }
    }
    return unused;
}

// 0x8014E29C (88 bytes)
bool SampleManager::LockSample(int id) {
    bool found = false;
    int index = FindSampleIndex(id);
    if (index != -1) {
        found = true;
        samples[index].locks++;
    }
    return found;
}

// 0x8014E2F4 (76 bytes)
void* SampleManager::FindSamplePointer(int id) {
    void* data = 0;
    int index = FindSampleIndex(id);
    if (index != -1) data = samples[index].data;
    return data;
}

// 0x8014E340 (176 bytes): binary search. Returns -1 if there is no sample with this id.
int SampleManager::FindSampleIndex(int id) {
    int result = -1;
    bool found = false;
    int low = 0;
    if (samples.empty()) return -1;
    int high = samples.size();
    int middle;
    do {
        middle = (high - low) / 2 + low;
        if (middle == low) break;
        if (samples[middle].id < id)
            low = middle;
        else if (samples[middle].id > id)
            high = middle;
        else
            found = true;
    } while (!found);
    if (found || samples[middle].id == id) result = middle;
    return result;
}

// Strings of the inline functions in x_debug.hpp, not used in this build
extern "C" {
extern const char lbl_80272CE0[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_80272D0C[] = "OS HALTED in DebugHalt()\n";
}

// 0x8014E3F0 (124 bytes): tells if there is room for one more sample
bool SampleManager::PreInsertTest() {
    bool room = true;
    if (samples.size() >= samples.capacity()) {
        x_printf__FPCce("WARNING:  SampleManager() Vector Growth.  Memory Fragmentation is probable!\n");
        if (fixedSize) room = false;
    }
    return room;
}
