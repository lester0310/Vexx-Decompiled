#include "game/Q_CollisionOctree.hpp"

class Iff;
class CMaterial;

struct ParserVTableSlot {
    short delta;
    short pad;
    void* fn;
};

struct CPlainTextFileParser {
    ParserVTableSlot* vtable; // 0x0000
    char pad04[0x0890];       // 0x0004..0x0893
    int isOpen;               // 0x0894
    int tokenType;            // 0x0898
    char valueBuf[0x0C24];    // 0x089C..0x14BF -> sizeof == 0x14C0 (5312)

    inline int IsKey(const char* name) {
        typedef int (*Fn)(void*, const char*);
        return ((Fn)vtable[11].fn)((char*)this + vtable[11].delta, name);
    }
};

struct LoadZeroPair {
    int first;
    int second;
};

struct LoadTimerInit {
    LoadZeroPair pair;
    char gap[8];
    int third;
    char tail[12];
    inline void Reset(const LoadZeroPair& z) {
        pair = z;
        third = 0;
    }
};

namespace x_std {
class string {
public:
    string() { m_Data = m_EmptyData; }
    ~string() {
        if (m_Data != m_EmptyData) {
            Delete();
        }
    }
    void reserve(unsigned int n) { reserve__Q25x_std6stringFUi(this, n); }
    char* x_data() { return x_data__Q25x_std6stringFv(this); }

    static char* m_EmptyData __asm__("m_EmptyData__Q25x_std6string");
    void Delete() __asm__("Delete__Q25x_std6stringFv");
private:
    char* m_Data;
    static void reserve__Q25x_std6stringFUi(void*, unsigned int) __asm__("reserve__Q25x_std6stringFUi");
    static char* x_data__Q25x_std6stringFv(void*) __asm__("x_data__Q25x_std6stringFv");
};
}

inline void* operator new[](__SIZE_TYPE__, void* where) { return where; }
extern "C" void* __nwa__FUiPCci(unsigned int size);

inline CCollisionOctree::CMemoryUsage& CCollisionOctree::CMemoryUsage::operator+=(const CMemoryUsage& other)
{
    m_TotalBytes += other.m_TotalBytes;
    m_NodeBytes += other.m_NodeBytes;
    m_FaceBytes += other.m_FaceBytes;
    m_FaceListBytes += other.m_FaceListBytes;
    m_VertexBytes += other.m_VertexBytes;
    m_UnkBytes5 += other.m_UnkBytes5;
    m_UnkBytes6 += other.m_UnkBytes6;
    m_UnkBytes7 += other.m_UnkBytes7;
    return *this;
}

extern "C" {
extern const char lbl_8026DFF8[];
extern const char lbl_8026E01C[];
extern const char lbl_8026E028[];
extern const char lbl_8026E048[];
extern const char lbl_8026E050[];
extern const char lbl_8026E058[];
extern const char lbl_8026E060[];
extern const char lbl_8026E068[];
extern const char lbl_8026E070[];
extern CCollisionOctree::CMemoryUsage lbl_8030A114;

int seekChunk__3IffFPCci(void* pIff, const char* id, int flag);
int seekForm__3IffFPCci(void* pIff, const char* id, int flag);
int chunkLength__3IffFv(void* pIff);
void exitChunk__3IffFv(void* pIff);
void exitForm__3IffPointer(void* pIff);
int seekFirstChunk__3IffFPCci(void* pIff, const char* id, int flag);
int seekNextChunk__3IffFPCci(void* pIff, const char* id, int flag);
void readS32__3IffFPii(void* pIff, void* pDest, int count);
void readF32_pointer(void* pIff, float* pDest, int count);
void readString__3IffFPci(void* pIff, void* pDest, int count);

CPlainTextFileParser* __ct__20CPlainTextFileParserFPCc(CPlainTextFileParser* parser, const char* name);
void __dt__20CPlainTextFileParserFv(CPlainTextFileParser* parser, int flags);
int Load__20CPlainTextFileParserFPCci(CPlainTextFileParser* parser, const char* data, int len);
int GetNext__20CPlainTextFileParserFv(CPlainTextFileParser* parser);

CMaterial* CreateByParsing__9CMaterialFR15CTextFileParser(CPlainTextFileParser* parser);
void* __nw__FUi(unsigned int size);
void* __ct__10CMaterialsFv(void* mem);
void push_back__Q25x_std52vector_P9CMaterial_Q25x_std22allocator_P9CMaterial__FRCP9CMaterial(void* vec, CMaterial** pMat);

void LoadFaces__16CCollisionOctreeFP3Iff(CCollisionOctree* self, void* pIff);
void LoadFaceLists__16CCollisionOctreeFP3Iff(CCollisionOctree* self, void* pIff);
void LoadOctreeNodes__16CCollisionOctreeFP3Iff(CCollisionOctree* self, void* pIff);
}

static inline void PushMaterial(void* vec, CMaterial* mat)
{
    push_back__Q25x_std52vector_P9CMaterial_Q25x_std22allocator_P9CMaterial__FRCP9CMaterial(vec, &mat);
}

