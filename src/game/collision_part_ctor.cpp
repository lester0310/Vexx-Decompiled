#include "game/Q_Collision.hpp"
#include "game/game_allocator.hpp"

// CCollisionPart constructors, SetRadius and deleting destructor (0x80122640..0x801227A4).
// Symbol names are mapped to retail spellings in tools/sym_fixups.json
// (wrappers -> __ct__..., _vt.14CCollisionPart -> __vt__14CCollisionPart).
// The two 0.0f literals own .rodata 0x8026E214/0x8026E218 (one pool per function).

inline void* operator new(game_size_t, void* p) { return p; }

namespace x_std {
class string {
public:
    string() : m_Data(m_EmptyData) {}
    ~string() { if (m_Data != m_EmptyData) Delete(); }
    void Delete();
    static char* m_EmptyData;
private:
    char* m_Data;
};
}

#include "game/collision_part.hpp"

inline CCollisionPart::CPartInfo::CPartInfo() {
    m_kind = KIND_NONE;
    m_flags = 0x78;
    m_position.Zero();
    m_size.Zero();
    m_bone = -1;
    m_hotPoint = -1;
    m_materialTypes = 0;
}

void CCollisionPart::SetRadius(float radius) { m_radius = radius; }

// The separate copy of the inline constructor
extern "C" CCollisionPart::CPartInfo* CPartInfo_ct(CCollisionPart::CPartInfo* self) { return ::new (self) CCollisionPart::CPartInfo; }

CCollisionPart::CCollisionPart(KindType kind) {
    Initialize();
    m_info.m_kind = kind;
}

CCollisionPart::~CCollisionPart() {}
