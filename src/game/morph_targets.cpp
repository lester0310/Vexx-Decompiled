#include "game/morph_stream.hpp"

struct TargetTable {
    char reserved[16];
    short offset, padding;
    void (*load)(void*, void*);
};
extern "C" {
extern const char g_kTargetsId__5Morph[], g_kTargetsDataId__5Morph[], lbl_8026AE00[];
extern const float lbl_8026AE34, lbl_8026AE38, lbl_8026AE3C, lbl_8026AE40;
extern MorphSystem* lbl_802A6280;
void* __nwa__FUiPCci(unsigned);
int seekChunk__3IffFPCci(void*, const char*, int);
void exitChunk__3IffFv(void*);
void readS32_pointer(void*, int*, int);
void fn_800B3FE4(void*, void*, int);
void readS32__3IffFPii(void*, void*, int);
int CPrecisePathFollower__IsEmpty(CacheManager*);
unsigned* fn_80239EFC(CacheManager*);

static inline void* allocateTargets(unsigned count) {
    CacheManager* manager = lbl_802A6280->manager;
    unsigned size = count * 2;
    CacheManagerTable* table = manager->table;
    void* handle = table->allocate(reinterpret_cast<char*>(manager) + table->allocateOffset,
                                   size, lbl_8026AE00, 157);
    if (!CPrecisePathFollower__IsEmpty(manager)) *fn_80239EFC(manager) += size;
    short* cursor = reinterpret_cast<short*>(manager->resolve(handle));
    for (unsigned i = 0; i < count; ++i) *cursor++ = -1;
    return handle;
}

int fn_800FBDA0(MorphTargets* targets, void* iff) {
    int indices, ranges;
    seekChunk__3IffFPCci(iff, g_kTargetsId__5Morph, 0);
    readS32_pointer(iff, &targets->count, 1);
    readS32_pointer(iff, &indices, 1);
    targets->indices = static_cast<unsigned short*>(__nwa__FUiPCci(indices * sizeof(unsigned short)));
    fn_800B3FE4(iff, targets->indices, indices);
    readS32_pointer(iff, &ranges, 1);
    targets->ranges = static_cast<MorphRange*>(__nwa__FUiPCci(ranges * sizeof(MorphRange)));
    readS32__3IffFPii(iff, targets->ranges, ranges * sizeof(MorphRange));

    void* handle = allocateTargets(targets->count);
    targets->handle = handle;
    readS32__3IffFPii(iff, lbl_802A6280->manager->resolve(targets->handle), targets->count * 2);
    exitChunk__3IffFv(iff);
    seekChunk__3IffFPCci(iff, g_kTargetsDataId__5Morph, 0);
    TargetTable* methods = static_cast<TargetTable*>(targets->table);
    methods->load(reinterpret_cast<char*>(targets) + methods->offset, iff);
    exitChunk__3IffFv(iff);
    return 1;
}

void fn_800FBF80(MorphTable* table, MorphSubstream* sub, MorphTargets* targets, float weight, int layer) {
    int target = sub->target;
    short* base;
    if (target >= 0 && target < targets->count)
        base = reinterpret_cast<short*>(lbl_802A6280->manager->resolve(targets->handle)) + target;
    else base = 0;
    // Retail assumes the substream references a valid target.
    MorphRange& range = targets->ranges[*base + layer];
    int count = range.count;
    int id = range.start;
    unsigned short* indices = targets->indices;
    for (int i = 0; i < count; ++i, ++id) {
        MorphEntry& entry = table->entries[indices[id]];
        for (int j = 0; j < 4; ++j) {
            if (entry.ids[j] != -1 && entry.weights[j] < lbl_8026AE34)
                entry.ids[j] = -1;
        }
        int slot;
        for (slot = 0; slot < 4; ++slot)
            if (entry.ids[slot] == id) break;
        if (slot < 4) {
            entry.weights[slot] += weight;
        } else {
            int weakest = -1;
            float minimum = lbl_8026AE38;
            for (slot = 0; slot < 4; ++slot) {
                if (entry.ids[slot] == -1) break;
                if (entry.weights[slot] < minimum) {
                    minimum = entry.weights[slot];
                    weakest = slot;
                }
            }
            if (slot < 4) ++entry.count;
            else slot = weakest;
            entry.ids[slot] = id;
            entry.weights[slot] = weight;
        }
        unsigned pos = slot;
        if (entry.weights[pos] < lbl_8026AE3C) entry.weights[pos] = lbl_8026AE3C;
        else if (entry.weights[pos] > lbl_8026AE40) entry.weights[pos] = lbl_8026AE40;
    }
}
}
