// Vexx (GJXP51) - box_collision_part
// INFERRED: the file name, from the class.
// Address: 0x80130958 - 0x80131610, 9 functions.

// Vexx (GJXP51) - Span 9: fog_debug_fonts_spatial_trees_suite
// Address: 0x801236B8 - 0x8013890C (size 0x15254, 86,612 bytes)
// Functions: 350 functions

struct vector3 {
    float x, y, z;
    vector3() {}
    vector3(float a, float b, float c) : x(a), y(b), z(c) {}
    void Zero() { x = y = z = 0.0f; }
    void Set(float a, float b, float c) {
        x = a;
        y = b;
        z = c;
    }
};

#pragma implementation "box_collision_part.hpp"
#include "game/game_allocator.hpp"
#include "game/x_string_field.hpp"

struct color {
    int rgba;
    color(const color& other) : rgba(other.rgba) {}
};

#include "game/collision_part_kinds.hpp"
#include "game/collision_record.hpp"

namespace Rendering {
class CBufferedLineSegmentVertexes {
public:
    void Render();
};
}

extern "C" {
extern void __builtin_delete(void*);
 extern int RenderLines__9RenderingFiPC7vector3PC5colori(int, void*, void*, int);
extern float x_sqrt__Ff(float);

void* __ct__Q29Rendering28CBufferedLineSegmentVertexesFv(void* self);

void __dt__Q29Rendering28CBufferedLineSegmentVertexesFv(void* self, unsigned int flags);

void Add__Q29Rendering28CBufferedLineSegmentVertexesFfff5color(void* self, float x, float y, float z, const int* color);
extern const float* max__H1Zf_5x_stdRCX01T1_RCX01(const float*, const float*);
extern const float* min_f___5x_stdFRCfRCf(const float*, const float*);

// 0x80130958 (764 bytes): RenderBoxWireFrame__FRC7vector3RC7vector35color
void RenderBoxWireFrame__FRC7vector3RC7vector35color(void* centerArg, void* sizeArg, void* color) {
    const float* center = (const float*)centerArg;
    const float* size = (const float*)sizeArg;
    int c = *(const int*)color;
    char buffer[808];
    __ct__Q29Rendering28CBufferedLineSegmentVertexesFv(buffer);
    float corner[3];
    corner[0] = center[0] - size[0] * 0.5f;
    corner[1] = center[1] - size[1] * 0.5f;
    corner[2] = center[2] - size[2] * 0.5f;
    float x = corner[0], y = corner[1], z = corner[2];
    int tmp;
    for (int i = 0; i < 2; i++) {
        float px = i * size[0] + x;
        tmp = c;
        Add__Q29Rendering28CBufferedLineSegmentVertexesFfff5color(buffer, px, y, z, &tmp);
        tmp = c;
        Add__Q29Rendering28CBufferedLineSegmentVertexesFfff5color(buffer, px, y + size[1], z, &tmp);
        tmp = c;
        Add__Q29Rendering28CBufferedLineSegmentVertexesFfff5color(buffer, px, y + size[1], z, &tmp);
        tmp = c;
        Add__Q29Rendering28CBufferedLineSegmentVertexesFfff5color(buffer, px, y + size[1], z + size[2], &tmp);
        tmp = c;
        Add__Q29Rendering28CBufferedLineSegmentVertexesFfff5color(buffer, px, y + size[1], z + size[2], &tmp);
        tmp = c;
        Add__Q29Rendering28CBufferedLineSegmentVertexesFfff5color(buffer, px, y, z + size[2], &tmp);
        tmp = c;
        Add__Q29Rendering28CBufferedLineSegmentVertexesFfff5color(buffer, px, y, z + size[2], &tmp);
        tmp = c;
        Add__Q29Rendering28CBufferedLineSegmentVertexesFfff5color(buffer, px, y, z, &tmp);
    }
    tmp = c;
    Add__Q29Rendering28CBufferedLineSegmentVertexesFfff5color(buffer, x, y, z, &tmp);
    tmp = c;
    Add__Q29Rendering28CBufferedLineSegmentVertexesFfff5color(buffer, x + size[0], y, z, &tmp);
    tmp = c;
    Add__Q29Rendering28CBufferedLineSegmentVertexesFfff5color(buffer, x, y + size[1], z, &tmp);
    tmp = c;
    Add__Q29Rendering28CBufferedLineSegmentVertexesFfff5color(buffer, x + size[0], y + size[1], z, &tmp);
    tmp = c;
    Add__Q29Rendering28CBufferedLineSegmentVertexesFfff5color(buffer, x, y + size[1], z + size[2], &tmp);
    tmp = c;
    Add__Q29Rendering28CBufferedLineSegmentVertexesFfff5color(buffer, x + size[0], y + size[1], z + size[2], &tmp);
    tmp = c;
    Add__Q29Rendering28CBufferedLineSegmentVertexesFfff5color(buffer, x, y, z + size[2], &tmp);
    tmp = c;
    Add__Q29Rendering28CBufferedLineSegmentVertexesFfff5color(buffer, x + size[0], y, z + size[2], &tmp);
    __dt__Q29Rendering28CBufferedLineSegmentVertexesFv(buffer, 2);
}
int MovingSphereCollidesWithAxisAlignedBoxFaceX__12IntersectionFRQ212Intersection8CContactRC7vector3RC7vector3RC7vector3f(Intersection::CContact&, const vector3& start, const vector3& movement, const vector3& size, float radius);
int MovingSphereCollidesWithAxisAlignedBoxFaceY__12IntersectionFRQ212Intersection8CContactRC7vector3RC7vector3RC7vector3f(Intersection::CContact&, const vector3& start, const vector3& movement, const vector3& size, float radius);
int MovingSphereCollidesWithAxisAlignedBoxFaceZ__12IntersectionFRQ212Intersection8CContactRC7vector3RC7vector3RC7vector3f(Intersection::CContact&, const vector3& start, const vector3& movement, const vector3& size, float radius);


// 0x80130C54 (1148 bytes): FindCollision__17CBoxCollisionPartCFR10CCollisionRC7vector3RC7vector3f — 3-axis AABB sphere sweep collision test.
}  // extern "C"

