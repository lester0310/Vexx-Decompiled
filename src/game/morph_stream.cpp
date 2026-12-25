#include "game/morph_stream.hpp"

struct MorphIff {
    const char* file;
};

extern "C" {
extern const char g_kCompressedInfo__5Morph[], g_kSubstreamKeysId__5Morph[];
extern const char lbl_8026AE44[], lbl_8026AE4C[], lbl_8026AE50[];
extern const char lbl_8026AE9C[], lbl_8026AEF4[], lbl_8026AF04[], lbl_8026AF3C[], lbl_8026AF90[];
extern const float lbl_8026AFBC, lbl_8026AFC8;
extern const double lbl_8026AFC0;
extern void* _g_Game;
void* __nwa__FUiPCci(unsigned);
int seekForm__3IffFPCci(void*, const char*, int);
int seekChunk__3IffFPCci(void*, const char*, int);
void exitChunk__3IffFv(void*);
void exitForm__3IffPointer(void*);
void readS32_pointer(void*, int*, int);
void readF32_pointer(void*, float*, int);
void readU8_pointer(void*, char*, int);
void readS16__3IffFPsi(void*, short*, int);
void readU32__3IffFPUii(void*, unsigned*, int);
void readS32__3IffFPii(void*, void*, int);
void x_printf__FPCce(const char*, ...);
void fn_801FC040(const char*, ...);
void ReportSeriousError__5CGameFPCce(void*, const char*, ...);
unsigned fn_800FDF5C(AnimationCache*);

static inline MorphSubstream* allocateStreams(unsigned n) {
    char* storage = static_cast<char*>(__nwa__FUiPCci(n * sizeof(MorphSubstream) + 8));
    MorphSubstream* streams = reinterpret_cast<MorphSubstream*>(storage + 8);
    reinterpret_cast<unsigned*>(streams)[-2] = n;
    MorphSubstream* it = streams;
    for (unsigned i = n; i--; ++it) {
        it->target = -1;
        it->unused = 0;
        it->keys = 0;
        it->fieldC = 0;
    }
    return streams;
}

int Load__Q25Morph12CMorphStreamFR3Iff(MorphStream* stream, MorphIff* iff) {
    float version;
    int platform;
    seekForm__3IffFPCci(iff, lbl_8026AE44, 0);
    seekChunk__3IffFPCci(iff, lbl_8026AE4C, 1);
    readF32_pointer(iff, &version, 1);
    if (version != lbl_8026AFBC) {
        ReportSeriousError__5CGameFPCce(_g_Game, lbl_8026AE50, lbl_8026AFC0, version);
        return 0;
    }
    readS32_pointer(iff, &platform, 1);
    if (platform != 0) {
        ReportSeriousError__5CGameFPCce(_g_Game, lbl_8026AE9C, platform, 0, iff->file);
        return 0;
    }
    readS16__3IffFPsi(iff, &stream->unused, 1);
    readS16__3IffFPsi(iff, &stream->frameCount, 1);
    readF32_pointer(iff, &stream->duration, 1);
    readS32_pointer(iff, &stream->rate, 1);
    readS32_pointer(iff, &stream->encoding, 1);
    readS32_pointer(iff, &stream->count, 1);
    exitChunk__3IffFv(iff);
    if (stream->encoding == 0) {
        seekChunk__3IffFPCci(iff, g_kSubstreamKeysId__5Morph, 0);
        unsigned keys = 0;
        readU32__3IffFPUii(iff, &keys, 1);
        stream->keys = static_cast<float*>(__nwa__FUiPCci(keys * sizeof(float)));
        readF32_pointer(iff, stream->keys, keys);
        exitChunk__3IffFv(iff);
        seekChunk__3IffFPCci(iff, lbl_8026AEF4, 0);
        stream->streams = allocateStreams(stream->count);
        readS32__3IffFPii(iff, stream->streams, stream->count * sizeof(MorphSubstream));
        for (int i = 0; i < stream->count; ++i) {
            MorphSubstream& sub = stream->streams[i];
            sub.keys = stream->keys + reinterpret_cast<unsigned>(sub.keys);
        }
        exitChunk__3IffFv(iff);
    } else if (stream->encoding == 1) {
        seekChunk__3IffFPCci(iff, g_kCompressedInfo__5Morph, 0);
        readS16__3IffFPsi(iff, &stream->blockFrames, 1);
        readS16__3IffFPsi(iff, &stream->compressed, 1);
        readF32_pointer(iff, &stream->scale, 1);
        if (stream->scale <= lbl_8026AFC8) {
            x_printf__FPCce(lbl_8026AF04, iff->file);
            return 0;
        }
        readS32_pointer(iff, &stream->byteCount, 1);
        if (stream->byteCount < 0) {
            x_printf__FPCce(lbl_8026AF3C, iff->file);
            return 0;
        }
        stream->bytes = static_cast<char*>(__nwa__FUiPCci(stream->byteCount));
        readU8_pointer(iff, stream->bytes, stream->byteCount);
        int offsets;
        readS32_pointer(iff, &offsets, 1);
        stream->offsets = static_cast<int*>(__nwa__FUiPCci((offsets + 4) * sizeof(int)));
        readS32_pointer(iff, stream->offsets, offsets);
        exitChunk__3IffFv(iff);
        seekChunk__3IffFPCci(iff, lbl_8026AEF4, 0);
        stream->streams = allocateStreams(stream->count);
        for (int i = 0; i < stream->count; ++i)
            readS32_pointer(iff, &stream->streams[i].target, 1);
        exitChunk__3IffFv(iff);
        stream->key = reinterpret_cast<void*>(fn_800FDF5C(lbl_802A6348));
    } else {
        fn_801FC040(lbl_8026AF90, iff->file, stream->encoding);
        return 0;
    }
    exitForm__3IffPointer(iff);
    stream->duration = float(stream->frameCount - 1) / stream->rate;
    return 1;
}
}
