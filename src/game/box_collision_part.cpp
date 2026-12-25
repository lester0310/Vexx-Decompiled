// Vexx (GJXP51) - box_collision_part
// Address: 0x80130958 - 0x80131610, 9 functions.

// Vexx (GJXP51) - Span 9: fog_debug_fonts_spatial_trees_suite
// Address: 0x801236B8 - 0x8013890C (size 0x15254, 86,612 bytes)
// Functions: 350 functions

namespace Rendering {
class CBufferedLineSegmentVertexes {
public:
    void Render();
};
}

extern "C" {
extern void __builtin_delete(void*);
 extern int fn_80125ACC(int, void*, void*, int);
extern float x_sqrt__Ff(float);

void* fn_8012595C(void* self);

void __dt__Q29Rendering28CBufferedLineSegmentVertexesFv(void* self, unsigned int flags);

void fn_80125A1C(void* self, float x, float y, float z, const int* color);
extern const float* max__H1Zf_5x_stdRCX01T1_RCX01(const float*, const float*);
extern const float* fn_0x8022DBB4(const float*, const float*);

// 0x80130958 (764 bytes): fn_80130958
void fn_80130958(void* centerArg, void* sizeArg, void* color) {
    const float* center = (const float*)centerArg;
    const float* size = (const float*)sizeArg;
    int c = *(const int*)color;
    char buffer[808];
    fn_8012595C(buffer);
    float corner[3];
    corner[0] = center[0] - size[0] * 0.5f;
    corner[1] = center[1] - size[1] * 0.5f;
    corner[2] = center[2] - size[2] * 0.5f;
    float x = corner[0], y = corner[1], z = corner[2];
    int tmp;
    for (int i = 0; i < 2; i++) {
        float px = i * size[0] + x;
        tmp = c;
        fn_80125A1C(buffer, px, y, z, &tmp);
        tmp = c;
        fn_80125A1C(buffer, px, y + size[1], z, &tmp);
        tmp = c;
        fn_80125A1C(buffer, px, y + size[1], z, &tmp);
        tmp = c;
        fn_80125A1C(buffer, px, y + size[1], z + size[2], &tmp);
        tmp = c;
        fn_80125A1C(buffer, px, y + size[1], z + size[2], &tmp);
        tmp = c;
        fn_80125A1C(buffer, px, y, z + size[2], &tmp);
        tmp = c;
        fn_80125A1C(buffer, px, y, z + size[2], &tmp);
        tmp = c;
        fn_80125A1C(buffer, px, y, z, &tmp);
    }
    tmp = c;
    fn_80125A1C(buffer, x, y, z, &tmp);
    tmp = c;
    fn_80125A1C(buffer, x + size[0], y, z, &tmp);
    tmp = c;
    fn_80125A1C(buffer, x, y + size[1], z, &tmp);
    tmp = c;
    fn_80125A1C(buffer, x + size[0], y + size[1], z, &tmp);
    tmp = c;
    fn_80125A1C(buffer, x, y + size[1], z + size[2], &tmp);
    tmp = c;
    fn_80125A1C(buffer, x + size[0], y + size[1], z + size[2], &tmp);
    tmp = c;
    fn_80125A1C(buffer, x, y, z + size[2], &tmp);
    tmp = c;
    fn_80125A1C(buffer, x + size[0], y, z + size[2], &tmp);
    __dt__Q29Rendering28CBufferedLineSegmentVertexesFv(buffer, 2);
}
extern int MovingSphereCollidesWithAxisAlignedBoxFaceX__12IntersectionFRQ212Intersection8CContactRC7vector3RC7vector3RC7vector3f(void*, const void*, const void*, const void*, float);
extern int MovingSphereCollidesWithAxisAlignedBoxFaceY__12IntersectionFRQ212Intersection8CContactRC7vector3RC7vector3RC7vector3f(void*, const void*, const void*, const void*, float);
extern int MovingSphereCollidesWithAxisAlignedBoxFaceZ__12IntersectionFRQ212Intersection8CContactRC7vector3RC7vector3RC7vector3f(void*, const void*, const void*, const void*, float);
extern void Reset__10CCollisionFPCQ212Intersection8CContactPCQ210CCollision5CFace(void*, void*, int);

struct SweepVec {
    float x, y, z;
    SweepVec() {}
    SweepVec(float a, float b, float c) : x(a), y(b), z(c) {}
    void Set(float a, float b, float c) {
        x = a;
        y = b;
        z = c;
    }
};

struct SweepHit {
    float t;
    SweepVec point;
    int pad[4];
    void SetPoint(const SweepVec& p) { point = p; }
};

struct SweepBox {
    char pad0[0x38];
    SweepVec size;
};

struct SweepCollision {
    char pad0[0x24];
    SweepVec normal;
};

// 0x80130C54 (1148 bytes): FindCollision__17CBoxCollisionPartCFR10CCollisionRC7vector3RC7vector3f — 3-axis AABB sphere sweep collision test.
int FindCollision__17CBoxCollisionPartCFR10CCollisionRC7vector3RC7vector3f(SweepBox* self, SweepCollision* col, const SweepVec* pos, const SweepVec* vel, float radius) {
    if (radius == 0.0f) radius = 0.01f;
    float reach = radius + 0.01f;
    int found = 0;
    SweepHit hit;
    SweepVec normal(0.0f, 0.0f, 0.0f);
    if (vel->x < 0.0f) {
        if (pos->x + vel->x - reach <= self->size.x) {
            if (MovingSphereCollidesWithAxisAlignedBoxFaceX__12IntersectionFRQ212Intersection8CContactRC7vector3RC7vector3RC7vector3f(&hit, pos, vel, &self->size, radius)) {
                found = 1;
                normal.Set(1.0f, 0.0f, 0.0f);
            }
        }
    } else if (vel->x > 0.0f) {
        if (pos->x + vel->x + reach >= -self->size.x) {
            SweepVec start(-pos->x, pos->y, pos->z);
            SweepVec move(-vel->x, vel->y, vel->z);
            if (MovingSphereCollidesWithAxisAlignedBoxFaceX__12IntersectionFRQ212Intersection8CContactRC7vector3RC7vector3RC7vector3f(&hit, &start, &move, &self->size, radius)) {
                found = 1;
                SweepVec p = hit.point;
                p.x = -p.x;
                hit.SetPoint(p);
                normal.Set(-1.0f, 0.0f, 0.0f);
            }
        }
    }
    if (!found) {
        if (vel->y < 0.0f) {
            if (pos->y + vel->y - reach <= self->size.y) {
                if (MovingSphereCollidesWithAxisAlignedBoxFaceY__12IntersectionFRQ212Intersection8CContactRC7vector3RC7vector3RC7vector3f(&hit, pos, vel, &self->size, radius)) {
                    found = 1;
                    normal.Set(0.0f, 1.0f, 0.0f);
                }
            }
        } else if (vel->y > 0.0f) {
            if (pos->y + vel->y + reach >= -self->size.y) {
                SweepVec start(pos->x, -pos->y, pos->z);
                SweepVec move(vel->x, -vel->y, vel->z);
                if (MovingSphereCollidesWithAxisAlignedBoxFaceY__12IntersectionFRQ212Intersection8CContactRC7vector3RC7vector3RC7vector3f(&hit, &start, &move, &self->size, radius)) {
                    found = 1;
                    SweepVec p = hit.point;
                    p.y = -p.y;
                    hit.SetPoint(p);
                    normal.Set(0.0f, -1.0f, 0.0f);
                }
            }
        }
    }
    if (!found) {
        if (vel->z < 0.0f) {
            if (pos->z + vel->z - reach <= self->size.z) {
                if (MovingSphereCollidesWithAxisAlignedBoxFaceZ__12IntersectionFRQ212Intersection8CContactRC7vector3RC7vector3RC7vector3f(&hit, pos, vel, &self->size, radius)) {
                    found = 1;
                    normal.Set(0.0f, 0.0f, 1.0f);
                }
            }
        } else if (vel->z > 0.0f) {
            if (pos->z + vel->z + reach >= -self->size.z) {
                SweepVec start(pos->x, pos->y, -pos->z);
                SweepVec move(vel->x, vel->y, -vel->z);
                if (MovingSphereCollidesWithAxisAlignedBoxFaceZ__12IntersectionFRQ212Intersection8CContactRC7vector3RC7vector3RC7vector3f(&hit, &start, &move, &self->size, radius)) {
                    found = 1;
                    SweepVec p = hit.point;
                    p.z = -p.z;
                    hit.SetPoint(p);
                    normal.Set(0.0f, 0.0f, -1.0f);
                }
            }
        }
    }
    if (found) {
        Reset__10CCollisionFPCQ212Intersection8CContactPCQ210CCollision5CFace(col, &hit, 0);
        col->normal = normal;
    }
    return found;
}

// 0x801310D0 (468 bytes): fn_801310D0 — signed distance from point to box.
float fn_801310D0(const void* box, const float* pt) {
    float dx = (pt[0] <= 0.0f) ? (-pt[0] - *(const float*)((const char*)box + 0x38)) : (pt[0] - *(const float*)((const char*)box + 0x38));
    float dy = (pt[1] <= 0.0f) ? (-pt[1] - *(const float*)((const char*)box + 0x3C)) : (pt[1] - *(const float*)((const char*)box + 0x3C));
    float dz = (pt[2] <= 0.0f) ? (-pt[2] - *(const float*)((const char*)box + 0x40)) : (pt[2] - *(const float*)((const char*)box + 0x40));
    float res;
    if (dx <= 0.0f && dy <= 0.0f && dz <= 0.0f) {
        res = *max__H1Zf_5x_stdRCX01T1_RCX01(&dx, fn_0x8022DBB4(&dy, &dz));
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

// 0x801312A4 (252 bytes): fn_801312A4 — AABB vs sphere intersection with
// closest-point output to *out.
int fn_801312A4(void* self, float* out, const float* pt, float r) {
    float ex = *(float*)((char*)self + 56);
    float px = pt[0];
    int hit = 0;
    float py = pt[1];
    float pz = pt[2];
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
    float ey = *(float*)((char*)self + 60);
    if (py < -ey) {
        dy = py + ey;
        distSq += dy * dy;
    } else if (py > ey) {
        dy = py - ey;
        distSq += dy * dy;
    } else {
        dy = 0.0f;
    }
    float ez = *(float*)((char*)self + 64);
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
        hit = 1;
        out[0] = pt[0] - dx;
        out[1] = pt[1] - dy;
        out[2] = pt[2] - dz;
    }
    return hit;
}
extern void* __ct__14CCollisionPartFQ214CCollisionPart8KindType(void*, int);
extern char __vt__17CBoxCollisionPart[];

}

// Unused in this file, but retail emits it between the constants of
// fn_801312A4 and the constructor.
extern const float lbl_802703C8 = 0.5f;

struct BoxVector {
    float x, y, z;
    void Zero() { x = y = z = 0.0f; }
};

struct BoxCollisionPart {
    char base[52];
    void* vtable;
    BoxVector halfSize;
};

extern "C" {
// 0x801313A0 (88 bytes): __ct__17CBoxCollisionPartFv - base ctor with kind 2,
// install the vtable and clear the half size.
void* __ct__17CBoxCollisionPartFv(BoxCollisionPart* self) {
    __ct__14CCollisionPartFQ214CCollisionPart8KindType(self, 2);
    self->vtable = __vt__17CBoxCollisionPart;
    self->halfSize.Zero();
    return self;
}

// 0x801313F8 (80 bytes): SetRadius__17CBoxCollisionPartFv — store 2 * length of the vector
// at +56/+60/+64 into +44.
void SetRadius__17CBoxCollisionPartFv(void* self) {
    float y = *(float*)((char*)self + 56);
    char* base = (char*)self + 56;
    float x = *(float*)(base + 4);
    float z = *(float*)(base + 8);
    float len = y * y + x * x + z * z;
    *(float*)((char*)self + 44) = x_sqrt__Ff(len) * 2.0f;
}

static inline bool aabb_axis_in(float v, float e) {
    return v >= -e && v <= e;
}

// 0x80131448 (172 bytes): fn_80131448 — point-in-AABB test on X/Y/Z.
int fn_80131448(void* self, const float* pt) {
    int res = 0;
    if (aabb_axis_in(pt[0], *(float*)((char*)self + 56)) &&
        aabb_axis_in(pt[1], *(float*)((char*)self + 60)) &&
        aabb_axis_in(pt[2], *(float*)((char*)self + 64))) {
        res = 1;
    }
    return res;
}

static inline SweepVec operator*(const SweepVec& v, float s) {
    return SweepVec(v.x * s, v.y * s, v.z * s);
}

struct BoxColor {
    int rgba;
    BoxColor(const BoxColor& other) : rgba(other.rgba) {}
};

extern void draw_box(const SweepVec&, const SweepVec&, BoxColor) __asm__("fn_80130958");

// 0x801314F4 (120 bytes): fn_801314F4 — draw the box, centered on the origin
// and twice its half size, in the given color.
void fn_801314F4(SweepBox* self, const BoxColor* color) {
    draw_box(SweepVec(0.0f, 0.0f, 0.0f), self->size * 2.0f, *color);
}

// 0x8013156C (164 bytes): fn_8013156C — AABB vs sphere intersection test:
// sum squared distance outside [-ext, +ext] on X/Y/Z and compare <= r*r.
int fn_8013156C(void* self, float* pt, float r) {
    // Literal zero: a named extern constant changes the f11/f12 allocation.
    float distSq = 0.0f;
    float ex = *(float*)((char*)self + 56);
    float px = pt[0];
    float py = pt[1];
    float pz = pt[2];
    if (px < -ex) {
        float d = px + ex;
        distSq += d * d;
    } else if (px > ex) {
        float d = px - ex;
        distSq += d * d;
    }
    float ey = *(float*)((char*)self + 60);
    if (py < -ey) {
        float d = py + ey;
        distSq += d * d;
    } else if (py > ey) {
        float d = py - ey;
        distSq += d * d;
    }
    float ez = *(float*)((char*)self + 64);
    if (pz < -ez) {
        float d = pz + ez;
        distSq += d * d;
    } else if (pz > ez) {
        float d = pz - ez;
        distSq += d * d;
    }
    return distSq <= r * r;
}
}
