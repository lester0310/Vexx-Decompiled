// Vexx (GJXP51) - tumbling_physics
// Address: 0x80129BD0 - 0x8012A600, 7 functions.

extern "C" {
extern int GetProperty__15CTextFileParserFPvPC9CProperty(void*, void*, void*);
extern const float lbl_8026F344;

// 0x80129BD0 (192 bytes): fn_80129BD0 — initialize 10 vec3 members at
// self+0x4..0x70 to lbl_8026F344 and return self.
void* fn_80129BD0(void* self) {
    float z = lbl_8026F344;
    char* p = (char*)self;
    float* v0 = (float*)(p + 0x04); v0[2] = z; v0[1] = z; v0[0] = z;
    float* v1 = (float*)(p + 0x10); v1[2] = z; v1[1] = z; v1[0] = z;
    float* v2 = (float*)(p + 0x1c); v2[2] = z; v2[1] = z; v2[0] = z;
    float* v3 = (float*)(p + 0x28); v3[2] = z; v3[1] = z; v3[0] = z;
    float* v4 = (float*)(p + 0x34); v4[2] = z; v4[1] = z; v4[0] = z;
    float* v5 = (float*)(p + 0x40); v5[2] = z; v5[1] = z; v5[0] = z;
    float* v6 = (float*)(p + 0x4c); v6[2] = z; v6[1] = z; v6[0] = z;
    float* v7 = (float*)(p + 0x58); v7[2] = z; v7[1] = z; v7[0] = z;
    float* v8 = (float*)(p + 0x64); v8[2] = z; v8[1] = z; v8[0] = z;
    float* v9 = (float*)(p + 0x70); v9[2] = z; v9[1] = z; v9[0] = z;
    return self;
}
extern float x_ModAngle2__Ff(float);
extern void fn_8012A390(void*);
}

struct AngularVec {
    float x, y, z;
};

struct AngularPhysics {
    float field0;
    AngularVec inertia, maxVelocity, friction, spring, field34;
    AngularVec velocity, force, minAngle, maxAngle, bounce;
};

static inline int IsMovable(float inertia) { return inertia > 0.0f && inertia < 1e+30f; }

static inline float AngleMin(float a, float b) { return a <= b ? a : b; }

static inline float AngleMax(float a, float b) { return a >= b ? a : b; }

