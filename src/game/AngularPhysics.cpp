// Vexx (GJXP51) - tumbling_physics
// INFERRED: the file name, from the class.
// Address: 0x80129BD0 - 0x8012A600, 7 functions.

// Nothing reads this one.
extern "C" {
extern const float lbl_8026F340 = 0.0f;
}

struct AngularVec {
    float x, y, z;
    void Zero() { x = y = z = 0.0f; }
};

struct AngularPhysics {
    float field0;
    AngularVec inertia, maxVelocity, friction, spring, field34;
    AngularVec velocity, force, minAngle, maxAngle, bounce;
};

struct CProperty {
    const char* name;
    int type;
    int offset;
    const float* scale;
};

extern "C" {
extern int GetProperty__15CTextFileParserFPvPC9CProperty(void*, void*, const CProperty*);
extern int FindProperty__15CTextFileParserFPC9CProperty(void*, const CProperty*);
extern float x_ModAngle2__Ff(float);
extern void CorrectSpeed__15CAngularPhysicsFv(AngularPhysics*);

// 0x80129BD0 (192 bytes): __ct__15CAngularPhysicsFv — CAngularPhysics constructor: clear the vectors.
AngularPhysics* __ct__15CAngularPhysicsFv(AngularPhysics* self) {
    self->inertia.Zero();
    self->maxVelocity.Zero();
    self->friction.Zero();
    self->spring.Zero();
    self->field34.Zero();
    self->velocity.Zero();
    self->force.Zero();
    self->minAngle.Zero();
    self->maxAngle.Zero();
    self->bounce.Zero();
    return self;
}
}

static inline int IsMovable(float inertia) { return inertia > 0.0f && inertia < 1e+30f; }

static inline float AngleMin(float a, float b) { return a <= b ? a : b; }

static inline float AngleMax(float a, float b) { return a >= b ? a : b; }

static inline void BounceAxis(float& velocity, const float& bounce, float past, float inside) {
    if (!(past >= 0.0f)) {
        float depth = -past;
        if (inside < 0.0f) inside = -inside;
        if (!(depth >= inside)) velocity = -velocity * bounce;
    }
}

static inline bool IsMovableAxis(float inertia) { return inertia > 0.0f && inertia < 1e+30f; }

