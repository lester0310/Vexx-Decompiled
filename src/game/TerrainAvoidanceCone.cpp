// Vexx (GJXP51) - TerrainAvoidanceCone
// Range: 0x80215604 - 0x8021657C.
#include "game/follow_cone_probe_types.hpp"

extern "C" {
extern const char lbl_8028AA08[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_8028AA34[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_8028AA50[40] = "Filename not saved in release builds.";

// 0x80215604: GenerateLocalBasePoints
void GenerateLocalBasePoints__21CTerrainAvoidanceConeFv(CTerrainAvoidanceCone* self) {
    vector3 up(0.0f, 1.0f, 0.0f);
    quaternion turn;
    vector3 axis = self->apex;
    axis -= self->base;
    axis.Normalize();
    vector3 side;
    if (axis.y > 0.99f)
        side.Set(1.0f, 0.0f, 0.0f);
    else
        side = axis.Cross(up);
    vector3 cross = side.Cross(axis);
    vector3 spoke = cross;
    spoke.SetLength(self->baseRadius);
    float step = 360.0f / self->count;
    if (!self->unshifted) {
        turn.Set(axis, step * 0.5f * 0.0174532924f);
        spoke = turn * spoke;
    }
    self->points[0] = spoke;
    turn.Set(axis, step * 0.0174532924f);
    for (int i = 1; i < self->count; ++i) {
        spoke = turn * spoke;
        self->points[i] = spoke;
    }
}

// 0x80215CB8: BasePointsToWorldCoords
void BasePointsToWorldCoords__21CTerrainAvoidanceConeFv(CTerrainAvoidanceCone* self) {
    int i;
    if (self->againstTerrain) {
        CCollision collision;
        vector3 origin = self->base;
        vector3 target, move;
        CCollisionSubspace space;
        space.Box().Set(self->base, self->baseRadius);
        SetActors__18CCollisionSubspaceFRC6CLeveli(space, *self->level, 258);
        for (i = 0; i < self->count; ++i) {
            target = self->points[i];
            target += self->base;
            move = target;
            move -= origin;
            if (FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionRC18CCollisionSubspacePC6CActoriRC7vector3RC7vector3f(self->level, collision, space, 0, self->mask, origin, move, 0.05f))
                self->points[i] = SourcePosition__10CCollisionCFv(&collision);
            else
                self->points[i] += self->base;
        }
    } else {
        for (i = 0; i < self->count; ++i)
            self->points[i] += self->base;
    }
}

const float& max__H1Zf_5x_stdRCX01T1_RCX01(const float&, const float&);

// 0x80215F30: SideCasts. Returns the number of rays that hit nothing.
int SideCasts__21CTerrainAvoidanceConeFR7vector3(CTerrainAvoidanceCone* self, vector3& average) {
    average.SetZero();
    int misses = 0;
    CCollision collision;
    vector3 origin = self->apex;
    vector3 target, move;
    float length = (self->base - self->apex).Length();
    CCollisionSubspace space;
    space.Box().Set(self->base, max__H1Zf_5x_stdRCX01T1_RCX01(length, self->baseRadius));
    SetActors__18CCollisionSubspaceFRC6CLeveli(space, *self->level, self->mask);
    for (int i = 0; i < self->count; ++i) {
        if (self->apexRadius > 0.0f) {
            vector3 spoke = self->points[i];
            spoke -= self->apex;
            spoke.SetLength(self->apexRadius);
            origin = self->apex + spoke;
            if (self->debug) {
                xcolor lineColor(255, 255, 0);
            }
        }
        target = self->points[i];
        move = target;
        move -= origin;
        int hit = FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionRC18CCollisionSubspacePC6CActoriRC7vector3RC7vector3f(self->level, collision, space, 0, self->mask, origin, move, 0.0f);
        if (hit) {
            average += (self->points[i] - self->base) * collision.m_contact.m_fraction;
            const CCollision* contact = &collision;
            if (self->debug) {
                vector3 point = SourcePosition__10CCollisionCFv(contact);
                xcolor pointColor(255, 0, 255);
            }
        } else {
            ++misses;
            average += self->points[i] - self->base;
            if (self->debug) {
                xcolor pointColor(255, 255, 0);
            }
        }
        if (self->debug) {
            xcolor color(255, 255, 0);
            if (hit)
                color.Set(128, 128, 0);
        }
    }
    average += self->base;
    if (self->debug) {
        xcolor pointColor(0, 0, 255);
    }
    return misses;
}

void Initialize__21CTerrainAvoidanceConeFv(CTerrainAvoidanceCone* self);
}

extern const char lbl_8028AAAC[] = "Blocking on an async load for CRC=%x.\n";

// 0x80216410
CTerrainAvoidanceCone::CTerrainAvoidanceCone() { Initialize__21CTerrainAvoidanceConeFv(this); }

extern "C" {
// 0x80216450
void Initialize__21CTerrainAvoidanceConeFv(CTerrainAvoidanceCone* self) {
    self->baseRadius = 1.0f;
    self->apexRadius = 0.0f;
    self->unshifted = 1;
    self->againstTerrain = 1;
    self->count = 0;
    self->debug = 0;
    self->mask = _g_Game->settings->terrainMask | 258;
    self->apex.SetZero();
    self->base.SetZero();
}

extern const float lbl_8028AADC = 0.0f;

// 0x802164BC: SetBaseRadius
void SetBaseRadius__21CTerrainAvoidanceConeFf(CTerrainAvoidanceCone* self, float radius) { self->baseRadius = radius; }

// 0x802164C4: SetApexRadius
void SetApexRadius__21CTerrainAvoidanceConeFf(CTerrainAvoidanceCone* self, float radius) { self->apexRadius = radius; }

// 0x802164CC
void SetParameters__21CTerrainAvoidanceConeFfiii(CTerrainAvoidanceCone* self, float radius, int unshifted, int count, int againstTerrain) {
    self->baseRadius = radius;
    self->unshifted = unshifted;
    self->againstTerrain = againstTerrain;
    self->count = count;
}

// 0x802164E0: GetAverageBasePoint. Returns 0 when nothing is in the way, 1 when something is, 2 when all rays hit.
int GetAverageBasePoint__21CTerrainAvoidanceConeFR7vector3(CTerrainAvoidanceCone* self, vector3& average) {
    GenerateLocalBasePoints__21CTerrainAvoidanceConeFv(self);
    BasePointsToWorldCoords__21CTerrainAvoidanceConeFv(self);
    int misses = SideCasts__21CTerrainAvoidanceConeFR7vector3(self, average);
    int result;
    if (misses == 0)
        result = 2;
    else if (misses == self->count)
        result = 0;
    else
        result = 1;
    if (result != 2 && self->debug) {
        xcolor pointColor(0, 0, 0);
    }
    return result;
}
}
