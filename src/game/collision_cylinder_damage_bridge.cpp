// Vexx (GJXP51) - ground info, and the octree and sphere collision parts
// Range: 0x80122B8C - 0x80123678 (2796 bytes, 22 functions)
// Built with -mps-float. Owns .rodata 0x8026E3C0-0x8026E48C.

struct Vec3 {
    float x, y, z;
    Vec3() {}
    Vec3(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}
    void Set(float x_, float y_, float z_) { x = x_; y = y_; z = z_; }
    float SquaredLength() const { return x * x + y * y + z * z; }
};
inline Vec3 operator-(const Vec3& a, const Vec3& b) { return Vec3(a.x - b.x, a.y - b.y, a.z - b.z); }
inline float dot(const Vec3& a, const Vec3& b) { return a.x * b.x + a.y * b.y + a.z * b.z; }

struct Color { unsigned char r, g, b, a; };

struct Actor {
    char pad0[52];
    int kinds;                      // 52
    bool IsAny(int mask) const {
        bool any = true;
        if (!(kinds & mask))
            any = false;
        return any;
    }
};
struct ActorPtr { void* links[3]; };

struct Collision {
    int material;                   // 0
    char pad4[16];
    int source[1];                  // 20
    Vec3 point;                     // 24
    Vec3 normal;                    // 36
    int word48;
    Actor* actor;                   // 52
    char pad56[28];
    int surface;                    // 84
    char pad88[16];
};

struct GroundInfo {
    int word0;
    int word4;
    float lowestNormal;             // 8
    int kinds;                      // 12
    int ignoredKinds;               // 16
    int valid;                      // 20
    Vec3 normal;                    // 24
    Vec3 point;                     // 36
    int surface;                    // 48
    ActorPtr actor;                 // 52
    float height;                   // 64
    int word68;
};

struct Octree {
    char pad0[40];
    Vec3 low, high;                 // 40, 52
};

struct CollisionPart {
    char pad0[44];
    float radius;                   // 44
    int word48;
    const void* table;              // 52
};
struct OctreePart : CollisionPart {
    Octree* octree;                 // 56
};
struct SpherePart : CollisionPart {
    int isSphere;                   // 56
    Vec3 radii;                     // 60
};
// The same object seen with its virtual functions.
struct VirtualPart {
    char pad0[52];
    virtual void V1();
    virtual void V2();
    virtual void SetRadius();
};

struct MovingSphere {
    Vec3 center;
    float radius;
    Vec3 motion;
    MovingSphere(const Vec3& center_, float radius_, const Vec3& motion_)
        : center(center_), radius(radius_), motion(motion_) {}
};
struct SphereHit { int words[10]; };

inline float maxFloat(float a, float b) { return a >= b ? a : b; }
inline float absFloat(float value) { return value < 0.0f ? -value : value; }

inline bool isBetween(float value, float low, float high) {
    bool between = false;
    if (value >= low && value <= high)
        between = true;
    return between;
}

