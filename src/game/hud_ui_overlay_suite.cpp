// Vexx (GJXP51) - block pool, box transform, backdrop, HUD and the base of animated meshes
// Range: 0x8020860C - 0x8020C050
#include "game/resource_table.hpp"

typedef float ps_pair __attribute__((mode(PS)));

struct vector3 {
    float x, y, z;
    vector3() {}
    vector3(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}
    vector3(const vector3& other) : x(other.x), y(other.y), z(other.z) {}
    void Set(float x_, float y_, float z_) {
        x = x_;
        y = y_;
        z = z_;
    }
    void SetZero() { x = y = z = 0.0f; }
    float& operator[](int index) { return (&x)[index]; }
    float operator[](int index) const { return (&x)[index]; }
    float Length() const;
    vector3& operator+=(const vector3& other) {
        x += other.x;
        y += other.y;
        z += other.z;
        return *this;
    }
};
extern "C" float x_sqrt__Ff(float);
inline float vector3::Length() const { return x_sqrt__Ff(x * x + y * y + z * z); }
inline vector3 operator+(const vector3& a, const vector3& b) { return vector3(a.x + b.x, a.y + b.y, a.z + b.z); }
inline vector3 operator-(const vector3& a, const vector3& b) { return vector3(a.x - b.x, a.y - b.y, a.z - b.z); }
inline float Lerp(float a, float b, float t) { return a + t * (b - a); }
inline vector3 Lerp(const vector3& a, const vector3& b, float t) {
    return vector3(Lerp(a.x, b.x, t), Lerp(a.y, b.y, t), Lerp(a.z, b.z, t));
}

struct vector4 {
    float x, y, z, w;
    vector4() {}
    vector4(const vector3& v, float w_) : x(v.x), y(v.y), z(v.z), w(w_) {}
    vector4(float x_, float y_, float z_, float w_) : x(x_), y(y_), z(z_), w(w_) {}
    void SetZero() { x = y = z = w = 0.0f; }
};
inline vector4 Point(const vector3& v) { return vector4(v.x, v.y, v.z, 0.0f); }
struct quaternion {
    float x, y, z, w;
    quaternion() {}
    quaternion(float x_, float y_, float z_, float w_) : x(x_), y(y_), z(z_), w(w_) {}
    void SetIdentity() {
        x = y = z = 0.0f;
        w = 1.0f;
    }
    // Cheap normalization for a length near 1.
    void Renormalize() {
        float square = x * x + y * y + z * z + w * w;
        float scale = 2.043719f - square * 1.611413f + square * 0.56835127f * square;
        x *= scale;
        y *= scale;
        z *= scale;
        w *= scale;
    }
};

struct matrix4 {
    union {
        float m[4][4];
        ps_pair ps[8];
    };
    matrix4() {}
    matrix4(ps_pair p0, ps_pair p1, ps_pair p2, ps_pair p3, ps_pair p4, ps_pair p5, ps_pair p6, ps_pair p7) {
        ps[0] = p0; ps[1] = p1; ps[2] = p2; ps[3] = p3;
        ps[4] = p4; ps[5] = p5; ps[6] = p6; ps[7] = p7;
    }
    void SetIdentity() {
        m[0][1] = m[0][2] = m[0][3] = m[1][0] = m[1][2] = m[1][3] = m[2][0] = m[2][1] = m[2][3] = m[3][0] = m[3][1] = m[3][2] = 0.0f;
        m[0][0] = m[1][1] = m[2][2] = m[3][3] = 1.0f;
    }
    vector3 GetTranslation() const { return vector3(m[3][0], m[3][1], m[3][2]); }
    void SetTranslation(const vector3& v) {
        m[3][0] = v.x;
        m[3][1] = v.y;
        m[3][2] = v.z;
    }
    void AddTranslation(vector3 v) {
        m[3][0] += v.x;
        m[3][1] += v.y;
        m[3][2] += v.z;
    }
    void Translate(const vector3& v) {
        m[3][0] += m[0][0] * v.x + m[1][0] * v.y + m[2][0] * v.z;
        m[3][1] += m[0][1] * v.x + m[1][1] * v.y + m[2][1] * v.z;
        m[3][2] += m[0][2] * v.x + m[1][2] * v.y + m[2][2] * v.z;
        m[3][3] += m[0][3] * v.x + m[1][3] * v.y + m[2][3] * v.z;
    }
    vector3 Rotate(const vector3& v) const {
        return vector3(m[0][0] * v.x + m[1][0] * v.y + m[2][0] * v.z, m[0][1] * v.x + m[1][1] * v.y + m[2][1] * v.z,
                       m[0][2] * v.x + m[1][2] * v.y + m[2][2] * v.z);
    }
    vector3 Transform(const vector3& v) const {
        return vector3(m[0][0] * v.x + m[1][0] * v.y + m[2][0] * v.z + m[3][0], m[0][1] * v.x + m[1][1] * v.y + m[2][1] * v.z + m[3][1],
                       m[0][2] * v.x + m[1][2] * v.y + m[2][2] * v.z + m[3][2]);
    }
};
inline matrix4 operator*(const matrix4& a, const matrix4& b) {
    return matrix4(
        __builtin_ps_madds0(a.ps[4], b.ps[1], __builtin_ps_madds1(a.ps[2], b.ps[0], __builtin_ps_muls0(a.ps[0], b.ps[0]))),
        __builtin_ps_madds0(a.ps[5], b.ps[1], __builtin_ps_madds1(a.ps[3], b.ps[0], __builtin_ps_muls0(a.ps[1], b.ps[0]))),
        __builtin_ps_madds0(a.ps[4], b.ps[3], __builtin_ps_madds1(a.ps[2], b.ps[2], __builtin_ps_muls0(a.ps[0], b.ps[2]))),
        __builtin_ps_madds0(a.ps[5], b.ps[3], __builtin_ps_madds1(a.ps[3], b.ps[2], __builtin_ps_muls0(a.ps[1], b.ps[2]))),
        __builtin_ps_madds0(a.ps[4], b.ps[5], __builtin_ps_madds1(a.ps[2], b.ps[4], __builtin_ps_muls0(a.ps[0], b.ps[4]))),
        __builtin_ps_madds0(a.ps[5], b.ps[5], __builtin_ps_madds1(a.ps[3], b.ps[4], __builtin_ps_muls0(a.ps[1], b.ps[4]))),
        __builtin_ps_madds0(a.ps[4], b.ps[7], __builtin_ps_madds1(a.ps[2], b.ps[6], __builtin_ps_madds0(a.ps[0], b.ps[6], a.ps[6]))),
        __builtin_ps_madds0(a.ps[5], b.ps[7], __builtin_ps_madds1(a.ps[3], b.ps[6], __builtin_ps_madds0(a.ps[1], b.ps[6], a.ps[7]))));
}

extern "C" {
void __builtin_delete(void*);
void* fn_8013890C(unsigned int size, const char* tag, int detail);
void fn_80255DF0(char* first, char* last, const int& value);
}

inline int RoundUp(int value, int unit) { return (value + unit - 1) / unit * unit; }

// Blocks of one size, with a flag for each block that is in use.
struct BlockPool {
    int blockSize;
    int count;                      // 4
    char* blocks;                   // 8
    char* used;                     // 12
    int bytes;                      // 16
    BlockPool(int size, int count);
};

// 0x8020860C
BlockPool::BlockPool(int size, int count_) : blockSize(RoundUp(size, 4)), count(count_), blocks(0), used(0) { bytes = blockSize * count; }

extern "C" {
// 0x80208640: destructor
void fn_80208640(BlockPool* self, int flags) {
    delete[] self->blocks;
    self->blocks = 0;
    delete[] self->used;
    self->used = 0;
    if (flags & 1)
        __builtin_delete(self);
}

void* fn_802086D0(BlockPool* self, const char* tag, int detail);

// 0x802086A8
void* fn_802086A8(BlockPool* self) { return fn_802086D0(self, 0, 0); }

// 0x802086D0: gives a free block, or one from the heap when the pool is full
void* fn_802086D0(BlockPool* self, const char* tag, int detail) {
    if (!self->blocks && self->count > 0) {
        self->blocks = new char[self->bytes];
        self->used = new char[self->count];
        fn_80255DF0(self->used, self->used + self->count, 0);
    }
    void* block = 0;
    if (self->blocks) {
        for (int i = 0; !block && i < self->count; ++i) {
            if (!self->used[i]) {
                self->used[i] = 1;
                block = self->blocks + i * self->blockSize;
            }
        }
    }
    if (!block)
        block = fn_8013890C(self->blockSize, tag, detail);
    return block;
}

// 0x802087C0: gives a block back
void fn_802087C0(BlockPool* self, char* block) {
    const char* end = self->blocks + self->bytes;
    if (block >= self->blocks && block < end)
        self->used[(block - self->blocks) / self->blockSize] = 0;
    else
        delete[] block;
}
}

