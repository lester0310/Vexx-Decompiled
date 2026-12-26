// Vexx (GJXP51) - CTracker: flies in waves to the actor that made it
// INFERRED: the file name, from the class.
// Range: 0x801E610C - 0x801E65D8.
#include "game/creature_helper_types.hpp"

// Strings of the inline functions in x_debug.hpp, not used in this build
extern const char lbl_80287028[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_80287054[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_80287070[] = "Filename not saved in release builds.";
extern const char lbl_80287098[] = "";

extern "C" {
// The method table that the compiler makes in this file. The maker has the constructor written out: a constructor in the class leaves a copy of
// itself here, which the original linker removed.
extern const void* const kTable[] __asm__("_vt.8CTracker");
extern const CProperty lbl_8028709C[];  // the property table: an empty one
extern const float lbl_802870F0;

extern const float lbl_802870AC, lbl_802870B0, lbl_802870B4, lbl_802870B8;
extern const float lbl_802870BC, lbl_802870C0, lbl_802870C4;
float x_ModAngle__Ff(float);
}

void CTracker::Update(float time) {
    CActor* target = m_associates.Get() ? m_associates->m_fingered.Get() : 0;
    m_angle = x_ModAngle__Ff(m_angle + time * lbl_802870AC);
    vector3 direction, adjusted;

    // Turns the speed to the target before the wave.
    if (target) {
        const vector3& velocity = *CurrentVelocity();
        float speed = x_sqrt__Ff(dot(velocity, velocity));
        const vector3& destination = target->m_position;
        const vector3& position = m_position;
        vector3& heading = direction;
        float dx = destination.x - position.x;
        float dy = destination.y - position.y;
        float dz = destination.z - position.z;
        direction.x = dx;
        direction.y = dy;
        direction.z = dz;
        direction.y += lbl_802870B0;
        float square = dot(heading, heading);
        int valid = square >= lbl_802870B4;
        if (valid) {
            float scale = x_1oversqrt__Ff(square);
            heading.x *= scale;
            heading.y *= scale;
            heading.z *= scale;
        }
        if (!m_physics)
            AddPhysics();
        float vx = heading.x * speed;
        float vy = heading.y * speed;
        float vz = heading.z * speed;
        adjusted.x = vx;
        adjusted.y = vy;
        adjusted.z = vz;
        m_physics->m_velocity = adjusted;
    }
    direction = Velocity(this);
    direction.y = lbl_802870B8;
    if (NormalizeWith<lbl_802870BC, lbl_802870C0>(direction)) {
        vector3 up, side, offset, vertical, lateral;
        vector3& verticalAxis = up;
        verticalAxis.x = lbl_802870B8;
        verticalAxis.y = lbl_802870C4;
        verticalAxis.z = lbl_802870B8;
        vector3& forward = direction;
        float sideX = forward.y * up.z - forward.z * up.y;
        float sideY = forward.z * up.x - forward.x * up.z;
        float sideZ = forward.x * up.y - forward.y * up.x;
        side.x = sideX;
        side.y = sideY;
        side.z = sideZ;
        float sine, cosine;
        x_sincos__FfRfRf(m_angle, sine, cosine);
        float height = (cosine + cosine) * time;
        float width = sine * time;
        vertical.x = up.x * height;
        vertical.y = up.y * height;
        vertical.z = up.z * height;
        lateral.x = side.x * width;
        lateral.y = side.y * width;
        lateral.z = side.z * width;
        offset.x = vertical.x + lateral.x;
        offset.y = vertical.y + lateral.y;
        offset.z = vertical.z + lateral.z;
        vector3& movement = m_movement;
        movement.x += offset.x;
        movement.y += offset.y;
        movement.z += offset.z;
    }
    CActor::Update(time);
}

CTracker::~CTracker() {}

// Port: use `return new CTracker(name, className, geometryFileName);` with the constructor : CActor(name, className, geometryFileName) { Initialize(); }
CActor* CTracker::Make(const char* name, const char* className, const char* geometryFileName) {
    CTracker* self = static_cast<CTracker*>(operator new(sizeof(CTracker)));
    __ct__6CActorFPCcPCcPCc_800BA2D4(self, name, className, geometryFileName);
    SetMethodTable(self, kTable);
    self->Initialize();
    return self;
}

void CTracker::Initialize() { m_angle = lbl_802870F0; }

int CTracker::ParseProperty(CTextFileParser& parser) { return ParseOwnOrActorProperty(this, parser, lbl_8028709C); }

// The constants of this file
extern "C" {
extern const CProperty lbl_8028709C[] = {
    {0, 0, 0, 0},
};
extern const float lbl_802870AC = 12.566371f;
extern const float lbl_802870B0 = 0.3f;
extern const float lbl_802870B4 = 1e-25f;
extern const float lbl_802870B8 = 0.0f;
extern const float lbl_802870BC = 1e-07f;
extern const float lbl_802870C0 = 1000000.0f;
extern const float lbl_802870C4 = 1.0f;
extern const char lbl_802870C8[] = "Blocking on an async load for CRC=%x.\n";
extern const float lbl_802870F0 = 0.0f;
}
