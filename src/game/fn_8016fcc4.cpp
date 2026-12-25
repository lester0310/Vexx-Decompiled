// Vexx (GJXP51) - fn_8016fcc4
// Address: 0x8016FCC4 - 0x8017019C (size 0x4D8)
// Symbol: UnderwaterSwimAdvance__13CPlayerObjectFR6CActorf
//
// PS2 name: CPlayerObject::UnderwaterSwimAdvance(CActor&, float) (medium)
// Built with -mps-float. Owns .rodata 0x8027A234-0x8027A25C, so the float constants must stay literals.
// Member names are descriptive.

#include "game/player.hpp"

extern "C" {
extern const float lbl_8026D6B8; // length of a tick

float x_ModAngle2__Ff(float);
void fn_80117474(float& value, int ticks, float from, float to, float rate); // blends an angle
bool fn_80196C74(CPlayerObject*);  // out of the water
}

// Maps a stick axis from -1..1 to low..high.
static inline float FromStick(float low, float high, float v) { return (high - low) * ((v + 1.0f) * 0.5f) + low; }

static inline radian3 Rotations(const CActor* actor) {
    if (actor->m_rotation.m_isQuaternion) {
        return CSchizoRotation::BuildAngles(actor->m_rotation.m_quaternion);
    }
    return actor->m_rotation.m_angles;
}

static inline void BlendPitch(CPlayerObject* self, float pitch, float dt) {
        radian3 rotations = Rotations(self);
        float current = rotations.x;
        float x = current;
        bool suited = self->m_powerup == 3;
        float low = self->m_parameters.fUnderwaterPitchBlend;
        if (suited) {
            low = self->m_parameters.fPowerupUnderwaterPitchBlend;
        }
        float high = self->m_parameters.fUnderwaterMaxPitchBlend;
        if (suited) {
            high = self->m_parameters.fPowerupUnderwaterMaxPitchBlend;
        }
        float range = high - low;
        range = low + range * self->SwimForceScale();
        fn_80117474(x, (int)(dt / lbl_8026D6B8), current, pitch, range);
        rotations.x = x;
        self->SetRotations(rotations);
}

static inline float Abs(float v) { return v < 0.0f ? -v : v; }

static inline void ApplyTurn(CPlayerObject* self, float limit) {
    if (self->m_yawStep != 0.0f) {
        radian3 rotations = Rotations(self);
        float yaw = rotations.y;
        float turn = x_ModAngle2__Ff(self->m_yawStep);
        self->m_yawStep = turn;
        if (limit != 0.0f) {
            if (Abs(turn) > limit) {
                if (turn < 0.0f) {
                    limit = -limit;
                }
                self->m_yawStep = turn - limit;
                yaw += limit;
            } else {
                yaw += turn;
                self->m_yawStep = 0.0f;
            }
        } else {
            yaw += turn;
        }
        rotations.y = yaw;
        self->SetRotations(rotations);
    }
}

static inline float ToRadians(float degrees) { return degrees * 0.017453292f; }

static inline void AddForce(CBasicPhysics* physics, const vector3& force) { physics->m_force += force; }

static inline bool HasNoAnimation(const CActor* actor) { return actor->m_mode.Get() == 0; }

static inline int ModeOf(const CActor* actor) { return actor->m_mode.Get() ? actor->m_mode->m_current : 0; }

static inline int PreviousMode(const CActor* actor) { return HasNoAnimation(actor) ? 0 : actor->m_mode->m_previous; }

static inline float ModeTime(const CActor* actor) { return !HasNoAnimation(actor) ? actor->m_mode->m_time : 0.0f; }

// Per-frame update while swimming under water: pitches with the stick, picks the matching animation,
// turns, banks and pushes the player forward, and leaves the water at the surface.
void CPlayerObject::UnderwaterSwimAdvance(CActor& actor, float dt) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    if (PreviousMode(self) == 92 && ModeTime(self) < 0.02f) {
        radian3 rotations = Rotations(self);
        rotations.x = -1.3962634f;
        self->SetRotations(rotations);
    }
    float pitch = ToRadians(FromStick(-80.0f, 80.0f, self->m_stickY));
    BlendPitch(self, pitch, dt);
    if (Abs(pitch) < 0.1f) {
        int mode = self->m_powerup == 3 ? 216 : 66;
        if (ModeOf(self) != mode) {
            self->SetMode(mode);
            return;
        }
    } else if (pitch < 0.0f) {
        int mode = self->m_powerup == 3 ? 218 : 67;
        if (ModeOf(self) != mode) {
            self->SetMode(mode);
            return;
        }
    } else {
        int mode = self->m_powerup == 3 ? 217 : 68;
        if (ModeOf(self) != mode) {
            self->SetMode(mode);
            return;
        }
    }
    float rate = self->SwimmingTurnRate();
    if (self->m_stickX != 0.0f) {
        self->m_yawStep = ToRadians(rate) * -self->m_stickX * dt;
    } else {
        self->m_yawStep = 0.0f;
    }
    ApplyTurn(self, 0.0f);
    self->Bank(self->m_parameters.fUnderwaterTurnMaxBank, 0.03f, dt);
    self->UpdateSwimForce();
    if (self->unknown3236 != 0.0f) {
        CBasicPhysics* physics = self->m_physics;
        AddForce(physics, self->ForwardInWorld() * self->unknown3236);
    } else {
        int mode = self->m_powerup == 3 ? 219 : 65;
        self->SetMode(mode);
    }
    if (fn_80196C74(self)) {
        if (self->m_powerup == 3) {
            self->unknown3144 = 1;
            self->SetMode(70);
        } else {
            self->SetMode(63);
        }
    } else {
        self->GoFromSwimmingToStanding();
    }
}
