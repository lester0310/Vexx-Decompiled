// Vexx (GJXP51) - performance
// Address: 0x80127848 - 0x80129BD0, 21 functions.

extern "C" {
extern void* _g_Game;
extern void* __nw__FUi(unsigned int);
extern void Print__7CDebugIFiPCce(void*, int, const char*, ...);
extern int m_EmptyData__Q25x_std6string;
extern void Delete__Q25x_std6stringFv(void*);
extern void __builtin_delete(void*);
extern float x_sqrt__Ff(float);
extern int GetProperty__15CTextFileParserFPvPC9CProperty(void*, void*, void*);
extern void LogWarning__5CGameFPCce(void*, const char*, ...);
extern void* memset(void*, int, int, ...);
extern void __as__Q25x_std6stringFPCc(void*, const char*);
extern char lbl_80309C16[];
extern int x_memcpy__FPvPCvi(void*, const void*, int);
extern int fn_801299F0(void*);
}

// Performance stream: recorded snapshot bytes plus the current read offset.
struct PerfStream {
    char* data;
    int pos;

    signed char ReadByte() {
        int offset = pos;
        signed char value;
        x_memcpy__FPvPCvi(&value, data + offset, 1);
        pos += 1;
        return value;
    }
    float ReadFloat() {
        int offset = pos;
        float value;
        x_memcpy__FPvPCvi(&value, data + offset, 4);
        pos += 4;
        return value;
    }
};

