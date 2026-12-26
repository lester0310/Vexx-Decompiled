// INFERRED: the file name, from the class.
#include "game/Q_Collision.hpp"

// Strings of the inline functions in x_debug.hpp, not used in this build
extern "C" {
extern const char lbl_8026E2BC[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_8026E2E8[] = "OS HALTED in DebugHalt()\n";
}

class CLevel;
class CActor;

extern "C" {
void ListCollidingActors__6CLevelCFR22CQuickVector_P6CActor_RCQ212Intersection4CBoxi(const void* level, void* actors, const void* box, int mask);
const float& minFloat(const float& a, const float& b) __asm__("min_f___5x_stdFRCfRCf");
}

struct ActorArray
{
    void* begin;
    void* end;
    void Clear() { end = begin; }
};

class CCollisionSubspace
{
public:
    void SetActors(const CLevel& level, int mask);

    vector3 m_Min; // 0x00
    vector3 m_Max; // 0x0C
    ActorArray m_Actors; // 0x18
};

void CCollisionSubspace::SetActors(const CLevel& level, int mask)
{
    m_Actors.Clear();
    ListCollidingActors__6CLevelCFR22CQuickVector_P6CActor_RCQ212Intersection4CBoxi(&level, &m_Actors, this, mask);
}

struct CylinderShape
{
    char part[56]; // CCollisionPart
    vector3 size; // 56: full width, height and depth
};

// CCylinderCollisionPart::SignedDistanceToBoundary: distance from a local point to an upright
// cylinder (negative inside). Shapes whose width and depth differ are not cylinders and give 0.
extern "C" float SignedDistanceToBoundary__22CCylinderCollisionPartCFRC7vector3(const CylinderShape* self, const vector3& point)
{
    float distance;
    const vector3& size = self->size;
    if (size.X == size.Z) {
        float radius = size.X * 0.5f;
        distance = point.X * point.X + point.Z * point.Z;
        float above = point.Y - size.Y * 0.5f;
        float below = -point.Y - size.Y * 0.5f;
        float outside = x_sqrt(distance) - radius;
        if (outside <= 0.0f) {
            if (above >= 0.0f)
                distance = minFloat(above, -outside);
            else if (below >= 0.0f)
                distance = minFloat(below, -outside);
            else
                distance = -minFloat(minFloat(-above, -below), -outside);
        } else if (above >= 0.0f) {
            distance = x_sqrt(above * above + outside * outside);
        } else if (below >= 0.0f) {
            distance = x_sqrt(below * below + outside * outside);
        } else {
            distance = outside;
        }
    } else {
        distance = 0.0f;
    }
    return distance;
}
