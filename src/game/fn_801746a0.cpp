// Vexx (GJXP51) - Span Area 1: fn_801746a0
// Address: 0x801746A0 - 0x80174920 (size 0x280)
// Symbol: fn_801746A0
//
// NonMatching: 112/160 instructions, exact size, no padding.
// The 136-byte frame comes from seven vector3 objects in retail's slot
// order: origPos 8, newPos 24, delta 40, move 56 (named locals, in declaration
// order), then the step temporary 72, the inline's by-value copy 88 and its
// result 104. To get that order, LocalToWorld writes through an out reference
// (a by-value return allocates its temporary before the argument copy). The
// remaining diff is sched1 order inside the matrix multiply (retail hoists the
// Pos() loads for `move -= Pos(self)` above the result stores).

struct vector3 {
    float x, y, z;
    vector3() {}
    vector3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    vector3& operator-=(const vector3& o) { x -= o.x; y -= o.y; z -= o.z; return *this; }
};

extern "C" {
extern const float lbl_8027A450; // 0.0f

void* Refresh__6CActorCFv(void*);
int Move__6CActorFRC7vector3P18CCollisionSubspacei(void*, const vector3&, void*, int);
void SetPosition__6CActorFRC7vector3(void*, const vector3&);
}

static inline const vector3& Pos(char* self) { return *(const vector3*)(self + 72); }
static inline const float* WorldMatrix(char* self) {
    if ((unsigned char)self[50]) {
        char* desc = *(char**)(self + 608) + 776;
        void* parent = *(void**)(self + 124);
        (*(void (**)(void*, void*))(desc + 4))(self + *(short*)desc,
                                               parent ? Refresh__6CActorCFv(parent) : 0);
        self[50] = 0;
    }
    return (const float*)(self + 328);
}

static inline void LocalToWorld(char* self, vector3& out, const vector3& in) {
    vector3 v = in;
    const float* m = WorldMatrix(self);
    vector3 r;
    r.x = (m[0] * v.x + m[4] * v.y + m[8] * v.z) + m[12];
    r.z = (m[2] * v.x + m[6] * v.y + m[10] * v.z) + m[14];
    r.y = (m[1] * v.x + m[5] * v.y + m[9] * v.z) + m[13];
    out = r;
}

extern "C" int fn_801746A0(char* self, const vector3& targetPos, float yOffset) {
    vector3 origPos = Pos(self);
    vector3 newPos;
    vector3 delta = targetPos;
    vector3 move;
    delta -= Pos(self);
    LocalToWorld(self, newPos, vector3(lbl_8027A450, lbl_8027A450, yOffset));
    move = newPos;
    move -= Pos(self);
    if (Move__6CActorFRC7vector3P18CCollisionSubspacei(self, move, 0, 0)) {
        if (Move__6CActorFRC7vector3P18CCollisionSubspacei(self, delta, 0, 0)) {
            move.x = -move.x;
            move.y = -move.y;
            move.z = -move.z;
            Move__6CActorFRC7vector3P18CCollisionSubspacei(self, move, 0, 0);
            return 1;
        }
    }
    SetPosition__6CActorFRC7vector3(self, origPos);
    return 0;
}
