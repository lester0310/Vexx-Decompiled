// Vexx (GJXP51) - a face of the collision octree, and the test of a point against it
// Shared by collision_octree_ray_collision and collision_octree_sphere_collision. Member names are descriptive.
#ifndef GAME_COLLISION_OCTREE_FACE_HPP
#define GAME_COLLISION_OCTREE_FACE_HPP

struct vector3 {
    float x, y, z;

    vector3() {}
    vector3(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}
    float LengthSquared() const { return x * x + y * y + z * z; }
    float Dot(const vector3& v) const { return x * v.x + y * v.y + z * v.z; }
    vector3 Cross(const vector3& v) const { return vector3(y * v.z - z * v.y, z * v.x - x * v.z, x * v.y - y * v.x); }
};
inline vector3 operator+(const vector3& a, const vector3& b) { return vector3(a.x + b.x, a.y + b.y, a.z + b.z); }
inline vector3 operator-(const vector3& a, const vector3& b) { return vector3(a.x - b.x, a.y - b.y, a.z - b.z); }
inline vector3 operator*(const vector3& v, float s) { return vector3(v.x * s, v.y * s, v.z * s); }

struct Face;
struct Collision {
    int words0[5];
    float m_fraction;     // 20
    vector3 m_touchPoint; // 24
    vector3 m_normal;     // 36
    int words48[10];
    int m_vertex;         // 88
    int m_edge;           // 92

    void Reset(const void* contact, const Face* face) __asm__("Reset__10CCollisionFPCQ212Intersection8CContactPCQ210CCollision5CFace");
};

extern "C" {
extern unsigned char lbl_802A6478; // kinds of faces that do not collide
}

struct Face {
    vector3 m_normal;             // 0
    const vector3* m_vertices[3]; // 12
    union {
        unsigned int m_flags;     // 24
        unsigned char m_flagBytes[4];
    };

    // Is the point inside the edge from a to b, or at most `radius` away from it?
    bool IsInsideEdge(const vector3& point, const vector3& a, const vector3& b, float radius) const {
        bool inside = false;
        vector3 edge = b - a;
        vector3 outward = edge.Cross(m_normal);
        float lengthSquared = edge.LengthSquared();
        vector3 fromA = point - a;
        float side = fromA.Dot(outward);
        if (side <= 0.0f) {
            inside = true;
        } else if (side * side <= lengthSquared * radius * radius) {
            if (fromA.Dot(edge) >= 0.0f) {
                vector3 fromB = point - b;
                if (fromB.Dot(edge) <= 0.0f)
                    inside = true;
                else
                    inside = fromB.LengthSquared() <= radius * radius;
            }
        }
        return inside;
    }
    bool IsInside(const vector3& point, const vector3& a, const vector3& b, const vector3& c, float radius) const {
        bool inside = false;
        if (IsInsideEdge(point, a, b, radius) && IsInsideEdge(point, b, c, radius) && IsInsideEdge(point, c, a, radius))
            inside = true;
        return inside;
    }
};

#endif
