// Vexx (GJXP51) - collision_octree_traverse
// Address: 0x8011F39C - 0x8011F680 (size 0x2E4)
// Symbol: FindCollisionFromSphere__16CCollisionOctreeCFR10CCollisionRC11CSphereCast
//
// Owns .rodata 0x8026E0C4-0x8026E0C8, so the float constant must stay a literal.
// Uses its own small view of the octree classes, limited to the members this function reads.

struct vector3 {
    float x, y, z;
};

struct CSphereCast;
struct CGame;
struct CBox;
struct CCollision;
struct COctreeNode;
struct CCachedNodes;
class CCollisionOctree;

extern "C" {
void Enclose__Q212Intersection4CBoxFRC11CSphereCast(CBox*, const CSphereCast&); // encloses a sphere cast
bool FindCollisionFromSphere__16CCollisionOctreeFR10CCollisionPC37COneWayOctree_20CCollisionOctreeNode_RC11CSphereCastRCQ212Intersection4CBox(CCollision&, COctreeNode*, const CSphereCast&, const CBox&);
bool FindCachedCollisionFromSphere__16CCollisionOctreeFR10CCollisionRC11CSphereCastRC26CCollisionOctreeCachedInfo(CCollision&, const CSphereCast&, const CCachedNodes&);
void ListNodesTouchingBox__16CCollisionOctreeFR26CCollisionOctreeCachedInfoPC37COneWayOctree_20CCollisionOctreeNode_(CCachedNodes&, COctreeNode*); // lists the nodes that touch the cached box
void LogWarning__5CGameFPCce(CGame*, const char*, ...);
void UseCachedNodes__16CCollisionOctreei(CCollisionOctree*, int);

extern int m_DebugCountForSphereOctreeCast__15CollisionOctree;          // sphere cast count
extern const char lbl_8026E080[]; // too many cached nodes
extern CGame* _g_Game;
}

struct CBox {
    vector3 m_min; // 0
    vector3 m_max; // 12

    CBox(const CSphereCast& cast) { Enclose__Q212Intersection4CBoxFRC11CSphereCast(this, cast); }

    bool Contains(const CBox& box) const {
        return m_min.x <= box.m_min.x && m_max.x >= box.m_max.x && m_min.z <= box.m_min.z && m_max.z >= box.m_max.z &&
               m_min.y <= box.m_min.y && m_max.y >= box.m_max.y;
    }
};

struct CMaterial {
    char pad0[8];
    unsigned int m_types; // 8
};

struct CFace {
    char pad0[26];
    unsigned short m_materialIndex; // 26, counted from 1
};

struct CCollision {
    CFace* m_face;                // 0
    char pad4[80 - 4];
    CMaterial* m_material;        // 80
    unsigned int m_materialTypes; // 84

    void SetMaterial(CMaterial* material) {
        m_material = material;
        m_materialTypes = material->m_types;
    }
};

struct CMaterialList {
    int m_0;
    CMaterial** m_start;  // 4
    CMaterial** m_finish; // 8

    int size() const { return m_finish - m_start; }
    CMaterial*& operator[](int i) { return m_start[i]; }
};

struct CCachedNodes {
    COctreeNode* m_nodes[100]; // 0
    COctreeNode** m_finish;    // 400
    COctreeNode** m_limit;     // 404
    CBox m_box;                // 408
    signed char m_skip;        // 432
    signed char m_retries;     // 433

    bool IsEmpty() const { return m_nodes == m_finish; }
    bool IsFull() const { return m_finish >= m_limit; }
    void Clear() { m_finish = m_nodes; }
};

class CCollisionOctree {
public:
    char pad0[36];
    CMaterialList* m_materials;   // 36
    char pad28[88 - 40];
    COctreeNode* m_root;          // 88
    char pad5C[124 - 92];
    CCachedNodes* m_cached;       // 124

    bool HasCachedNodes() const { return m_cached != 0; }
};

// Finds a better collision for a moving sphere. While the node cache is on, only the nodes near the
// last cast are tested. A cache that overflows is skipped for 100 casts, then switched off for good
// once its retries run out.
extern "C" bool FindCollisionFromSphere__16CCollisionOctreeCFR10CCollisionRC11CSphereCast(CCollisionOctree* self, CCollision& collision, const CSphereCast& cast) {
    m_DebugCountForSphereOctreeCast__15CollisionOctree++;
    CBox box(cast);
    bool found = false;
    bool usedCache = false;
    if (self->HasCachedNodes()) {
        if (self->m_cached->m_skip > 0) {
            self->m_cached->m_skip--;
        } else {
            if (self->m_cached->IsEmpty() || !self->m_cached->m_box.Contains(box)) {
                self->m_cached->Clear();
                self->m_cached->m_box = box;
                self->m_cached->m_box.m_min.x -= 1.0f;
                self->m_cached->m_box.m_min.y -= 1.0f;
                self->m_cached->m_box.m_min.z -= 1.0f;
                self->m_cached->m_box.m_max.x += 1.0f;
                self->m_cached->m_box.m_max.y += 1.0f;
                self->m_cached->m_box.m_max.z += 1.0f;
                ListNodesTouchingBox__16CCollisionOctreeFR26CCollisionOctreeCachedInfoPC37COneWayOctree_20CCollisionOctreeNode_(*self->m_cached, self->m_root);
            }
            if (!self->m_cached->IsFull()) {
                usedCache = true;
                found = FindCachedCollisionFromSphere__16CCollisionOctreeFR10CCollisionRC11CSphereCastRC26CCollisionOctreeCachedInfo(collision, cast, *self->m_cached);
            } else {
                self->m_cached->Clear();
                usedCache = false;
                if (self->m_cached->m_retries > 0) {
                    self->m_cached->m_retries--;
                    self->m_cached->m_skip = 100;
                } else {
                    LogWarning__5CGameFPCce(_g_Game, lbl_8026E080, 100);
                    UseCachedNodes__16CCollisionOctreei(self, 0);
                }
            }
        }
    }
    if (!usedCache) {
        found = FindCollisionFromSphere__16CCollisionOctreeFR10CCollisionPC37COneWayOctree_20CCollisionOctreeNode_RC11CSphereCastRCQ212Intersection4CBox(collision, self->m_root, cast, box);
    }
    if (found && collision.m_face) {
        int index = collision.m_face->m_materialIndex;
        if (index > 0 && self->m_materials && index <= self->m_materials->size()) {
            collision.SetMaterial((*self->m_materials)[index - 1]);
        }
    }
    return found;
}
