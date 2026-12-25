#include "morph_stream.hpp"

extern "C" {
extern const char lbl_8026AE00[];
void UncompressedCacheMiss__Q25Morph12CMorphStreamFiR14CMemoryManagerRQ221UncompressedAnimation14CCacheMissInfo(MorphStream*, unsigned, CacheManager*, LoadedBlocks*);
void* GetCacheID__Q25Morph12CMorphStreamCFv(MorphStream*);
unsigned GetBlockBufferSize__Q25Morph12CMorphStreamCFi(MorphStream*, int);

void fn_800FCBC4(void* stream, unsigned index, CacheManager* manager, LoadedBlocks* out) {
    UncompressedCacheMiss__Q25Morph12CMorphStreamFiR14CMemoryManagerRQ221UncompressedAnimation14CCacheMissInfo(static_cast<MorphStream*>(stream), index, manager, out);
}

void UncompressedCacheMiss__Q25Morph12CMorphStreamFiR14CMemoryManagerRQ221UncompressedAnimation14CCacheMissInfo(MorphStream* stream, unsigned index, CacheManager* manager, LoadedBlocks* out) {
    unsigned size = GetBlockBufferSize__Q25Morph12CMorphStreamCFi(stream, index);
    CacheManagerTable* table = manager->table;
    out->first = table->allocate(reinterpret_cast<char*>(manager) + table->allocateOffset,
                                 size, lbl_8026AE00, 671);
    out->firstSize = size;
    UncompressBlock__Q25Morph12CMorphStreamCFiPf(stream, index, reinterpret_cast<float*>(manager->resolve(out->first)));
}

float* GetUncompressedFrame__Q25Morph12CMorphStreamCFi(MorphStream* stream, int frame) {
    int block = frame / stream->blockFrames;
    frame -= block * stream->blockFrames;
    char* data = GetUncompressedData__Q221UncompressedAnimation6CCacheCFUiiPFPviR14CMemoryManagerRQ221UncompressedAnimation14CCacheMissInfo_vPv(lbl_802A6348, GetCacheID__Q25Morph12CMorphStreamCFv(stream), block, fn_800FCBC4, stream);
    return reinterpret_cast<float*>(data) + frame * stream->count;
}

void* GetCacheID__Q25Morph12CMorphStreamCFv(MorphStream* stream) {
    return stream->key;
}

unsigned GetBlockBufferSize__Q25Morph12CMorphStreamCFi(MorphStream* stream, int block) {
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
