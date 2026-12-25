#ifndef GAME_MORPH_STREAM_HPP
#define GAME_MORPH_STREAM_HPP

#include "game/uncompressed_animation_cache.hpp"

struct MorphLayer {
    int active;
    float time, weight;
    int unused;
    float scale, fadeIn, hold, fadeOut;
};
struct MorphEntry {
    int count;
    int ids[4];
    float weights[4];
};
struct MorphTable {
    int count;
    MorphEntry* entries;
};
struct MorphRange { short count, start; };
struct MorphTargets {
    unsigned short* indices;
    MorphRange* ranges;
    int count;
    void* handle;
    void* table;
};
struct MorphSubstream {
    int target;
    int unused;
    float* keys;
    int fieldC;
};
struct MorphStream {
    short unused, frameCount;
    float duration;
    int rate;
    int encoding;
    float* keys;
    int count;
    MorphSubstream* streams;
    char* bytes;
    int* offsets;
    float scale;
    short blockFrames;
    short compressed;
    int byteCount;
    void* key;
};
struct StreamData {
    int unused;
    float time;
    char state[14];
    short first, second;
    float fraction, weight;
};
struct MorphSystem {
    char state[40];
    CacheManager* manager;
};
extern "C" {
void UncompressBlock__Q25Morph12CMorphStreamCFiPf(MorphStream*, int, float*);
float* GetUncompressedFrame__Q25Morph12CMorphStreamCFi(MorphStream*, int);
void Add__Q25Morph11CMorphTableFRCQ25Morph15CMorphSubstreamRCQ25Morph17CMorphTargetsBasefi(MorphTable*, MorphSubstream*, MorphTargets*, float, int);
}

#endif
