// Vexx (GJXP51) - 0x801AAC70 - 0x801AAF68 (size 0x2F8)
//
// Moves an actor around a tilted ellipse. When it has no period of its own the
// phase follows the level's music clock instead of the game clock.
// Built with -mps-float. Owns .rodata 0x80280D20-0x80280D38, so the float
// constants must stay literals.

extern "C" {
float x_ModAngle__Ff(float);
float x_cos__Ff(float);
float x_sin__Ff(float);
void x_sincos__FfRfRf(float angle, float& s, float& c);
}

// Read by csun_setup, which shares this file's constant pool in retail.
extern "C" const float lbl_80280D20 = 1.0f;

struct vector3 {
    float x, y, z;

    vector3() {}
    vector3(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}
    void Set(float x_, float y_, float z_) {
        x = x_;
        y = y_;
        z = z_;
    }
};

struct matrix4 {
    float m[16];

    operator float*() { return m; }
    operator const float*() const { return m; }

    matrix4() {}
    matrix4(const vector3& a) {
        float sx, cx, sy, cy, sz, cz;
        x_sincos__FfRfRf(a.x, sx, cx);
        x_sincos__FfRfRf(a.y, sy, cy);
        x_sincos__FfRfRf(a.z, sz, cz);
        float sxsz = sx * sz;
        float sxcz = sx * cz;
        (*this)[0] = cy * cz + sy * sxsz;
        (*this)[1] = cx * sz;
        (*this)[2] = cy * sxsz - sy * cz;
        (*this)[4] = sy * sxcz - sz * cy;
        (*this)[5] = cx * cz;
        (*this)[6] = sy * sz + sxcz * cy;
        (*this)[8] = cx * sy;
        (*this)[9] = -sx;
        (*this)[10] = cx * cy;
        (*this)[12] = (*this)[13] = (*this)[14] = 0.0f;
        (*this)[3] = (*this)[7] = (*this)[11] = 0.0f;
        (*this)[15] = 1.0f;
    }
    void Transform(vector3* v, int count) const {
        for (int i = 0; i < count; i++) {
            float vx = v->x;
            float vy = v->y;
            float vz = v->z;
            v->x = (*this)[0] * vx + (*this)[4] * vy + (*this)[8] * vz + (*this)[12];
            v->y = (*this)[1] * vx + (*this)[5] * vy + (*this)[9] * vz + (*this)[13];
            v->z = (*this)[2] * vx + (*this)[6] * vy + (*this)[10] * vz + (*this)[14];
            v++;
        }
    }
};

struct CMusicTime {
    float m_fraction; // 0
    int m_beat;       // 4
    int m_bar;        // 8
};

struct CMusicSync {
    int m_barsPerLoop;  // 0
    int m_beatsPerBar;  // 4
    int m_ticksPerBeat; // 8
    int m_C;
    CMusicTime m_time;  // 16

    float Ticks(const CMusicTime& time) const {
        return time.m_fraction + m_ticksPerBeat * (time.m_beat + m_beatsPerBar * time.m_bar);
    }
    int TicksPerLoop() const { return m_ticksPerBeat * m_beatsPerBar * m_barsPerLoop; }
    float Fraction() const { return Ticks(m_time) / TicksPerLoop(); }
};

struct CLevel {
    char pad0[420];
    CMusicSync* m_sync; // 420
};

struct CJinxedGame {
    char pad0[472];
    float m_time; // 472
};

struct COrbitActor {
    char pad0[88];
    CLevel* m_level;      // 88
    char pad5C[616 - 92];
    float m_period;       // 616
    float m_radiusX;      // 620
    float m_radiusZ;      // 624
    float m_phase;        // 628
    vector3 m_tilt;       // 632
    vector3 m_offset;     // 644

    void Update(float elapsed);
};

extern "C" {
extern CJinxedGame* _g_JinxedGame;
void Update__6CActorFf(COrbitActor*, float);
}

inline void COrbitActor::Update(float elapsed) {
    Update__6CActorFf(this, elapsed);
    float angle = 0.0f;
    if (m_level != 0 && m_period <= 0.0f) {
        angle = x_ModAngle__Ff((m_level->m_sync->Fraction() + m_phase) * 6.2831855f);
    } else {
        angle = x_ModAngle__Ff((_g_JinxedGame->m_time + m_phase) * 6.2831855f / m_period);
    }
    float x = x_cos__Ff(angle) * m_radiusX;
    m_offset.y = 0.0f;
    m_offset.x = x;
    m_offset.z = x_sin__Ff(angle) * m_radiusZ;
    matrix4 rotation(m_tilt);
    rotation.Transform(&m_offset, 1);
}

extern "C" void Update__4CSunFf(COrbitActor* self, float elapsed) {
    self->Update(elapsed);
}
