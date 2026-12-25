// Vexx (GJXP51) - fn_801777d0
// Address: 0x801777D0 - 0x80177D00 (size 0x530)
// Symbol: UpdateFPCameraPosition__13CPlayerObjectFv
//
// PS2 name: CPlayerObject::UpdateFPCameraPosition (medium)
// Built with -mps-float. Owns .rodata 0x8027A52C-0x8027A550, so the float constants must stay literals.
// Member names are descriptive.

extern "C" void x_sincos__FfRfRf(float angle, float& s, float& c);

struct vector3 {
    float x, y, z;

    vector3() {}
    vector3(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}
    void Set(float x_, float y_, float z_) {
        x = x_;
        y = y_;
        z = z_;
    }
    vector3& operator+=(const vector3& v) {
        x += v.x;
        y += v.y;
        z += v.z;
        return *this;
    }
    vector3& operator-=(const vector3& v) {
        x -= v.x;
        y -= v.y;
        z -= v.z;
        return *this;
    }
    void RotateX(float angle) {
        float s, c;
        x_sincos__FfRfRf(angle, s, c);
        float newY = c * y - s * z;
        z = c * z + s * y;
        y = newY;
    }
    void RotateY(float angle) {
        float s, c;
        x_sincos__FfRfRf(angle, s, c);
        float newX = c * x + s * z;
        z = c * z - s * x;
        x = newX;
    }
};

struct CActor;
struct CLevel;
struct CPlayerObject;

struct CCollision {
    char pad0[104];
};

struct CAnimation {
    int m_mode; // 0
};

struct safe_ptr {
    CActor* m_actor;
};

extern "C" {
CActor* __opP6CActor__Ct8safe_ptr1Z6CActor(const safe_ptr*);
int FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(
    CLevel*, CCollision&, const CActor*, int, const vector3& from, const vector3& move, float radius);
void* FluidRegionContaining__6CLevelCFRC7vector3(CLevel*, const vector3&);
vector3 LinearVector3Blend__FRC7vector3RC7vector3fi(const vector3& from, const vector3& to, float t, int); // LinearVector3Blend
}

struct CGround {
    int m_0;
    safe_ptr m_actor; // 4

    CActor* Actor() const { return __opP6CActor__Ct8safe_ptr1Z6CActor(&m_actor); }
};

struct CActor {
    char pad0[52];
    unsigned int m_flags;    // 52
    char pad38[72 - 56];
    vector3 m_position;      // 72
    char pad54[88 - 84];
    CLevel* m_level;        // 88
    char pad5C[196 - 92];
    vector3 m_lastPosition;  // 196
    char padD0[324 - 208];
    CAnimation* m_animation; // 324
    char pad148[520 - 328];
    CGround* m_ground;       // 520

    const vector3& Position() const { return m_position; }
    int Mode() const { return m_animation ? m_animation->m_mode : 0; }
    bool HasFlag(unsigned int f) const {
        bool set = true;
        if (!(m_flags & f)) {
            set = false;
        }
        return set;
    }
    bool IsFixed() const { return HasFlag(2); }
    CActor* GroundActor() const { return m_ground ? m_ground->Actor() : 0; }
};

struct CPlayerObject : CActor {
    char pad20C[3036 - 524];
    int m_crouching;           // 3036
    char padBE0[3416 - 3040];
    float m_cameraYaw;         // 3416
    float m_cameraPitch;       // 3420
    vector3 m_cameraTarget;    // 3424
    vector3 m_cameraPosition;  // 3436
};

// Places the first-person camera: a point beside and in front of the head, pulled back to the head when a
// wall or fluid is in the way, with both camera points eased towards their goals.
extern "C" void UpdateFPCameraPosition__13CPlayerObjectFv(CPlayerObject* self) {
    const float side = 0.75f;
    bool blocked = false;
    float height = 0.8f;
    if (self->m_crouching) {
        height = 0.7f;
    }
    vector3 offset(0.0f, 0.0f, side);
    float angle = 1.5707964f;
    if (self->Mode() == 53) {
        angle = -1.5707964f;
    }
    offset.RotateY(self->m_cameraYaw + angle);
    vector3 moved(0.0f, 0.0f, 0.0f);
    if (self->GroundActor() && !self->GroundActor()->IsFixed()) {
        const vector3& last = self->m_lastPosition;
        moved = self->Position();
        float dx = moved.x - last.x;
        float dy = moved.y - last.y;
        float dz = moved.z - last.z;
        moved.x = dx;
        moved.y = dy;
        moved.z = dz;
    }
    vector3 target(0.0f, height, 1.5f);
    target.RotateX(self->m_cameraPitch);
    target.RotateY(self->m_cameraYaw);
    target += self->Position();
    target += offset;
    vector3 head = self->Position();
    head.y += height;
    vector3 end = target;
    vector3 move = end;
    move -= head;
    CCollision collision;
    if (FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(
            self->m_level, collision, self, 3, head, move, 0.2f)
        || FluidRegionContaining__6CLevelCFRC7vector3(self->m_level, end)) {
        target = head;
        if (self->m_crouching) {
            target += offset;
        }
        blocked = true;
    }
    self->m_cameraTarget = LinearVector3Blend__FRC7vector3RC7vector3fi(self->m_cameraTarget, target, 0.2f, 1);
    self->m_cameraTarget += moved;
    vector3 position(0.0f, 0.0f, -1.0f);
    position.RotateX(self->m_cameraPitch);
    position.RotateY(self->m_cameraYaw);
    position.y += height;
    position += self->Position();
    if (!blocked || self->m_crouching) {
        position += offset;
    }
    self->m_cameraPosition = LinearVector3Blend__FRC7vector3RC7vector3fi(self->m_cameraPosition, position, 0.2f, 1);
}
