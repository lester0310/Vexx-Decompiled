#ifndef GAME_MORPH_HPP
#define GAME_MORPH_HPP

// Morph targets: shapes of a mesh, such as an expression of a face, that animations blend in. Namespace, class and function names are from the PS2 build.
// Member names are descriptive.
#pragma interface

#include "game/iff.hpp"
#include "game/morph_data.hpp"
#include "game/morph_substream.hpp"
#include "game/uncompressed_animation_cache.hpp"

namespace Morph {
class CMorphTargetsBase {
public:
    struct CRange {
        short m_count;
        short m_first;
    };

    inline CMorphTargetsBase();           // defined in morph_targets.hpp, because the compiler would write it out in Morph.cpp
    virtual ~CMorphTargetsBase();         // 1
    virtual int LoadTargetData(Iff& iff) = 0;  // 2
    int Load(Iff& iff);

    unsigned short* m_vertices;  // 0: the vertices that the targets move
    CRange* m_ranges;            // 4: a part of them for each target and layer
    int m_count;                 // 8: of the targets
    void* m_firstRanges;         // 12: a block of the memory manager; for each target, or -1
    // 16: the method table
};

// An animation of the weights
class CMorphStream {
public:
    enum { kUncompressed, kCompressed };

    int Load(Iff& iff);
    void UpdateKeys(Anim::CStreamData& data, float time) const;
    void Evaluate(CMorphTable& table, const CMorphTargetsBase& targets, const Anim::CStreamData& data, int layer) const;
    void Evaluate(CMorphTable& table, const CMorphTargetsBase& targets, float weight, int layer) const;
    void UncompressBlock(int block, float* to) const;
    void UncompressedCacheMiss(int block, CacheManager& manager, LoadedBlocks& blocks);
    float* GetUncompressedFrame(int frame) const;
    void* GetCacheID() const;
    unsigned int GetBlockBufferSize(int block) const;

    short unknown0;
    short m_frames;              // 2
    float m_duration;            // 4
    int m_framesPerSecond;       // 8
    int m_encoding;              // 12
    float* m_keys;               // 16: without compression
    int m_count;                 // 20: of the substreams
    CMorphSubstream* m_streams;  // 24
    unsigned char* m_bytes;      // 28: compressed
    int* m_offsets;              // 32: of the blocks in the bytes
    float m_scale;               // 36
    short m_framesPerBlock;      // 40
    short m_isCompressed;        // 42
    int m_byteCount;             // 44
    void* m_cacheId;             // 48
};
}

#endif