inline void SetPoint(Intersection::CContact& hit, const vector3& point) { hit.m_touchPoint = point; }

bool CBoxCollisionPart::FindCollision(CCollision& collision, const vector3& position, const vector3& movement, float radius) const {
    if (radius == 0.0f) radius = 0.01f;
    float reach = radius + 0.01f;
    bool found = false;
    Intersection::CContact hit;
    vector3 normal(0.0f, 0.0f, 0.0f);
    if (movement.x < 0.0f) {
        if (position.x + movement.x - reach <= m_halfSize.x) {
            if (MovingSphereCollidesWithAxisAlignedBoxFaceX__12IntersectionFRQ212Intersection8CContactRC7vector3RC7vector3RC7vector3f(hit, position, movement, m_halfSize, radius)) {
                found = true;
                normal.Set(1.0f, 0.0f, 0.0f);
            }
        }
    } else if (movement.x > 0.0f) {
        if (position.x + movement.x + reach >= -m_halfSize.x) {
            vector3 start(-position.x, position.y, position.z);
            vector3 move(-movement.x, movement.y, movement.z);
            if (MovingSphereCollidesWithAxisAlignedBoxFaceX__12IntersectionFRQ212Intersection8CContactRC7vector3RC7vector3RC7vector3f(hit, start, move, m_halfSize, radius)) {
                found = true;
                vector3 p = hit.m_touchPoint;
                p.x = -p.x;
                SetPoint(hit, p);
                normal.Set(-1.0f, 0.0f, 0.0f);
            }
        }
    }
    if (!found) {
        if (movement.y < 0.0f) {
            if (position.y + movement.y - reach <= m_halfSize.y) {
                if (MovingSphereCollidesWithAxisAlignedBoxFaceY__12IntersectionFRQ212Intersection8CContactRC7vector3RC7vector3RC7vector3f(hit, position, movement, m_halfSize, radius)) {
                    found = true;
                    normal.Set(0.0f, 1.0f, 0.0f);
                }
            }
        } else if (movement.y > 0.0f) {
            if (position.y + movement.y + reach >= -m_halfSize.y) {
                vector3 start(position.x, -position.y, position.z);
                vector3 move(movement.x, -movement.y, movement.z);
                if (MovingSphereCollidesWithAxisAlignedBoxFaceY__12IntersectionFRQ212Intersection8CContactRC7vector3RC7vector3RC7vector3f(hit, start, move, m_halfSize, radius)) {
                    found = true;
                    vector3 p = hit.m_touchPoint;
                    p.y = -p.y;
                    SetPoint(hit, p);
                    normal.Set(0.0f, -1.0f, 0.0f);
                }
            }
        }
    }
    if (!found) {
        if (movement.z < 0.0f) {
            if (position.z + movement.z - reach <= m_halfSize.z) {
                if (MovingSphereCollidesWithAxisAlignedBoxFaceZ__12IntersectionFRQ212Intersection8CContactRC7vector3RC7vector3RC7vector3f(hit, position, movement, m_halfSize, radius)) {
                    found = true;
                    normal.Set(0.0f, 0.0f, 1.0f);
                }
            }
        } else if (movement.z > 0.0f) {
            if (position.z + movement.z + reach >= -m_halfSize.z) {
                vector3 start(position.x, position.y, -position.z);
                vector3 move(movement.x, movement.y, -movement.z);
                if (MovingSphereCollidesWithAxisAlignedBoxFaceZ__12IntersectionFRQ212Intersection8CContactRC7vector3RC7vector3RC7vector3f(hit, start, move, m_halfSize, radius)) {
                    found = true;
                    vector3 p = hit.m_touchPoint;
                    p.z = -p.z;
                    SetPoint(hit, p);
                    normal.Set(0.0f, 0.0f, -1.0f);
                }
            }
        }
    }
    if (found) {
        collision.Reset(&hit, 0);
        collision.m_contact.m_normal = normal;
    }
    return found;
}

