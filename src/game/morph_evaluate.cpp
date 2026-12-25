#include "morph_stream.hpp"

extern "C" {
extern MorphSystem* gGeometryResourceManager;
extern char __vt__Q25Morph17CMorphTargetsBase[];
extern const float lbl_8026B008, lbl_8026B00C, lbl_8026B018, lbl_8026B01C, lbl_8026B020;
void __builtin_vec_delete(void*);
void __builtin_delete(void*);

void Update__Q25Morph10CLayerDataFf(MorphLayer* layer, float delta) {
    layer->time += delta;
    if (layer->time <= lbl_8026B008 || layer->time > layer->fadeIn + layer->hold + layer->fadeOut) {
        layer->weight = lbl_8026B008;
        layer->active = 0;
        return;
    }
    if (layer->time < layer->fadeIn)
        layer->weight = layer->time / layer->fadeIn;
    else if (layer->time > layer->fadeIn + layer->hold)
        layer->weight = lbl_8026B00C - (layer->time - layer->fadeIn - layer->hold) / layer->fadeOut;
    else
        layer->weight = lbl_8026B00C;
    layer->weight *= layer->scale;
}

void __dt__Q25Morph17CMorphTargetsBaseFv(MorphTargets* self, int flags) {
    self->table = __vt__Q25Morph17CMorphTargetsBase;
    if (self->indices) __builtin_vec_delete(self->indices);
    self->indices = 0;
    if (self->ranges) __builtin_vec_delete(self->ranges);
    self->ranges = 0;
    CacheManager* manager = gGeometryResourceManager->manager;
    void* handle = self->handle;
    unsigned count = self->count;
    if (handle) {
        struct Target {};
        Target* targets = reinterpret_cast<Target*>(manager->resolve(handle));
        while (count) targets[--count].~Target();
        manager->freeBlock(handle);
    }
    self->handle = 0;
    if (flags & 1) __builtin_delete(self);
}

void Reset__Q25Morph11CMorphTableFv(MorphTable* table) {
    for (int i = 0; i < table->count; ++i) {
        table->entries[i].count = 0;
        for (int j = 0; j < 4; ++j)
            table->entries[i].ids[j] = -1;
    }
}

void UpdateKeys__Q25Morph12CMorphStreamCFRQ24Anim11CStreamDataf(MorphStream* stream, StreamData* data, float time) {
    data->time = time;
    if (stream->frameCount > 1) {
        float key = time * stream->rate;
        int index = (int)key;
        data->first = index;
        data->second = index + 1;
        data->fraction = key - index;
    } else {
        data->second = 0;
        data->first = 0;
        data->fraction = lbl_8026B018;
    }
}

void Evaluate__Q25Morph12CMorphStreamCFRQ25Morph11CMorphTableRCQ25Morph17CMorphTargetsBaseRCQ24Anim11CStreamDatai(MorphStream* stream, MorphTable* table, MorphTargets* targets, StreamData* data, int layer) {
    float* first = 0;
    float* second = 0;
    MorphSubstream* sub = stream->streams;
    if (stream->compressed) {
        first = GetUncompressedFrame__Q25Morph12CMorphStreamCFi(stream, data->first);
        second = GetUncompressedFrame__Q25Morph12CMorphStreamCFi(stream, data->second);
    }
    for (int i = 0; i < stream->count; ++sub, ++i) {
        float a, b;
        if (stream->compressed) {
            a = first[i];
            b = second[i];
        } else {
            a = sub->keys[data->first];
            b = sub->keys[data->second];
        }
        a += (b - a) * data->fraction;
        a *= data->weight;
        float weight = a;
        if (weight >= lbl_8026B01C)
            Add__Q25Morph11CMorphTableFRCQ25Morph15CMorphSubstreamRCQ25Morph17CMorphTargetsBasefi(table, sub, targets, weight, layer);
    }
}

void Evaluate__Q25Morph12CMorphStreamCFRQ25Morph11CMorphTableRCQ25Morph17CMorphTargetsBasefi(MorphStream* stream, MorphTable* table, MorphTargets* targets, float weight, int layer) {
    MorphSubstream* sub = stream->streams;
    for (int i = 0; i < stream->count; ++i, ++sub) {
        if (weight >= lbl_8026B020)
            Add__Q25Morph11CMorphTableFRCQ25Morph15CMorphSubstreamRCQ25Morph17CMorphTargetsBasefi(table, sub, targets, weight, layer);
    }
}
}