extern "C" {
extern const void* const __vt__20COctreeCollisionPart[];
extern const void* const __vt__20CSphereCollisionPart[];

Vec3 SourcePosition__10CCollisionCFv(const Collision*);
void link__t8safe_ptr1Z6CActorP6CActor(ActorPtr*, Actor*);
void __t8safe_ptr1Z6CActor(ActorPtr*);
void destroyActorPtr(ActorPtr*, int) __asm__("_._t8safe_ptr1Z6CActor");
void __dl__19CGameClassAllocatorPv(void*);
void __ct__14CCollisionPartFQ214CCollisionPart8KindType(CollisionPart*, int kind);
void __dt__14CCollisionPartFv(CollisionPart*, int flags);
int FindCollisionFromRay__C16CCollisionOctreeR10CCollisionRC7vector3T2(Octree*, Collision*, const Vec3*, const Vec3*);
int FindCollisionFromSphere__16CCollisionOctreeCFR10CCollisionRC11CSphereCast(Octree*, Collision*, const MovingSphere&);
void SetMaterial__C16CCollisionOctreeR10CCollision(Octree*, Collision*);
float Radius__C16CCollisionOctree(Octree*);
float SignedDistanceToBoundary__C16CCollisionOctreeRC7vector3(Octree*, const Vec3*);
void Render__C16CCollisionOctreeG5color(Octree*, Color);
int MovingPointCollidesWithSphere__12IntersectionFRQ212Intersection23CSphereToSegmentContactRC7vector3RC7vector3RC7vector3f(SphereHit*, const Vec3*, const Vec3*, const Vec3*, float);
void Reset__10CCollisionFPCQ212Intersection8CContactPCQ210CCollision5CFace(Collision*, const void*, int);
void RenderEllipsoidWireFrame__9RenderingFRC7vector3RC7vector35colorf(const Vec3&, const Vec3&, Color, float);
float x_sqrt__Ff(float);

static inline float sourceHeight(const Collision* collision) { return SourcePosition__10CCollisionCFv(collision).y; }

// 0x80122B8C: remember a collision if it is better ground than the last one
void Consider__11CGroundInfoFRC10CCollision(GroundInfo* self, const Collision* collision) {
    Actor* actor = collision->actor;
    if (actor && actor->IsAny(self->kinds) && !actor->IsAny(self->ignoredKinds)) {
        const Vec3& normal = collision->normal;
        if (normal.y >= self->lowestNormal) {
            bool better = false;
            if (!self->valid) {
                better = true;
            } else {
                Vec3 position = SourcePosition__10CCollisionCFv(collision);
                if (position.y < self->height)
                    better = true;
            }
            if (better) {
                self->valid = 1;
                self->normal = collision->normal;
                self->point = collision->point;
                self->surface = collision->surface;
                link__t8safe_ptr1Z6CActorP6CActor(&self->actor, collision->actor);
                self->height = sourceHeight(collision);
                self->word68 = 0;
            }
        }
    }
}

static inline void reset(GroundInfo* self) {
    self->lowestNormal = 0.0f;
    self->kinds = 3;
    self->ignoredKinds = 0;
    self->valid = 0;
    link__t8safe_ptr1Z6CActorP6CActor(&self->actor, 0);
}

GroundInfo* __ct__11CGroundInfoFv(GroundInfo* self) {
    __t8safe_ptr1Z6CActor(&self->actor);
    self->word4 = 1;
    reset(self);
    self->word68 = 0;
    self->normal.Set(0.0f, 0.0f, 0.0f);
    self->surface = 0;
    self->height = 0.0f;
    return self;
}

void __dt__11CGroundInfoFv(GroundInfo* self, int flags) {
    destroyActorPtr(&self->actor, 2);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

// String literals from x_debug.hpp. No function here reads them. Retail has a copy before the octree part and another
// before the sphere part, so the original most likely had three source files here.
extern const char lbl_8026E3C4[72] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp\0OS HALTED in DebugHalt()\n";

// 0x80122DA0: is the point between a floor and a ceiling of the octree?
bool ContainsPoint__20COctreeCollisionPartCFRC7vector3(OctreePart* self, const Vec3& point) {
    Octree* octree = self->octree;
    bool inside = false;
    const Vec3& low = octree->low;
    const Vec3& high = octree->high;
    if (isBetween(point.x, low.x, high.x) && isBetween(point.y, low.y, high.y) && isBetween(point.z, low.z, high.z)) {
        float top = high.y + 1.0f;
        float drop = top - point.y;
        Vec3 above(point.x, top, point.z);
        Vec3 down(0.0f, -drop, 0.0f);
        Collision collision;
        if (FindCollisionFromRay__C16CCollisionOctreeR10CCollisionRC7vector3T2(octree, &collision, &above, &down)) {
            float bottom = low.y - 1.0f;
            float rise = point.y - bottom;
            Vec3 below(point.x, bottom, point.z);
            Vec3 up(0.0f, rise, 0.0f);
            if (FindCollisionFromRay__C16CCollisionOctreeR10CCollisionRC7vector3T2(octree, &collision, &below, &up))
                inside = true;
        }
    }
    return inside;
}

OctreePart* __ct__20COctreeCollisionPartFPC16CCollisionOctree(OctreePart* self, Octree* octree) {
    __ct__14CCollisionPartFQ214CCollisionPart8KindType(self, 4);
    self->octree = octree;
    self->table = __vt__20COctreeCollisionPart;
    return self;
}

void __dt__20COctreeCollisionPartFv(OctreePart* self, int flags) {
    self->table = __vt__20COctreeCollisionPart;
    __dt__14CCollisionPartFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

// 0x80122FD8: collide a moving point or sphere with the octree
int FindCollision__20COctreeCollisionPartCFR10CCollisionRC7vector3RC7vector3f(OctreePart* self, Collision* collision, const Vec3* start, const Vec3* motion, float radius) {
    int hit;
    if (radius == 0.0f) {
        hit = FindCollisionFromRay__C16CCollisionOctreeR10CCollisionRC7vector3T2(self->octree, collision, start, motion);
    } else {
        hit = FindCollisionFromSphere__16CCollisionOctreeCFR10CCollisionRC11CSphereCast(self->octree, collision, MovingSphere(*start, radius, *motion));
    }
    if (hit && collision->material)
        SetMaterial__C16CCollisionOctreeR10CCollision(self->octree, collision);
    return hit;
}

void COctreeCollisionPart_SetRadius(OctreePart* self) { self->radius = Radius__C16CCollisionOctree(self->octree); }

float SignedDistanceToBoundary__20COctreeCollisionPartCFRC7vector3(OctreePart* self, const Vec3* point) {
    return SignedDistanceToBoundary__C16CCollisionOctreeRC7vector3(self->octree, point);
}

void Render__20COctreeCollisionPartCF5color(OctreePart* self, Color color) { Render__C16CCollisionOctreeG5color(self->octree, color); }

bool TestIntersectionWithSphere__20COctreeCollisionPartCFRC7vector3f(OctreePart* self, const Vec3* point, float distance) {
    return SignedDistanceToBoundary__C16CCollisionOctreeRC7vector3(self->octree, point) < distance;
}

// 0x80123158: nearest point of the octree within a distance
bool FindIntersectionWithSphere__20COctreeCollisionPartCFR7vector3RC7vector3f(OctreePart* self, Vec3* nearest, const Vec3* point, float distance) {
    bool found = false;
    float boundary = SignedDistanceToBoundary__C16CCollisionOctreeRC7vector3(self->octree, point);
    if (boundary < distance) {
        if (distance > 1.0f || absFloat(boundary) <= 1.0f) {
            *nearest = *point;
            found = true;
        }
    }
    return found;
}

extern const char lbl_8026E420[72] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp\0OS HALTED in DebugHalt()\n";

// Does the ray move into the sphere? A ray that does not move always counts.
static inline bool isMovingInto(const Vec3& start, const Vec3& motion, const Vec3& center) {
    bool into = true;
    const float limit = -0.0001f;
    if (motion.SquaredLength() > 0.0f) {
        float approach = dot(motion, start - center);
        if (approach >= limit)
            into = false;
    }
    return into;
}

// 0x801231F8: CSphereCollisionPart::FindCollision, collide a moving sphere with this sphere.
// The PS2 build has the second half as a function of its own, FinalizeRayCollisionWithSphere.
int FindCollision__20CSphereCollisionPartCFR10CCollisionRC7vector3RC7vector3f(CollisionPart* self, Collision* collision, const Vec3* start, const Vec3* motion, float radius) {
    SphereHit hitStorage;
    SphereHit& hit = hitStorage;
    Vec3 center(0.0f, 0.0f, 0.0f);
    int found = MovingPointCollidesWithSphere__12IntersectionFRQ212Intersection23CSphereToSegmentContactRC7vector3RC7vector3RC7vector3f(&hit, start, motion, &center, self->radius + radius);
    if (found) {
        Reset__10CCollisionFPCQ212Intersection8CContactPCQ210CCollision5CFace(collision, &hit, 0);
        bool into = isMovingInto(*start, *motion, center);
        if (into)
            Reset__10CCollisionFPCQ212Intersection8CContactPCQ210CCollision5CFace(collision, collision->source, 0);
        found = into;
    }
    return found;
}

SpherePart* __ct__20CSphereCollisionPartFv(SpherePart* self) {
    __ct__14CCollisionPartFQ214CCollisionPart8KindType(self, 1);
    self->table = __vt__20CSphereCollisionPart;
    self->isSphere = 1;
    self->radii.Set(1.0f, 1.0f, 1.0f);
    return self;
}

void SetRadius__20CSphereCollisionPartFv(SpherePart* self) {
    self->radius = maxFloat(self->radii.x, maxFloat(self->radii.y, self->radii.z));
    self->isSphere = self->radii.x == self->radii.y && self->radii.x == self->radii.z;
}

void SetRadius__20CSphereCollisionPartFf(SpherePart* self, float radius) {
    self->radii.Set(radius, radius, radius);
    self->radius = radius;
}

void SetRadius__20CSphereCollisionPartFRC7vector3(SpherePart* self, const Vec3* radii) {
    self->radii = *radii;
    reinterpret_cast<VirtualPart*>(self)->SetRadius();
}

float SignedDistanceToBoundary__20CSphereCollisionPartCFRC7vector3(SpherePart* self, const Vec3* point) {
    float distance;
    if (self->isSphere)
        distance = x_sqrt__Ff(point->SquaredLength()) - self->radius;
    else
        distance = 0.0f;
    return distance;
}

bool ContainsPoint__20CSphereCollisionPartCFRC7vector3(SpherePart* self, const Vec3* point) {
    bool inside;
    if (self->isSphere) {
        inside = point->SquaredLength() <= self->radius * self->radius;
    } else {
        float x = point->x / self->radii.x;
        float y = point->y / self->radii.y;
        float z = point->z / self->radii.z;
        inside = x * x + y * y + z * z <= 1.0f;
    }
    return inside;
}

void Render__20CSphereCollisionPartCF5color(SpherePart* self, Color color) {
    RenderEllipsoidWireFrame__9RenderingFRC7vector3RC7vector35colorf(Vec3(0.0f, 0.0f, 0.0f), self->radii, color, 12.0f);
}

bool TestIntersectionWithSphere__20CSphereCollisionPartCFRC7vector3f(SpherePart* self, const Vec3* point, float distance) {
    float reach = distance + self->radius;
    return point->SquaredLength() <= reach * reach;
}

// 0x801235B0: nearest point of the sphere within a distance
bool FindIntersectionWithSphere__20CSphereCollisionPartCFR7vector3RC7vector3f(SpherePart* self, Vec3* nearest, const Vec3* point, float distance) {
    bool found = false;
    float squared = point->SquaredLength();
    float reach = distance + self->radius;
    if (squared <= reach * reach) {
        found = true;
        if (squared <= self->radius * self->radius) {
            nearest->Set(0.0f, 0.0f, 0.0f);
        } else {
            float scale = self->radius / x_sqrt__Ff(squared);
            nearest->x = point->x * scale;
            nearest->y = point->y * scale;
            nearest->z = point->z * scale;
        }
    }
    return found;
}

// No function here reads this constant: it belongs to a function that the original linker removed.
extern const float lbl_8026E488 = 0.0f;
}
