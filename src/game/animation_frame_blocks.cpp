#include "morph_stream.hpp"

extern "C" {
extern const char lbl_8026AE00[];
void fn_800FCBE4(MorphStream*, unsigned, CacheManager*, LoadedBlocks*);
void* fn_800FCCF0(MorphStream*);
unsigned fn_800FCCF8(MorphStream*, int);

void fn_800FCBC4(void* stream, unsigned index, CacheManager* manager, LoadedBlocks* out) {
    fn_800FCBE4(static_cast<MorphStream*>(stream), index, manager, out);
}

void fn_800FCBE4(MorphStream* stream, unsigned index, CacheManager* manager, LoadedBlocks* out) {
    unsigned size = fn_800FCCF8(stream, index);
    CacheManagerTable* table = manager->table;
    out->first = table->allocate(reinterpret_cast<char*>(manager) + table->allocateOffset,
                                 size, lbl_8026AE00, 671);
    out->firstSize = size;
    fn_800FC658(stream, index, reinterpret_cast<float*>(manager->resolve(out->first)));
}

float* fn_800FCC7C(MorphStream* stream, int frame) {
    int block = frame / stream->blockFrames;
    frame -= block * stream->blockFrames;
    char* data = fn_800FD858(lbl_802A6348, fn_800FCCF0(stream), block, fn_800FCBC4, stream);
    return reinterpret_cast<float*>(data) + frame * stream->count;
}

void* fn_800FCCF0(MorphStream* stream) {
    return stream->key;
}

unsigned fn_800FCCF8(MorphStream* stream, int block) {
    int size = stream->blockFrames;
    int total = stream->frameCount;
    int last = (block + 1) * size - 1;
    int frames;
    if (last < total)
        frames = size;
    else
        frames = total - block * size;
    return stream->count * (frames << 2);
}
}
