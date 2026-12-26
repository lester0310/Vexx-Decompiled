// Vexx (GJXP51) - Morph: morph targets, the animations that blend them, and their decompression
// Range: 0x800FBDA0 - 0x800FCD38 (3992 bytes, 15 functions). The file name is in the game itself: "C:/Projects/NewTech/Shared/World/Morph.cpp".
// Built with -mps-float. Owns .rodata 0x8026AD88-0x8026B028, so the strings and constants must stay literals.
#pragma implementation "morph.hpp"
#include "game/morph.hpp"

extern "C" {
// Strings of the inline functions in x_debug.hpp, not used in this build
extern const char lbl_8026AD88[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_8026ADB4[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_8026ADD0[] = "Filename not saved in release builds.";
}

class CGame;
struct CGeometryResourceManager {
    char unknown0[40];
    CacheManager* m_memory;  // 40
};
struct BitReader {
    char unknown0[24];
};

extern "C" {
extern CGame* _g_Game;
extern CGeometryResourceManager* gGeometryResourceManager;

void x_printf__FPCce(const char*, ...);
void Log__FPCce(const char*, ...);
void ReportSeriousError__5CGameFPCce(CGame*, const char*, ...);
unsigned int GetNextUniqueID__Q221UncompressedAnimation6CCacheFv(AnimationCache*);  // the next id of the cache
void __ct__12CBitInStreamFPCUci(BitReader*, const unsigned char*, int bits);
void DecompressS16__19AnimationCompressorFR12CBitInStreamiPs(BitReader*, int count, short* to);
int IsEmpty(CacheManager*) __asm__("empty__Q25x_std52stack_Ui_Q25x_std32list_Ui_Q25x_std13allocator_Ui___CFv");
unsigned int* Top(CacheManager*) __asm__("top__Q25x_std52stack_Ui_Q25x_std32list_Ui_Q25x_std13allocator_Ui___Fv");
}

// The original has the name of the file and the line of each allocation.
#define MORPH_FILE "C:/Projects/NewTech/Shared/World/Morph.cpp"

static inline void* Allocate(CacheManager* manager, unsigned int size, const char* file, int line) {
    CacheManagerTable* table = manager->table;
    return table->allocate(reinterpret_cast<char*>(manager) + table->allocateOffset, size, file, line);
}
static inline short* ShortsAt(void* block) { return reinterpret_cast<short*>(gGeometryResourceManager->m_memory->resolve(block)); }

// A block of numbers that start as -1
static inline void* AllocateShorts(unsigned int count, const char* file, int line) {
    CacheManager* manager = gGeometryResourceManager->m_memory;
    unsigned int size = count * 2;
    void* block = Allocate(manager, size, file, line);
    if (!IsEmpty(manager)) *Top(manager) += size;
    short* numbers = reinterpret_cast<short*>(manager->resolve(block));
    for (unsigned int i = 0; i < count; ++i) numbers[i] = -1;
    return block;
}

namespace Morph {
// 0x800FBDA0 (480 bytes)
int CMorphTargetsBase::Load(Iff& iff) {
    int vertices, ranges;
    iff.seekChunk("TGTS", 0);
    iff.readS32(&m_count, 1);
    iff.readS32(&vertices, 1);
    m_vertices = new unsigned short[vertices];
    iff.readU16(m_vertices, vertices);
    iff.readS32(&ranges, 1);
    m_ranges = new CRange[ranges];
    iff.readMisc(m_ranges, ranges * sizeof(CRange));

    void* block = AllocateShorts(m_count, MORPH_FILE, 157);
    m_firstRanges = block;
    iff.readMisc(ShortsAt(m_firstRanges), m_count * 2);
    iff.exitChunk();
    iff.seekChunk("TDAT", 0);
    LoadTargetData(iff);
    iff.exitChunk();
    return 1;
}

// 0x800FBF80 (536 bytes)
void CMorphTable::Add(const CMorphSubstream& stream, const CMorphTargetsBase& targets, float weight, int layer) {
    int target = stream.m_target;
    short* first;
    if (target >= 0 && target < targets.m_count)
        first = ShortsAt(targets.m_firstRanges) + target;
    else
        first = 0;  // retail reads it all the same: the target must be right
    CMorphTargetsBase::CRange& range = targets.m_ranges[*first + layer];
    int count = range.m_count;
    int id = range.m_first;
    unsigned short* vertices = targets.m_vertices;
    for (int i = 0; i < count; ++i, ++id) {
        CEntry& entry = m_entries[vertices[id]];
        for (int j = 0; j < 4; ++j) {
            if (entry.m_ids[j] != -1 && entry.m_weights[j] < 0.05f) entry.m_ids[j] = -1;
        }
        int* ids = entry.m_ids;
        int slot;
        for (slot = 0; slot < 4; ++slot)
            if (entry.m_ids[slot] == id) break;
        if (slot < 4) {
            entry.m_weights[slot] += weight;
        } else {
            int weakest = -1;
            float minimum = 9999.0f;
            for (slot = 0; slot < 4; ++slot) {
                if (ids[slot] == -1) break;
                if (entry.m_weights[slot] < minimum) {
                    minimum = entry.m_weights[slot];
                    weakest = slot;
                }
            }
            if (slot < 4)
                ++entry.m_count;
            else
                slot = weakest;
            ids[slot] = id;
            entry.m_weights[slot] = weight;
        }
        unsigned int place = slot;
        if (entry.m_weights[place] < 0.0f)
            entry.m_weights[place] = 0.0f;
        else if (entry.m_weights[place] > 1.0f)
            entry.m_weights[place] = 1.0f;
    }
}

// 0x800FC198 (1216 bytes)
int CMorphStream::Load(Iff& iff) {
    float version;
    int platform;
    iff.seekForm("STRM", 0);
    iff.seekChunk("HDR", 1);
    iff.readF32(&version, 1);
    if (version != 1.1f) {
        ReportSeriousError__5CGameFPCce(_g_Game, "CMorphStream::Load - unsupported version (supports %.1f, attempting %.1f)", 1.1f, version);
        return 0;
    }
    iff.readS32(&platform, 1);
    if (platform != 0) {
        ReportSeriousError__5CGameFPCce(_g_Game, "CMorphStream::Load - target is unsupported (supports %d, attempting %d) - %s", platform, 0, iff.fileName);
        return 0;
    }
    iff.readS16(&unknown0, 1);
    iff.readS16(&m_frames, 1);
    iff.readF32(&m_duration, 1);
    iff.readS32(&m_framesPerSecond, 1);
    iff.readS32(&m_encoding, 1);
    iff.readS32(&m_count, 1);
    iff.exitChunk();
    if (m_encoding == kUncompressed) {
        iff.seekChunk("KEYS", 0);
        unsigned int keys = 0;
        iff.readU32(&keys, 1);
        m_keys = new float[keys];
        iff.readF32(m_keys, keys);
        iff.exitChunk();
        iff.seekChunk("SUBS", 0);
        m_streams = new CMorphSubstream[m_count];
        iff.readMisc(m_streams, m_count * sizeof(CMorphSubstream));
        for (int i = 0; i < m_count; ++i) {
            CMorphSubstream& stream = m_streams[i];
            stream.m_keys = m_keys + reinterpret_cast<unsigned int>(stream.m_keys);
        }
        iff.exitChunk();
    } else if (m_encoding == kCompressed) {
        iff.seekChunk("CMPR", 0);
        iff.readS16(&m_framesPerBlock, 1);
        iff.readS16(&m_isCompressed, 1);
        iff.readF32(&m_scale, 1);
        if (m_scale <= 0.0f) {
            x_printf__FPCce("ERROR:translation scale for morph (%s) is not valid\n", iff.fileName);
            return 0;
        }
        iff.readS32(&m_byteCount, 1);
        if (m_byteCount < 0) {
            x_printf__FPCce("ERROR:compressed data size in DPCM data for morph (%s) is out of expected range\n", iff.fileName);
            return 0;
        }
        m_bytes = new unsigned char[m_byteCount];
        iff.readU8(m_bytes, m_byteCount);
        int offsets;
        iff.readS32(&offsets, 1);
        m_offsets = new int[offsets + 4];
        iff.readS32(m_offsets, offsets);
        iff.exitChunk();
        iff.seekChunk("SUBS", 0);
        m_streams = new CMorphSubstream[m_count];
        for (int i = 0; i < m_count; ++i) iff.readS32(&m_streams[i].m_target, 1);
        iff.exitChunk();
        m_cacheId = reinterpret_cast<void*>(GetNextUniqueID__Q221UncompressedAnimation6CCacheFv(gUncompressedAnimationCache));
    } else {
        Log__FPCce("Morph (%s) has unknown compression type %d\n", iff.fileName, m_encoding);
        return 0;
    }
    iff.exitForm();
    m_duration = float(m_frames - 1) / m_framesPerSecond;
    return 1;
}

// 0x800FC658 (296 bytes)
void CMorphStream::UncompressBlock(int block, float* to) const {
    BitReader reader;
    short values[64];
    int* offsets = m_offsets;
    int start = offsets[block];
    int frames;
    if ((block + 1) * m_framesPerBlock - 1 < m_frames)
        frames = m_framesPerBlock;
    else
        frames = m_frames - block * m_framesPerBlock;
    int bits = (offsets[block + 1] - offsets[block]) << 3;
    __ct__12CBitInStreamFPCUci(&reader, m_bytes + start, bits);
    for (int i = 0; i < m_count; ++i) {
        DecompressS16__19AnimationCompressorFR12CBitInStreamiPs(&reader, frames, values);
        float* place = to + i;
        short* value = values;
        for (int j = 0; j < frames; ++j) {
            *place = *value++ * m_scale;
            place += m_count;
        }
    }
}

// String of the inline functions that wait for a resource, not used in this build
extern "C" const char lbl_8026AFE0[] = "Blocking on an async load for CRC=%x.\n";

// 0x800FC780 (164 bytes)
void CLayerData::Update(float time) {
    m_time += time;
    if (m_time <= 0.0f || m_time > m_fadeInTime + m_holdTime + m_fadeOutTime) {
        m_weight = 0.0f;
        m_isActive = 0;
        return;
    }
    if (m_time < m_fadeInTime)
        m_weight = m_time / m_fadeInTime;
    else if (m_time > m_fadeInTime + m_holdTime)
        m_weight = 1.0f - (m_time - m_fadeInTime - m_holdTime) / m_fadeOutTime;
    else
        m_weight = 1.0f;
    m_weight *= m_maximum;
}

// Gives a block of the memory manager back, and destroys its numbers
struct Number {};
static inline void Free(void* block, unsigned int count) {
    CacheManager* manager = gGeometryResourceManager->m_memory;
    if (block) {
        Number* numbers = reinterpret_cast<Number*>(manager->resolve(block));
        while (count) numbers[--count].~Number();
        manager->freeBlock(block);
    }
}

// 0x800FC824 (224 bytes)
CMorphTargetsBase::~CMorphTargetsBase() {
    delete[] m_vertices;
    m_vertices = 0;
    delete[] m_ranges;
    m_ranges = 0;
    Free(m_firstRanges, m_count);
    m_firstRanges = 0;
}

// 0x800FC904 (100 bytes)
void CMorphTable::Reset() {
    for (int i = 0; i < m_count; ++i) {
        m_entries[i].m_count = 0;
        for (int j = 0; j < 4; ++j) m_entries[i].m_ids[j] = -1;
    }
}

// 0x800FC968 (168 bytes)
void CMorphStream::UpdateKeys(Anim::CStreamData& data, float time) const {
    data.m_time = time;
    if (m_frames > 1) {
        float key = time * m_framesPerSecond;
        int index = (int)key;
        data.m_firstKey = index;
        data.m_secondKey = index + 1;
        data.m_fraction = key - index;
    } else {
        data.m_secondKey = 0;
        data.m_firstKey = 0;
        data.m_fraction = 0.0f;
    }
}

// 0x800FCA10 (272 bytes)
void CMorphStream::Evaluate(CMorphTable& table, const CMorphTargetsBase& targets, const Anim::CStreamData& data, int layer) const {
    float* first = 0;
    float* second = 0;
    CMorphSubstream* stream = m_streams;
    if (m_isCompressed) {
        first = GetUncompressedFrame(data.m_firstKey);
        second = GetUncompressedFrame(data.m_secondKey);
    }
    for (int i = 0; i < m_count; ++stream, ++i) {
        float a, b;
        if (m_isCompressed) {
            a = first[i];
            b = second[i];
        } else {
            a = stream->m_keys[data.m_firstKey];
            b = stream->m_keys[data.m_secondKey];
        }
        a += (b - a) * data.m_fraction;
        a *= data.m_weight;
        float weight = a;
        if (weight >= 0.05f) table.Add(*stream, targets, weight, layer);
    }
}

// 0x800FCB20 (164 bytes)
void CMorphStream::Evaluate(CMorphTable& table, const CMorphTargetsBase& targets, float weight, int layer) const {
    CMorphSubstream* stream = m_streams;
    for (int i = 0; i < m_count; ++i, ++stream) {
        if (weight >= 0.05f) table.Add(*stream, targets, weight, layer);
    }
}
}

// 0x800FCBC4 (32 bytes): the cache calls it for a block that it does not have
extern "C" void CacheMissCallback__5MorphFPviR14CMemoryManagerRQ221UncompressedAnimation14CCacheMissInfo(void* stream, unsigned int block, CacheManager* manager, LoadedBlocks* blocks) {
    static_cast<Morph::CMorphStream*>(stream)->UncompressedCacheMiss(block, *manager, *blocks);
}

namespace Morph {
// 0x800FCBE4 (152 bytes)
void CMorphStream::UncompressedCacheMiss(int block, CacheManager& manager, LoadedBlocks& blocks) {
    unsigned int size = GetBlockBufferSize(block);
    blocks.first = Allocate(&manager, size, MORPH_FILE, 671);
    blocks.firstSize = size;
    UncompressBlock(block, reinterpret_cast<float*>(manager.resolve(blocks.first)));
}

// 0x800FCC7C (116 bytes)
float* CMorphStream::GetUncompressedFrame(int frame) const {
    int block = frame / m_framesPerBlock;
    frame -= block * m_framesPerBlock;
    char* data = GetUncompressedData__Q221UncompressedAnimation6CCacheCFUiiPFPviR14CMemoryManagerRQ221UncompressedAnimation14CCacheMissInfo_vPv(
        gUncompressedAnimationCache, GetCacheID(), block, CacheMissCallback__5MorphFPviR14CMemoryManagerRQ221UncompressedAnimation14CCacheMissInfo, const_cast<CMorphStream*>(this));
    return reinterpret_cast<float*>(data) + frame * m_count;
}

// 0x800FCCF0 (8 bytes)
void* CMorphStream::GetCacheID() const { return m_cacheId; }

// 0x800FCCF8 (64 bytes)
unsigned int CMorphStream::GetBlockBufferSize(int block) const {
    int size = m_framesPerBlock;
    int total = m_frames;
    int last = (block + 1) * size - 1;
    int frames;
    if (last < total)
        frames = size;
    else
        frames = total - block * size;
    return m_count * (frames << 2);
}
}