inline float StepTowards(float current, float target, float limit) {
    float difference = target - current;
    if (difference < -limit)
        return current - limit;
    if (difference > limit)
        return current + limit;
    return target;
}

extern "C" {
// 0x80208828: moves each component towards the target
void ConstantBlend__8BlendingFR7vector3RC7vector3ff(vector3* current, const vector3* target, float rate, float time) {
    current->x = StepTowards(current->x, target->x, rate * time);
    current->y = StepTowards(current->y, target->y, rate * time);
    current->z = StepTowards(current->z, target->z, rate * time);
}

// 0x802088D4: box around a transformed box
void fn_802088D4(const matrix4& matrix, vector3& low, vector3& high) {
    vector3 oldLow, oldHigh;
    oldLow = low;
    oldHigh = high;
    low = matrix.GetTranslation();
    high = matrix.GetTranslation();
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 3; ++j) {
            float a = matrix.m[j][i] * (&oldLow.x)[j];
            float b = matrix.m[j][i] * (&oldHigh.x)[j];
            if (a < b) {
                low[i] += a;
                high[i] += b;
            } else {
                low[i] += b;
                high[i] += a;
            }
        }
    }
}
}

class CActor;
class CCamera;
#include "game/level.hpp"
class CActor {
public:
    char unknown0[46];
    unsigned char active;           // 46
    char unknown47[17];
    unsigned int flags;             // 64
    unsigned int renderFlags;       // 68
    vector3 position;               // 72
    int unknown84;
    CLevel* level;                  // 88
    char unknown92[23];
    unsigned char updateMode;       // 115
    char unknown116[492];
    // 608: table of virtual functions
#define SLOT(n) virtual void Slot##n();
#define SLOTS(n) SLOT(n##0) SLOT(n##1) SLOT(n##2) SLOT(n##3) SLOT(n##4) SLOT(n##5) SLOT(n##6) SLOT(n##7) SLOT(n##8) SLOT(n##9)
    SLOTS(1) SLOTS(2) SLOTS(3) SLOTS(4) SLOTS(5) SLOTS(6) SLOTS(7) SLOTS(8) SLOTS(9)
    SLOT(100) SLOT(101) SLOT(102) SLOT(103) SLOT(104) SLOT(105) SLOT(106)
    virtual void PlaceAtCamera();   // 98
#undef SLOTS
#undef SLOT
};
class CCamera : public CActor {
public:
    char unknown612[460];
    int following;                  // 1072
    vector3 followPosition;         // 1076
    void GetViewPosition(vector3& out) const {
        if (following)
            out = level->m_renderCamera->followPosition;
        else
            out = position;
    }
};
struct CGame {
    char unknown0[184];
    unsigned int renderFlags;       // 184
};

extern "C" {
extern CGame* _g_Game;
extern void* __vt__9CBackdrop[];
extern void* __vt__4CHUD[];
extern const float lbl_80289CCC;
CActor* __ct__6CActorFPCcPCcPCc_800BA2D4(CActor*, const char*, const char*, const char*);
void __dt__6CActorFv(CActor*, int);
void SetPosition__6CActorFRC7vector3(CActor*, const vector3&);
void AddPublicSetting__6CActorFQ26CActor17PublicSettingType(CActor*, int);
void SetRenderOrder__6CActorFSc(CActor*, int);
void Render__6CActorFv(CActor*);
void SetGlobalRenderFlags__5CGameFUi(CGame*, unsigned int);
void Initialize__9CBackdropFv(CActor*);
}
inline void SetTable(CActor* self, void** table) { *reinterpret_cast<void***>(&self->unknown116[492]) = table; }

extern "C" {
// 0x80208A08: constructor of CBackdrop
CActor* __ct__9CBackdropFPCcPCcPCc(CActor* self, const char* name, const char* type, const char* path) {
    __ct__6CActorFPCcPCcPCc_800BA2D4(self, name, type, path);
    SetTable(self, __vt__9CBackdrop);
    Initialize__9CBackdropFv(self);
    return self;
}

// 0x80208A4C: destructor
void __dt__9CBackdropFv(CActor* self, int flags) {
    SetTable(self, __vt__9CBackdrop);
    Initialize__9CBackdropFv(self);
    __dt__6CActorFv(self, flags);
}

// 0x80208A94: Initialize
void Initialize__9CBackdropFv(CActor* self) {
    SetRenderOrder__6CActorFSc(self, -100);
    self->renderFlags |= 0x2000;
}
}

// Both functions below have their own zero in retail. The first one is just before the 8-byte aligned constants of this unit.
struct EarlierZero {
    static float Get() { return lbl_80289CCC; }
};
struct Zero {
    static float Get() { return 0.0f; }
};
template <class ZeroSource> inline void CameraPosition(const CActor* self, vector3& out) {
    if (self->level && self->level->m_renderCamera)
        self->level->m_renderCamera->GetViewPosition(out);
    else
        out.x = out.y = out.z = ZeroSource::Get();
}

extern "C" {
// 0x80208AD0: GetCurrentCameraPosition
void GetCurrentCameraPosition__9CBackdropFR7vector3(const CActor* self, vector3& out) { CameraPosition<EarlierZero>(self, out); }

// 0x80208B54: keeps the backdrop around the camera
void fn_80208B54(CActor* self) {
    vector3 position;
    CameraPosition<Zero>(self, position);
    SetPosition__6CActorFRC7vector3(self, position);
}

// 0x80208BE8: Render
void Render__9CBackdropFv(CActor* self) {
    self->PlaceAtCamera();
    unsigned int flags = _g_Game->renderFlags;
    SetGlobalRenderFlags__5CGameFUi(_g_Game, 0x35000000);
    Render__6CActorFv(self);
    SetGlobalRenderFlags__5CGameFUi(_g_Game, flags);
}
}

