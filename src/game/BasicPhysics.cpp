// Vexx (GJXP51) - CBasicPhysics: 0x8007A734 - 0x8007B214
#include "game/materials_effects_types.hpp"

// Strings of the inline functions in x_debug.hpp, not used in this build
extern "C" {
extern const char lbl_80261690[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_802616BC[] = "OS HALTED in DebugHalt()\n";
extern const float lbl_802616D8 = 0.0f;
}

// One row of a property table. The table ends with a row of zeros.
struct CProperty {
    const char* name;
    int type;               // 13 float
    int offset;             // of the field in the object
    const float* scale;
};

struct VirtualEntry {
    short adjust;
    short index;
    int (*function)(void*, const char*);
};

struct CTextFileParser {
    VirtualEntry* table;
};

struct CGame {
    char unknown0[132];
    float frameTime;        // 132
};
extern CGame* _g_Game;

struct CBasicPhysics {
    int unknown0;
    float mass;             // 4
    float inverseMass;      // 8
    float gravity;          // 12
    float maxSpeed;         // 16
    float friction;         // 20
    float elasticity;       // 24
    Vec3 velocity;          // 28
    Vec3 unknown40;         // 40
    Vec3 force;             // 52
    CBasicPhysics();
    void SetMass(float value);
    void SetInfiniteMass() {
        mass = 1e30f;
        inverseMass = 0.0f;
    }
    void ResetMass() {
        mass = 1e30f;
        gravity = 0.0f;
        inverseMass = 0.0f;
    }
    int hasMass() const { return mass > 0.0f; }
    void CorrectSpeed();
};

extern "C" {
int GetProperty__15CTextFileParserFPvPC9CProperty(CTextFileParser*, void*, const CProperty*);
int FindProperty__15CTextFileParserFPC9CProperty(CTextFileParser*, const CProperty*);
float BounceBack__13CBasicPhysicsFPC13CBasicPhysicsRC7vector3ff(CBasicPhysics* self, const CBasicPhysics* other, const Vec3& normal, float friction, float bounce);
}

inline void CBasicPhysics::SetMass(float value) {
    if (value >= 1e30f) {
        mass = 1e30f;
        inverseMass = 0.0f;
    } else if (value <= 0.0f) {
        mass = 0.0f;
        inverseMass = 1e30f;
    } else {
        mass = value;
        inverseMass = 1.0f / value;
    }
}

extern "C" {
extern const CProperty m_MemberProperties__13CBasicPhysics[] = {
    {"Friction", 13, 20, 0},
    {"Elasticity", 13, 24, 0},
    {"Mass", 13, 4, 0},
    {"Gravity", 13, 12, 0},
    {0, 0, 0, 0},
};

// 0x8007A734: ParseProperty
int ParseProperty__13CBasicPhysicsFR15CTextFileParser(CBasicPhysics* self, CTextFileParser* parser) {
    int found = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, m_MemberProperties__13CBasicPhysics)) {
        found = 1;
        if (parser->table[11].function(reinterpret_cast<char*>(parser) + parser->table[11].adjust, "Mass")) {
            float mass = self->mass;
            if (mass == 0.0f)
                self->SetInfiniteMass();
            else if (mass < 0.0f)
                self->SetMass(0.0f);
            else
                self->SetMass(mass);
        }
    }
    return found;
}

// 0x8007A82C: BounceBack
float BounceBack__13CBasicPhysicsFPC13CBasicPhysicsRC7vector3ff(CBasicPhysics* self, const CBasicPhysics* other, const Vec3& normal, float friction, float bounce) {
    float speed = self->velocity.dot(normal);
    float push = self->force.dot(normal);
    Vec3 along = normal * speed;
    float otherSpeed;
    if (other)
        otherSpeed = other->velocity.dot(normal);
    else
        otherSpeed = 0.0f;
    Vec3 otherAlong = normal * otherSpeed;
    if (push < 0.0f) {
        Vec3 side = self->velocity - along;
        if (friction != 0.0f) {
            float length = x_sqrt__Ff(side.x * side.x + side.y * side.y + side.z * side.z);
            if (length > 0.0f) {
                Vec3 direction = side * (1.0f / length);
                float drop = -friction * push * self->inverseMass * _g_Game->frameTime;
                self->velocity -= side;
                if (drop < length)
                    self->velocity += direction * (length - drop);
            }
        }
    }
    if (speed < 0.0f)
        self->velocity -= along * (bounce + 1.0f);
    self->velocity += otherAlong * bounce;
    return bounce;
}

