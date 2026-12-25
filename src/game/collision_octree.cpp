#include "game/Q_CollisionOctree.hpp"

extern u8 g_NonCollidingFaceFlags __asm__("lbl_802A6478");
extern u32 g_RayQueryCount __asm__("lbl_802A6480");

extern "C" {
void fn_8012595C(void*);
void __dt__Q29Rendering28CBufferedLineSegmentVertexesFv(void*, int);
extern u32 lbl_8030A114[8] __asm__("lbl_8030A114");
extern char lbl_8030A140[0x328] __asm__("lbl_8030A140");

void fn_80121D98(int r3, int r4)
{
    if (r4 == 0xffff)
    {
        if (r3 != 0)
        {
            lbl_8030A114[0] = 0;
            lbl_8030A114[1] = 0;
            lbl_8030A114[2] = 0;
            lbl_8030A114[3] = 0;
            lbl_8030A114[4] = 0;
            lbl_8030A114[5] = 0;
            lbl_8030A114[6] = 0;
            lbl_8030A114[7] = 0;
            fn_8012595C(&lbl_8030A140);
        }
        else
        {
            __dt__Q29Rendering28CBufferedLineSegmentVertexesFv(&lbl_8030A140, 2);
        }
    }
}
}

namespace CollisionOctree
{
    void SetNonCollidingFaceFlags(u8 flags)
    {
        g_NonCollidingFaceFlags = flags;
    }

    u8 NonCollidingFaceFlags()
    {
        return g_NonCollidingFaceFlags;
    }
} // namespace CollisionOctree

CCollisionOctree::CCollisionOctree()
{
    m_CachedInfo = 0;
    Initialize();
}

CCollisionOctree::~CCollisionOctree()
{
    unload();
    delete m_CachedInfo;
}

void CCollisionOctree::SetBounds(COneWayOctree<CCollisionOctreeNode>* pNode,
                                 const CollisionOctree::CBounds& bounds)
{
    if (pNode == 0) return;
    pNode->m_Bounds = bounds;
    for (s32 oct = 0; oct < 8; ++oct)
    {
        COneWayOctree<CCollisionOctreeNode>* child = pNode->m_Children[oct];
        if (child != 0)
        {
            CollisionOctree::CBounds childBounds;
            childBounds.Build(bounds, (COctant)oct);
            SetBounds(child, childBounds);
        }
    }
}

void CCollisionOctree::Initialize()
{
    m_VertexCount = 0;
    m_FaceCount = 0;
    m_NodeCount = 0;
    m_FaceListTableCount = 0;
    m_Vertices = 0;
    m_Faces = 0;
    m_FacePartitionCount = 0;
    m_NodeTable = 0;
    m_FaceListTable = 0;
    m_Materials = 0;
    m_RootNode = 0;
}

void CCollisionOctree::Render(color col) const
{
}

// The size of a pointer as a shift. Retail has a shift here, and a plain index gives other instructions.
enum { POINTER_SHIFT = sizeof(void*) == 8 ? 3 : 2 };

void CCollisionOctree::SetMaterial(CCollision& collision) const
{
    const CollisionOctree::CFace* face = (const CollisionOctree::CFace*)collision.m_face;
    if (face == 0) return;
    s32 matIndex = face->m_MaterialIndex;
    if (matIndex <= 0) return;
    if (m_Materials == 0) return;
    struct VectorHead { void* p; CMaterial** start; CMaterial** finish; };
    VectorHead* vec = (VectorHead*)m_Materials;
    s32 count = vec->finish - vec->start;
    if (matIndex > count) return;
    CMaterial* mat = *(CMaterial**)((char*)vec->start + ((matIndex - 1) << POINTER_SHIFT));
    collision.m_material = mat;
    collision.m_materialTypes = mat->m_MaterialTypes;
}

bool CCollisionOctree::FindCollisionFromRay(CCollision& collision,
                                            const vector3& start,
                                            const vector3& end) const
{
    g_RayQueryCount++;
    bool res = FindCollisionWithRay(collision, m_RootNode, start, end);
    if (res)
    {
        const CollisionOctree::CFace* face = (const CollisionOctree::CFace*)collision.m_face;
        if (face == 0) return res;
        s32 matIndex = face->m_MaterialIndex;
        if (matIndex <= 0) return res;
        if (m_Materials == 0) return res;
        struct VectorHead { void* p; CMaterial** start; CMaterial** finish; };
        VectorHead* vec = (VectorHead*)m_Materials;
        s32 count = vec->finish - vec->start;
        if (matIndex > count) return res;
        CMaterial* mat = *(CMaterial**)((char*)vec->start + ((matIndex - 1) << POINTER_SHIFT));
        collision.m_material = mat;
        collision.m_materialTypes = mat->m_MaterialTypes;
    }
    return res;
}

void CCollisionOctree::UseCachedNodes(int bUse)
{
    CCollisionOctreeCachedInfo* pNew;
    if (bUse)
    {
        if (m_CachedInfo != 0) return;
        pNew = new CCollisionOctreeCachedInfo;
        delete m_CachedInfo;
        m_CachedInfo = pNew;
    }
    else
    {
        delete m_CachedInfo;
        m_CachedInfo = 0;
    }
}

float CCollisionOctree::SignedDistanceToBoundary(const vector3& point) const
{
    return SignedDistanceToBoundary(m_RootNode, point, 1e30f);
}

extern "C" {
void fn_801221E4()
{
    fn_80121D98(1, 0xFFFF);
}

void fn_80122210()
{
    fn_80121D98(0, 0xFFFF);
}
}
