#ifndef GAME_MATERIALS_EFFECTS_TYPES_HPP
#define GAME_MATERIALS_EFFECTS_TYPES_HPP

// Types shared by the sources split out of the back of scene_materials_navigation_suite:
// the physics helper, the post-processing effects and the sound manager.

// The virtual tables are linked from the retail data section, not emitted here.
#pragma interface

struct x_std_PlacementNewDummy;
inline void* operator new(unsigned int, x_std_PlacementNewDummy* place) { return place; }

struct Vec3 {
    float x, y, z;
    Vec3() {}
    Vec3(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}
    void Set(float x_, float y_, float z_) {
        x = x_;
        y = y_;
        z = z_;
    }
    void Zero() { x = y = z = 0.0f; }
    float dot(const Vec3& other) const { return x * other.x + y * other.y + z * other.z; }
    Vec3 operator*(float scale) const { return Vec3(x * scale, y * scale, z * scale); }
    Vec3 operator-(const Vec3& other) const { return Vec3(x - other.x, y - other.y, z - other.z); }
    Vec3 operator+(const Vec3& other) const { return Vec3(x + other.x, y + other.y, z + other.z); }
    Vec3 operator-() const { return Vec3(-x, -y, -z); }
    Vec3& operator+=(const Vec3& other) {
        x += other.x;
        y += other.y;
        z += other.z;
        return *this;
    }
    Vec3& operator-=(const Vec3& other) {
        x -= other.x;
        y -= other.y;
        z -= other.z;
        return *this;
    }
    Vec3& operator*=(float scale) {
        x *= scale;
        y *= scale;
        z *= scale;
        return *this;
    }
};

extern "C" {
float x_sqrt__Ff(float);
int x_strlen__FPCc(const char*);
char* x_strcpy__FPcPCc(char*, const char*);
int x_strcmp__FPCcT0(const char*, const char*);
void* __nw__FUi(unsigned int);
void __builtin_delete(void*);
}

struct x_bitmap;

// The part of the x_std vector that the effect lists use. Retail calls one out-of-line copy of each
// member per element type.
struct allocator {
    allocator() {}
};

// The interface of an object that uses an effect
struct CEffectUser {
    virtual ~CEffectUser();
    virtual void unknown1() = 0;
    virtual void unknown2() = 0;
};

struct UserVector {
    allocator alloc;
    CEffectUser** first;
    CEffectUser** last;
    CEffectUser** capacity;
    UserVector(const allocator& a = allocator());
    ~UserVector();
    void clear();
    int empty() const { return last <= first; }
};

// CPostProcessing::CEffect
struct CEffect {
    enum State { StateOff, StateOn, StateHeld };
    int id;                     // 0
    char* name;                 // 4
    int state;                  // 8
    UserVector users;           // 12
    int unknown28;              // 28
    CEffect(const char* name_);
    virtual ~CEffect();         // table at 32
    virtual void PreRender();
    virtual void PostRender();
    virtual void PostRenderAfterOverlays();
    virtual void Set(int state_);
    int isActive() const { return static_cast<unsigned int>(state - 1) <= 1; }
};

// CPostProcessing::CFullscreenEffect
struct CFullscreenEffect : CEffect {
    CFullscreenEffect(const char* name_);
    virtual ~CFullscreenEffect();
    virtual void Display();
    virtual void DisplayAfterOverlays();
    virtual void Clear();
};

struct EffectVector {
    typedef CEffect* T;
    allocator alloc;
    T* first;
    T* last;
    T* capacity;
    EffectVector(const allocator& a = allocator());
    ~EffectVector();
    void clear();
    void reserve(unsigned int count);
    void push_back(T const& value);
    T* erase(T* position);
    T* begin() { return first; }
    T* end() { return last; }
    unsigned int size() const { return static_cast<unsigned int>(last - first); }
};

struct FullscreenVector {
    typedef CFullscreenEffect* T;
    allocator alloc;
    T* first;
    T* last;
    T* capacity;
    FullscreenVector(const allocator& a = allocator());
    ~FullscreenVector();
    void clear();
    void reserve(unsigned int count);
    void push_back(T const& value);
    void pop_back();
    T* erase(T* position);
    T* begin() { return first; }
    T* end() { return last; }
    T& back() { return *(last - 1); }
    unsigned int size() const { return static_cast<unsigned int>(last - first); }
    int empty() const { return last <= first; }
};

struct ScreenCamera;

struct CPostProcessing {
    FullscreenVector fullscreen;        // 0
    FullscreenVector newFullscreen;     // 16
    EffectVector effects;               // 32
    EffectVector newEffects;            // 48
    ScreenCamera* camera;               // 64
    int unknown68;                      // 68
    int unknown72;                      // 72
    struct Item {
        int words[4];
        Item() {}
    };
    Item unknown76[4];                  // 76
    int unknown140;
    int enabled;                        // 144
    CPostProcessing();
    ~CPostProcessing();
};
extern CPostProcessing* _s_pPostProcessing__15CPostProcessing;

extern "C" {
CPostProcessing* __ct__15CPostProcessingFv(CPostProcessing* self);
void __dt__15CPostProcessingFv(CPostProcessing* self, int flags);
void RemoveFullscreenEffect__15CPostProcessingFPQ215CPostProcessing17CFullscreenEffect(CPostProcessing* self, CFullscreenEffect* effect);
}

#endif