/**
 * @brief CCollisionOctree::Load (0x8011ECA0, 1320 B)
 *
 * Master collision loader reading materials, vertices, bounding volumes, and
 * triggering face, face list, and octree node deserialization.
 */
void CCollisionOctree::Load(Iff* pIff)
{
    LoadZeroPair zero = { 0, 0 };
    LoadTimerInit init1;
    init1.Reset(zero);

    LoadTimerInit init2;

    if (seekChunk__3IffFPCci(pIff, lbl_8026DFF8, 0) != 0)
    {
        init2.Reset(zero);

        int len = chunkLength__3IffFv(pIff);
        x_std::string text;
        x_std::string* pText = &text;
        pText->reserve(len);
        char* data = pText->x_data();
        readString__3IffFPci(pIff, data, len);
        data[len] = 0;

        CPlainTextFileParser parser;
        __ct__20CPlainTextFileParserFPCc(&parser, 0);
        Load__20CPlainTextFileParserFPCci(&parser, data, len);
        GetNext__20CPlainTextFileParserFv(&parser);

        while (parser.IsKey(lbl_8026E01C) != 0)
        {
            CMaterial* mat = CreateByParsing__9CMaterialFR15CTextFileParser(&parser);
            if (mat != 0)
            {
                m_MemoryUsage.m_VertexBytes += 0x30;
                if (m_Materials == 0)
                {
                    m_Materials = __ct__10CMaterialsFv(__nw__FUi(16));
                }
                PushMaterial(m_Materials, mat);
            }
        }
        __dt__20CPlainTextFileParserFv(&parser, 2);
    }

    seekForm__3IffFPCci(pIff, lbl_8026E028, 1);
    init2.Reset(zero);

    while (seekNextChunk__3IffFPCci(pIff, lbl_8026E048, 0) != 0)
    {
        unsigned int len = (unsigned int)chunkLength__3IffFv(pIff);
        m_VertexCount += len / 12;
        exitChunk__3IffFv(pIff);
    }

    m_Vertices = new (__nwa__FUiPCci(m_VertexCount * sizeof(vector3))) vector3[m_VertexCount];
    m_MemoryUsage.m_UnkBytes6 += m_VertexCount * 12;
    m_MemoryUsage.m_UnkBytes5 += m_VertexCount;
    m_VertexCount = 0;

    if (seekFirstChunk__3IffFPCci(pIff, lbl_8026E048, 0) != 0)
    {
        do
        {
            unsigned int count = (unsigned int)chunkLength__3IffFv(pIff) / 12;
            readS32__3IffFPii(pIff, &m_Vertices[m_VertexCount], count * 12);
            m_VertexCount += count;
            exitChunk__3IffFv(pIff);
        } while (seekNextChunk__3IffFPCci(pIff, lbl_8026E048, 0) != 0);
    }

    seekChunk__3IffFPCci(pIff, lbl_8026E050, 1);
    bool hasFaces = false;
    readF32_pointer(pIff, &m_Bounds.m_Min.X, 1);
    readF32_pointer(pIff, &m_Bounds.m_Max.X, 1);
    readF32_pointer(pIff, &m_Bounds.m_Min.Y, 1);
    readF32_pointer(pIff, &m_Bounds.m_Max.Y, 1);
    readF32_pointer(pIff, &m_Bounds.m_Min.Z, 1);
    readF32_pointer(pIff, &m_Bounds.m_Max.Z, 1);
    exitChunk__3IffFv(pIff);

    seekChunk__3IffFPCci(pIff, lbl_8026E058, 1);
    readF32_pointer(pIff, &m_ScaledBounds.m_Min.X, 1);
    readF32_pointer(pIff, &m_ScaledBounds.m_Max.X, 1);
    readF32_pointer(pIff, &m_ScaledBounds.m_Min.Y, 1);
    readF32_pointer(pIff, &m_ScaledBounds.m_Max.Y, 1);
    readF32_pointer(pIff, &m_ScaledBounds.m_Min.Z, 1);
    readF32_pointer(pIff, &m_ScaledBounds.m_Max.Z, 1);
    exitChunk__3IffFv(pIff);

    if (seekNextChunk__3IffFPCci(pIff, lbl_8026E060, 0) != 0)
    {
        LoadFaces__16CCollisionOctreeFP3Iff(this, (void*)pIff);
        hasFaces = true;
        exitChunk__3IffFv(pIff);

        seekChunk__3IffFPCci(pIff, lbl_8026E068, 1);
        LoadFaceLists__16CCollisionOctreeFP3Iff(this, (void*)pIff);
        exitChunk__3IffFv(pIff);

        seekChunk__3IffFPCci(pIff, lbl_8026E070, 1);
        LoadOctreeNodes__16CCollisionOctreeFP3Iff(this, (void*)pIff);
        exitChunk__3IffFv(pIff);
    }

    if (hasFaces)
    {
        m_RootNode = m_NodeTable;
        SetBounds(m_NodeTable, m_ScaledBounds);
    }

    exitForm__3IffPointer(pIff);

    lbl_8030A114 += m_MemoryUsage;
}
