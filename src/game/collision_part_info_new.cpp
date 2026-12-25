#include "game/Q_Collision.hpp"
#include "game/game_allocator.hpp"

class CCollisionOctree;

extern "C" {
extern const float lbl_8026E210;
void* __as__Q25x_std6stringFRCQ25x_std6string(void* self, const void* other);
}

namespace x_std {
class string {
public:
    inline string& operator=(const string& other)
    {
        __as__Q25x_std6stringFRCQ25x_std6string(this, &other);
        return *this;
    }
private:
    char* m_Data;
};
}

#include "game/collision_part_kinds.hpp"









/**
 * @brief CCollisionPart::CPartInfo::New() const (0x8012244C, 500 B)
 *
 * Factory instantiating specific collision part geometry based on kind type:
 * Sphere (1), Box (2), Cylinder (3), Octree/Mesh (4).
 */
CCollisionPart* CCollisionPart::CPartInfo::New() const {
    CCollisionPart* part = 0;
    switch (m_kind) {
    case KIND_NONE:
        break;
    case KIND_SPHERE: {
        CSphereCollisionPart* sphere = new CSphereCollisionPart;
        sphere->SetRadius(m_size.X * lbl_8026E210);
        part = sphere;
        break;
    }
    case KIND_BOX: {
        CBoxCollisionPart* box = new CBoxCollisionPart;
        box->m_halfSize = m_size;
        box->m_halfSize *= lbl_8026E210;
        part = box;
        break;
    }
    case KIND_CYLINDER: {
        CCylinderCollisionPart* cylinder = new CCylinderCollisionPart;
        cylinder->m_size = m_size;
        part = cylinder;
        break;
    }
    case KIND_OCTREE:
        part = new COctreeCollisionPart(0);
        break;
    default:
        break;
    }
    if (part != 0) {
        part->m_info = *this;
        part->m_info.m_position = m_position;
        part->SetRadius();
    }
    return part;
}