extern "C" {
// 0x80129C90 (1792 bytes): fn_80129C90 — CAngularPhysics::Update: apply spring force,
// friction and angle limits to each axis, then clear the forces and clamp.
void fn_80129C90(AngularPhysics* self, const AngularVec* angles, float dt) {
    if (IsMovable(self->inertia.x)) {
        float angle = angles->x;
        while (angle >= 3.1415927f) angle -= 6.2831855f;
        if (self->spring.x > 0.0f && angle != 0.0f) {
            self->force.x += -self->spring.x * angle * dt;
        } else if (self->force.x == 0.0f && self->spring.x < 0.0f && angle != 0.0f) {
            float push = self->spring.x * angle;
            self->force.x += push * dt;
            if (push * self->velocity.x <= 0.0f) {
                self->force.x *= 0.8f;
                self->velocity.x *= 0.98f;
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
            float past, inside;
            if (self->velocity.x < zero) {
                past = x_ModAngle2__Ff(angle - x_ModAngle2__Ff(-self->minAngle.x));
                inside = angle - x_ModAngle2__Ff(self->maxAngle.x);
            } else if (self->velocity.x > zero) {
                past = x_ModAngle2__Ff(x_ModAngle2__Ff(self->maxAngle.x) - angle);
                inside = x_ModAngle2__Ff(-self->minAngle.x) - angle;
            } else {
                goto next_x;
            }
            inside = x_ModAngle2__Ff(inside);
            if (!(past >= zero)) {
                float depth = -past;
                if (inside < zero) inside = -inside;
                if (!(depth >= inside)) self->velocity.x = -self->velocity.x * self->bounce.x;
            }
next_x:;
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
                self->force.y *= 0.8f;
                self->velocity.y *= 0.98f;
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
            float past, inside;
            if (self->velocity.y < zero) {
                past = x_ModAngle2__Ff(angle - x_ModAngle2__Ff(-self->minAngle.y));
                inside = angle - x_ModAngle2__Ff(self->maxAngle.y);
            } else if (self->velocity.y > zero) {
                past = x_ModAngle2__Ff(x_ModAngle2__Ff(self->maxAngle.y) - angle);
                inside = x_ModAngle2__Ff(-self->minAngle.y) - angle;
            } else {
                goto next_y;
            }
            inside = x_ModAngle2__Ff(inside);
            if (!(past >= zero)) {
                float depth = -past;
                if (inside < zero) inside = -inside;
                if (!(depth >= inside)) self->velocity.y = -self->velocity.y * self->bounce.y;
            }
next_y:;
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
                self->force.z *= 0.8f;
                self->velocity.z *= 0.98f;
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
            float past, inside;
            if (self->velocity.z < zero) {
                past = x_ModAngle2__Ff(angle - x_ModAngle2__Ff(-self->minAngle.z));
                inside = angle - x_ModAngle2__Ff(self->maxAngle.z);
            } else if (self->velocity.z > zero) {
                past = x_ModAngle2__Ff(x_ModAngle2__Ff(self->maxAngle.z) - angle);
                inside = x_ModAngle2__Ff(-self->minAngle.z) - angle;
            } else {
                goto next_z;
            }
            inside = x_ModAngle2__Ff(inside);
            if (!(past >= zero)) {
                float depth = -past;
                if (inside < zero) inside = -inside;
                if (!(depth >= inside)) self->velocity.z = -self->velocity.z * self->bounce.z;
            }
next_z:;
        }
    }
    AngularVec& force = self->force;
    force.x = force.y = force.z = 0.0f;
    fn_8012A390(self);
}
extern float lbl_8026F590;

// 0x8012A390 (184 bytes): fn_8012A390 — clamp self->f[16..18] to [-lim, +lim]
// Skip an axis when its limit at self->f[4..6] compares <= lbl_8026F590.
void fn_8012A390(void* self) {
    float* f = (float*)self;
    if (!(f[4] <= *(volatile float*)&lbl_8026F590)) {
        if (f[16] > f[4]) {
            f[16] = f[4];
        } else if (f[16] < -f[4]) {
            f[16] = -f[4];
        }
    }
    if (!(f[5] <= *(volatile float*)&lbl_8026F590)) {
        if (f[17] > f[5]) {
            f[17] = f[5];
        } else if (f[17] < -f[5]) {
            f[17] = -f[5];
        }
    }
    if (!(f[6] <= *(volatile float*)&lbl_8026F590)) {
        if (f[18] > f[6]) {
            f[18] = f[6];
        } else if (f[18] < -f[6]) {
            f[18] = -f[6];
        }
    }
}
extern int fn_800B8098(void*, void*);
extern int lbl_8026F430[];

// 0x8012A448 (56 bytes): fn_8012A448 — IsProperty: dispatches through
// fn_800B8098 with the AngularPhysics property-table label; bool result via
// cmpwi/li/bne/li.
int fn_8012A448(void* self, void* parser) {
    return fn_800B8098(self, lbl_8026F430) != 0;
}
extern float lbl_8026F594;
extern float lbl_8026F598;
extern float lbl_8026F59C;
extern float lbl_8026F5A0;

static inline bool angular_in_range(float v) {
    return v > lbl_8026F594 && v < lbl_8026F598;
}

// 0x8012A480 (172 bytes): fn_8012A480 — return 1 if none of self->f[1..3] are
// strictly inside (lbl_8026F594, lbl_8026F598).
int fn_8012A480(void* self) {
    float* f = (float*)self;
    int any = 0;
    if (angular_in_range(f[1]) || angular_in_range(f[2]) || angular_in_range(f[3])) {
        any = 1;
    }
    return any ^ 1;
}

// 0x8012A52C (172 bytes): fn_8012A52C — parse AngularPhysics property; if
// matched, clamp self->f[4..6] <= lbl_8026F59C to lbl_8026F5A0.
int fn_8012A52C(void* self, void* parser) {
    int result = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, lbl_8026F430) != 0) {
        float thresh = lbl_8026F59C;
        result = 1;
        if (*(float*)((char*)self + 16) <= thresh) {
            *(float*)((char*)self + 16) = lbl_8026F5A0;
        }
        if (*(float*)((char*)self + 20) <= thresh) {
            *(float*)((char*)self + 20) = lbl_8026F5A0;
        }
        if (*(float*)((char*)self + 24) <= thresh) {
            *(float*)((char*)self + 24) = lbl_8026F5A0;
        }
    }
    return result;
}
extern const float lbl_8026F5A4;
extern const float lbl_8026F5A8;

// 0x8012A5D8 (40 bytes): __ct__16CTumblingPhysicsFv
void* __ct__16CTumblingPhysicsFv(void* self) {
    float* f = (float*)self;
    f[0] = lbl_8026F5A4;
    f[1] = lbl_8026F5A8;
    f[2] = lbl_8026F5A8;
    f[3] = lbl_8026F5A8;
    return self;
}
}