// Strings of the inline functions in x_debug.hpp. Retail has them once for every original source file; this unit joins several.
extern const char lbl_80289CD4[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_80289D00[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_80289D1C[] = "Filename not saved in release builds.";
extern const char lbl_80289D44[] = "[Hud]";

class CScreenSprite {
public:
    char unknown0[76];
    // 76: table of virtual functions
    virtual void Slot1();
    virtual void Update(float time);
    virtual void Render();
};
typedef x_std::list<CScreenSprite*> SpriteList;
struct SpriteIterator {
    SpriteList::link* position;
    CScreenSprite*& operator*() const { return reinterpret_cast<SpriteList::node*>(position)->value; }
    SpriteIterator& operator++() {
        position = position->next;
        return *this;
    }
    bool operator!=(const SpriteIterator& other) const { return position != other.position; }
};
inline bool Differs(const SpriteList::link* a, const SpriteList::link* b) { return a != b; }
struct DebugOptions {
    int unknown0[4];
    int showHud;                    // 16
};
extern "C" {
extern DebugOptions lbl_8030A908;
SpriteIterator begin__Q25x_std60list_P13CScreenSprite_Q25x_std27allocator_P13CScreenSprite__Fv(SpriteList*);
SpriteIterator end__Q25x_std60list_P13CScreenSprite_Q25x_std27allocator_P13CScreenSprite__Fv(SpriteList*);
SpriteIterator erase__Q25x_std60list_P13CScreenSprite_Q25x_std27allocator_P13CScreenSprite__FQ35x_std60list_P13CScreenSprite_Q25x_std27allocator_P13CScreenSprite__8iterator(SpriteList*, SpriteIterator);
void __ct__Q25x_std60list_P13CScreenSprite_Q25x_std27allocator_P13CScreenSprite__FRCQ25x_std27allocator_P13CScreenSprite_(SpriteList*, const x_std::allocator&);
void __dt__Q25x_std60list_P13CScreenSprite_Q25x_std27allocator_P13CScreenSprite__Fv(SpriteList*, int);
void push_back__Q25x_std60list_P13CScreenSprite_Q25x_std27allocator_P13CScreenSprite__FRCP13CScreenSprite(SpriteList*, CScreenSprite* const&);
}

class CHUD : public CActor {
public:
    int unknown612;
    char sprites[20];               // 616
    CCamera* camera;                // 636

    SpriteList* Sprites() { return reinterpret_cast<SpriteList*>(sprites); }
    bool IsShown() const {
        bool shown = true;
        if (!(flags & 64))
            shown = false;
        return shown;
    }
    bool IsVisible() const { return IsShown() && active; }
    void Update(float time);
    void AddSprite(void* sprite);
};

extern "C" {
void fn_80208EF4(CHUD*);

// 0x80208C54: Render
void Render__4CHUDFv(CHUD* self) {
    if (self->IsVisible() && lbl_8030A908.showHud && (!self->camera || self->level->m_renderCamera == self->camera)) {
        SpriteIterator it;
        for (it = begin__Q25x_std60list_P13CScreenSprite_Q25x_std27allocator_P13CScreenSprite__Fv(self->Sprites()); it != end__Q25x_std60list_P13CScreenSprite_Q25x_std27allocator_P13CScreenSprite__Fv(self->Sprites()); ++it)
            (*it)->Render();
    }
}

// 0x80208D58: RemoveSprite
bool RemoveSprite__4CHUDFPC13CScreenSprite(CHUD* self, const CScreenSprite* sprite) {
    CScreenSprite* found = 0;
    SpriteIterator position;
    if (sprite) {
        for (SpriteList::link* it = begin__Q25x_std60list_P13CScreenSprite_Q25x_std27allocator_P13CScreenSprite__Fv(self->Sprites()).position; Differs(it, end__Q25x_std60list_P13CScreenSprite_Q25x_std27allocator_P13CScreenSprite__Fv(self->Sprites()).position) && !found; it = it->next) {
            if (reinterpret_cast<SpriteList::node*>(it)->value == sprite) {
                position.position = it;
                erase__Q25x_std60list_P13CScreenSprite_Q25x_std27allocator_P13CScreenSprite__FQ35x_std60list_P13CScreenSprite_Q25x_std27allocator_P13CScreenSprite__8iterator(self->Sprites(), position);
                found = reinterpret_cast<SpriteList::node*>(it)->value;
            }
        }
    }
    return found != 0;
}

// 0x80208E2C: constructor
CHUD* __ct__4CHUDFPC7CCamera(CHUD* self, CCamera* camera) {
    __ct__6CActorFPCcPCcPCc_800BA2D4(self, "[Hud]", 0, 0);
    SetTable(self, __vt__4CHUD);
    __ct__Q25x_std60list_P13CScreenSprite_Q25x_std27allocator_P13CScreenSprite__FRCQ25x_std27allocator_P13CScreenSprite_(self->Sprites(), x_std::allocator());
    fn_80208EF4(self);
    self->camera = camera;
    SetRenderOrder__6CActorFSc(self, 113);
    return self;
}

// 0x80208EA0: destructor
void __dt__4CHUDFv(CHUD* self, int flags) {
    SetTable(self, __vt__4CHUD);
    fn_80208EF4(self);
    __dt__Q25x_std60list_P13CScreenSprite_Q25x_std27allocator_P13CScreenSprite__Fv(self->Sprites(), 2);
    __dt__6CActorFv(self, flags);
}

// 0x80208EF4
void fn_80208EF4(CHUD* self) {
    self->camera = 0;
    self->updateMode = 2;
    AddPublicSetting__6CActorFQ26CActor17PublicSettingType(self, 0x80000);
}
}

// 0x80208F28
void CHUD::Update(float time) {
    if (active) {
        SpriteIterator it;
        for (it = begin__Q25x_std60list_P13CScreenSprite_Q25x_std27allocator_P13CScreenSprite__Fv(Sprites()); it != end__Q25x_std60list_P13CScreenSprite_Q25x_std27allocator_P13CScreenSprite__Fv(Sprites()); ++it)
            (*it)->Update(time);
    }
}

// 0x80208FE4
void CHUD::AddSprite(void* sprite) {
    CScreenSprite* added = static_cast<CScreenSprite*>(sprite);
    if (added)
        push_back__Q25x_std60list_P13CScreenSprite_Q25x_std27allocator_P13CScreenSprite__FRCP13CScreenSprite(Sprites(), added);
}

// 44 bytes: the constants of the next original source file start on an 8-byte boundary.
extern const char lbl_80289D54[44] = "Blocking on an async load for CRC=%x.\n";
extern const char lbl_80289D80[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_80289DAC[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_80289DC8[40] = "Filename not saved in release builds.";

// Counted handle of an animation or a morph animation.
struct AnimationHandle {
    unsigned int index;
    ResourceTable* table;
    void* Get() const { return table->Data(index); }
};
// Animation of a skeleton.
inline const AnimationHandle& HandleAt(const AnimationHandle* handles, unsigned int index) { return handles[index]; }
struct AnimationStream {
    int unknown0[3];
    int frameCount;                 // 12
    int unknown16[15];
    float duration;                 // 76
    int frameRate;                  // 80
};
struct MeshData {
    int unknown0;
    AnimationHandle* animations;    // 4
    int unknown8[3];
    AnimationHandle* morphs;        // 20
    int unknown24[3];
    short* morphOfAnimation;        // 36, -1: none
    int unknown40[2];
    int animationCount;             // 48
    const short& MorphOf(int index) const { return morphOfAnimation[index]; }
};

// One animation to play.
struct AnimationRequest {
    int index;
    int mode;                       // 4
    int masks;                      // 8
    float speed;                    // 12
    int blendCurve;                 // 16
    float blendTime;                // 20
    int flags;                      // 24, 1: wait for the end, 2: keep the phase
    AnimationRequest() : index(-1), mode(0), masks(0), speed(1.0f), blendCurve(0), blendTime(0.0f), flags(0) {}
};
inline const AnimationRequest& RequestAt(const x_std::vector<AnimationRequest>& list, unsigned int index) { return list.first[index]; }
// Position in an animation stream.
struct StreamControl {
    int index;                      // -1: none
    float time;                     // 4
    float speed;                    // 8
    float weight;                   // 12
    int mode;                       // 16
    short forward;                  // 20
    short frame;                    // 22
    short nextFrame;                // 24
    float fraction;                 // 28, between the two frames
    float blend;                    // 32
    vector3 keep;                   // 36
    vector3 remove;                 // 48
    StreamControl()
        : index(-1), time(0.0f), speed(1.0f), weight(1.0f), mode(0), forward(1), frame(0), nextFrame(0), fraction(0.0f), blend(1.0f),
          keep(1.0f, 1.0f, 1.0f), remove(0.0f, 0.0f, 0.0f) {}
};
struct BonePose {
    quaternion rotation;
    vector4 translation;            // 16
    BonePose() : rotation(0.0f, 0.0f, 0.0f, 1.0f), translation(0.0f, 0.0f, 0.0f, 0.0f) {}
};
struct HotPoint {
    int bone;                       // -1: none
    vector3 offset;                 // 4
};
struct MeshOverride {
    int enabled;
    int index;                      // 4
    int unknown8;
    int unknown12;
    MeshOverride() : enabled(0), index(-1), unknown8(0), unknown12(0) {}
};
struct MorphLayer {
    int active;
    float time;                     // 4
    float weight;                   // 8
    int stream;                     // 12
    float scale;                    // 16
    float fadeIn;                   // 20
    float hold;                     // 24
    float fadeOut;                  // 28
    MorphLayer() : active(0), time(0.0f), weight(0.0f), stream(-1), scale(1.0f), fadeIn(0.0f), hold(0.0f), fadeOut(0.0f) {}
};
struct MorphTable {
    int count;
    char* entries;                  // 4
    ~MorphTable() {
        delete[] entries;
        entries = 0;
    }
};
struct MorphData {
    int unknown0[8];
    float weight;                   // 32
};
struct MeshPart {
    float visibility;
    int material;                   // 4
    int unknown8;
    int next;                       // 12, -1: last
};
inline const MeshPart& Part(const x_std::vector<MeshPart>& parts, unsigned int index) { return parts.first[index]; }
inline MeshPart& Part(x_std::vector<MeshPart>& parts, unsigned int index) { return parts.first[index]; }
struct MeshResource {
    int unknown0[4];
    x_std::vector<MeshPart> parts;  // 16
    int unknown32[12];
    int boneCount;                  // 80: start of the skeleton
    int unknown84[3];
    void* morphTargets;             // 96
    x_std::vector<HandleD> morphs;  // 100
    void* Skeleton() { return &boneCount; }
    int MaterialOf(int index) const { return index >= 0 ? Part(parts, index).material : -1; }
    int NextOf(int index) const { return Part(parts, index).next; }
};
struct MeshMaterial {
    int unknown0[5];
    unsigned int flags;             // 20
};
struct MaterialManager {
    char unknown0[5136];
    MeshMaterial* materials[1];     // 5136
    void SetFlags(int index, unsigned int flags) {
        if (index >= 0) {
            MeshMaterial* material = materials[index];
            if (material)
                material->flags |= flags;
        }
    }
    void ClearFlags(int index, unsigned int flags) {
        if (index >= 0) {
            MeshMaterial* material = materials[index];
            if (material)
                material->flags &= ~flags;
        }
    }
};
inline const AnimationHandle& MorphHandle(const x_std::vector<HandleD>& list, unsigned int index) {
    return reinterpret_cast<const AnimationHandle&>(list.first[index]);
}
inline void* MorphAt(int index, const MeshResource* resource) {
    void* stream = 0;
    if (index >= 0 && index < static_cast<int>(resource->morphs.size()))
        stream = MorphHandle(resource->morphs, index).Get();
    return stream;
}
typedef float (*BlendCurve)(float);
struct view;

class CMesh {
public:
    int unknown0;
    MeshData* data;                 // 4
    int unknown8[2];
    vector3 center;                 // 16
    vector3 size;                   // 28
    char unknown40[48];
    // 88: table of virtual functions
    CMesh(MeshResource* resource);
    virtual ~CMesh();
#define SLOT(n) virtual void Slot##n();
    SLOT(2) SLOT(3) SLOT(4) SLOT(5) SLOT(6) SLOT(7) SLOT(8) SLOT(9) SLOT(10) SLOT(11) SLOT(12) SLOT(13) SLOT(14)
    SLOT(15) SLOT(16) SLOT(17) SLOT(18) SLOT(19) SLOT(20) SLOT(21) SLOT(22) SLOT(23) SLOT(24) SLOT(25) SLOT(26)
    SLOT(27) SLOT(28) SLOT(29)
    virtual void GetBoneMatrix(int bone, matrix4& out);     // 30
    SLOT(31) SLOT(32) SLOT(33) SLOT(34) SLOT(35) SLOT(36) SLOT(37) SLOT(38) SLOT(39) SLOT(40) SLOT(41) SLOT(42)
    virtual void ResetOverride(int index);                  // 43
#undef SLOT
    void SetAnimation(const AnimationRequest& request);

    int AnimationCount() const {
        int count = 0;
        if (data)
            count = data->animationCount;
        return count;
    }
    AnimationStream* Animation(int index) const {
        AnimationStream* stream = 0;
        if (data && index != -1) {
            if (index >= 0 && index < data->animationCount)
                stream = static_cast<AnimationStream*>(HandleAt(data->animations, index).Get());
        }
        return stream;
    }
    void* MorphOf(int index) const {
        void* stream = 0;
        if (data && index != -1) {
            int morph = data->MorphOf(index);
            if (morph != -1)
                stream = HandleAt(data->morphs, morph).Get();
        }
        return stream;
    }
};

class CDynamicMeshBase : public CMesh {
public:
    virtual ~CDynamicMeshBase();    // __dt__16CDynamicMeshBaseFv; keeps the table of virtual functions out of this file
    MeshResource* resource;         // 92
    int options;                    // 96, 1: always visible, 2: stays at the origin
    // Queue of animations and the one that is playing, for each of the two channels.
    int current;                    // 100, -1: none waiting
    int count;                      // 104
    AnimationRequest requests[3];   // 108
    StreamControl control;          // 192
    int secondCurrent;              // 252
    int secondCount;                // 256
    AnimationRequest secondRequests[3];     // 260
    StreamControl secondControl;    // 344
    float startTimes[2];            // 404
    int waitForEnd;                 // 412
    int state;                      // 416
    int loops[2];                   // 420
    int started;                    // 428, 2: blends from the last pose
    float blendTime;                // 432
    float blendLength;              // 436
    float poseBlend;                // 440
    int blending;                   // 444, both channels play
    float blend;                    // 448
    BlendCurve curve;               // 452
    vector3 rootPosition;           // 456
    vector3 lastRootPosition;       // 468
    vector3 rootMovement;           // 480
    quaternion rootRotation;        // 492
    BonePose* poses[2];             // 508
    int fromPose;                   // 516
    int toPose;                     // 520
    char* unknown524;
    vector3 unknown528;
    vector3 offset;                 // 540
    vector3 lastOffset;             // 552
    int unknown564[3];
    matrix4 root;                   // 576
    float speedRange[2];            // 640
    float secondSpeedRange[2];      // 648
    float unknown656;
    float unknown660;
    MorphTable* morphTable;         // 664
    MorphData* morphData;           // 668
    int activeMorphs;               // 672
    MorphLayer* morphLayers;        // 676
    float lastTime;                 // 680
    float time;                     // 684
    float secondLastTime;           // 688
    float secondTime;               // 692
    int hotPointCount;              // 696
    HotPoint* hotPoints;            // 700
    matrix4* hotPointMatrices;      // 704
    MeshOverride* overrides;        // 708

    CDynamicMeshBase(MeshResource* resource);

    bool Waiting() const { return current != -1; }
    int PlayingAnimation() const {
        if (!blending)
            return control.index;
        if (blend < 0.5f)
            return control.index;
        return secondControl.index;
    }
    int CurrentAnimation() const { return Waiting() ? requests[current].index : PlayingAnimation(); }
};

extern "C" {
extern void* lbl_802D2A80[];
extern ResourceTable* gMorphResourceManager;
extern MaterialManager* _g_pMaterialManager;
extern int (*_STDIO_FileExists)(const char*);
void ReportSeriousError__5CGameFPCce(CGame*, const char*, ...);
void LogWarning__5CGameFPCce(CGame*, const char*, ...);
void GetDataFileName__5CGameCFPCcPc(const CGame*, const char*, char*);
view* ENG_GetActiveView__Fv();
int SphereInView__4viewFQ24view6systemRC7vector3f(view*, int, const vector3&, float);
int SphereOnViewFrustum__4viewFQ24view6systemRC7vector3f(view*, int, const vector3&, float);
void GetBindMatrix__Q24Anim9CSkeletonCFiR7matrix4(void* skeleton, int bone, matrix4& out);
void EvaluateLocalRoot__Q24Anim9CSkeletonCFR7vector3R10quaternioniPPCQ24Anim15CSkeletonStreamPPCQ24Anim11CStreamDataPQ24Anim16CEvaluatedStreamPQ24Anim16CEvaluatedStreamf(void* skeleton, vector3& position, quaternion& rotation, int count, AnimationStream** streams, StreamControl** controls,
                 BonePose* from, BonePose* to, float blend);
void Evaluate__Q24Anim9CSkeletonCFP7matrix4RC7matrix4iPPCQ24Anim15CSkeletonStreamPPCQ24Anim11CStreamDataPQ24Anim16CEvaluatedStreamPQ24Anim16CEvaluatedStreamfPQ24Anim13CBoneOverride(void* skeleton, matrix4* bones, const matrix4& root, int count, AnimationStream** streams, StreamControl** controls,
                 BonePose* from, BonePose* to, float blend, MeshOverride* overrides);
void fn_800F6FA8(void* skeleton, matrix4* bones, const matrix4& root);
int UpdateTime__Q24Anim15CSkeletonStreamCFRQ24Anim11CStreamDataf(const AnimationStream* stream, StreamControl& control, float time);
void GetRotateKey__Q24Anim15CSkeletonStreamCFiiR10quaternion(const AnimationStream* stream, int bone, int frame, quaternion& rotation);
void GetTranslateKey__Q24Anim15CSkeletonStreamCFiiRQ24Anim8CVector3(const AnimationStream* stream, int bone, int frame, vector3& translation);
vector3 TransformByBindMatrix__Q24Anim9CSkeletonCFiRC7vector3(void* skeleton, int bone, const vector3& offset);
void __dt__5CMeshFv(CDynamicMeshBase*, int);
float GetAnimationDuration__5CMeshCFi(const CMesh*, int index);
void Update__Q25Morph10CLayerDataFf(MorphLayer*, float time);
void Reset__Q25Morph11CMorphTableFv(MorphTable*);
void UpdateKeys__Q25Morph12CMorphStreamCFRQ24Anim11CStreamDataf(void* stream, MorphData*, float time);
void Evaluate__Q25Morph12CMorphStreamCFRQ25Morph11CMorphTableRCQ25Morph17CMorphTargetsBaseRCQ24Anim11CStreamDatai(void* stream, MorphTable*, void* targets, MorphData*, int layer);
void Evaluate__Q25Morph12CMorphStreamCFRQ25Morph11CMorphTableRCQ25Morph17CMorphTargetsBasefi(void* stream, MorphTable*, void* targets, float weight, int layer);
matrix4 fn_802213BC(const matrix4&, const matrix4&);
void reserve__Q25x_std112vector_39TResourceHandle_Q25Morph12CMorphStream__Q25x_std52allocator_39TResourceHandle_Q25Morph12CMorphStream___FUi(x_std::vector<HandleD>*, unsigned int);
HandleD LoadResource__40TResourceManager_Q25Morph12CMorphStream_FPCc(ResourceTable*, const char*);
void push_back__Q25x_std112vector_39TResourceHandle_Q25Morph12CMorphStream__Q25x_std52allocator_39TResourceHandle_Q25Morph12CMorphStream___FRC39TResourceHandle_Q25Morph12CMorphStream_(x_std::vector<HandleD>*, const HandleD&);
int FindResource__40TResourceManager_Q25Morph12CMorphStream_CFPCc(ResourceTable*, const char*);
void Initialize__16CDynamicMeshBaseFv(CDynamicMeshBase*);
void SetInitialAnim__16CDynamicMeshBaseFv(CDynamicMeshBase*);
void SetupNextAnim__16CDynamicMeshBaseFf(CDynamicMeshBase*, float);
void UpdateMorphs__16CDynamicMeshBaseFf(CDynamicMeshBase*, float);
void GetTranslationMasks__16CDynamicMeshBaseFUiR7vector3R7vector3(CDynamicMeshBase*, unsigned int masks, vector3& keep, vector3& remove);
void EvaluateHotPoints__16CDynamicMeshBaseFRC7matrix4PC7matrix4(CDynamicMeshBase*, const matrix4& root, const matrix4* bones);
BlendCurve GetBlendEval__16CDynamicMeshBaseCFQ25CMesh10eBlendType(const CDynamicMeshBase*, int type);
float BlendEvalLinear__16CDynamicMeshBaseFf(float);
}

// 0x80209018
CDynamicMeshBase::CDynamicMeshBase(MeshResource* resource_) : CMesh(resource_), resource(resource_) {
    Initialize__16CDynamicMeshBaseFv(this);
    if (resource)
        reserve__Q25x_std112vector_39TResourceHandle_Q25Morph12CMorphStream__Q25x_std52allocator_39TResourceHandle_Q25Morph12CMorphStream___FUi(&resource->morphs, 30);
}

extern "C" {
// 0x802091D4: destructor
void __dt__16CDynamicMeshBaseFv(CDynamicMeshBase* self, int flags) {
    *reinterpret_cast<void***>(&self->unknown40[48]) = lbl_802D2A80;
    delete[] self->poses[0];
    self->poses[1] = 0;
    self->poses[0] = 0;
    delete[] self->unknown524;
    self->unknown524 = 0;
    self->hotPoints = 0;
    delete[] self->hotPointMatrices;
    self->hotPointMatrices = 0;
    delete[] self->overrides;
    self->overrides = 0;
    delete self->morphTable;
    self->morphTable = 0;
    delete[] self->morphData;
    self->morphData = 0;
    delete[] self->morphLayers;
    self->morphLayers = 0;
    Initialize__16CDynamicMeshBaseFv(self);
    __dt__5CMeshFv(self, flags);
}

// 0x802092D4: Initialize
void Initialize__16CDynamicMeshBaseFv(CDynamicMeshBase* self) {
    self->options = 0;
    self->current = -1;
    self->count = 0;
    self->secondCurrent = -1;
    self->secondCount = 0;
    self->startTimes[0] = 0.0f;
    self->startTimes[1] = 0.0f;
    self->waitForEnd = 0;
    self->state = 0;
    self->loops[0] = 0;
    self->loops[1] = 0;
    self->started = 0;
    self->blendTime = 0.0f;
    self->blendLength = 0.0f;
    self->poseBlend = 1.0f;
    self->blending = 0;
    self->blend = 0.0f;
    self->curve = 0;
    self->time = 0.0f;
    self->lastTime = 0.0f;
    self->secondTime = 0.0f;
    self->secondLastTime = 0.0f;
    self->rootPosition.SetZero();
    self->lastRootPosition.SetZero();
    self->rootMovement.SetZero();
    self->rootRotation.SetIdentity();
    self->toPose = 1;
    self->poses[1] = 0;
    self->poses[0] = 0;
    self->fromPose = 0;
    self->unknown524 = 0;
    self->unknown528.SetZero();
    self->offset.SetZero();
    self->lastOffset.SetZero();
    self->root.SetIdentity();
    self->hotPointCount = 0;
    self->hotPoints = 0;
    self->hotPointMatrices = 0;
    self->control.index = -1;
    self->control.mode = 0;
    self->secondControl.index = -1;
    self->secondControl.mode = 0;
    self->current = 0;
    self->count = 1;
    self->requests[0].index = 0;
    self->current = -1;
    self->count = 0;
    self->startTimes[0] = 0.0f;
    self->startTimes[1] = 0.0f;
    self->secondCurrent = -1;
    self->secondCount = 0;
    self->curve = BlendEvalLinear__16CDynamicMeshBaseFf;
    self->overrides = 0;
    self->unknown528.Set(0.0f, 0.0f, 0.0f);
    self->speedRange[0] = 1.0f;
    self->speedRange[1] = 1.0f;
    self->secondSpeedRange[0] = 1.0f;
    self->secondSpeedRange[1] = 1.0f;
    self->unknown656 = 1.0f;
    self->unknown660 = 1.0f;
    self->morphTable = 0;
    self->morphData = 0;
    self->activeMorphs = 0;
    self->morphLayers = 0;
}

// 0x802094A4: InitBlendStream
void InitBlendStream__16CDynamicMeshBaseFv(CDynamicMeshBase* self) {
    int count = self->resource->boneCount;
    BonePose* poses = new BonePose[count * 2];
    self->poses[0] = poses;
    self->poses[1] = poses + count;
    for (int i = 0; i < count; ++i) {
        self->poses[0][i].rotation.SetIdentity();
        self->poses[0][i].translation.SetZero();
        self->poses[1][i].rotation.SetIdentity();
        self->poses[1][i].translation.SetZero();
    }
}

// 0x802095D0: GetHotPoint
void GetHotPoint__16CDynamicMeshBaseCFiR7matrix4(const CDynamicMeshBase* self, int index, matrix4& out) {
    const HotPoint& point = self->hotPoints[index];
    if (point.bone != -1) {
        out = self->hotPointMatrices[index];
        out.Translate(TransformByBindMatrix__Q24Anim9CSkeletonCFiRC7vector3(self->resource->Skeleton(), point.bone, point.offset));
    } else {
        out = self->hotPointMatrices[index];
    }
}

}
inline void MoveInto(matrix4& matrix, const matrix4& parent) { matrix = fn_802213BC(parent, matrix); }
extern "C" {
// 0x802097B8: GetCollisionHotPoint
void GetCollisionHotPoint__16CDynamicMeshBaseCFiR7matrix4(const CDynamicMeshBase* self, int index, matrix4& out) {
    const HotPoint& point = self->hotPoints[index];
    if (point.bone != -1) {
        GetBindMatrix__Q24Anim9CSkeletonCFiR7matrix4(self->resource->Skeleton(), point.bone, out);
        out.Translate(point.offset);
        MoveInto(out, self->hotPointMatrices[index]);
    } else {
        out = self->hotPointMatrices[index];
    }
}

// 0x802099C8: SetAnimation
void SetAnimation__16CDynamicMeshBaseFRC9CAnimData(CDynamicMeshBase* self, const AnimationRequest& request) {
    if (!self->AnimationCount())
        return;
    self->current = 0;
    self->count = 1;
    self->requests[0] = request;
    switch (request.mode) {
    case 2:
    case 3:
    case 6:
    case 7: {
        const AnimationStream* stream = self->Animation(request.index);
        self->startTimes[0] = stream->duration - 1.0f / stream->frameRate;
        break;
    }
    default:
        self->startTimes[0] = 0.0f;
        break;
    }
    self->secondCount = 0;
    if (!self->started) {
        self->secondRequests[0].blendCurve = 0;
        self->requests[0].blendCurve = 0;
        SetInitialAnim__16CDynamicMeshBaseFv(self);
        self->started = 1;
    }
}

// 0x80209B54: SetAnimation with a list. All but the last one wait for their end.
void SetAnimation__16CDynamicMeshBaseFRCQ25x_std50vector_9CAnimData_Q25x_std21allocator_9CAnimData__(CDynamicMeshBase* self, const x_std::vector<AnimationRequest>& list) {
    if (!self->AnimationCount())
        return;
    for (unsigned int i = 0; i < list.size(); ++i) {
        self->requests[i] = RequestAt(list, i);
        if (i < list.size() - 1) {
            self->requests[i].flags |= 1;
            switch (self->requests[i].mode) {
            case 0:
                self->requests[i].mode = 1;
                break;
            case 1:
                break;
            case 2:
                self->requests[i].mode = 3;
                break;
            case 3:
                break;
            case 4:
                self->requests[i].mode = 5;
                break;
            case 5:
                break;
            case 6:
                self->requests[i].mode = 7;
                break;
            }
        }
    }
    self->current = 0;
    self->count = list.size();
    self->startTimes[0] = 0.0f;
    self->secondCount = 0;
    if (!self->started) {
        self->secondRequests[0].blendCurve = 0;
        self->requests[0].blendCurve = 0;
    }
}

// 0x80209D04: SetInitialAnim
void SetInitialAnim__16CDynamicMeshBaseFv(CDynamicMeshBase* self) {
    if (self->current == -1)
        return;
    const AnimationStream* stream = self->Animation(self->requests[self->current].index);
    vector3 translation;
    GetTranslateKey__Q24Anim15CSkeletonStreamCFiiRQ24Anim8CVector3(stream, 0, 0, translation);
    self->poses[0][0].translation = self->poses[1][0].translation = Point(translation);
    self->rootPosition = vector3(translation);
    {
        quaternion rotation;
        GetRotateKey__Q24Anim15CSkeletonStreamCFiiR10quaternion(stream, 0, 0, rotation);
        self->poses[0][0].rotation = self->poses[1][0].rotation = rotation;
    }
    self->rootRotation = self->poses[0][0].rotation;
    self->started = 1;
    SetupNextAnim__16CDynamicMeshBaseFf(self, 0.0f);
}
}

extern "C" {
// 0x80209F10: Update. Gives the times of the playing animation before and after.
void Update__16CDynamicMeshBaseFf(CDynamicMeshBase* self, float time, float& before, float& after) {
    if (!self->AnimationCount() || (self->control.index == -1 && self->current == -1)) {
        before = after = 0.0f;
        return;
    }
    vector3 remove(0.0f, 0.0f, 0.0f);
    vector3 secondRemove(0.0f, 0.0f, 0.0f);
    if (self->control.index != -1)
        remove = self->control.remove;
    if (self->secondControl.index != -1)
        secondRemove = self->secondControl.remove;
    AnimationStream* secondStream = 0;
    bool changed = false;
    if (!self->waitForEnd && self->current != -1) {
        switch (self->started) {
        case 0:
            changed = true;
            SetupNextAnim__16CDynamicMeshBaseFf(self, 0.0f);
            self->poseBlend = 1.0f;
            break;
        case 1:
        case 2:
            SetupNextAnim__16CDynamicMeshBaseFf(self, 0.0f);
            changed = true;
            break;
        }
    }
    if (self->blending) {
        self->control.blend = self->blend;
        self->secondControl.blend = 1.0f - self->blend;
        float amount = self->curve(self->blend);
        self->control.weight = Lerp(self->speedRange[0], self->speedRange[1], amount);
        self->secondControl.weight = Lerp(self->secondSpeedRange[0], self->secondSpeedRange[1], amount);
    } else {
        self->secondControl.weight = 1.0f;
        self->control.weight = 1.0f;
    }
    self->lastTime = self->control.time;
    AnimationStream* stream = self->Animation(self->control.index);
    self->state = UpdateTime__Q24Anim15CSkeletonStreamCFRQ24Anim11CStreamDataf(stream, self->control, time);
    self->time = self->control.time;
    if (self->state == 1 || self->state == 2)
        ++self->loops[0];
    if (self->secondControl.index != -1) {
        self->secondLastTime = self->secondControl.time;
        secondStream = self->Animation(self->secondControl.index);
        UpdateTime__Q24Anim15CSkeletonStreamCFRQ24Anim11CStreamDataf(secondStream, self->secondControl, time);
        self->secondTime = self->secondControl.time;
    }
    switch (self->started) {
    case 0:
    case 1:
        self->poseBlend = 1.0f;
        break;
    case 2:
        self->blendTime += time;
        if (self->blendTime >= self->blendLength) {
            self->blendTime = self->blendLength;
            self->started = 1;
        }
        self->poseBlend = 0.0f;
        if (self->blendLength != 0.0f)
            self->poseBlend = self->curve(self->blendTime / self->blendLength);
        break;
    }
    if (changed) {
        self->lastOffset = self->offset;
        BonePose* pose = self->poses[self->toPose];
        vector3 translation;
        GetTranslateKey__Q24Anim15CSkeletonStreamCFiiRQ24Anim8CVector3(stream, 0, 0, translation);
        vector3 start;
        start = vector3(translation);
        vector4& value = pose->translation;
        value.x = Lerp(value.x, start.x, remove.x);
        value.y = Lerp(value.y, start.y, remove.y);
        value.z = Lerp(value.z, start.z, remove.z);
    }
    AnimationStream* streams[2];
    StreamControl* controls[2];
    int count = 1;
    streams[0] = stream;
    controls[0] = &self->control;
    if (self->blending) {
        streams[1] = secondStream;
        controls[1] = &self->secondControl;
        count = 2;
    }
    EvaluateLocalRoot__Q24Anim9CSkeletonCFR7vector3R10quaternioniPPCQ24Anim15CSkeletonStreamPPCQ24Anim11CStreamDataPQ24Anim16CEvaluatedStreamPQ24Anim16CEvaluatedStreamf(self->resource->Skeleton(), self->rootPosition, self->rootRotation, count, streams, controls, self->poses[self->fromPose],
                self->poses[self->toPose], self->poseBlend);
    self->rootPosition.x *= self->control.keep.x;
    self->rootPosition.y *= self->control.keep.y;
    self->rootPosition.z *= self->control.keep.z;
    if (changed) {
        vector3 translation;
        GetTranslateKey__Q24Anim15CSkeletonStreamCFiiRQ24Anim8CVector3(stream, 0, 0, translation);
        self->rootMovement = self->rootPosition - vector3(translation);
    } else if (self->state != 2) {
        if (self->state == 1) {
            vector3 translation;
            GetTranslateKey__Q24Anim15CSkeletonStreamCFiiRQ24Anim8CVector3(stream, 0, stream->frameCount - 1, translation);
            self->rootMovement = vector3(translation) - self->lastRootPosition;
            GetTranslateKey__Q24Anim15CSkeletonStreamCFiiRQ24Anim8CVector3(stream, 0, 0, translation);
            self->rootMovement += self->rootPosition - vector3(translation);
        } else {
            self->rootMovement = self->rootPosition - self->lastRootPosition;
        }
    }
    self->rootMovement.x *= self->control.remove.x;
    self->rootMovement.y *= self->control.remove.y;
    self->rootMovement.z *= self->control.remove.z;
    self->offset.x = self->rootPosition.x * (1.0f - self->control.remove.x);
    self->offset.y = self->rootPosition.y * (1.0f - self->control.remove.y);
    self->offset.z = self->rootPosition.z * (1.0f - self->control.remove.z);
    {
        vector3 translation;
        GetTranslateKey__Q24Anim15CSkeletonStreamCFiiRQ24Anim8CVector3(stream, 0, 0, translation);
        vector3 start;
        start = vector3(translation);
        self->offset.x += start.x * self->control.remove.x;
        self->offset.y += start.y * self->control.remove.y;
        self->offset.z += start.z * self->control.remove.z;
        self->offset = Lerp(self->lastOffset, self->offset, self->poseBlend);
    }
    self->lastRootPosition = self->rootPosition;
    if (self->state)
        self->waitForEnd = 0;
    if (self->morphTable)
        UpdateMorphs__16CDynamicMeshBaseFf(self, time);
    if (!self->blending) {
        before = self->lastTime;
        after = self->time;
    } else if (self->blend < 0.5f) {
        before = self->lastTime;
        after = self->time;
    } else {
        before = self->secondLastTime;
        after = self->secondTime;
    }
}

// 0x8020A77C: SetupNextAnim
void SetupNextAnim__16CDynamicMeshBaseFf(CDynamicMeshBase* self, float) {
    const AnimationRequest& request = self->requests[self->current];
    int oldIndex = self->control.index;
    float oldTime = self->control.time;
    self->control.index = request.index;
    self->control.time = self->startTimes[0];
    self->startTimes[0] = 0.0f;
    self->control.mode = request.mode;
    GetTranslationMasks__16CDynamicMeshBaseFUiR7vector3R7vector3(self, request.masks, self->control.keep, self->control.remove);
    self->control.speed = request.speed;
    self->blendLength = request.blendTime;
    self->blendTime = 0.0f;
    self->curve = GetBlendEval__16CDynamicMeshBaseCFQ25CMesh10eBlendType(self, request.blendCurve);
    self->loops[0] = 0;
    self->control.blend = 0.0f;
    self->blending = 0;
    self->waitForEnd = request.flags & 1;
    if (self->secondCurrent != -1) {
        const AnimationRequest& other = self->secondRequests[self->secondCurrent];
        self->secondControl.index = other.index;
        self->secondControl.time = self->startTimes[1];
        self->startTimes[1] = 0.0f;
        self->secondControl.mode = other.mode;
        GetTranslationMasks__16CDynamicMeshBaseFUiR7vector3R7vector3(self, other.masks, self->secondControl.keep, self->secondControl.remove);
        self->secondControl.speed = other.speed;
        self->blendLength = other.blendTime;
        self->blendTime = 0.0f;
        self->curve = GetBlendEval__16CDynamicMeshBaseCFQ25CMesh10eBlendType(self, other.blendCurve);
        self->loops[1] = 0;
        self->secondControl.blend = 1.0f - self->control.blend;
        self->speedRange[0] = 1.0f;
        float duration = self->Animation(self->control.index)->duration;
        float ratio = duration / self->Animation(self->secondControl.index)->duration;
        self->speedRange[1] = ratio;
        self->secondSpeedRange[0] = 1.0f / ratio;
        self->secondSpeedRange[1] = 1.0f;
        self->blending = 1;
    }
    if (request.flags & 2) {
        float phase = oldTime / self->Animation(oldIndex)->duration;
        self->control.time = self->Animation(self->control.index)->duration * phase;
        if (self->blending)
            self->secondControl.time = self->Animation(self->secondControl.index)->duration * phase;
    }
    if (++self->current == self->count)
        self->current = -1;
    self->secondCurrent = -1;
    if (request.blendCurve == 0 || request.blendTime == 0.0f)
        self->started = 1;
    else
        self->started = 2;
    switch (self->control.mode) {
    case 0:
    case 1:
    case 4:
    case 5:
        self->control.forward = 1;
        break;
    case 2:
    case 3:
    case 6:
    case 7:
        self->control.forward = -1;
        break;
    }
    self->fromPose ^= 1;
    self->toPose ^= 1;
    self->SetAnimation(request);
}
}

inline void Blend(const quaternion& a, const quaternion& b, float t, quaternion& result) {
    if (a.x * b.x + a.y * b.y + a.z * b.z + a.w * b.w < 0.0f) {
        result.x = Lerp(a.x, -b.x, t);
        result.y = Lerp(a.y, -b.y, t);
        result.z = Lerp(a.z, -b.z, t);
        result.w = Lerp(a.w, -b.w, t);
    } else {
        result.x = Lerp(a.x, b.x, t);
        result.y = Lerp(a.y, b.y, t);
        result.z = Lerp(a.z, b.z, t);
        result.w = Lerp(a.w, b.w, t);
    }
}

extern "C" {
// 0x8020ABB4: GetBoneMatrixAtGivenTime
void GetBoneMatrixAtGivenTime__16CDynamicMeshBaseCFR7matrix4ifi(CDynamicMeshBase* self, matrix4& out, int bone, float time, int animation) {
    if (self->AnimationCount() <= 0)
        ReportSeriousError__5CGameFPCce(_g_Game, "Animation missing");
    StreamControl control;
    control.fraction = 0.0f;
    control.mode = 0;
    control.time = time;
    control.index = animation;
    AnimationStream* stream = self->Animation(animation);
    float duration = stream->duration;
    if (control.time >= duration)
        control.time -= duration;
    float position = control.time * stream->frameRate;
    short frame = static_cast<short>(position);
    int frames = stream->frameCount;
    control.frame = (frame + frames) % frames;
    control.nextFrame = (control.frame + 1 + frames) % frames;
    control.fraction = position - static_cast<int>(position);
    vector3 a, b;
    GetTranslateKey__Q24Anim15CSkeletonStreamCFiiRQ24Anim8CVector3(stream, 0, control.frame, a);
    GetTranslateKey__Q24Anim15CSkeletonStreamCFiiRQ24Anim8CVector3(stream, 0, control.nextFrame, b);
    vector3 translation = Lerp(a, b, control.fraction);
    quaternion c, d;
    GetRotateKey__Q24Anim15CSkeletonStreamCFiiR10quaternion(stream, 0, control.frame, c);
    GetRotateKey__Q24Anim15CSkeletonStreamCFiiR10quaternion(stream, 0, control.nextFrame, d);
    quaternion rotation;
    Blend(c, d, control.fraction, rotation);
    rotation.Renormalize();
    out.AddTranslation(translation);
    matrix4* bones = new matrix4[self->resource->boneCount];
    BonePose* poses = new BonePose[self->resource->boneCount];
    poses[0].rotation = rotation;
    poses[0].translation.SetZero();
    AnimationStream* streams[] = {stream};
    StreamControl* controls[] = {&control};
    Evaluate__Q24Anim9CSkeletonCFP7matrix4RC7matrix4iPPCQ24Anim15CSkeletonStreamPPCQ24Anim11CStreamDataPQ24Anim16CEvaluatedStreamPQ24Anim16CEvaluatedStreamfPQ24Anim13CBoneOverride(self->resource->Skeleton(), bones, out, 1, streams, controls, poses, 0, 1.0f, 0);
    matrix4 local;
    matrix4 world = bones[bone];
    self->GetBoneMatrix(bone, local);
    out.SetIdentity();
    out.SetTranslation(local.GetTranslation());
    out = world * out;
    delete[] bones;
    bones = 0;
    delete[] poses;
    poses = 0;
}

// 0x8020B34C: EvaluateSkeleton
void EvaluateSkeleton__16CDynamicMeshBaseFP7matrix4RC7matrix4(CDynamicMeshBase* self, matrix4* bones) {
    self->root.SetIdentity();
    if (!(self->options & 2))
        self->root.Translate(self->offset);
    if (self->AnimationCount()) {
        switch (self->started) {
        case 0:
            fn_800F6FA8(self->resource->Skeleton(), bones, self->root);
            self->control.index = 0;
            self->started = 1;
            break;
        case 1:
        case 2: {
            AnimationStream* streams[2];
            StreamControl* controls[2];
            streams[0] = self->Animation(self->control.index);
            controls[0] = &self->control;
            int count = 1;
            if (self->blending) {
                streams[1] = self->Animation(self->secondControl.index);
                controls[1] = &self->secondControl;
                count = 2;
            }
            Evaluate__Q24Anim9CSkeletonCFP7matrix4RC7matrix4iPPCQ24Anim15CSkeletonStreamPPCQ24Anim11CStreamDataPQ24Anim16CEvaluatedStreamPQ24Anim16CEvaluatedStreamfPQ24Anim13CBoneOverride(self->resource->Skeleton(), bones, self->root, count, streams, controls, self->poses[self->fromPose],
                        self->poses[self->toPose], self->poseBlend, self->overrides);
            break;
        }
        }
    } else {
        ReportSeriousError__5CGameFPCce(_g_Game, "Animation missing");
        fn_800F6FA8(self->resource->Skeleton(), bones, self->root);
    }
    EvaluateHotPoints__16CDynamicMeshBaseFRC7matrix4PC7matrix4(self, self->root, bones);
}

// 0x8020B668: GetFrustumClipTest. 0: outside, 1: cut by the edge, 2: inside
int GetFrustumClipTest__16CDynamicMeshBaseFRC7matrix4P4view(const CDynamicMeshBase* self, const matrix4& matrix, view* camera) {
    if (self->options & 1)
        return 2;
    float radius;
    {
        vector3 size = matrix.Rotate(self->size);
        radius = size.Length() * 0.5f;
    }
    if (radius == 0.0f)
        return 2;
    vector3 point = matrix.Transform(self->center);
    if (!camera)
        camera = ENG_GetActiveView__Fv();
    if (!SphereInView__4viewFQ24view6systemRC7vector3f(camera, 0, point, radius))
        return 0;
    if (SphereOnViewFrustum__4viewFQ24view6systemRC7vector3f(camera, 0, point, radius))
        return 2;
    return 1;
}

// 0x8020B820: InitializeBoneOverrideTable
void InitializeBoneOverrideTable__16CDynamicMeshBaseCFv(CDynamicMeshBase* self) {
    if (!self->overrides) {
        self->overrides = new MeshOverride[self->resource->boneCount];
        for (int i = 0; i < self->resource->boneCount; ++i) {
            self->ResetOverride(i);
            self->overrides[i].unknown12 = 0;
        }
    }
}

// 0x8020B8FC: SetMaterialVisibility
void SetMaterialVisibility__16CDynamicMeshBaseFif(CDynamicMeshBase* self, int part, float amount) {
    if (part < 0)
        return;
    MeshResource* resource = self->resource;
    Part(resource->parts, part).visibility = amount;
    if (amount > 0.0f) {
        for (; part != -1; part = resource->NextOf(part))
            _g_pMaterialManager->SetFlags(resource->MaterialOf(part), 0x800);
    } else {
        for (; part != -1; part = resource->NextOf(part))
            _g_pMaterialManager->ClearFlags(resource->MaterialOf(part), 0x800);
    }
}
}

struct Iff {
    char data[1060];
    Iff(int mode);
    ~Iff();
};
struct StreamFileName {
    int unknown0;
    const char* name;               // 4
};
inline const StreamFileName& FileAt(const x_std::vector<StreamFileName>& files, unsigned int index) { return files.first[index]; }

extern "C" {
// 0x8020BA30: LoadMorphExpressionStreams
void LoadMorphExpressionStreams__16CDynamicMeshBaseFPC20CStreamFileNamesList(CDynamicMeshBase* self, const x_std::vector<StreamFileName>* files) {
    if (!files)
        return;
    int count = files->size();
    if (!count)
        return;
    reserve__Q25x_std112vector_39TResourceHandle_Q25Morph12CMorphStream__Q25x_std52allocator_39TResourceHandle_Q25Morph12CMorphStream___FUi(&self->resource->morphs, self->resource->morphs.size() + count);
    Iff file(0);
    for (int i = 0; i < count; ++i) {
        char path[260];
        GetDataFileName__5CGameCFPCcPc(_g_Game, FileAt(*files, i).name, path);
        if (FindResource__40TResourceManager_Q25Morph12CMorphStream_CFPCc(gMorphResourceManager, path) || _STDIO_FileExists(path))
            push_back__Q25x_std112vector_39TResourceHandle_Q25Morph12CMorphStream__Q25x_std52allocator_39TResourceHandle_Q25Morph12CMorphStream___FRC39TResourceHandle_Q25Morph12CMorphStream_(&self->resource->morphs, LoadResource__40TResourceManager_Q25Morph12CMorphStream_FPCc(gMorphResourceManager, path));
        else
            LogWarning__5CGameFPCce(_g_Game, "Could not load MorphExpression: '%s' [%d]\n", path, i);
    }
    if (self->resource->morphs.size())
        self->morphLayers = new MorphLayer[8];
}

// 0x8020BBEC: UpdateMorphs
void UpdateMorphs__16CDynamicMeshBaseFf(CDynamicMeshBase* self, float time) {
    void* stream = self->MorphOf(self->control.index);
    if (stream && self->morphData->weight > 0.0f)
        UpdateKeys__Q25Morph12CMorphStreamCFRQ24Anim11CStreamDataf(stream, self->morphData, self->control.time);
    self->activeMorphs = 0;
    if (self->morphLayers) {
        MorphLayer* layer = self->morphLayers;
        for (int i = 0; i < 6; ++i, ++layer) {
            if (layer->active) {
                Update__Q25Morph10CLayerDataFf(layer, time);
                ++self->activeMorphs;
            }
        }
    }
}

// 0x8020BCF0: EvaluateMorphs
void EvaluateMorphs__16CDynamicMeshBaseFi(CDynamicMeshBase* self, int target) {
    MeshResource* resource = self->resource;
    Reset__Q25Morph11CMorphTableFv(self->morphTable);
    void* stream = self->MorphOf(self->control.index);
    if (stream && self->morphData->weight > 0.0f)
        Evaluate__Q25Morph12CMorphStreamCFRQ25Morph11CMorphTableRCQ25Morph17CMorphTargetsBaseRCQ24Anim11CStreamDatai(stream, self->morphTable, resource->morphTargets, self->morphData, target);
    self->activeMorphs = 0;
    if (self->morphLayers) {
        MorphLayer* layer = self->morphLayers;
        for (int i = 0; i < 6; ++i, ++layer) {
            if (layer->active && layer->weight > 0.0f)
                Evaluate__Q25Morph12CMorphStreamCFRQ25Morph11CMorphTableRCQ25Morph17CMorphTargetsBasefi(MorphAt(layer->stream, self->resource), self->morphTable, resource->morphTargets, layer->weight, target);
        }
    }
}

extern const char lbl_80289EB4[] = "Blocking on an async load for CRC=%x.\n";
extern const char lbl_80289EDC[] = "rb";

// 0x8020BE70: GetCurrentAnimation
int GetCurrentAnimation__16CDynamicMeshBaseCFv(const CDynamicMeshBase* self) {
    if (self->Waiting())
        return self->requests[self->current].index;
    if (!self->blending)
        return self->control.index;
    if (self->blend < 0.5f)
        return self->control.index;
    return self->secondControl.index;
}

// 0x8020BED4: GetCurrentAnimationTime
float GetCurrentAnimationTime__16CDynamicMeshBaseCFv(const CDynamicMeshBase* self) {
    if (!self->AnimationCount())
        return 0.0f;
    if (self->Waiting())
        return self->startTimes[0];
    if (!self->blending)
        return self->control.time;
    if (self->blend < 0.5f)
        return self->control.time;
    return self->secondControl.time;
}

// 0x8020BF58: SetCurrentAnimationTime
void SetCurrentAnimationTime__16CDynamicMeshBaseFf(CDynamicMeshBase* self, float time) {
    float duration = GetAnimationDuration__5CMeshCFi(self, self->control.index);
    while (time >= duration)
        time -= duration;
    if (self->Waiting())
        self->startTimes[0] = time;
    else
        self->control.time = time;
}

// 0x8020BFD8: GetCurrentAnimationDuration
float GetCurrentAnimationDuration__16CDynamicMeshBaseCFv(const CDynamicMeshBase* self) { return GetAnimationDuration__5CMeshCFi(self, self->CurrentAnimation()); }
}
