// Screen shake, 0x800ECF78 - 0x800ED4F4.
// INFERRED: the file name, from the class.

// Strings of the inline functions in x_debug.hpp, not used in this build
extern "C" {
extern const char lbl_80269C88[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_80269CB4[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_80269CD0[] = "Filename not saved in release builds.";
}
struct Matrix4;
struct AnimationData { int id, first, last; float speed; int mode; float blend; int flags; };
struct Mesh {
    char field0[88];
    virtual void destroy();
    virtual void update(float seconds, float* from, float* to);
    virtual void render(const Matrix4& matrix, float alpha);
#define UNUSED4(n) virtual void n##0(); virtual void n##1(); virtual void n##2(); virtual void n##3();
    virtual void a0(); virtual void a1(); virtual void a2();
    virtual int materialIndex(int part);
    UNUSED4(b) UNUSED4(c)
    virtual void setAnimation(const AnimationData& data);
    virtual void d1(); virtual void d2(); virtual void d3();
    UNUSED4(e)
    virtual void f0(); virtual void f1();
    virtual void loadAnimations(const void* streams);
    virtual void f3();
    virtual void hotPoint(int index, Matrix4& result) const;
    virtual void collisionHotPoint(int index, Matrix4& result) const;
    virtual void bindMatrix(int index, Matrix4& result) const;
    virtual void boneMatrixAtTime(Matrix4& result, int bone, float time, int flags) const;
    UNUSED4(g) UNUSED4(h)
    virtual void g8();
    virtual void initializeOverrideTable() const;
    virtual void initializeOverride(int bone, void* callback, const Matrix4& matrix, void* context, int flags) const;
    virtual void deactivateOverride(int bone) const;
    virtual void activateOverride(int bone) const;
    virtual int isOverrideActive(int bone) const;
    virtual void forceMaterial(int material);
    virtual int material();
};
struct Vector3 { float x, y, z; Vector3() {} Vector3(float a, float b, float c) : x(a), y(b), z(c) {} void set(float a, float b, float c) { x = a; y = b; z = c; } void clear() { x = y = z = 0.0f; } void add(const Vector3& v, float s) { set(x + v.x * s, y + v.y * s, z + v.z * s); } void add(const Vector3& v) { set(x + v.x, y + v.y, z + v.z); } };
struct GeometryHolder { void* field0; Mesh* mesh; };
struct ActorPhysics { char field0[28]; Vector3 velocity;  void setVelocity(const Vector3& value) { velocity = value; } };
struct ActorPassengers { char field0[32]; int count; };
struct Actor {
    char field0[41];
    signed char order;
    char field2A[8];
    unsigned char matrixDirty;
    unsigned options;
    char field38[16];
    Vector3 position;
    int field54;
    struct ActorLevel* level;
    char field5C[24];
    const char* name;
    int field78;
    Actor* parent;
    char field80[16];
    GeometryHolder* geometry;
    Vector3 size;
    char fieldA0[116];
    ActorPhysics* physics;
    int field118;
    Vector3 delta;
    char field128[96];
    float world[16];
    char field1C8[64];
    ActorPassengers* passengers;
    char field20C[84];
    const void* methods;
    inline void setVelocity(const Vector3& value);
    void setDelta(const Vector3& value) { delta = value; }
    int passengerCount() const { int count = 0; if (passengers) count = passengers->count; return count; }
    inline void refreshMatrix();
};
struct ActorCamera : Actor { int field264; int view[1]; };
struct ScreenShake : Actor {
    int field264;
    int kind, axes;
    float field270, shiftX, shiftY, currentX, currentY, limitX, limitY, speedX, speedY, duration, field298, field29C, elapsed, field2A4, nearScale, farScale, range;
};
extern "C" {
Actor* __ct__6CActorFv_800BA1C4(Actor*);
void __dt__6CActorFv(Actor*, int);
void AddPublicSetting__6CActorFQ26CActor17PublicSettingType(Actor*, int);
extern const char __vt__12CScreenShake[], __vt__14CSpringManager[], __vt__11CVideoActor[], __vt__11CWaterActor[];
}
struct WidgetMethods {
    char field0[608];
    virtual const void* type();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void refresh();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v70();
    virtual void v71();
    virtual void v72();
    virtual void v73();
    virtual void v74();
    virtual void v75();
    virtual void v76();
    virtual void v77();
    virtual void v78();
    virtual void v79();
    virtual void v80();
    virtual void v81();
    virtual void v82();
    virtual void v83();
    virtual void v84();
    virtual void v85();
    virtual void v86();
    virtual void v87();
    virtual void v88();
    virtual void v89();
    virtual void v90();
    virtual void v91();
    virtual void v92();
    virtual void v93();
    virtual void v94();
    virtual void v95();
    virtual void v96();
    virtual void v97();
    virtual int up();
    virtual int down();
    virtual int left();
    virtual int right();
    virtual int activate();
    virtual int moveNext();
    virtual int movePrevious();
    virtual int accept();
    virtual void cancel();
    virtual int buttonsPressed(unsigned pressed, unsigned held);
    virtual int buttonsReleased(unsigned released, unsigned held);
    virtual int gotFocus();
    virtual int losingFocus();
    virtual void finalize();
};
inline Vector3 operator-(const Vector3& a, const Vector3& b) { return Vector3(a.x - b.x, a.y - b.y, a.z - b.z); }
extern "C" {
float x_sin__Ff(float);
float x_cos__Ff(float);
float x_frand__Fff(float, float);
ActorCamera* Camera__6CLevelCFi(const ActorLevel*, int);
int CameraCount__6CLevelCFv(const ActorLevel*);
void AddCameraShake__7CCameraFff(ActorCamera*, float, float);
}
inline float dot(const Vector3& a, const Vector3& b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
inline float distanceSquared(const Vector3& a, const Vector3& b) { Vector3 away = b - a; return dot(away, away); }
extern "C" {
void Initialize__12CScreenShakeFfUiUiffffff(ScreenShake* self, float a, unsigned kind, unsigned b, float c, float d, float e, float f, float g, float h);

// 0x800ECF78 CScreenShake::Update
void Update__12CScreenShakeFf(ScreenShake* self, float seconds) {
    const float frame = 1.0f / 60.0f;
    if (self->duration >= 0.0f && self->elapsed >= self->duration) {
        ((WidgetMethods*)self)->refresh();
        return;
    }
    float scale = self->duration > 0.0f ? (self->duration - self->elapsed) / self->duration : 1.0f;
    switch (self->kind) {
    case 0: {
        float step = seconds / frame * self->field270;
        if (self->axes & 1) {
            self->currentX += self->speedX * step;
            if ((self->currentX > self->limitX && self->speedX > 0.0f) || (self->currentX < -self->limitX && self->speedX < 0.0f)) {
                self->speedX = -self->speedX;
                self->limitX = x_frand__Fff(0.0f, 0.5f);
            }
            self->shiftX = self->currentX;
        }
        if (self->axes & 2) {
            self->currentY += self->speedY * step;
            if ((self->currentY > self->limitY && self->speedY > 0.0f) || (self->currentY < -self->limitY && self->speedY < 0.0f)) {
                self->speedY = -self->speedY;
                self->limitY = x_frand__Fff(0.0f, 0.5f);
            }
            self->shiftY = self->currentY;
        }
        break;
    }
    case 1: {
        float angle = self->elapsed * self->field270;
        angle = (angle - (int)angle) * 3.14159265f * 4.0f;
        if (self->axes & 1) self->shiftX = x_sin__Ff(angle) / 4.0f;
        if (self->axes & 2) self->shiftY = x_cos__Ff(angle) / 4.0f;
        break;
    }
    }
    self->elapsed += seconds;
    if (self->duration >= 0.0f && self->elapsed >= self->duration) {
        self->shiftX = 0.0f;
        self->shiftY = 0.0f;
    }
    for (int i = 0; i < CameraCount__6CLevelCFv(self->level); ++i) {
        ActorCamera* camera = Camera__6CLevelCFi(self->level, i);
        bool reached = true;
        if (self->range != 0.0f) {
            float range = self->range * self->range;
            float distance = distanceSquared(camera->position, self->position);
            if (distance <= range) {
                float value = self->nearScale;
                if (self->farScale != value) {
                    if (self->farScale < value) value = self->farScale + (value - self->farScale) * ((range - distance) / range);
                    else value = value + (self->farScale - value) * (distance / range);
                }
                scale *= value;
            } else reached = false;
        } else scale *= self->nearScale;
        if (reached) {
            self->shiftX *= scale;
            self->shiftY *= scale;
            AddCameraShake__7CCameraFff(camera, self->shiftX, self->shiftY);
        }
    }
}

// 0x800ED340 CScreenShake::CScreenShake
Actor* __ct__12CScreenShakeFfUiUiffffff(ScreenShake* self, float a, unsigned kind, unsigned b, float c, float d, float e, float f, float g, float h) {
    __ct__6CActorFv_800BA1C4(self);
    self->methods = __vt__12CScreenShake;
    Initialize__12CScreenShakeFfUiUiffffff(self, a, kind, b, c, d, e, f, g, h);
    return self;
}

// 0x800ED404 CScreenShake::~CScreenShake
void __dt__12CScreenShakeFv(ScreenShake* self, int flags) {
    self->methods = __vt__12CScreenShake;
    __dt__6CActorFv(self, flags);
}

// String of the inline functions that wait for a resource.
extern const char lbl_80269D1C[] = "Blocking on an async load for CRC=%x.\n";

// 0x800ED434 CScreenShake::Initialize
void Initialize__12CScreenShakeFfUiUiffffff(ScreenShake* self, float a, unsigned kind, unsigned b, float c, float d, float e, float f, float g, float h) {
    self->kind = kind;
    self->axes = b;
    self->shiftX = 0.0f;
    self->shiftY = 0.0f;
    self->field270 = f;
    self->speedX = 0.1f;
    self->speedY = 0.1f;
    self->duration = a;
    self->elapsed = 0.0f;
    self->field298 = 0.0f;
    self->field29C = 0.0f;
    self->nearScale = c;
    self->farScale = d;
    self->range = e;
    if (self->kind == 0) {
        self->limitX = x_frand__Fff(0.0f, 0.5f);
        self->limitY = x_frand__Fff(0.0f, 0.5f);
        self->currentX = 0.0f;
        self->currentY = 0.0f;
    }
    self->order = -128;
    AddPublicSetting__6CActorFQ26CActor17PublicSettingType(self, 0x80000);
}
}