extern "C" {
// 0x80127848 (1216 bytes): GetSnapShot__18CPerformanceStreamFR20CPerformanceSnapShotff — read one snapshot from the stream:
// scaled byte deltas (mode 0) or absolute floats (mode 0x40), position in
// snap[0..2], angles in snap[3..5] and one byte at +24. Restores the offset
// and returns 0 for an unknown mode. Suggested PS2 name:
// CPerformanceStream::GetSnapShot.
int GetSnapShot__18CPerformanceStreamFR20CPerformanceSnapShotff(PerfStream* self, float* snap, float posScale, float rotScale) {
    int start = self->pos;
    int ok = 0;
    unsigned char flags[3];
    flags[0] = 0;
    flags[1] = 0;
    int header = fn_801299F0(self);
    flags[0] = header & 0x3F;
    int mode = header & 0xC0;
    if ((header & 1) == 0) {
        flags[1] = 0;
    } else {
        flags[1] = fn_801299F0(self);
    }
    if (mode == 0) {
        if (flags[0] & 32) {
            snap[0] += (float)self->ReadByte() * posScale;
        }
        if (flags[0] & 16) {
            snap[1] += (float)self->ReadByte() * posScale;
        }
        if (flags[0] & 8) {
            snap[2] += (float)self->ReadByte() * posScale;
        }
        if (flags[0] & 4) {
            snap[3] += (float)self->ReadByte() * rotScale * 0.017453292f;
        }
        if (flags[0] & 2) {
            snap[4] += (float)self->ReadByte() * rotScale * 0.017453292f;
        }
        if (flags[1] & 128) {
            snap[5] += (float)self->ReadByte() * rotScale * 0.017453292f;
        }
    } else if (mode == 0x40) {
        if (flags[0] & 32) {
            snap[0] = self->ReadFloat();
        }
        if (flags[0] & 16) {
            snap[1] = self->ReadFloat();
        }
        if (flags[0] & 8) {
            snap[2] = self->ReadFloat();
        }
        if (flags[0] & 4) {
            snap[3] = self->ReadFloat();
        }
        if (flags[0] & 2) {
            snap[4] = self->ReadFloat();
        }
        if (flags[1] & 128) {
            snap[5] = self->ReadFloat();
        }
    } else {
        goto fail;
    }
    if (flags[1] & 64) {
        ((unsigned char*)snap)[24] = self->ReadByte();
    }
    ok = 1;
    goto end;
fail:
    self->pos = start;
    ok = 0;
end:
    return ok;
}
extern void __t8safe_ptr1Z6CActor(void*);
extern void link__t8safe_ptr1Z6CActorP6CActor(void*, int);
extern void safe_safe_ptr_actor_dtor(void*, int);
extern float perf_zero __asm__("lbl_8026F21C");
extern float perf_frame __asm__("lbl_8026F220");
extern float perf_one __asm__("lbl_8026F224");
extern float perf_rate __asm__("lbl_8026F228");
extern const float lbl_8026F22C;

struct XStrMember {
    int data;
    XStrMember() : data(m_EmptyData__Q25x_std6string) {}
    ~XStrMember() {
        if (data != m_EmptyData__Q25x_std6string) {
            Delete__Q25x_std6stringFv(this);
        }
    }
};

struct Fn80127D08Sub24 {
    XStrMember name;
    int field4;
    int pad[7];
    Fn80127D08Sub24() : field4(0) {}
};

// 0x80127D08 (272 bytes): __ct__12CPerformanceFv — constructor: strings, safe_ptr, float
// defaults, and three heap allocations (+4, +0x54, +0x5c).
struct PerformanceFields {
    int name;
    Fn80127D08Sub24* stream;
    float field8;
    int fieldC;
    float field10, field14, field18;
    int actor[3];
    int field28, field2C, field30, field34;
    float field38, field3C, field40, field44, field48;
    int field4C;
    float field50;
    void* point;
    int field58;
    void* previousPoint;
    int beginWith;
    int field64, field68;
    int field6C, field70, field74, field78, field7C;
    int beginMode, endMode, abortMode;
};

void* __ct__12CPerformanceFv(void* self) {
    PerformanceFields* o = (PerformanceFields*)self;
    o->name = m_EmptyData__Q25x_std6string;
    __t8safe_ptr1Z6CActor(o->actor);
    o->beginWith = m_EmptyData__Q25x_std6string;
    o->beginMode = m_EmptyData__Q25x_std6string;
    o->endMode = m_EmptyData__Q25x_std6string;
    o->abortMode = m_EmptyData__Q25x_std6string;
    o->field8 = perf_zero;
    o->field10 = perf_zero;
    o->field18 = perf_zero;
    o->field14 = perf_zero;
    link__t8safe_ptr1Z6CActorP6CActor(o->actor, 0);
    o->field28 = 0;
    o->field2C = 0;
    o->field30 = 0;
    *(Fn80127D08Sub24**)((char*)self + 0x04) = new Fn80127D08Sub24;
    *(float*)((char*)self + 0x38) = perf_frame;
    *(float*)((char*)self + 0x40) = perf_one;
    o->field3C = perf_rate;
    o->field44 = o->field40;
    o->field48 = lbl_8026F22C;
    o->field50 = o->field40;
    o->field6C = 0;
    o->field70 = 0;
    o->field74 = 0;
    o->field78 = 0;
    o->field7C = 1;
    o->point = __nw__FUi(0x1c);
    o->previousPoint = __nw__FUi(0x1c);
    return self;
}

// The constructor reads these as plain floats, so they are declared without
// const above and defined here, after their only user.
extern const float lbl_8026F21C = 0.0f;
extern const float lbl_8026F220 = 0.0333f;
extern const float lbl_8026F224 = 1.0f;
extern const float lbl_8026F228 = 1.5f;
extern const float lbl_8026F22C = 0.01f;

struct Fn80127E18Obj {
    XStrMember s0;
    XStrMember* p4;
    char pad8[0x14];
    char safePtr[0xc];
    char pad28[0x2c];
    void* p54;
    int pad58;
    void* p5c;
    XStrMember s60;
    char pad64[0x1c];
    XStrMember s80;
    XStrMember s84;
    XStrMember s88;
};

// 0x80127E18 (276 bytes): __dt__12CPerformanceFv — dtor freeing owned string/heap objects
// (+4, +0x54, +0x5c), destroying string members (+0x88, +0x84, +0x80, +0x60, +0),
// and safe_ptr at +0x1c.
void __dt__12CPerformanceFv(void* self, int flags) {
    Fn80127E18Obj* o = (Fn80127E18Obj*)self;
    XStrMember* p = o->p4;
    if (p != 0) {
        p->~XStrMember();
        __builtin_delete(p);
    }
    o->p4 = 0;
    __builtin_delete(o->p54);
    o->p54 = 0;
    __builtin_delete(o->p5c);
    o->p5c = 0;
    o->s88.~XStrMember();
    o->s84.~XStrMember();
    o->s80.~XStrMember();
    o->s60.~XStrMember();
    safe_safe_ptr_actor_dtor(o->safePtr, 2);
    o->s0.~XStrMember();
    if (flags & 1) {
        __builtin_delete(self);
    }
}
extern int fn_80129B0C(void*, void*);
extern void* lbl_802A6504;
extern void resize__Q25x_std6stringFUic(void*, unsigned int, char);
extern void append__Q25x_std6stringFPCcUi(void*, const char*, unsigned int);

// 0x80127F2C (464 bytes): CPerformance::CreateByParsing — retail :: name via
// safe-name wrapper + sym_fixups rename.
void* safe_cperformance_create_by_parsing(void* parser) {
    char* p = (char*)parser;
    char* perf = (char*)__ct__12CPerformanceFv(__nw__FUi(0xb4));
    {
        char* vt = *(char**)p;
        const char* name = ((const char* (*)(void*))(*(void**)(vt + 0x54)))(p + *(short*)(vt + 0x50));
        __as__Q25x_std6stringFPCc(perf, name);
    }
    Print__7CDebugIFiPCce(lbl_80309C16, 0, "Loading performance '%s'...
", *(void**)perf);
    int depth;
    {
        char* vt = *(char**)p;
        depth = ((int (*)(void*))(*(void**)(vt + 0x34)))(p + *(short*)(vt + 0x30));
    }
    {
        char* vt = *(char**)p;
        ((void (*)(void*))(*(void**)(vt + 0x2c)))(p + *(short*)(vt + 0x28));
    }
    while (1) {
        {
            char* vt = *(char**)p;
            if (((int (*)(void*))(*(void**)(vt + 0x24)))(p + *(short*)(vt + 0x20)) != 0) {
                break;
            }
        }
        {
            char* vt = *(char**)p;
            if (((int (*)(void*))(*(void**)(vt + 0x34)))(p + *(short*)(vt + 0x30)) < depth + 1) {
                break;
            }
        }
        if (fn_80129B0C(perf, parser) != 0) {
            char* vt = *(char**)p;
            ((void (*)(void*))(*(void**)(vt + 0x2c)))(p + *(short*)(vt + 0x28));
        } else {
            int isScript;
            {
                char* vt = *(char**)p;
                isScript = ((int (*)(void*, void*))(*(void**)(vt + 0x5c)))(p + *(short*)(vt + 0x58), lbl_802A6504);
            }
            if (isScript != 0) {
                void* scriptStr = *(void**)(perf + 4);
                resize__Q25x_std6stringFUic(scriptStr, 0, 0);
                const char* data;
                {
                    char* vt = *(char**)p;
                    data = ((const char* (*)(void*))(*(void**)(vt + 0x74)))(p + *(short*)(vt + 0x70));
                }
                unsigned int len;
                {
                    char* vt = *(char**)p;
                    len = ((unsigned int (*)(void*))(*(void**)(vt + 0x7c)))(p + *(short*)(vt + 0x78));
                }
                append__Q25x_std6stringFPCcUi(scriptStr, data, len);
                {
                    char* vt = *(char**)p;
                    ((void (*)(void*))(*(void**)(vt + 0x2c)))(p + *(short*)(vt + 0x28));
                }
            } else {
                {
                    char* vt = *(char**)p;
                    ((void (*)(void*, const char*))(*(void**)(vt + 0x1d4)))(p + *(short*)(vt + 0x1d0), "Performance property");
                }
                {
                    char* vt = *(char**)p;
                    ((void (*)(void*))(*(void**)(vt + 0x2c)))(p + *(short*)(vt + 0x28));
                }
            }
        }
    }
    return perf;
}
extern void* __rf__17safe_ptrCFv(void*);
extern int HasPublicSettings__6CActorCFUi(void*, int);
extern int GetIsActive__6CActorCFv(void*);

static inline bool is_ptr_nonzero_801280fc(void* p) {
    return p != 0;
}

extern void* __ml__17safe_ptrCFv(void*);
}

// Shared layouts for the performance controller functions (0x801280FC-0x80129590).
struct PerfVec {
    float x, y, z;
    PerfVec() {}
    PerfVec(float a, float b, float c) : x(a), y(b), z(c) {}
    float SquaredLength() const {
        return x * x + y * y + z * z;
    }
    float Length() const {
        return x_sqrt__Ff(SquaredLength());
    }
    PerfVec& operator*=(float s) {
        x *= s;
        y *= s;
        z *= s;
        return *this;
    }
    PerfVec& operator+=(const PerfVec& o) {
        x += o.x;
        y += o.y;
        z += o.z;
        return *this;
    }
};
static inline PerfVec operator+(const PerfVec& a, const PerfVec& b) {
    return PerfVec(a.x + b.x, a.y + b.y, a.z + b.z);
}
static inline PerfVec operator-(const PerfVec& a, const PerfVec& b) {
    return PerfVec(a.x - b.x, a.y - b.y, a.z - b.z);
}

extern "C" {
    extern PerfVec perf_build_angles(const void*) __asm__("BuildAngles__15CSchizoRotationFRC10quaternion");
    extern PerfVec perf_collision_slide(const void*) __asm__("BouncedMovement__10CCollisionCFv");
    extern void AddPhysics__6CActorFv(void*);
}

struct PerfPhysics {
    char pad0[12];
    float fieldC;
    char pad10[12];
    PerfVec velocity;
};

struct PerfAnim {
    int field0;
    char pad4[24];
    int field1C;
    int field20;
};

struct PerfConfig {
    int field0;
    unsigned int flags;
    float speed;
    char padC[16];
    float turnSpeed;
    char pad20[4];
    float walkSpeed;
    int Flag() const {
        int set = 1;
        if ((flags & 1) == 0) set = 0;
        return set;
    }
};

struct PerfGravity {
    char pad0[4];
    float field4;
};

struct PerfSpeeds {
    int field0;
    int field4;
    float field8;
    float fieldC;
};

struct PerfShape {
    char pad0[8];
    PerfSpeeds* speeds;
    PerfSpeeds* GetSpeeds() const { return speeds; }
};

struct PerfActor {
    char pad0[0x2E];
    unsigned char field2E;
    char pad2F[3];
    unsigned char flags32;
    char pad33[0x11];
    unsigned int flags44;
    PerfVec position;
    char pad54[0xA0];
    int useQuat;
    float quat[4];
    PerfVec angles;
    PerfPhysics* physics;
    char pad118[4];
    PerfVec push;
    char pad128[0x1C];
    PerfAnim* anim;
    char pad148[0xAC];
    PerfConfig* config;
    char pad1F8[12];
    PerfGravity* gravity;
    char pad208[4];
    PerfShape* shape;
    char pad210[12];
    int field21C;
    PerfVec GetAngles() const {
        if (useQuat) return perf_build_angles(quat);
        return angles;
    }
    PerfVec& Angles() {
        flags32 |= 2;
        if (useQuat) {
            useQuat = 0;
            angles = perf_build_angles(quat);
        } return angles;
    }
    PerfPhysics* Physics() {
        if (physics == 0) AddPhysics__6CActorFv(this);
        return physics;
    }
    bool HasAnim() const {
        return anim != 0;
    }
    int AnimId() const {
        return anim ? anim->field0 : 0;
    }
    bool IsGrounded() const {
        return HasPublicSettings__6CActorCFUi((void*)this, 0x4000) == 0 && field2E != 0;
    }
    bool AnimFlag1C() const {
        return HasAnim() && anim->field1C != 0 && GetIsActive__6CActorCFv((void*)this) != 0;
    }
    bool AnimFlag20() const {
        return HasAnim() && anim->field20 != 0 && GetIsActive__6CActorCFv((void*)this) != 0;
    }
    float PhysicsScale() const {
        return physics ? physics->fieldC : 0.0f;
    }
    float Gravity() const {
        return gravity ? gravity->field4 : 0.0f;
    }
    PerfSpeeds* Speeds() const {
        return shape ? shape->speeds : 0;
    }
    PerfSpeeds* Movement() const {
        return shape ? shape->GetSpeeds() : 0;
    }
};

struct PerfActorPtr {
    int a, b;
    PerfActor* object;
    bool IsValid() const {
        return object != 0;
    }
    PerfActor* operator->() const {
        return (PerfActor*)__rf__17safe_ptrCFv((void*)this);
    }
    PerfActor& operator*() const {
        return *(PerfActor*)__ml__17safe_ptrCFv((void*)this);
    }
};

struct PerfPoint {
    PerfVec position;
    PerfVec rotation;
    unsigned char state;
};

struct PerfController {
    char pad0[0x1C];
    PerfActorPtr actor;
    char pad28[0x2C];
    PerfPoint* points;
    char pad58[0x34];
    int moved, turned;
    int animId, isGrounded, animFlag1C, animFlag20;
    float physicsScale;
    int field21C;
    float gravity;
    int hasSpeeds;
};

struct PerfCollision {
    int data[26];
};

struct PerfResponse {
    int retry;
    int field4;
    int count;
    int fieldC, field10, field14;
    int field18;
    int field1C;
    PerfResponse() : retry(1), field4(0), count(1), field18(0) {}
};

extern "C" {
extern const char lbl_8026F268[] = "Unable to find actor matching performance '%s'";

// 0x801280FC (488 bytes): SavePerformerSettings__12CPerformanceFv — snapshot actor state into debug struct.
void SavePerformerSettings__12CPerformanceFv(void* object) {
    PerfController* self = (PerfController*)object;
    if (!self->actor.IsValid()) return;
    self->animId = self->actor->AnimId();
    self->isGrounded = self->actor->IsGrounded();
    self->animFlag1C = self->actor->AnimFlag1C();
    self->animFlag20 = self->actor->AnimFlag20();
    self->physicsScale = self->actor->PhysicsScale();
    self->field21C = self->actor->field21C;
    self->gravity = self->actor->Gravity();
    self->hasSpeeds = self->actor->Speeds() != 0 && self->actor->Speeds()->field4 != 0;
}
extern void link_safe_ptr_actor_801282e4(void*, void*) __asm__("link__t8safe_ptr1Z6CActorP6CActor");
extern void UseStep__6CActorFi(void*, int);
extern void SetPosition__6CActorFRC7vector3(void*, void*);
extern void SetRotations__6CActorFRC7radian3(void*, void*);
extern void SetModeUpdated__6CActorFi(void*, int);
extern void SetNeverUpdates__6CActorFi(void*, int);
extern void SetGravityEffect__6CActorFf(void*, float);

static inline int perf_flags_bit0(char* p) {
    int set = 1;
    if ((*(unsigned int*)(p + 4) & 1u) == 0) {
        set = 0;
    }
    return set;
}

static inline void perf_actor_set_state(char* actor, unsigned char state) {
    char* vt = *(char**)(actor + 0x260);
    ((void (*)(void*, unsigned char))*(void**)(vt + 0x264))(actor + *(short*)(vt + 0x260), state);
}

static inline void perf_actor_set_mode(char* actor, int mode) {
    char* vt = *(char**)(actor + 0x260);
    ((void (*)(void*, int))*(void**)(vt + 0x26C))(actor + *(short*)(vt + 0x268), mode);
}

// 0x801282E4 (724 bytes): StartPlaying__12CPerformanceFP6CActor — attach actor to track/spline controller.
void StartPlaying__12CPerformanceFP6CActor(void* self, void* actor) {
    char* s = (char*)self;
    PerfController* c = (PerfController*)self;
    link_safe_ptr_actor_801282e4(s + 0x1C, actor);
    *(int*)(*(char**)(s + 4) + 4) = 0;
    *(float*)(s + 0x14) = 0.0f;
    *(float*)(s + 0x4C) = 0.0f;
    *(int*)(s + 0x58) = 0;
    *(float*)(s + 0x0C) = *(float*)(s + 0x08);
    *(int*)(s + 0x30) = 1;
    int disablePhysics = 1;
    char* a = (char*)__rf__17safe_ptrCFv(s + 0x1C);
    *(unsigned int*)(a + 0x44) |= 0x00040000u;
    SavePerformerSettings__12CPerformanceFv(self);
    *(float*)(s + 0x18) = 0.0f;
    *(int*)(s + 0x8C) = 0;
    *(int*)(s + 0x90) = 0;
    if (GetSnapShot__18CPerformanceStreamFR20CPerformanceSnapShotff(*(PerfStream**)(s + 4), *(float**)(s + 0x54), *(float*)(s + 0x48), *(float*)(s + 0x44)) != 0) {
        switch (*(int*)(s + 0x74)) {
        case 1:
        case 2: {
            *(int*)(s + 0x8C) = 0;
            *(int*)(s + 0x90) = 0;
            if (*(int*)(s + 0x74) == 2) {
                perf_actor_set_mode((char*)actor, *(int*)(s + 0x80));
            }
            if (*(void**)((char*)__rf__17safe_ptrCFv(s + 0x1C) + 0x1F4) != 0 &&
                perf_flags_bit0(*(char**)((char*)__rf__17safe_ptrCFv(s + 0x1C) + 0x1F4))) {
                disablePhysics = 0;
                if (c->actor->Speeds() == 0) {
                    UseStep__6CActorFi(c->actor.operator->(), 1);
                    c->actor->Movement()->field8 = c->actor->config->walkSpeed;
                    c->actor->Movement()->fieldC =
                        (*(PerfActorPtr*)(s + 0x1C))->config->walkSpeed;
                } else if (c->actor->Speeds()->field4 == 0) {
                    UseStep__6CActorFi(__rf__17safe_ptrCFv(s + 0x1C), 1);
                }
            }
            break;
        }
        case 0: {
            char* pt = *(char**)(s + 0x54);
            *(int*)(s + 0x8C) = 1;
            *(int*)(s + 0x90) = 1;
            SetPosition__6CActorFRC7vector3(actor, pt);
            SetRotations__6CActorFRC7radian3(actor, pt + 0xC);
            perf_actor_set_state((char*)actor, *(unsigned char*)(pt + 0x18));
            break;
        }
        }
    }
    char* sp = s + 0x1C;
    if (is_ptr_nonzero_801280fc(*(void**)(sp + 8))) {
        SetModeUpdated__6CActorFi(__rf__17safe_ptrCFv(sp), 0);
        SetNeverUpdates__6CActorFi(__rf__17safe_ptrCFv(sp), 1);
        if (disablePhysics != 0) {
            UseStep__6CActorFi(__rf__17safe_ptrCFv(sp), 0);
            SetGravityEffect__6CActorFf(__rf__17safe_ptrCFv(sp), 0.0f);
            *(unsigned int*)((char*)__rf__17safe_ptrCFv(sp) + 0x21C) &= ~2u;
        }
    }
}
extern void SetModeIsManaged__6CActorFi(void*, int);
extern void Hold__6CActorFf(void*, float);

static inline bool safe_ptr_valid(void* sp) {
    return *(void**)((char*)sp + 8) != 0;
}

// 0x801285B8 (260 bytes): RestorePerformerSettings__12CPerformanceFv — restore actor state saved in self and
// unlink safe_ptr at self+0x1c if self+0x30 is nonzero.
void RestorePerformerSettings__12CPerformanceFv(void* self) {
    char* s = (char*)self;
    if (*(int*)(s + 0x30) != 0) {
        if (safe_ptr_valid(s + 0x1c)) {
            char* sp = s + 0x1c;
            SetModeUpdated__6CActorFi(__rf__17safe_ptrCFv(sp), *(int*)(s + 0x9c));
            SetModeIsManaged__6CActorFi(__rf__17safe_ptrCFv(sp), *(int*)(s + 0xa0));
            SetNeverUpdates__6CActorFi(__rf__17safe_ptrCFv(sp), *(int*)(s + 0x98) == 0);
            SetGravityEffect__6CActorFf(__rf__17safe_ptrCFv(sp), *(float*)(s + 0xa4));
            *(int*)((char*)__rf__17safe_ptrCFv(sp) + 0x21c) = *(int*)(s + 0xa8);
            Hold__6CActorFf(__rf__17safe_ptrCFv(sp), *(float*)(s + 0xac));
            if (*(int*)(s + 0xb0) != 0) {
                UseStep__6CActorFi(__rf__17safe_ptrCFv(sp), *(int*)(s + 0xb0));
            }
            *(unsigned int*)((char*)__rf__17safe_ptrCFv(sp) + 0x44) &= ~0x00040000u;
        }
        link__t8safe_ptr1Z6CActorP6CActor(s + 0x1c, 0);
        *(int*)(s + 0x30) = 0;
    }
}

// 0x801286BC (304 bytes): End__12CPerformanceFv — detach actor and dispatch post-detach
// behavior based on mode at self+0x78 (0..3).
void End__12CPerformanceFv(void* self) {
    char* s = (char*)self;
    if (safe_ptr_valid(s + 0x1c)) {
        char* actor = (char*)__ml__17safe_ptrCFv(s + 0x1c);
        RestorePerformerSettings__12CPerformanceFv(self);
        switch (*(int*)(s + 0x78)) {
        case 0: {
            void* statePtr = *(void**)(actor + 0x144);
            void* val = statePtr ? *(void**)statePtr : 0;
            char* vt = *(char**)(actor + 0x260);
            ((void (*)(void*, void*))(*(void**)(vt + 0x264)))(actor + *(short*)(vt + 0x260), 0);
            vt = *(char**)(actor + 0x260);
            ((void (*)(void*, void*))(*(void**)(vt + 0x264)))(actor + *(short*)(vt + 0x260), val);
            break;
        }
        case 1:
            StartPlaying__12CPerformanceFP6CActor(self, actor);
            break;
        case 2: {
            char* vt = *(char**)(actor + 0x260);
            ((void (*)(void*, void*))(*(void**)(vt + 0x264)))(actor + *(short*)(vt + 0x260), 0);
            vt = *(char**)(actor + 0x260);
            ((void (*)(void*, void*))(*(void**)(vt + 0x26c)))(actor + *(short*)(vt + 0x268), *(void**)(s + 0x84));
            break;
        }
        case 3: {
            char* vt = *(char**)(actor + 0x260);
            ((void (*)(void*))(*(void**)(vt + 0x1bc)))(actor + *(short*)(vt + 0x1b8));
            break;
        }
        }
    }
}

// 0x801287EC (240 bytes): Abort__12CPerformanceFv — if safe_ptr at +28 is valid, dispatch
// switch on state at +124 (cases 2, 3, 4).
void Abort__12CPerformanceFv(void* self) {
    char* sp = (char*)self + 28;
    int valid = (*(int*)(sp + 8) != 0);
    if (valid) {
        char* actor = (char*)__ml__17safe_ptrCFv(sp);
        switch (*(int*)((char*)self + 124)) {
        case 1:
            break;
        case 2:
            RestorePerformerSettings__12CPerformanceFv(self);
            StartPlaying__12CPerformanceFP6CActor(self, actor);
            break;
        case 3: {
            RestorePerformerSettings__12CPerformanceFv(self);
            char* vt1 = *(char**)(actor + 608);
            short d1 = *(short*)(vt1 + 608);
            void (*f1)(void*, int) = *(void (**)(void*, int))(vt1 + 612);
            f1(actor + d1, 0);
            char* vt2 = *(char**)(actor + 608);
            short d2 = *(short*)(vt2 + 616);
            void (*f2)(void*, int) = *(void (**)(void*, int))(vt2 + 620);
            f2(actor + d2, *(int*)((char*)self + 136));
            break;
        }
        case 4: {
            RestorePerformerSettings__12CPerformanceFv(self);
            char* vt = *(char**)(actor + 608);
            short d = *(short*)(vt + 440);
            void (*f)(void*) = *(void (**)(void*))(vt + 444);
            f(actor + d);
            break;
        }
        }
    }
}
extern float x_MinAngleDiff__Fff(float, float);
extern int Move__6CActorFRC7vector3R10CCollisionR18CCollisionResponseP18CCollisionSubspace(void*, void*, void*, void*, void*);
extern int SpeedUsedToDetermineWalkingMode__13CPlayerObjectFv(void*);
extern const float* max__H1Zf_5x_stdRCX01T1_RCX01(const float*, const float*);

}
static inline float Square(float v) { return v * v; }
extern "C" {
// 0x801288DC (1048 bytes): Blend__12CPerformanceFR6CActorRfRfRC20CPerformanceSnapShotf — interpolate actor toward target state with collision sweep.
int Blend__12CPerformanceFR6CActorRfRfRC20CPerformanceSnapShotf(void* object, void* actorObject, float* remaining, float* retry, void* targetState, float dt) {
    PerfController* self = (PerfController*)object;
    PerfActor* actor = (PerfActor*)actorObject;
    PerfPoint* target = (PerfPoint*)targetState;
    int done = 0;
    int move;
    if (dt <= 0.001f || *remaining >= dt - 0.001f) done = 1;
    PerfVec dest(0.0f, 0.0f, 0.0f);
    PerfVec start = actor->position;
    if (done) {
        dest = target->position;
        SetRotations__6CActorFRC7radian3(actor, &target->rotation);
        move = 1;
    } else {
        dest = start;
        float t = *remaining / dt;
        PerfVec rot = actor->GetAngles();
        float dx = self->points->position.x - dest.x;
        if (dx != 0.0f) dest.x += dx * t;
        float dy = self->points->position.y - dest.y;
        if (dy != 0.0f) dest.y += dy * t;
        float dz = self->points->position.z - dest.z;
        if (dz != 0.0f) dest.z += dz * t;
        float a = x_MinAngleDiff__Fff(self->points->rotation.x, rot.x);
        if (a != 0.0f) rot.x += a * t;
        a = x_MinAngleDiff__Fff(self->points->rotation.y, rot.y);
        if (a != 0.0f) rot.y += a * t;
        a = x_MinAngleDiff__Fff(self->points->rotation.z, rot.z);
        if (a != 0.0f) rot.z += a * t;
        SetRotations__6CActorFRC7radian3(actor, &rot);
        move = 1;
    }
    float used = done ? dt : *remaining;
    if (move) {
        PerfResponse response;
        PerfVec delta = dest - start;
        while (response.retry != 0 && response.count > 0) {
            PerfCollision hit;
            if (Move__6CActorFRC7vector3R10CCollisionR18CCollisionResponseP18CCollisionSubspace(actor, &delta, &hit, &response, 0) != 0) {
                response.retry = 0;
            } else {
                delta = perf_collision_slide(&hit);
            }
            response.count--;
        }
        PerfVec diff = actor->position - dest;
        if (diff.SquaredLength() <= Square(0.01f) || SpeedUsedToDetermineWalkingMode__13CPlayerObjectFv(self) == 1) {
            SetPosition__6CActorFRC7vector3(actor, &dest);
            if (done) perf_actor_set_state((char*)actor, target->state);
        } else {
            *retry += used;
            done = 0;
            SetPosition__6CActorFRC7vector3(actor, &start);
        }
    }
    float left = *remaining - dt;
    float zero = 0.0f;
    *remaining = *max__H1Zf_5x_stdRCX01T1_RCX01(&left, &zero);
    return done;
}
extern int MoveToTarget__12CPerformanceFf(void*, float);
extern int fn_801299D4(void*);
extern void* platform_portal_get_attached_actor(void*);
}

struct PerfVec3 {
    float x, y, z;
};

static inline int perf_stream_at_end(char* s) {
    int end = 0;
    if (*(int*)(s + 0x30) == 0 || (int)platform_portal_get_attached_actor(s) >= fn_801299D4(s)) {
        end = 1;
    }
    return end;
}

static inline void perf_actor_advance(char* actor, float dt) {
    char* vt = *(char**)(actor + 0x260);
    ((void (*)(void*, float))*(void**)(vt + 0x304))(actor + *(short*)(vt + 0x300), dt);
}

static inline PerfVec3* perf_actor_velocity(char* actor) {
    if (*(void**)(actor + 0x114) == 0) {
        AddPhysics__6CActorFv(actor);
    }
    return (PerfVec3*)(*(char**)(actor + 0x114) + 0x1c);
}

extern "C" {
// 0x80128CF4 (1056 bytes): AdvancePlaying__12CPerformanceFf — advance a playing performance by dt:
// approach the first snapshot, then step the actor through the stream until the
// time is used up. Suggested PS2 name: CPerformance::AdvancePlaying.
int AdvancePlaying__12CPerformanceFf(void* self, float dt) {
    char* s = (char*)self;
    int result = 0;
    char* sp = s + 0x1c;
    char* actor = (char*)__ml__17safe_ptrCFv(sp);
    if (*(int*)(s + 0x8c) == 0 || *(int*)(s + 0x90) == 0) {
        if (MoveToTarget__12CPerformanceFf(s, dt) != 0) {
            char* snap = *(char**)(s + 0x54);
            SetPosition__6CActorFRC7vector3(actor, snap);
            SetRotations__6CActorFRC7radian3(actor, snap + 12);
            perf_actor_set_state(actor, *(unsigned char*)(snap + 0x18));
            if (is_ptr_nonzero_801280fc(*(void**)(sp + 8))) {
                SetModeUpdated__6CActorFi(__rf__17safe_ptrCFv(sp), 0);
                SetNeverUpdates__6CActorFi(__rf__17safe_ptrCFv(sp), 1);
                UseStep__6CActorFi(__rf__17safe_ptrCFv(sp), 0);
                SetGravityEffect__6CActorFf(__rf__17safe_ptrCFv(sp), 0.0f);
                *(unsigned int*)((char*)__rf__17safe_ptrCFv(sp) + 0x21C) &= ~2u;
            }
        } else {
            perf_actor_advance(actor, dt);
        }
        result = 0;
    } else if (perf_stream_at_end(s) && *(int*)(s + 0x58) != 0) {
        End__12CPerformanceFv(s);
        result = *(int*)(s + 0x30) == 0;
    } else {
        dt *= *(float*)(s + 0x50);
        float wait = *(float*)(s + 0xc);
        if (wait > 0.0f) {
            wait -= dt;
            *(float*)(s + 0xc) = wait;
            if (*(float*)(s + 8) <= 0.0f) {
                dt = -wait;
                *(float*)(s + 0xc) = 0.0f;
            }
        }
        if (*(float*)(s + 0xc) <= 0.0f) {
            float rem = dt;
            float retry = 0.0f;
            *(float*)(s + 0x14) += dt;
            *(int*)(s + 0x58) = Blend__12CPerformanceFR6CActorRfRfRC20CPerformanceSnapShotf(s, actor, &rem, &retry, *(void**)(s + 0x54), *(float*)(s + 0x18));
            float used = dt - rem;
            if (*(int*)(s + 0x58) == 0 && retry > 0.0f) {
                retry += rem;
                rem = 0.0f;
            }
            float left;
            float zero;
            *(float*)(s + 0x18) = *(int*)(s + 0x58) == 0
                ? (left = *(float*)(s + 0x18) - used + retry, zero = 0.0f,
                   *max__H1Zf_5x_stdRCX01T1_RCX01(&left, &zero))
                : 0.0f;
            if (*(float*)(s + 0x18) <= 0.0f) {
                *(float*)(s + 0x18) = *(float*)(s + 0x38);
            }
            while (*(int*)(s + 0x58) != 0 && !perf_stream_at_end(s)) {
                *(int*)(s + 0x58) = 0;
                *(float*)(s + 0x18) = *(float*)(s + 0x38);
                if (GetSnapShot__18CPerformanceStreamFR20CPerformanceSnapShotff(*(PerfStream**)(s + 4), *(float**)(s + 0x54), *(float*)(s + 0x48), *(float*)(s + 0x44)) != 0 && rem > 0.0f) {
                    float before = rem;
                    *(int*)(s + 0x58) = Blend__12CPerformanceFR6CActorRfRfRC20CPerformanceSnapShotf(s, actor, &rem, &retry, *(void**)(s + 0x54), *(float*)(s + 0x18));
                    float left2 = *(float*)(s + 0x18) - (before - retry - rem);
                    float zero2 = 0.0f;
                    *(float*)(s + 0x18) = *max__H1Zf_5x_stdRCX01T1_RCX01(&left2, &zero2);
                }
            }
            *(float*)(s + 0x4c) += retry;
            PerfVec3* v = perf_actor_velocity(actor);
            v->x = v->y = v->z = 0.0f;
            perf_actor_advance(actor, dt);
            float length = *(float*)(s + 0x40);
            if (*(float*)(s + 0x4c) >= length) {
                if (*(int*)(s + 0x7c) != 0) {
                    if (*(int*)(s + 0x7c) != 1) {
                        Abort__12CPerformanceFv(s);
                    }
                }
            }
        }
    }
    return result;
}
extern const float* fn_0x8022DBB4(const float*, const float*);
extern float WorldYawTo__6CActorCFRC7vector3(void*, void*);

static inline float perf_abs(float v) { return v < 0.0f ? -v : v; }

static inline float perf_clamp(float v, float lo, float hi) { if (v < lo) return lo; if (v > hi) return hi; return v; }

// 0x80129114 (1148 bytes): MoveToTarget__12CPerformanceFf — step actor position & yaw toward target snapshot.
int MoveToTarget__12CPerformanceFf(void* object, float dt) {
    const float defaultSpeed = 10.0f;
    const float defaultTurnSpeed = 6.2831855f;
    const float positionTolerance = 0.02f;
    const float angleTolerance = 0.017453292f;
    PerfController* self = (PerfController*)object;
    PerfActor& actor = *self->actor;
    if (self->moved == 0) {
        PerfVec delta = self->points->position - actor.position;
        float distance = delta.Length();
        if (distance <= positionTolerance) {
            self->moved = 1;
        } else {
            float speed = actor.config != 0 && actor.config->speed != 0.0f ? actor.config->speed : defaultSpeed;
            float step = speed * dt;
            delta *= 1.0f / distance;
            delta *= *fn_0x8022DBB4(&distance, &step);
            if (self->actor->config != 0 && self->actor->config->Flag()) {
                self->actor->Physics()->velocity *= 0.8f;
                self->actor->push += delta;
            } else {
                PerfVec next = actor.position + delta;
                SetPosition__6CActorFRC7vector3(&actor, &next);
            }
        }
    }
    if (self->moved) SetPosition__6CActorFRC7vector3(&actor, &self->points->position);
    if (self->turned == 0) {
        float yaw = self->moved ? self->points->rotation.y : WorldYawTo__6CActorCFRC7vector3(&actor, &self->points->position);
        float diff = x_MinAngleDiff__Fff(yaw, actor.GetAngles().y);
        if (self->moved && perf_abs(diff) <= angleTolerance) {
            self->turned = 1;
        } else {
            float turn = actor.config != 0 && actor.config->turnSpeed != 0.0f ? actor.config->turnSpeed : defaultTurnSpeed;
            float limit = turn * dt;
            float turnBy = perf_clamp(diff, -limit, limit);
            actor.Angles().y += turnBy;
        }
    }
    if (self->turned) actor.Angles().y = self->points->rotation.y;
    return self->moved && self->turned;
}
}

static inline void ClearProperty(void* entry, const int& size) { memset(entry, 0, size); }

extern "C" {
// Strings of the inline functions in x_debug.hpp, emitted by this file.
extern const char lbl_8026F2CC[] = "Blocking on an async load for CRC=%x.\n";
extern const char lbl_8026F2F4[] = "";
extern const char lbl_8026F2F8[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_8026F324[] = "OS HALTED in DebugHalt()\n";
}

struct PropInitEntry {
    int name;
    int type;
    int offset;
    int extra;
    PropInitEntry() { ClearProperty(this, 16); }
    PropInitEntry& Set(const int& n, const int& t, const int& o) {
        name = n;
        type = t;
        offset = o;
        return *this;
    }
};

extern "C" {
extern int lbl_802A64F4, lbl_802A64F8, lbl_802A64FC, lbl_802A6524;
extern int lbl_802A6520, lbl_802A6500, lbl_802A6508, lbl_802A6514;
extern int lbl_802A650C, lbl_802A6518, lbl_802A6510, lbl_802A651C, lbl_802A6528;

}

static inline PropInitEntry StartProperty() { return PropInitEntry().Set(lbl_802A64F4, 13, 0x08); }
static inline PropInitEntry TimeProperty() { return PropInitEntry().Set(lbl_802A64F8, 13, 0x10); }
static inline PropInitEntry SampleProperty() { return PropInitEntry().Set(lbl_802A64FC, 13, 0x38); }
static inline PropInitEntry MetersProperty() { return PropInitEntry().Set(lbl_802A6524, 13, 0x48); }
static inline PropInitEntry DegreesProperty() { return PropInitEntry().Set(lbl_802A6520, 13, 0x44); }
static inline PropInitEntry RateProperty() { return PropInitEntry().Set(lbl_802A6500, 13, 0x50); }
static inline PropInitEntry BeginWithProperty() { return PropInitEntry().Set(lbl_802A6508, 14, 0x74); }
static inline PropInitEntry BeginModeProperty() { return PropInitEntry().Set(lbl_802A6514, 15, 0x80); }
static inline PropInitEntry EndWithProperty() { return PropInitEntry().Set(lbl_802A650C, 14, 0x78); }
static inline PropInitEntry EndModeProperty() { return PropInitEntry().Set(lbl_802A6518, 15, 0x84); }
static inline PropInitEntry AbortWithProperty() { return PropInitEntry().Set(lbl_802A6510, 14, 0x7C); }
static inline PropInitEntry AbortModeProperty() { return PropInitEntry().Set(lbl_802A651C, 15, 0x88); }
static inline PropInitEntry FallProperty() { return PropInitEntry().Set(lbl_802A6528, 13, 0x40); }

// The performance property table (0xE0 bytes of .bss). Its constructor calls are
// 0x80129590 (1092 bytes), __static_initialization_and_destruction_0, and
// 0x80129BA4 (44 bytes), the _GLOBAL_.I stub at the end of the file.
PropInitEntry lbl_8030AB48[14] = {
    StartProperty(),
    TimeProperty(),
    SampleProperty(),
    MetersProperty(),
    DegreesProperty(),
    RateProperty(),
    BeginWithProperty(),
    BeginModeProperty(),
    EndWithProperty(),
    EndModeProperty(),
    AbortWithProperty(),
    AbortModeProperty(),
    FallProperty(),
    PropInitEntry()
};

// The functions from here to the end are inline functions that retail emits
// between the static initializer and its stub. The pragmas make this file
// their home, so they are normal globals in .text and not linkonce copies.
#pragma implementation
#pragma interface
extern "C" {
// 0x801299D4 (16 bytes): fn_801299D4 — lwz r9,4(r3); lwz r11,0(r9); lwz r3,-8(r11)
inline int fn_801299D4(void* self) {
    void* field = *(void**)((char*)self + 4);
    void* next = *(void**)field;
    return *(int*)((char*)next - 8);
}

// 0x801299E4 (12 bytes): retail symbol CPortal::GetAttachedActor —
// lwz r9, 0x4(r3); lwz r3, 0x4(r9). Safe name renamed by tools/symfix.py.
inline void* platform_portal_get_attached_actor(void* self) {
    return *(void**)((char*)(*(void**)((char*)self + 4)) + 4);
}

// 0x801299F0 (80 bytes): fn_801299F0 — copy one byte from self[0] +
// self[4] into a stack byte, bump self[4], return the byte.
inline int fn_801299F0(void* self) {
    char* s = (char*)self;
    int offset = *(int*)(s + 4);
    char tmp;
    x_memcpy__FPvPCvi(&tmp, (char*)*(int*)s + offset, 1);
    *(int*)(s + 4) += 1;
    return (unsigned char)tmp;
}

// 0x80129A40 (4 bytes): fn_80129A40
inline void fn_80129A40() {
    // Rendering fog effects, debug fonts, buffered lines, and named item trees
}
extern void* first_actor_by_name_var(void*, void*, void*, ...)
    __asm__("FirstActorByName__10CActorTreeCFPCc");

// 0x80129A44 (124 bytes): StartPlaying__12CPerformanceFR6CLevel — lookup actor by name; if null log
// warning and return 0, else attach via StartPlaying__12CPerformanceFP6CActor and return 1.
inline int StartPlaying__12CPerformanceFR6CLevel(void* self, void* arg2) {
    void* actor;
    int result = 1;
    first_actor_by_name_var(&actor, *(void**)((char*)arg2 + 172), *(void**)self);
    if (actor == 0) {
        result = 0;
        LogWarning__5CGameFPCce(_g_Game, lbl_8026F268, *(void**)self);
    } else {
        StartPlaying__12CPerformanceFP6CActor(self, actor);
    }
    return result;
}

// 0x80129AC0 (76 bytes): Update__12CPerformanceFf — returns 1 when self[0x24] == 0, else 0
// when self[0x30] == 0, else AdvancePlaying__12CPerformanceFf(self, dt). Single-exit shape: the result
// pseudo is initialised to 0 before the first test (retail: li r9,0 after the
// first load) and set to 1 only on the self[0x24] == 0 path.
inline int Update__12CPerformanceFf(void* self, float dt) {
    int result = 0;
    if (((int*)self)[9] == 0) {
        result = 1;
    } else if (((int*)self)[12] != 0) {
        result = AdvancePlaying__12CPerformanceFf(self, dt);
    }
    return result;
}
extern void* lbl_802A64F0;
extern void reserve__Q25x_std6stringFUi(void*, unsigned int);

// 0x80129B0C (152 bytes): fn_80129B0C — try GetProperty(parser, self,
// lbl_8030AB48); else virtual call parser->vt[368/372](lbl_802A64F0, &cap) and
// reserve string at self[4].
inline int fn_80129B0C(void* self, void* parser) {
    int result = 0;
    unsigned int cap = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, lbl_8030AB48) != 0) {
        result = 1;
    } else {
        char* vt = *(char**)parser;
        short delta = *(short*)(vt + 368);
        int (*fn)(void*, void*, unsigned int*) =
            *(int (**)(void*, void*, unsigned int*))(vt + 372);
        if (fn((char*)parser + delta, lbl_802A64F0, &cap) != 0) {
            result = 1;
            reserve__Q25x_std6stringFUi(*(void**)((char*)self + 4), cap);
        }
    }
    return result;
}

}
