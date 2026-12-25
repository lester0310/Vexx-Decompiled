// Vexx (GJXP51) - Span Area 1: PoleClimbOnAdvance__13CPlayerObjectFR6CActorf
// Address: 0x80170598 - 0x801706D0 (size 0x138)

#include "game/player.hpp"

void CPlayerObject::PoleClimbOnAdvance(CActor& actor, float time) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    CActor* p = self->m_pole;
    if (((p->m_collidesWith | p->m_ignores) & 0x400) == 0) {
        vector3* last = (vector3*)(reinterpret_cast<char*>(self) + 0x3880);
        vector3* pp = &p->m_position;
        float px = pp->x;
        float py = pp->y;
        float pz = pp->z;
        float ly = last->y;
        float lz = last->z;
        float lx = last->x;
        vector3 d; d.x = px - lx; d.y = py - ly; d.z = pz - lz;
        vector3 v = self->m_position;
        v += d;
        self->SetPosition(v);
        *last = self->m_pole->m_position;
    }
    CMesh* r = self->Mesh();
    if (r->GetAnimReachedEnd() != 0) {
        self->SetMode(80);
    }
}