extern "C" {
// 0x80129C90 (1792 bytes): Update__15CAngularPhysicsFRC7radian3f — CAngularPhysics::Update: apply spring force,
// friction and angle limits to each axis, then clear the forces and clamp.
void Update__15CAngularPhysicsFRC7radian3f(AngularPhysics* self, const AngularVec* angles, float dt) {
    const float springDamping = 0.8f, velocityDamping = 0.98f;
    if (IsMovable(self->inertia.x)) {
        float angle = angles->x;
        while (angle >= 3.1415927f) angle -= 6.2831855f;
        if (self->spring.x > 0.0f && angle != 0.0f) {
            self->force.x += -self->spring.x * angle * dt;
        } else if (self->force.x == 0.0f && self->spring.x < 0.0f && angle != 0.0f) {
            float push = self->spring.x * angle;
            self->force.x += push * dt;
            if (push * self->velocity.x <= 0.0f) {
                self->force.x *= springDamping;
                self->velocity.x *= velocityDamping;
            }
        }
        float inverse = 1.0f / self->inertia.x;
        self->velocity.x += self->force.x * inverse;
        if (self->friction.x > 0.0f) {
            float drag = self->friction.x * dt * inverse;
            if (self->velocity.x < 0.0f) self->velocity.x = AngleMin(self->velocity.x + drag, 0.0f);
            else self->velocity.x = AngleMax(self->velocity.x - drag, 0.0f);
        }
        float zero = 0.0f;
        if (self->minAngle.x != zero || self->maxAngle.x != zero) {
            if (self->velocity.x < zero) {
            BounceAxis(self->velocity.x, self->bounce.x, x_ModAngle2__Ff(angle - x_ModAngle2__Ff(-self->minAngle.x)), x_ModAngle2__Ff(angle - x_ModAngle2__Ff(self->maxAngle.x)));
            } else if (self->velocity.x > zero) {
            BounceAxis(self->velocity.x, self->bounce.x, x_ModAngle2__Ff(x_ModAngle2__Ff(self->maxAngle.x) - angle), x_ModAngle2__Ff(x_ModAngle2__Ff(-self->minAngle.x) - angle));
            }
        }
    }
    if (IsMovable(self->inertia.y)) {
        float angle = angles->y;
        while (angle >= 3.1415927f) angle -= 6.2831855f;
        if (self->spring.y > 0.0f && angle != 0.0f) {
            self->force.y += -self->spring.y * angle * dt;
        } else if (self->force.y == 0.0f && self->spring.y < 0.0f && angle != 0.0f) {
            float push = self->spring.y * angle;
            self->force.y += push * dt;
            if (push * self->velocity.y <= 0.0f) {
                self->force.y *= springDamping;
                self->velocity.y *= velocityDamping;
            }
        }
        float inverse = 1.0f / self->inertia.y;
        self->velocity.y += self->force.y * inverse;
        if (self->friction.y > 0.0f) {
            float drag = self->friction.y * dt * inverse;
            if (self->velocity.y < 0.0f) self->velocity.y = AngleMin(self->velocity.y + drag, 0.0f);
            else self->velocity.y = AngleMax(self->velocity.y - drag, 0.0f);
        }
        float zero = 0.0f;
        if (self->minAngle.y != zero || self->maxAngle.y != zero) {
            if (self->velocity.y < zero) {
            BounceAxis(self->velocity.y, self->bounce.y, x_ModAngle2__Ff(angle - x_ModAngle2__Ff(-self->minAngle.y)), x_ModAngle2__Ff(angle - x_ModAngle2__Ff(self->maxAngle.y)));
            } else if (self->velocity.y > zero) {
            BounceAxis(self->velocity.y, self->bounce.y, x_ModAngle2__Ff(x_ModAngle2__Ff(self->maxAngle.y) - angle), x_ModAngle2__Ff(x_ModAngle2__Ff(-self->minAngle.y) - angle));
            }
        }
    }
    if (IsMovable(self->inertia.z)) {
        float angle = angles->z;
        while (angle >= 3.1415927f) angle -= 6.2831855f;
        if (self->spring.z > 0.0f && angle != 0.0f) {
            self->force.z += -self->spring.z * angle * dt;
        } else if (self->force.z == 0.0f && self->spring.z < 0.0f && angle != 0.0f) {
            float push = self->spring.z * angle;
            self->force.z += push * dt;
            if (push * self->velocity.z <= 0.0f) {
                self->force.z *= springDamping;
                self->velocity.z *= velocityDamping;
            }
        }
        float inverse = 1.0f / self->inertia.z;
        self->velocity.z += self->force.z * inverse;
        if (self->friction.z > 0.0f) {
            float drag = self->friction.z * dt * inverse;
            if (self->velocity.z < 0.0f) self->velocity.z = AngleMin(self->velocity.z + drag, 0.0f);
            else self->velocity.z = AngleMax(self->velocity.z - drag, 0.0f);
        }
        float zero = 0.0f;
        if (self->minAngle.z != zero || self->maxAngle.z != zero) {
            if (self->velocity.z < zero) {
            BounceAxis(self->velocity.z, self->bounce.z, x_ModAngle2__Ff(angle - x_ModAngle2__Ff(-self->minAngle.z)), x_ModAngle2__Ff(angle - x_ModAngle2__Ff(self->maxAngle.z)));
            } else if (self->velocity.z > zero) {
            BounceAxis(self->velocity.z, self->bounce.z, x_ModAngle2__Ff(x_ModAngle2__Ff(self->maxAngle.z) - angle), x_ModAngle2__Ff(x_ModAngle2__Ff(-self->minAngle.z) - angle));
            }
        }
    }
    AngularVec& force = self->force;
    force.x = force.y = force.z = 0.0f;
    CorrectSpeed__15CAngularPhysicsFv(self);
}
}

static const float degreesToRadians = 0.017453292f;
static const float springScale = 636.61975f;
static const float inertiaScale = 1e+03f;

