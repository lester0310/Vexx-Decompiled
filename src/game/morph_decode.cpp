#include "morph_stream.hpp"

extern "C" {
struct BitReader { char state[24]; };
void __ct__12CBitInStreamFPCUci(BitReader*, char*, int);
void DecompressS16__19AnimationCompressorFR12CBitInStreamiPs(BitReader*, int, short*);

void UncompressBlock__Q25Morph12CMorphStreamCFiPf(MorphStream* stream, int block, float* out) {
    BitReader reader;
    short values[64];
    int* offsets = stream->offsets;
    int start = offsets[block];
    int frames;
    if ((block + 1) * stream->blockFrames - 1 < stream->frameCount)
        frames = stream->blockFrames;
    else
        frames = stream->frameCount - block * stream->blockFrames;
    int bits = (offsets[block + 1] - offsets[block]) << 3;
    __ct__12CBitInStreamFPCUci(&reader, stream->bytes + start, bits);
    for (int i = 0; i < stream->count; ++i) {
        DecompressS16__19AnimationCompressorFR12CBitInStreamiPs(&reader, frames, values);
        float* dst = out + i;
        short* src = values;
        for (int j = 0; j < frames; ++j) {
            *dst = *src++ * stream->scale;
            dst += stream->count;
        }
    }
}
}
