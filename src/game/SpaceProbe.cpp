// Vexx (GJXP51) - SpaceProbe
// Range: 0x8021657C - 0x80216ABC.
#include "game/follow_cone_probe_types.hpp"

extern "C" {
extern const char lbl_8028AAE0[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_8028AB0C[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_8028AB28[40] = "Filename not saved in release builds.";
extern const int lbl_8028AB50 = 7;
}

// A sphere that moves along its own axes until it touches something.
class CSpaceProbe {
public:
    const CLevel* level;
    float radius;                           // 4
    vector3 axes[3];                        // 8
    CCollision collision;                   // 44
    vector3 position;                       // 148
    vector3 movement;                       // 160
    int mask;                               // 172
    CSpaceProbe(const CLevel* level, float radius, int mask, const vector3& x, const vector3& y, const vector3& z);
};

extern "C" {
// 0x8021657C: MoveBy
int MoveBy__11CSpaceProbeFfff(CSpaceProbe* self, float x, float y, float z) {
    self->movement.SetZero();
    self->movement += self->axes[0] * x;
    self->movement += self->axes[1] * y;
    self->movement += self->axes[2] * z;
    int hit = FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(
        self->level, self->collision, 0, self->mask, self->position, self->movement, self->radius);
    if (!hit)
        self->position += self->movement;
    return !hit;
}

// 0x8021671C: MoveAsFarAsPossibleBy
int MoveAsFarAsPossibleBy__11CSpaceProbeFfff(CSpaceProbe* self, float x, float y, float z) {
    self->movement.SetZero();
    self->movement += self->axes[0] * x;
    self->movement += self->axes[1] * y;
    self->movement += self->axes[2] * z;
    int hit = FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(
        self->level, self->collision, 0, self->mask, self->position, self->movement, self->radius);
    if (!hit)
        self->position += self->movement;
    else if (self->collision.m_contact.m_fraction > 0.0f)
        self->position += self->movement * self->collision.m_contact.m_fraction;
    return !hit;
}
}

extern const char lbl_8028AB5C[] = "Blocking on an async load for CRC=%x.\n";

// 0x80216924
CSpaceProbe::CSpaceProbe(const CLevel* level_, float radius_, int mask_, const vector3& x, const vector3& y, const vector3& z)
 {
    level = level_;
    radius = radius_;
    mask = mask_;
    axes[0] = x;
    axes[1] = y;
    axes[2] = z;
}

extern "C" {
// 0x802169AC: WarpBy. Moves without a look at what is in the way.
void WarpBy__11CSpaceProbeFfff(CSpaceProbe* self, float x, float y, float z) {
    self->position += self->axes[0] * x;
    self->position += self->axes[1] * y;
    self->position += self->axes[2] * z;
}
}