extern "C" {

// 0x801310D0 (468 bytes): SignedDistanceToBoundary__17CBoxCollisionPartCFRC7vector3 — signed distance from point to box.
}
float CBoxCollisionPart::SignedDistanceToBoundary(const vector3& point) const {
    float dx = (point.x <= 0.0f) ? (-point.x - m_halfSize.x) : (point.x - m_halfSize.x);
    float dy = (point.y <= 0.0f) ? (-point.y - m_halfSize.y) : (point.y - m_halfSize.y);
    float dz = (point.z <= 0.0f) ? (-point.z - m_halfSize.z) : (point.z - m_halfSize.z);
    float res;
    if (dx <= 0.0f && dy <= 0.0f && dz <= 0.0f) {
        res = *max__H1Zf_5x_stdRCX01T1_RCX01(&dx, min_f___5x_stdFRCfRCf(&dy, &dz));
    } else if (dx <= 0.0f) {
        if (dy <= 0.0f) {
            res = dz;
        } else if (dz <= 0.0f) {
            res = dy;
        } else {
            res = x_sqrt__Ff(dy * dy + dz * dz);
        }
    } else if (dy <= 0.0f) {
        if (dx <= 0.0f) {
            res = dz;
        } else if (dz <= 0.0f) {
            res = dx;
        } else {
            res = x_sqrt__Ff(dx * dx + dz * dz);
        }
    } else if (dz <= 0.0f) {
        if (dx <= 0.0f) {
            res = dy;
        } else if (dy <= 0.0f) {
            res = dx;
        } else {
            res = x_sqrt__Ff(dx * dx + dy * dy);
        }
    } else {
        res = x_sqrt__Ff(dx * dx + dy * dy + dz * dz);
    }
    return res;
}