// Property names, type (13 = float), field offset and unit scale.
extern const CProperty m_MemberProperties__15CAngularPhysics[] = {
    {"SpinIX", 13, 0x4, &inertiaScale},  // inertia.x
    {"SpinMaxSX", 13, 0x10, &degreesToRadians},  // maxVelocity.x
    {"SpinFTX", 13, 0x1c, &inertiaScale},  // friction.x
    {"SpinSTX", 13, 0x28, &springScale},  // spring.x
    {"SpinMinX", 13, 0x58, &degreesToRadians},  // minAngle.x
    {"SpinMaxX", 13, 0x64, &degreesToRadians},  // maxAngle.x
    {"SpinCEX", 13, 0x70, 0},  // bounce.x
    {"SpinIY", 13, 0x8, &inertiaScale},  // inertia.y
    {"SpinMaxSY", 13, 0x14, &degreesToRadians},  // maxVelocity.y
    {"SpinFTY", 13, 0x20, &inertiaScale},  // friction.y
    {"SpinSTY", 13, 0x2c, &springScale},  // spring.y
    {"SpinMinY", 13, 0x5c, &degreesToRadians},  // minAngle.y
    {"SpinMaxY", 13, 0x68, &degreesToRadians},  // maxAngle.y
    {"SpinCEY", 13, 0x74, 0},  // bounce.y
    {"SpinIZ", 13, 0xc, &inertiaScale},  // inertia.z
    {"SpinMaxSZ", 13, 0x18, &degreesToRadians},  // maxVelocity.z
    {"SpinFTZ", 13, 0x24, &inertiaScale},  // friction.z
    {"SpinSTZ", 13, 0x30, &springScale},  // spring.z
    {"SpinMinZ", 13, 0x60, &degreesToRadians},  // minAngle.z
    {"SpinMaxZ", 13, 0x6c, &degreesToRadians},  // maxAngle.z
    {"SpinCEZ", 13, 0x78, 0},  // bounce.z
    {0, 0, 0, 0},
};

extern "C" {
// 0x8012A390 (184 bytes): CorrectSpeed__15CAngularPhysicsFv — limit each velocity to its maximum; an axis
// without a positive maximum is not limited.
void CorrectSpeed__15CAngularPhysicsFv(AngularPhysics* self) {
    if (!(self->maxVelocity.x <= 0.0f)) {
        if (self->velocity.x > self->maxVelocity.x) {
            self->velocity.x = self->maxVelocity.x;
        } else if (self->velocity.x < -self->maxVelocity.x) {
            self->velocity.x = -self->maxVelocity.x;
        }
    }
    if (!(self->maxVelocity.y <= 0.0f)) {
        if (self->velocity.y > self->maxVelocity.y) {
            self->velocity.y = self->maxVelocity.y;
        } else if (self->velocity.y < -self->maxVelocity.y) {
            self->velocity.y = -self->maxVelocity.y;
        }
    }
    if (!(self->maxVelocity.z <= 0.0f)) {
        if (self->velocity.z > self->maxVelocity.z) {
            self->velocity.z = self->maxVelocity.z;
        } else if (self->velocity.z < -self->maxVelocity.z) {
            self->velocity.z = -self->maxVelocity.z;
        }
    }
}

// 0x8012A448 (56 bytes): IsProperty__15CAngularPhysicsFRC15CTextFileParser — IsProperty: is this one of the angular
// physics properties?
int IsProperty__15CAngularPhysicsFRC15CTextFileParser(void* self, void* parser) {
    return FindProperty__15CTextFileParserFPC9CProperty(self, m_MemberProperties__15CAngularPhysics) != 0;
}

// 0x8012A480 (172 bytes): IsEmpty__15CAngularPhysicsCFv — true if no axis can move.
int IsEmpty__15CAngularPhysicsCFv(AngularPhysics* self) {
    int any = 0;
    if (IsMovableAxis(self->inertia.x) || IsMovableAxis(self->inertia.y) || IsMovableAxis(self->inertia.z)) {
        any = 1;
    }
    return any ^ 1;
}

// 0x8012A52C (172 bytes): ParseProperty__15CAngularPhysicsFR15CTextFileParser — parse one property; a maximum velocity that
// is not positive becomes one full turn.
int ParseProperty__15CAngularPhysicsFR15CTextFileParser(AngularPhysics* self, void* parser) {
    int result = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, m_MemberProperties__15CAngularPhysics) != 0) {
        result = 1;
        if (self->maxVelocity.x <= 0.0f) self->maxVelocity.x = 6.2831855f;
        if (self->maxVelocity.y <= 0.0f) self->maxVelocity.y = 6.2831855f;
        if (self->maxVelocity.z <= 0.0f) self->maxVelocity.z = 6.2831855f;
    }
    return result;
}

struct TumblingPhysics {
    float w;
    float x, y, z;
};

// 0x8012A5D8 (40 bytes): __ct__16CTumblingPhysicsFv — identity rotation.
void* __ct__16CTumblingPhysicsFv(TumblingPhysics* self) {
    self->w = 1.0f;
    self->x = 0.0f;
    self->y = 0.0f;
    self->z = 0.0f;
    return self;
}
}