// 0x8007AB2C: Nudge
float Nudge__13CBasicPhysicsFR13CBasicPhysicsRC7vector3ff(CBasicPhysics* self, CBasicPhysics* other, const Vec3& normal, float friction, float bounce) {
    float result = 0.0f;
    if (!self->hasMass() || other->inverseMass == 0.0f) {
        if (self->inverseMass != 0.0f) {
            BounceBack__13CBasicPhysicsFPC13CBasicPhysicsRC7vector3ff(self, other, normal, friction, bounce);
            result = bounce;
        }
    } else if (self->inverseMass == 0.0f) {
        BounceBack__13CBasicPhysicsFPC13CBasicPhysicsRC7vector3ff(other, self, normal * -1.0f, friction, 1.0f);
    } else {
        float speed = self->velocity.dot(normal);
        float push = self->force.dot(normal);
        Vec3 along = normal * speed;
        float otherSpeed = other->velocity.dot(normal);
        if (!(speed >= 0.0f || otherSpeed < speed)) {
            Vec3 otherAlong = normal * otherSpeed;
            Vec3 side = self->velocity - along;
            Vec3 otherSide = other->velocity - otherAlong;
            float difference = otherSpeed - speed;
            difference += difference;
            float newSpeed = speed + difference / (self->mass / other->mass + 1.0f);
            float newOther = otherSpeed - difference / (other->mass / self->mass + 1.0f);
            self->velocity -= along;
            self->velocity += normal * (newSpeed * bounce);
            other->velocity -= normal * otherSpeed;
            other->velocity += normal * newOther;
            result = newSpeed >= 0.0f ? bounce : -1.0f;
            if (friction != 0.0f) {
                float length = x_sqrt__Ff(side.x * side.x + side.y * side.y + side.z * side.z);
                if (length > 0.0f) {
                    Vec3 direction = side * (1.0f / length);
                    float drop = -friction * push * self->inverseMass * _g_Game->frameTime;
                    self->velocity -= side;
                    if (drop < length)
                        self->velocity += direction * (length - drop);
                }
                float otherPush = other->force.dot(normal);
                float otherLength = x_sqrt__Ff(otherSide.x * otherSide.x + otherSide.y * otherSide.y + otherSide.z * otherSide.z);
                if (otherLength > 0.0f) {
                    Vec3 direction = otherSide * (1.0f / otherLength);
                    float drop = -friction * otherPush * other->inverseMass * _g_Game->frameTime;
                    other->velocity -= otherSide;
                    if (drop < otherLength)
                        other->velocity += direction * (otherLength - drop);
                }
            }
        }
    }
    return result;
}

}

// 0x8007B08C
CBasicPhysics::CBasicPhysics() {
    friction = 0.0f;
    elasticity = 0.0f;
    ResetMass();
    maxSpeed = 100.0f;
    velocity.Zero();
    unknown40.Zero();
    force.Zero();
}

extern "C" {
// 0x8007B0F4
void SetMass__13CBasicPhysicsFf(CBasicPhysics* self, float value) {
    if (value >= 1e30f) {
        self->mass = 1e30f;
        self->inverseMass = 0.0f;
    } else if (value <= 0.0f) {
        self->mass = 0.0f;
        self->inverseMass = 1e30f;
    } else {
        self->mass = value;
        self->inverseMass = 1.0f / value;
    }
}

// 0x8007B154: IsProperty
int IsProperty__13CBasicPhysicsFRC15CTextFileParser(CTextFileParser* parser) { return FindProperty__15CTextFileParserFPC9CProperty(parser, m_MemberProperties__13CBasicPhysics) != 0; }

// 0x8007B18C
void CorrectSpeed__13CBasicPhysicsFv(CBasicPhysics* self) {
    Vec3& velocity = self->velocity;
    float limit = self->maxSpeed;
    float squared = velocity.x * velocity.x + velocity.y * velocity.y + velocity.z * velocity.z;
    if (squared > limit * limit)
        velocity *= limit / x_sqrt__Ff(squared);
}
}