// 0x801312A4 (252 bytes): FindIntersectionWithSphere__17CBoxCollisionPartCFR7vector3RC7vector3f — AABB vs sphere intersection with
// closest-point output to *out.
bool CBoxCollisionPart::FindIntersectionWithSphere(vector3& closest, const vector3& center, float r) const {
    float ex = m_halfSize.x;
    float px = center.x;
    bool hit = false;
    float py = center.y;
    float pz = center.z;
    float distSq = 0.0f;
    float dx, dy, dz;
    if (px < -ex) {
        dx = px + ex;
        distSq += dx * dx;
    } else if (px > ex) {
        dx = px - ex;
        distSq += dx * dx;
    } else {
        dx = distSq;
    }
    float ey = m_halfSize.y;
    if (py < -ey) {
        dy = py + ey;
        distSq += dy * dy;
    } else if (py > ey) {
        dy = py - ey;
        distSq += dy * dy;
    } else {
        dy = 0.0f;
    }
    float ez = m_halfSize.z;
    if (pz < -ez) {
        dz = pz + ez;
        distSq += dz * dz;
    } else if (pz > ez) {
        dz = pz - ez;
        distSq += dz * dz;
    } else {
        dz = 0.0f;
    }
    if (distSq <= r * r) {
        hit = true;
        closest.x = center.x - dx;
        closest.y = center.y - dy;
        closest.z = center.z - dz;
    }
    return hit;
}
// Unused in this file, but retail emits it between the constants of
// FindIntersectionWithSphere__17CBoxCollisionPartCFR7vector3RC7vector3f and the constructor.
extern const float lbl_802703C8 = 0.5f;

// 0x801313A0 (88 bytes)
CBoxCollisionPart::CBoxCollisionPart() : CCollisionPart(KIND_BOX) { m_halfSize.Zero(); }

// 0x801313F8 (80 bytes)
void CBoxCollisionPart::SetRadius() {
    const vector3& half = m_halfSize;
    m_radius = x_sqrt__Ff(half.x * half.x + half.y * half.y + half.z * half.z) * 2.0f;
}

static inline bool aabb_axis_in(float v, float e) {
    return v >= -e && v <= e;
}

// 0x80131448 (172 bytes): ContainsPoint__17CBoxCollisionPartCFRC7vector3 — point-in-AABB test on X/Y/Z.
bool CBoxCollisionPart::ContainsPoint(const vector3& point) const {
    bool inside = false;
    if (aabb_axis_in(point.x, m_halfSize.x) && aabb_axis_in(point.y, m_halfSize.y) && aabb_axis_in(point.z, m_halfSize.z))
        inside = true;
    return inside;
}

static inline vector3 operator*(const vector3& v, float s) {
    return vector3(v.x * s, v.y * s, v.z * s);
}

extern "C" void draw_box(const vector3&, const vector3&, color) __asm__("RenderBoxWireFrame__FRC7vector3RC7vector35color");

// 0x801314F4 (120 bytes): Render__17CBoxCollisionPartCF5color — draw the box, centered on the origin
// and twice its half size, in the given color.
void CBoxCollisionPart::Render(color lines) const { draw_box(vector3(0.0f, 0.0f, 0.0f), m_halfSize * 2.0f, lines); }

// 0x8013156C (164 bytes): TestIntersectionWithSphere__17CBoxCollisionPartCFRC7vector3f — AABB vs sphere intersection test:
// sum squared distance outside [-ext, +ext] on X/Y/Z and compare <= r*r.
bool CBoxCollisionPart::TestIntersectionWithSphere(const vector3& center, float r) const {
    // Literal zero: a named extern constant changes the f11/f12 allocation.
    float distSq = 0.0f;
    float ex = m_halfSize.x;
    float px = center.x;
    float py = center.y;
    float pz = center.z;
    if (px < -ex) {
        float d = px + ex;
        distSq += d * d;
    } else if (px > ex) {
        float d = px - ex;
        distSq += d * d;
    }
    float ey = m_halfSize.y;
    if (py < -ey) {
        float d = py + ey;
        distSq += d * d;
    } else if (py > ey) {
        float d = py - ey;
        distSq += d * d;
    }
    float ez = m_halfSize.z;
    if (pz < -ez) {
        float d = pz + ez;
        distSq += d * d;
    } else if (pz > ez) {
        float d = pz - ez;
        distSq += d * d;
    }
    return distSq <= r * r;
}
