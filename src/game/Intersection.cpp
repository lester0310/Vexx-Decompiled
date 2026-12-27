// Intersection (0x800B4184-0x800B680C): moving spheres against points, lines, edges and boxes.
// INFERRED: the file name, from the class.
// Owns .rodata 0x8026725C-0x80267388.
// Function names follow the PS2 release; field and parameter names are guesses.

// INFERRED: nothing reads it. Retail has it here, perhaps of a source file that is otherwise gone.
static int lbl_802A62A8[2] __attribute__((aligned(8))) = {0, 0};

// Strings of the inline functions in x_debug.hpp, not used in this build
extern const char lbl_8026725C[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_80267288[] = "OS HALTED in DebugHalt()\n";

extern "C" float x_sqrt__Ff(float);

struct vector3 {
    float x, y, z;
    vector3() {}
    vector3(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}
    void Set(float x_, float y_, float z_) {
        x = x_;
        y = y_;
        z = z_;
    }
    void Clear() { Set(0.0f, 0.0f, 0.0f); }
    // The place on a ray after a part of the motion
    void SetAlong(const vector3& start, float part, const vector3& motion) {
        x = part * motion.x + start.x;
        y = part * motion.y + start.y;
        z = part * motion.z + start.z;
    }
    void Negate() {
        x = -x;
        y = -y;
        z = -z;
    }
    vector3& operator*=(float s) {
        x *= s;
        y *= s;
        z *= s;
        return *this;
    }
    vector3& operator-=(const vector3& v) {
        x -= v.x;
        y -= v.y;
        z -= v.z;
        return *this;
    }
    vector3 operator-() const { return vector3(-x, -y, -z); }
    float Dot(const vector3& v) const { return x * v.x + y * v.y + z * v.z; }
    float LengthSquared() const { return x * x + y * y + z * z; }
};
inline vector3 operator+(const vector3& a, const vector3& b) { return vector3(a.x + b.x, a.y + b.y, a.z + b.z); }
inline vector3 operator-(const vector3& a, const vector3& b) { return vector3(a.x - b.x, a.y - b.y, a.z - b.z); }
inline vector3 operator*(const vector3& a, float s) { return vector3(a.x * s, a.y * s, a.z * s); }
// Retail copies the vector before it divides it by a length, so the original operator did so too. INFERRED
inline vector3 Copy(const vector3& v) { return vector3(v.x, v.y, v.z); }
// The reciprocal is computed inside: retail loads the 1.0f after the vector is ready.
inline vector3 operator/(const vector3& v, float s) { return v * (1.0f / s); }
inline vector3 Cross(const vector3& a, const vector3& b) {
    return vector3(a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x);
}
inline float Abs(float value) { return value < 0.0f ? -value : value; }
inline float Square(float value) { return value * value; }

struct sphere {
    vector3 center;
    float radius;  // 12
};
struct CSphereCast {
    sphere start;
    vector3 motion;  // 16
};

// A collision: the part of the motion before it, the place and the direction away from the surface.
struct CContact {
    float time;
    vector3 position;  // 4
    vector3 normal;    // 16
    void SetNormal(const vector3& v) { normal = v; }
    void SetPosition(const vector3& v) { position = v; }
    void SourcePosition(vector3& out, const vector3& start, const vector3& motion) const {
        if (time <= 0.0001f) {
            out = start;
        } else {
            out.SetAlong(start, time, motion);
        }
    }
};
struct CSphereToSegmentContact : CContact {
    float fraction;  // 28: place on the line, 0 to 1 between its ends
    int nearSegment; // 32
};
struct CBox {
    vector3 low;
    vector3 high;    // 12
};

extern "C" {
// Counters of the tests
int m_DebugCountForMovingSphereCollidesWithPoint__12Intersection = 0;
int m_DebugCountForFixedSphereCollidesWithLine__12Intersection = 0;
int m_DebugCountForMovingSphereCollidesWithLine__12Intersection = 0;
int m_DebugCountForMovingPointCollidesWithSphere__12Intersection = 0;
int m_DebugCountForMovingSphereCollidesWithConvexPolygon__12Intersection = 0;
extern int lbl_802A62C4;
extern int m_DebugPrinter__15CTextFileParser;

// MovingSphereCollidesWithPoint
int MovingSphereCollidesWithPoint__12IntersectionFRQ212Intersection8CContactRC7vector3RC7vector3fRC7vector3(CContact& contact, const vector3& center, const vector3& motion, float radius, const vector3& point) {
    vector3 toPoint = point - center;
    float along = toPoint.Dot(motion);
    int hit;
    m_DebugCountForMovingSphereCollidesWithPoint__12Intersection++;
    if (along < 0.0f)
        return 0;
    float distanceSquared = toPoint.LengthSquared();
    float motionSquared = motion.LengthSquared();
    float radiusSquared = radius * radius;
    if (distanceSquared <= radiusSquared) {
        hit = 1;
        contact.time = 0.0f;
        contact.position = point;
        if (distanceSquared <= Square(0.001f)) {
            contact.normal.Set(1.0f, 0.0f, 0.0f);
        } else {
            contact.SetNormal(toPoint);
            contact.normal.Negate();
        }
    } else {
    if (motionSquared <= Square(0.001f))
        return 0;
    float alongSquared = along * along / motionSquared;
    float inside = radiusSquared - (distanceSquared - alongSquared);
    if (inside <= 0.0f)
        return 0;
    float distance = x_sqrt__Ff(alongSquared) - x_sqrt__Ff(inside);
    if (distance < 0.0f)
        return 0;
    if (distance * distance > motionSquared)
        return 0;
    float time = distance / x_sqrt__Ff(motionSquared);
    hit = 1;
    contact.time = time;
    contact.position = point;
    vector3 source;
    contact.SourcePosition(source, center, motion);
    vector3 normal = source;
    normal -= point;
    if (motion.Dot(normal) >= 0.0f)
        hit = 0;
    else
        contact.SetNormal(normal);
    }
    return hit;
}

// FixedSphereCollidesWithLine
int FixedSphereCollidesWithLine__12IntersectionFRQ212Intersection23CSphereToSegmentContactRC7vector3fRC7vector3RC7vector3(CSphereToSegmentContact& contact, const vector3& center, float radius, const vector3& a, const vector3& b) {
    vector3 toCenter = center - a;
    vector3 edge = b - a;
    float lengthSquared = edge.LengthSquared();
    int hit;
    m_DebugCountForFixedSphereCollidesWithLine__12Intersection++;
    if (lengthSquared <= Square(0.001f)) {
        vector3 still;
        still.x = still.y = still.z = 0.0f;
        if (MovingSphereCollidesWithPoint__12IntersectionFRQ212Intersection8CContactRC7vector3RC7vector3fRC7vector3(contact, center, still, radius, a)) {
            contact.fraction = 0.0f;
            contact.nearSegment = 0;
            hit = 1;
        } else {
            hit = 0;
        }
    } else {
        float along = toCenter.Dot(edge);
        float outside = toCenter.LengthSquared() * lengthSquared - along * along;
        hit = 0;
        if (!(outside >= radius * radius * lengthSquared)) {
            hit = 1;
            float length = x_sqrt__Ff(lengthSquared);
            float place = along / length;
            contact.time = 0.0f;
            contact.fraction = place / length;
            float part = contact.fraction;
            vector3& position = contact.position;
            position.x = part * edge.x + a.x;
            position.y = part * edge.y + a.y;
            position.z = part * edge.z + a.z;
            contact.nearSegment = place >= -radius && place <= length + radius;
            if (outside <= Square(0.001f) * lengthSquared) {
                contact.normal.Set(1.0f, 0.0f, 0.0f);
            } else {
                contact.normal = center;
                contact.normal -= contact.position;
            }
        }
    }
    return hit;
}

// MovingSphereCollidesWithLine
int MovingSphereCollidesWithLine__12IntersectionFRQ212Intersection23CSphereToSegmentContactRC7vector3RC7vector3fRC7vector3RC7vector3(CSphereToSegmentContact& contact, const vector3& center, const vector3& motion, float radius, const vector3& a,
                const vector3& b) {
    int hit = 0;
    vector3 edge = b - a;
    float lengthSquared = edge.LengthSquared();
    float motionSquared = motion.LengthSquared();
    m_DebugCountForMovingSphereCollidesWithLine__12Intersection++;
#ifndef TARGET_GC
    // A bug of the original: it does not set this for a moving sphere, but the test of a face reads it, and so gets what
    // was left on the stack. A port has to set it. The value is a guess: 1 lets the face test its corners.
    contact.nearSegment = 1;
#endif
    if (motionSquared <= Square(0.001f)) {
        hit = FixedSphereCollidesWithLine__12IntersectionFRQ212Intersection23CSphereToSegmentContactRC7vector3fRC7vector3RC7vector3(contact, center, radius, a, b);
    } else if (lengthSquared <= Square(0.001f)) {
        hit = MovingSphereCollidesWithPoint__12IntersectionFRQ212Intersection8CContactRC7vector3RC7vector3fRC7vector3(contact, center, motion, radius, a);
        contact.fraction = 0.0f;
    } else {
        float length = x_sqrt__Ff(lengthSquared);
        edge *= 1.0f / length;
        vector3 side = Cross(motion, edge);
        float sideSquared = side.LengthSquared();
        if (sideSquared <= Square(0.0001f)) {
            hit = FixedSphereCollidesWithLine__12IntersectionFRQ212Intersection23CSphereToSegmentContactRC7vector3fRC7vector3RC7vector3(contact, center, radius, a, b);
        } else {
            side *= 1.0f / x_sqrt__Ff(sideSquared);
            vector3 toCenter = center - a;
            float distance = toCenter.Dot(side);
            if (!(distance >= radius) && !(distance <= -radius)) {
                float reach = x_sqrt__Ff(radius * radius - distance * distance);
                // The motion in the plane through the line
                float offset = toCenter.Dot(side);
                vector3 across = Cross(side, edge);
                vector3 start = center - side * offset;
                vector3 end = center + motion;
                vector3 last = end - side * offset;
                float startDistance = (start - a).Dot(across);
                float endDistance = (last - a).Dot(across);
                if (!(endDistance >= reach)) {
                    if (startDistance <= reach) {
                        hit = 1;
                        contact.time = 0.0f;
                        contact.position = start - across * (start - a).Dot(across);
                        contact.fraction = (contact.position - a).Dot(edge) / length;
                        vector3 normal = contact.position - center;
                        float normalSquared = normal.LengthSquared();
                        if (normalSquared <= Square(0.001f)) {
                            contact.SetNormal(across * motion.Dot(across));
                        } else {
                            normal *= 1.0f / x_sqrt__Ff(normalSquared);
                            float speed = motion.Dot(normal);
                            if (speed <= 0.0f)
                                hit = 0;
                            else
                                contact.SetNormal(normal * -speed);
                        }
                    } else {
                        float time = (startDistance - reach) / (startDistance - endDistance);
                        if (time < 1.0f) {
                            hit = 1;
                            contact.time = time;
                            vector3 place = start + (last - start) * time;
                            vector3 source = center + motion * time;
                            contact.position = place - across * reach;
                            contact.fraction = (contact.position - a).Dot(edge) / length;
                            vector3 normal = Copy(contact.position - source) * (1.0f / radius);
                            if (motion.Dot(normal) <= 0.0f)
                                hit = 0;
                            else
                                contact.SetNormal(-normal);
                        }
                    }
                }
            }
        }
    }
    return hit;
}

// MovingSphereCollidesWithAxisAlignedEdge
int MovingSphereCollidesWithAxisAlignedEdge__12IntersectionFRQ212Intersection8CContactRC7vector3RC7vector3RC7vector3ffRC7vector3RC7vector3f(CContact& contact, const vector3& center, const vector3& motion, const vector3& direction, float distance, float radius,
                const vector3& a, const vector3& b, float length) {
    CSphereToSegmentContact line;
    m_DebugCountForMovingSphereCollidesWithLine__12Intersection++;
    int hit = 0;
    int lineHit = 0;
    if (distance <= 0.001f) {
        lineHit = FixedSphereCollidesWithLine__12IntersectionFRQ212Intersection23CSphereToSegmentContactRC7vector3fRC7vector3RC7vector3(line, center, radius, a, b);
    } else if (length <= 0.001f) {
        hit = MovingSphereCollidesWithPoint__12IntersectionFRQ212Intersection8CContactRC7vector3RC7vector3fRC7vector3(contact, center, motion, radius, a);
    } else {
        vector3 axis = b - a;
        axis *= 1.0f / length;
        if (Abs(axis.x) > 0.98f) {
            if (Abs(direction.x) > 0.999f)
                lineHit = FixedSphereCollidesWithLine__12IntersectionFRQ212Intersection23CSphereToSegmentContactRC7vector3fRC7vector3RC7vector3(line, center, radius, a, b);
            else
                lineHit = MovingSphereCollidesWithLine__12IntersectionFRQ212Intersection23CSphereToSegmentContactRC7vector3RC7vector3fRC7vector3RC7vector3(line, center, motion, radius, a, b);
        } else if (Abs(axis.y) > 0.98f) {
            if (Abs(direction.y) > 0.999f)
                lineHit = FixedSphereCollidesWithLine__12IntersectionFRQ212Intersection23CSphereToSegmentContactRC7vector3fRC7vector3RC7vector3(line, center, radius, a, b);
            else
                lineHit = MovingSphereCollidesWithLine__12IntersectionFRQ212Intersection23CSphereToSegmentContactRC7vector3RC7vector3fRC7vector3RC7vector3(line, center, motion, radius, a, b);
        } else if (Abs(axis.z) > 0.98f) {
            if (Abs(direction.z) > 0.999f)
                lineHit = FixedSphereCollidesWithLine__12IntersectionFRQ212Intersection23CSphereToSegmentContactRC7vector3fRC7vector3RC7vector3(line, center, radius, a, b);
            else
                lineHit = MovingSphereCollidesWithLine__12IntersectionFRQ212Intersection23CSphereToSegmentContactRC7vector3RC7vector3fRC7vector3RC7vector3(line, center, motion, radius, a, b);
        }
    }
    if (!hit && lineHit) {
        int near = line.nearSegment;
        float fraction = line.fraction;
        if (fraction < 0.0f) {
            if (near && MovingSphereCollidesWithPoint__12IntersectionFRQ212Intersection8CContactRC7vector3RC7vector3fRC7vector3(contact, center, motion, radius, a))
                hit = 1;
        } else if (fraction > 1.0f) {
            if (near && MovingSphereCollidesWithPoint__12IntersectionFRQ212Intersection8CContactRC7vector3RC7vector3fRC7vector3(contact, center, motion, radius, b))
                hit = 1;
        } else {
            hit = 1;
            contact = line;
        }
    }
    return hit;
}

// MovingPointCollidesWithSphere
int MovingPointCollidesWithSphere__12IntersectionFRQ212Intersection23CSphereToSegmentContactRC7vector3RC7vector3RC7vector3f(CContact& contact, const vector3& point, const vector3& motion, const vector3& center, float radius) {
    int hit;
    vector3 toCenter = center - point;
    float motionSquared = motion.LengthSquared();
    float distanceSquared = toCenter.LengthSquared();
    float radiusSquared = radius * radius;
    m_DebugCountForMovingPointCollidesWithSphere__12Intersection++;
    if (distanceSquared <= radiusSquared) {
        hit = 1;
        contact.time = 0.0f;
        contact.position = point;
        if (distanceSquared <= Square(0.001f)) {
            contact.normal.Set(1.0f, 0.0f, 0.0f);
        } else if (motionSquared <= 0.001f) {
            contact.normal = toCenter;
            contact.normal.Negate();
        } else {
            vector3 normal = toCenter * (1.0f / x_sqrt__Ff(distanceSquared));
            contact.SetNormal(normal * -motion.Dot(normal));
        }
    } else {
        if (motionSquared <= Square(0.001f)) {
            hit = 0;
        } else {
            float along = toCenter.Dot(motion);
            if (along < 0.0f) {
                hit = 0;
            } else {
                float alongSquared = along * along / motionSquared;
                float inside = radiusSquared - (distanceSquared - alongSquared);
                if (inside <= 0.0f) {
                    hit = 0;
                } else {
                    float distance = x_sqrt__Ff(alongSquared) - x_sqrt__Ff(inside);
                    if (distance < 0.0f || distance * distance > motionSquared) {
                        hit = 0;
                    } else {
                        hit = 1;
                        contact.time = distance / x_sqrt__Ff(motionSquared);
                        vector3 source = point + motion * contact.time;
                        contact.position = center;
                        vector3 normal = Copy(center - source) / radius;
                        float speed = motion.Dot(normal);
                        if (speed <= 0.0f)
                            hit = 0;
                        else
                            contact.SetNormal(normal * -speed);
                    }
                }
            }
        }
    }
    return hit;
}

// Constants of a function that the original linker removed; nothing reads them.
extern const float lbl_802672F0[4] = { 0.0f, 0.01f, 1.0f, 0.0001f };

// MovingSphereCollidesWithAxisAlignedBoxFaceZ: the side of the box at zero, looking along z.
// The position is relative to the center of that side; "size" is half of the width and height, and the depth.
int MovingSphereCollidesWithAxisAlignedBoxFaceZ__12IntersectionFRQ212Intersection8CContactRC7vector3RC7vector3RC7vector3f(CContact& contact, const vector3& center, const vector3& motion, const vector3& size, float radius) {
    m_DebugCountForMovingSphereCollidesWithConvexPolygon__12Intersection++;
    float time = 0.0f;
    float before = center.z - size.z;
    float after = before + motion.z;
    if (motion.z >= 0.0f || after >= radius || before < 0.0f)
        return 0;
    vector3 touch;
    vector3 place;
    if (before <= radius) {
        touch = center;
        place = center;
    } else {
        time = (radius - before) / motion.z;
        touch = motion * time + center;
        place = touch - vector3(0.0f, 0.0f, radius);
    }
    if (Abs(place.x) <= size.x && Abs(place.y) <= size.y) {
        contact.time = time;
        contact.SetPosition(place);
        contact.SetNormal(vector3(0.0f, 0.0f, 1.0f));
        return 1;
    }
    if (Abs(place.x) > size.x + radius || Abs(place.y) > size.y + radius)
        return 0;
    vector3 a;
    vector3 b;
    vector3 direction(0.0f, 0.0f, 0.0f);
    float distance = x_sqrt__Ff(motion.LengthSquared());
    if (distance > 0.001f)
        direction = Copy(motion) * (1.0f / distance);
    if (place.x < 0.0f) {
        a.Set(-size.x, -size.y, size.z);
        b.Set(-size.x, size.y, size.z);
        if (MovingSphereCollidesWithAxisAlignedEdge__12IntersectionFRQ212Intersection8CContactRC7vector3RC7vector3RC7vector3ffRC7vector3RC7vector3f(contact, center, motion, direction, distance, radius, a, b, size.y + size.y))
            return 1;
    } else {
        a.Set(size.x, size.y, size.z);
        b.Set(size.x, -size.y, size.z);
        if (MovingSphereCollidesWithAxisAlignedEdge__12IntersectionFRQ212Intersection8CContactRC7vector3RC7vector3RC7vector3ffRC7vector3RC7vector3f(contact, center, motion, direction, distance, radius, a, b, size.y + size.y))
            return 1;
    }
    if (place.y < 0.0f) {
        a.Set(size.x, -size.y, size.z);
        b.Set(-size.x, -size.y, size.z);
        if (MovingSphereCollidesWithAxisAlignedEdge__12IntersectionFRQ212Intersection8CContactRC7vector3RC7vector3RC7vector3ffRC7vector3RC7vector3f(contact, center, motion, direction, distance, radius, a, b, size.x + size.x))
            return 1;
    } else {
        a.Set(-size.x, size.y, size.z);
        b.Set(size.x, size.y, size.z);
        if (MovingSphereCollidesWithAxisAlignedEdge__12IntersectionFRQ212Intersection8CContactRC7vector3RC7vector3RC7vector3ffRC7vector3RC7vector3f(contact, center, motion, direction, distance, radius, a, b, size.x + size.x))
            return 1;
    }
    return 0;
}

// MovingSphereCollidesWithAxisAlignedBoxFaceY. The original passes the same line in both cases of the first test,
// and the normal of the z face; both look like copy mistakes, and retail has them.
int MovingSphereCollidesWithAxisAlignedBoxFaceY__12IntersectionFRQ212Intersection8CContactRC7vector3RC7vector3RC7vector3f(CContact& contact, const vector3& center, const vector3& motion, const vector3& size, float radius) {
    m_DebugCountForMovingSphereCollidesWithConvexPolygon__12Intersection++;
    float time = 0.0f;
    float before = center.y - size.y;
    float after = before + motion.y;
    if (motion.y >= 0.0f || after >= radius || before < 0.0f)
        return 0;
    vector3 touch;
    vector3 place;
    if (before <= radius) {
        touch = center;
        place = center;
    } else {
        time = (radius - before) / motion.y;
        touch = motion * time + center;
        place = touch - vector3(0.0f, radius, 0.0f);
    }
    if (Abs(place.z) <= size.z && Abs(place.x) <= size.x) {
        contact.time = time;
        contact.SetPosition(place);
        contact.SetNormal(vector3(0.0f, 0.0f, 1.0f));
        return 1;
    }
    if (Abs(place.z) > size.z + radius || Abs(place.x) > size.x + radius)
        return 0;
    vector3 a;
    vector3 b;
    vector3 direction(0.0f, 0.0f, 0.0f);
    float distance = x_sqrt__Ff(motion.LengthSquared());
    if (distance > 0.001f)
        direction = Copy(motion) * (1.0f / distance);
    if (place.z < 0.0f) {
        a.Set(-size.x, size.y, size.z);
        b.Set(size.x, size.y, size.z);
        if (MovingSphereCollidesWithAxisAlignedEdge__12IntersectionFRQ212Intersection8CContactRC7vector3RC7vector3RC7vector3ffRC7vector3RC7vector3f(contact, center, motion, direction, distance, radius, a, b, size.x + size.x))
            return 1;
    } else {
        a.Set(-size.x, size.y, size.z);
        b.Set(size.x, size.y, size.z);
        if (MovingSphereCollidesWithAxisAlignedEdge__12IntersectionFRQ212Intersection8CContactRC7vector3RC7vector3RC7vector3ffRC7vector3RC7vector3f(contact, center, motion, direction, distance, radius, a, b, size.x + size.x))
            return 1;
    }
    if (place.x < 0.0f) {
        a.Set(-size.x, size.y, -size.z);
        b.Set(-size.x, size.y, size.z);
        if (MovingSphereCollidesWithAxisAlignedEdge__12IntersectionFRQ212Intersection8CContactRC7vector3RC7vector3RC7vector3ffRC7vector3RC7vector3f(contact, center, motion, direction, distance, radius, a, b, size.z + size.z))
            return 1;
    } else {
        a.Set(size.x, size.y, -size.z);
        b.Set(size.x, size.y, size.z);
        if (MovingSphereCollidesWithAxisAlignedEdge__12IntersectionFRQ212Intersection8CContactRC7vector3RC7vector3RC7vector3ffRC7vector3RC7vector3f(contact, center, motion, direction, distance, radius, a, b, size.z + size.z))
            return 1;
    }
    return 0;
}

// MovingSphereCollidesWithAxisAlignedBoxFaceX. The normal is that of the z face here too.
int MovingSphereCollidesWithAxisAlignedBoxFaceX__12IntersectionFRQ212Intersection8CContactRC7vector3RC7vector3RC7vector3f(CContact& contact, const vector3& center, const vector3& motion, const vector3& size, float radius) {
    m_DebugCountForMovingSphereCollidesWithConvexPolygon__12Intersection++;
    float time = 0.0f;
    float before = center.x - size.x;
    float after = before + motion.x;
    if (motion.x >= 0.0f || after >= radius || before < 0.0f)
        return 0;
    vector3 touch;
    vector3 place;
    if (before <= radius) {
        touch = center;
        place = center;
    } else {
        time = (radius - before) / motion.x;
        touch = motion * time + center;
        place = touch - vector3(radius, 0.0f, 0.0f);
    }
    if (Abs(place.y) <= size.y && Abs(place.z) <= size.z) {
        contact.time = time;
        contact.SetPosition(place);
        contact.SetNormal(vector3(0.0f, 0.0f, 1.0f));
        return 1;
    }
    if (Abs(place.y) > size.y + radius || Abs(place.z) > size.z + radius)
        return 0;
    vector3 a;
    vector3 b;
    vector3 direction(0.0f, 0.0f, 0.0f);
    float distance = x_sqrt__Ff(motion.LengthSquared());
    if (distance > 0.001f)
        direction = Copy(motion) * (1.0f / distance);
    if (place.y < 0.0f) {
        a.Set(size.x, -size.y, -size.z);
        b.Set(size.x, -size.y, size.z);
        if (MovingSphereCollidesWithAxisAlignedEdge__12IntersectionFRQ212Intersection8CContactRC7vector3RC7vector3RC7vector3ffRC7vector3RC7vector3f(contact, center, motion, direction, distance, radius, a, b, size.z + size.z))
            return 1;
    } else {
        a.Set(size.x, size.y, -size.z);
        b.Set(size.x, size.y, size.z);
        if (MovingSphereCollidesWithAxisAlignedEdge__12IntersectionFRQ212Intersection8CContactRC7vector3RC7vector3RC7vector3ffRC7vector3RC7vector3f(contact, center, motion, direction, distance, radius, a, b, size.z + size.z))
            return 1;
    }
    if (place.z < 0.0f) {
        a.Set(size.x, -size.y, -size.z);
        b.Set(size.x, size.y, -size.z);
        if (MovingSphereCollidesWithAxisAlignedEdge__12IntersectionFRQ212Intersection8CContactRC7vector3RC7vector3RC7vector3ffRC7vector3RC7vector3f(contact, center, motion, direction, distance, radius, a, b, size.y + size.y))
            return 1;
    } else {
        a.Set(size.x, -size.y, size.z);
        b.Set(size.x, size.y, size.z);
        if (MovingSphereCollidesWithAxisAlignedEdge__12IntersectionFRQ212Intersection8CContactRC7vector3RC7vector3RC7vector3ffRC7vector3RC7vector3f(contact, center, motion, direction, distance, radius, a, b, size.y + size.y))
            return 1;
    }
    return 0;
}

// The box around a sphere and its motion
void Enclose__Q212Intersection4CBoxFRC11CSphereCast(CBox* box, const CSphereCast& cast) {
    if (cast.motion.x < 0.0f) {
        box->low.x = cast.start.center.x - cast.start.radius + cast.motion.x;
        box->high.x = cast.start.center.x + cast.start.radius;
    } else {
        box->low.x = cast.start.center.x - cast.start.radius;
        box->high.x = cast.start.center.x + cast.start.radius + cast.motion.x;
    }
    if (cast.motion.y < 0.0f) {
        box->low.y = cast.start.center.y - cast.start.radius + cast.motion.y;
        box->high.y = cast.start.center.y + cast.start.radius;
    } else {
        box->low.y = cast.start.center.y - cast.start.radius;
        box->high.y = cast.start.center.y + cast.start.radius + cast.motion.y;
    }
    if (cast.motion.z < 0.0f) {
        box->low.z = cast.start.center.z - cast.start.radius + cast.motion.z;
        box->high.z = cast.start.center.z + cast.start.radius;
    } else {
        box->low.z = cast.start.center.z - cast.start.radius;
        box->high.z = cast.start.center.z + cast.start.radius + cast.motion.z;
    }
}

// Constant of a function that the original linker removed; nothing reads it.
extern const float lbl_80267328 = 0.0f;

// Do a box and a sphere overlap?
// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
bool AreColliding__12IntersectionFRCQ212Intersection4CBoxRC6sphere(const CBox& box, const sphere& ball) {
    float total = 0.0f;
    float x = box.low.x - ball.center.x;
    if (x > 0.0f) {
        if (x >= ball.radius)
            return false;
        total += x * x;
    } else if (x < 0.0f) {
        float above = ball.center.x - box.high.x;
        if (above > 0.0f) {
            if (above >= ball.radius)
                return false;
            total += above * above;
        }
    }
    float z = box.low.z - ball.center.z;
    if (z > 0.0f) {
        if (z >= ball.radius)
            return false;
        total += z * z;
    } else if (z < 0.0f) {
        float above = ball.center.z - box.high.z;
        if (above > 0.0f) {
            if (above >= ball.radius)
                return false;
            total += above * above;
        }
    }
    float y = box.low.y - ball.center.y;
    if (y > 0.0f) {
        if (y >= ball.radius)
            return false;
        total += y * y;
    } else if (y < 0.0f) {
        float above = ball.center.y - box.high.y;
        if (above > 0.0f) {
            if (above >= ball.radius)
                return false;
            total += above * above;
        }
    }
    return total < ball.radius * ball.radius;
}

void GetSourcePosition__10CCollisionCFR7vector3(const CContact* self, vector3& out, const vector3& start, const vector3& motion) {
    self->SourcePosition(out, start, motion);
}

void ReverseContact(CContact* self) { self->normal.Negate(); }

// Reset of CContact
void Reset__Q212Intersection8CContactFv(CContact* self) {
    self->time = 0.0f;
    self->normal.Clear();
    self->position.Clear();
}

void Enclose__Q212Intersection4CBoxFRC7vector3fRC7vector3(CBox* box, const vector3& center, float radius, const vector3& motion) {
    if (motion.x < 0.0f) {
        box->low.x = center.x - radius + motion.x;
        box->high.x = center.x + radius;
    } else {
        box->low.x = center.x - radius;
        box->high.x = center.x + radius + motion.x;
    }
    if (motion.y < 0.0f) {
        box->low.y = center.y - radius + motion.y;
        box->high.y = center.y + radius;
    } else {
        box->low.y = center.y - radius;
        box->high.y = center.y + radius + motion.y;
    }
    if (motion.z < 0.0f) {
        box->low.z = center.z - radius + motion.z;
        box->high.z = center.z + radius;
    } else {
        box->low.z = center.z - radius;
        box->high.z = center.z + radius + motion.z;
    }
}

void Enclose__Q212Intersection4CBoxFRC6sphereRC7vector3(CBox* box, const sphere& ball, const vector3& motion) {
    if (motion.x < 0.0f) {
        box->low.x = ball.center.x - ball.radius + motion.x;
        box->high.x = ball.center.x + ball.radius;
    } else {
        box->low.x = ball.center.x - ball.radius;
        box->high.x = ball.center.x + ball.radius + motion.x;
    }
    if (motion.y < 0.0f) {
        box->low.y = ball.center.y - ball.radius + motion.y;
        box->high.y = ball.center.y + ball.radius;
    } else {
        box->low.y = ball.center.y - ball.radius;
        box->high.y = ball.center.y + ball.radius + motion.y;
    }
    if (motion.z < 0.0f) {
        box->low.z = ball.center.z - ball.radius + motion.z;
        box->high.z = ball.center.z + ball.radius;
    } else {
        box->low.z = ball.center.z - ball.radius;
        box->high.z = ball.center.z + ball.radius + motion.z;
    }
}
}

// Strings of the inline functions in x_debug.hpp, not used in this build
extern "C" {
extern const char lbl_80267340[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_8026736C[] = "OS HALTED in DebugHalt()\n";
}
