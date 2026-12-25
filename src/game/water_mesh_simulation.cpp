// Vexx (GJXP51) - water surface mesh, camera interest manager and free follow camera
// Range: 0x8020D7F0 - 0x80213BB0

namespace x_std {
template <class T> class allocator {
public:
    allocator() {}
};
// The members are calls to the copies in x_std.
template <class T, class Allocator = allocator<T> > class list {
public:
    struct node {
        node* next;
        node* previous;
        T value;                            // 8
    };
    struct iterator {
        node* position;
        T& operator*() const { return position->value; }
        iterator& operator++() {
            position = position->next;
            return *this;
        }
        bool operator!=(const iterator& other) const { return position != other.position; }
    };
    list(const Allocator& allocator = Allocator());
    ~list();
    iterator begin();
    iterator end();
    iterator erase(iterator);
    void clear();
private:
    Allocator alloc;
    int unknown4;
    node* first;                            // 8
    node* last;                             // 12
    int count;                              // 16
};
template <class T> class vector {
public:
    allocator<T> alloc;
    T* first;                               // 4
    T* last;                                // 8
    T* capacity;                            // 12
};
}

class CActor;
// Pointer that is cleared when its target goes away.
template <class T> class safe_ptr {
public:
    safe_ptr();
    ~safe_ptr();
    operator T*() const;
    T* operator->() const;
    safe_ptr& operator=(const safe_ptr&);
    safe_ptr& link(T*);
    safe_ptr& operator=(T* actor) {
        return link(actor);
    }
    bool operator!=(const safe_ptr& other) const { return target != other.target; }
private:
    safe_ptr* next;
    safe_ptr* previous;
    T* target;                              // 8
};

extern "C" {
float x_sqrt__Ff(float);
float x_1oversqrt__Ff(float);
float x_atan2__Fff(float, float);
float x_acos__Ff(float);
void x_sincos__FfRfRf(float angle, float& sine, float& cosine);
float x_ModAngle2__Ff(float);
float x_MinAngleDiff__Fff(float, float);
int x_rand__Fv();
void __builtin_delete(void*);
void __builtin_vec_delete(void*);
int SMEM_StackPushMarker__Fv();
void* SMEM_StackAlloc__Fi(int);
void SMEM_StackPopToMarker__Fv();
}

inline float Lesser(float a, float b) { return a <= b ? a : b; }
inline float Greater(float a, float b) { return a >= b ? a : b; }
inline float Absolute(float value) { return value < 0.0f ? -value : value; }

struct vector2 {
    float x, y;
    vector2() {}
    vector2(float x_, float y_) : x(x_), y(y_) {}
    void Set(float x_, float y_) {
        x = x_;
        y = y_;
    }
    vector2& operator*=(float scale) {
        x *= scale;
        y *= scale;
        return *this;
    }
};
struct vector3 {
    float x, y, z;
    vector3() {}
    vector3(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}
    void Set(float x_, float y_, float z_) {
        x = x_;
        y = y_;
        z = z_;
    }
    void SetZero() { x = y = z = 0.0f; }
    float Yaw() const { return x_atan2__Fff(x, z); }
    void RotateY(float angle) {
        float sine, cosine;
        x_sincos__FfRfRf(angle, sine, cosine);
        float turned = cosine * x + sine * z;
        z = cosine * z - sine * x;
        x = turned;
    }
    vector3& operator+=(const vector3& other) {
        x += other.x;
        y += other.y;
        z += other.z;
        return *this;
    }
    vector3& operator-=(const vector3& other) {
        x -= other.x;
        y -= other.y;
        z -= other.z;
        return *this;
    }
    vector3& operator*=(float scale) {
        x *= scale;
        y *= scale;
        z *= scale;
        return *this;
    }
    vector3& operator/=(float divisor) { return *this *= 1.0f / divisor; }
    float Dot(const vector3& other) const { return x * other.x + y * other.y + z * other.z; }
    bool operator==(const vector3& other) const { return x == other.x && y == other.y && z == other.z; }
    float LengthSquared() const { return x * x + y * y + z * z; }
    float Length() const { return x_sqrt__Ff(LengthSquared()); }
    vector3 Cross(const vector3& other) const {
        return vector3(y * other.z - z * other.y, z * other.x - x * other.z, x * other.y - y * other.x);
    }
    // Scales to a given length; a zero vector stays zero.
    void SetLength(float length) {
        float current = Length();
        *this *= current > 0.0f ? length / current : 0.0f;
    }
    // Scales a very short vector up before the second try. Returns 0 when there is no direction.
    int Normalize() {
        float square = LengthSquared();
        float scale;
        if (square >= 1e-7f) {
            scale = x_1oversqrt__Ff(square);
            *this *= scale;
            return 1;
        }
        float bigX = x * 1e6f;
        float bigY = y * 1e6f;
        float bigZ = z * 1e6f;
        square = bigX * bigX + bigY * bigY + bigZ * bigZ;
        if (square >= 1e-7f) {
            scale = x_1oversqrt__Ff(square);
            Set(bigX * scale, bigY * scale, bigZ * scale);
            return 1;
        }
        return 0;
    }
};
inline vector2 operator*(vector2 a, float scale) { return vector2(a.x * scale, a.y * scale); }
inline vector3 operator+(const vector3& a, const vector3& b) { return vector3(a.x + b.x, a.y + b.y, a.z + b.z); }
inline vector3 operator-(const vector3& a, const vector3& b) { return vector3(a.x - b.x, a.y - b.y, a.z - b.z); }
inline vector3 operator-(const vector3& a) { return vector3(-a.x, -a.y, -a.z); }
inline vector3 operator*(const vector3& a, float scale) { return vector3(a.x * scale, a.y * scale, a.z * scale); }
inline vector3 operator/(const vector3& a, float divisor) { return a * (1.0f / divisor); }

struct matrix4 {
    float m[4][4];
    matrix4() {}
    // Moves by an offset in local space.
    void Translate(const vector3& offset) {
        m[3][0] += m[0][0] * offset.x + m[1][0] * offset.y + m[2][0] * offset.z;
        m[3][1] += m[0][1] * offset.x + m[1][1] * offset.y + m[2][1] * offset.z;
        m[3][2] += m[0][2] * offset.x + m[1][2] * offset.y + m[2][2] * offset.z;
        m[3][3] += m[0][3] * offset.x + m[1][3] * offset.y + m[2][3] * offset.z;
    }
};
inline vector3 operator*(const matrix4& a, const vector3& v) {
    return vector3(a.m[0][0] * v.x + a.m[1][0] * v.y + a.m[2][0] * v.z + a.m[3][0],
                   a.m[0][1] * v.x + a.m[1][1] * v.y + a.m[2][1] * v.z + a.m[3][1],
                   a.m[0][2] * v.x + a.m[1][2] * v.y + a.m[2][2] * v.z + a.m[3][2]);
}
struct quaternion {
    float x, y, z, w;
    quaternion() {}
    quaternion(const vector3& axis, float angle) {
        float sine, cosine;
        x_sincos__FfRfRf(angle * 0.5f, sine, cosine);
        w = cosine;
        x = axis.x * sine;
        y = axis.y * sine;
        z = axis.z * sine;
    }
};
inline vector3 operator*(const quaternion& q, const vector3& v) {
    vector3 axis(q.x, q.y, q.z);
    vector3 once, twice;
    once = axis.Cross(v);
    twice = axis.Cross(once);
    once *= 2.0f * q.w;
    twice *= 2.0f;
    axis = v + once;
    axis += twice;
    return axis;
}

struct xcolor {
    unsigned char r, g, b, a;
    xcolor(unsigned char r_, unsigned char g_, unsigned char b_, unsigned char a_ = 255) {
        a = a_;
        r = r_;
        g = g_;
        b = b_;
    }
};

class CCollisionOctree;
struct CollisionFace {
    int unknown0[10];
    unsigned int flags;                     // 40
    bool IsSet(unsigned int flag) const {
        bool set = true;
        if (!(flags & flag))
            set = false;
        return set;
    }
};
struct CCollision {
    int kind;
    int unknown4;
    vector3 position;                       // 8
    float fraction;                         // 20
    vector3 movement;                       // 24
    vector3 normal;                         // 36
    int unknown48;
    CActor* actor;                          // 52
    int unknown56[6];
    const CollisionFace* face;              // 80
    int unknown84[5];
};

struct ActorList {
    CActor* first;
    int unknown4;
    int count;                              // 8
    CActor* First() const { return count ? first : 0; }
};
struct CLevel {
    char unknown0[172];
    ActorList* actors;                      // 172
    char unknown176[236];
    const CCollisionOctree* octree;         // 412
};
struct CollisionMasks {
    int unknown0[5];
    int player;                             // 20
};
struct CGame {
    char unknown0[156];
    const CollisionMasks* collisionMasks;   // 156
    char unknown160[24];
    unsigned int renderFlags;               // 184
};
struct DeferredRender {
    int unknown0;
    int flags;                              // 4
    int unknown8;
    int unknown12;
    int unknown16;
    short unknown20;
    int unknown24;
    float alpha;                            // 28
    void* timer;                            // 32
    int unknown36[4];
    void* mesh;                             // 52
    int unknown56[4];
    short matrix;                           // 72
    signed char matrixCount;                // 74
};
struct CMaterialManager {
    char unknown0[12524];
    matrix4* matrices;                      // 12524
    char unknown12528[32];
    DeferredRender* deferred;               // 12560
};

extern CGame* _g_Game;
extern CMaterialManager* _g_pMaterialManager;

extern "C" {
const void* Refresh__6CActorCFv(const CActor*);
int FindCollisionFromRay__C16CCollisionOctreeR10CCollisionRC7vector3T2(const CCollisionOctree*, CCollision&, const vector3&, const vector3&);
int DeferredAllocMatrices__16CMaterialManagerFi(CMaterialManager*, int count);              // DeferredAllocMatrices
void DeferredBegin__16CMaterialManagerFPC19CDeferredRenderBasei(CMaterialManager*, const void* renderer, int material);  // DeferredBegin
void DeferredEnd__16CMaterialManagerFv(CMaterialManager*);                        // DeferredEnd
void __ct__5CMeshFv(void*);                                    // __ct__5CMeshFv
void __dt__5CMeshFv(void*, int);                               // __dt__5CMeshFv
const int& fn_80225DFC(const int&, const int&);             // x_max
extern const char __vt__14CWaterMeshBase[];                           // table of virtual functions of CWaterMeshBase
extern const char __vt__25CFreeFollowCameraBehavior[];                           // table of virtual functions of CFreeFollowCameraBehavior
}

struct ActorInterest {
    int unknown0;
    float distance;                         // 4
};
struct ActorType {
    int unknown0[20];
    const ActorInterest* interest;          // 80
};
extern "C" vector3 BuildAngles__15CSchizoRotationFRC10quaternion(const quaternion&);

class CCollisionPart {
public:
    int unknown0;
    vector3 offset;                         // 4
    char unknown16[32];
    unsigned char unknown48;
    unsigned char unknown49;
    // 52: table of virtual functions
    virtual void Slot1();
    virtual void SetRadius(float);          // 2
};
struct CCollisionGeometry {
    int unknown0[3];
    CCollisionPart** parts;                 // 12
};
struct CBasicPhysics {
    int unknown0[3];
    float unknown12;
    int unknown16;
    float unknown20;
    float unknown24;
    vector3 velocity;                       // 28
};

extern "C" const vector3 m_ZeroVector__6CActor;

class CActor {
public:
    char unknown0[46];
    unsigned char visible;                  // 46
    char unknown47[3];
    unsigned char viewDirty;                // 50
    char unknown51[13];
    unsigned int flags;                     // 64
    int unknown68;
    vector3 position;                       // 72
    char unknown84[4];
    CLevel* level;                          // 88
    char unknown92[23];
    unsigned char unknown115;
    const char* name;                       // 116
    int unknown120;
    CActor* parent;                         // 124
    char unknown128[36];
    struct CCollisionGeometry* collision;   // 164
    char unknown168[28];
    vector3 previousPosition;               // 196
    char unknown208[36];
    int hasQuaternion;                      // 244
    quaternion turn;                        // 248
    vector3 angles;                         // 264
    struct CBasicPhysics* physics;          // 276
    int unknown280;
    vector3 movement;                       // 284
    char unknown296[32];
    matrix4 world;                          // 328
    char unknown392[132];
    const ActorType* type;                  // 524
    char unknown528[12];
    int collisionMask;                      // 540
    char unknown544[64];
    // 608: table of virtual functions
#define SLOT(n) virtual void Slot##n();
    SLOT(1) SLOT(2) SLOT(3) SLOT(4) SLOT(5) SLOT(6) SLOT(7) SLOT(8) SLOT(9)
    SLOT(10) SLOT(11) SLOT(12) SLOT(13) SLOT(14) SLOT(15) SLOT(16) SLOT(17) SLOT(18) SLOT(19)
    SLOT(20) SLOT(21) SLOT(22) SLOT(23) SLOT(24) SLOT(25) SLOT(26) SLOT(27) SLOT(28) SLOT(29)
    SLOT(30) SLOT(31) SLOT(32) SLOT(33) SLOT(34) SLOT(35) SLOT(36) SLOT(37) SLOT(38) SLOT(39)
    SLOT(40) SLOT(41) SLOT(42) SLOT(43) SLOT(44) SLOT(45) SLOT(46) SLOT(47) SLOT(48) SLOT(49)
    SLOT(50) SLOT(51) SLOT(52) SLOT(53) SLOT(54) SLOT(55) SLOT(56) SLOT(57) SLOT(58) SLOT(59)
    SLOT(60)
    virtual float TimeScale();              // 61
    SLOT(62) SLOT(63) SLOT(64) SLOT(65) SLOT(66) SLOT(67) SLOT(68) SLOT(69)
    SLOT(70) SLOT(71) SLOT(72) SLOT(73) SLOT(74) SLOT(75) SLOT(76) SLOT(77) SLOT(78) SLOT(79)
    SLOT(80) SLOT(81) SLOT(82) SLOT(83) SLOT(84) SLOT(85) SLOT(86) SLOT(87) SLOT(88) SLOT(89)
    SLOT(90) SLOT(91)
    virtual vector3 FollowPosition();       // 92
    SLOT(93) SLOT(94) SLOT(95) SLOT(96)
    virtual void PlaceView(const void* parent);     // 97
    SLOT(98) SLOT(99) SLOT(100) SLOT(101)
    virtual void TurnedByUser();            // 102
    virtual float DesiredYCoordinate(float y, float distance);  // 103

    vector3 Position() const { return position; }
    vector3 Angles() const { return hasQuaternion ? BuildAngles__15CSchizoRotationFRC10quaternion(turn) : angles; }
    const ActorInterest* Interest() const { return type ? type->interest : 0; }
    const vector3& Velocity() const { return physics ? physics->velocity : m_ZeroVector__6CActor; }
    bool IsSet(unsigned int flag) const {
        bool set = true;
        if (!(flags & flag))
            set = false;
        return set;
    }
    bool HasCollision() const {
        bool has = true;
        if (!collision)
            has = false;
        return has;
    }
    bool IsCollidable() const {
        bool collidable = false;
        if (IsSet(128) && visible && HasCollision())
            collidable = true;
        return collidable;
    }
    void ClearFlags(unsigned int mask) { flags &= ~mask; }
    void UpdateView() {
        if (viewDirty) {
            PlaceView(parent ? Refresh__6CActorCFv(parent) : 0);
            viewDirty = 0;
        }
    }
};
// The actor that shows the water.
class CWaterActor : public CActor {
public:
    char unknown612[8];
    float amplitude;                        // 620
    float speed;                            // 624
    float scale;                            // 628
    int detail;                             // 632
    const matrix4& World() {
        UpdateView();
        return world;
    }
};

struct CAnimTimer;
typedef x_std::vector<CAnimTimer*> TimerList;
struct Contact;

// Water surface that several meshes can share.
class CWaterMeshBaseResource {
public:
    int material;
    int references;                         // 4
    void* mesh;                             // 8
    short* rows;                            // 12: first vertex of each row
    unsigned int renderCount;               // 16
    int count;                              // 20
    vector3* vertices;                      // 24
    unsigned char phases[256];              // 28
    float unknown284;
    float unknown288;
    float unknown292;
    float unknown296;
    int width;                              // 300
    int height;                             // 304
    int unknown308;

    CWaterMeshBaseResource(void* mesh_);
    CWaterMeshBaseResource(int, void* mesh_);
    // 312: table of virtual functions
    virtual void Initialize();              // 1
    virtual void Update();                  // 2
    virtual void CreateWaterSurfaces(const CLevel& level, const matrix4& world, int detail, float scale);   // 3
    SLOT(4)
    virtual void Render(const matrix4& world, const TimerList& timers, float alpha);    // 5
    virtual ~CWaterMeshBaseResource();      // 6
    virtual void SetProperties(float, float, float, int, int);  // 7
    SLOT(8) SLOT(9)
    virtual int CollideVertex(int& vertex, Contact&, const vector3&, const vector3&, float);  // 10
    virtual int SnapPointToSurface(vector3&);       // 11
    virtual void PerturbSurface(const vector3&);    // 12
    virtual const void* Renderer();         // 13
    virtual void FinishSurfaces(const short* grid); // 14
    bool IsRealVertex(const short* grid, int x, int z) const;
};

class CWaterMeshBase {
public:
    int unknown0[17];
    TimerList timers;                       // 68
    int unknown84;
    const char* functions;                  // 88
    CWaterMeshBaseResource* resource;       // 92
};

// Tells which vertices around one vertex belong to the surface.
struct RealVertex {
    void MoveTo(const short& vertex_) { vertex = &vertex_; }
    const short* vertex;
    bool operator()(int offset) const {
        bool real = true;
        if (vertex[offset] == -1)
            real = false;
        return real;
    }
};

// 0x8020D7F0: a vertex is real when it or a neighbour is a vertex of the surface
bool CWaterMeshBaseResource::IsRealVertex(const short* grid, int x, int z) const {
    int w = width;
    int h = height;
    RealVertex real;
    const short* center = &grid[x + z * w];
    bool left = x > 0;
    bool right = x < w - 1;
    real.MoveTo(*center);
    if (real(0) || (left && real(-1)) || (right && real(1)))
        return true;
    if (z > 0) {
        real.MoveTo(*(center - w));
        if (real(0) || (left && real(-1)) || (right && real(1)))
            return true;
    }
    if (z < h - 1) {
        real.MoveTo(*(center + w));
        if (real(0) || (left && real(-1)) || (right && real(1)))
            return true;
    }
    return false;
}

struct RenderedVertex {
    void MoveTo(const short& vertex_) { vertex = &vertex_; }
    const short* vertex;
    int limit;
    bool operator()(int offset) const { return vertex[offset] != -1 && vertex[offset] < limit; }
};

extern "C" {
// 0x8020D980: the same for the vertices below a limit
bool IsRealVertex__22CWaterMeshBaseResourceCFPCsiii(const CWaterMeshBaseResource* self, const short* grid, int x, int z, int limit) {
    int w = self->width;
    int h = self->height;
    RenderedVertex rendered;
    rendered.limit = limit;
    const short* center = &grid[x + z * w];
    bool left = x > 0;
    bool right = x < w - 1;
    rendered.MoveTo(*center);
    if (rendered(0) || (left && rendered(-1)) || (right && rendered(1)))
        return true;
    if (z > 0) {
        rendered.MoveTo(*(center - w));
        if (rendered(0) || (left && rendered(-1)) || (right && rendered(1)))
            return true;
    }
    if (z < h - 1) {
        rendered.MoveTo(*(center + w));
        if (rendered(0) || (left && rendered(-1)) || (right && rendered(1)))
            return true;
    }
    return false;
}

// 0x8020DB9C: CreateWaterSurfaces
void CreateWaterSurfaces__22CWaterMeshBaseResourceFRC6CLevelRC7matrix4if(CWaterMeshBaseResource* self, const CLevel& level, const matrix4& world, int, float) {
    int index;
    short x, z;
    int width = self->width;
    const float extent = 1.0f;
    const float half = 0.5f;
    float cells = width - 1;
    float stepX = extent / cells;
    int height = self->height;
    cells = height - 1;
    float stepZ = extent / cells;
    const CCollisionOctree* octree = level.octree;
    int size = width * height * sizeof(short);
    short* grid;
    bool onStack;
    if (SMEM_StackPushMarker__Fv() >= size) {
        grid = static_cast<short*>(SMEM_StackAlloc__Fi(size));
        onStack = true;
    } else {
        SMEM_StackPopToMarker__Fv();
        grid = static_cast<short*>(operator new[](size));
        onStack = false;
    }
    vector3 point(0.0f, 0.0f, 0.0f);
    index = 0;
    for (z = 0; z < height; ++z) {
        point.z = stepZ * (z + half) - half;
        for (x = 0; x < width; ++x) {
            point.x = stepX * (x + half) - half;
            bool shown = false;
            vector3 position = world * point;
            static const vector3 down(0.0f, -10000.0f, 0.0f);
            CCollision collision;
            int hit = FindCollisionFromRay__C16CCollisionOctreeR10CCollisionRC7vector3T2(octree, collision, position, down);
            bool clear = hit && !(collision.face && collision.face->IsSet(4));
            if (clear && z != height - 1)
                shown = true;
            if (shown)
                grid[index] = -2;
            else
                grid[index] = -1;
            ++index;
        }
    }
    index = 0;
    for (z = 0; z < height; ++z) {
        for (x = 0; x < width - 1; ++x) {
            if (grid[index] == -1 && grid[index + 1] != -1)
                grid[index] = -2;
            ++index;
        }
        ++index;
    }
    for (z = 0; z < height; ++z)
        for (x = 0; x < width; ++x)
            self->IsRealVertex(grid, x, z);

    self->rows = new short[height + 1];
    self->count = 0;
    for (z = 0; z < height - 1; ++z) {
        self->rows[z] = self->count;
        index = z * width;
        for (x = 0; x < width - 1; ++x) {
            if (grid[index] == -2) {
                grid[index] = self->count;
                ++self->count;
            }
            ++index;
        }
    }
    self->rows[z] = self->count;
    self->renderCount = self->count;
    index = 0;
    for (z = 0; z < height; ++z) {
        for (x = 0; x < width; ++x) {
            if ((grid[index] == -1 || grid[index] == -2) && IsRealVertex__22CWaterMeshBaseResourceCFPCsiii(self, grid, x, z, self->renderCount)) {
                grid[index] = self->count;
                ++self->count;
            }
            ++index;
        }
    }
    for (z = 0; z < 256; ++z)
        self->phases[z] = x_rand__Fv();
    self->vertices = new vector3[self->count];
    float localZ = 0.0f;
    index = 0;
    for (z = 0; z < height; ++z) {
        float localX = 0.0f;
        for (x = 0; x < width; ++x) {
            if (grid[index] != -1)
                self->vertices[grid[index]].Set(localX - half, 0.0f, localZ - half);
            localX += stepX;
            ++index;
        }
        localZ += stepZ;
    }
    self->FinishSurfaces(grid);
    if (onStack)
        SMEM_StackPopToMarker__Fv();
    else
        delete[] grid;
}

extern const char lbl_8028A530[] = "Blocking on an async load for CRC=%x.\n";

// 0x8020E1F0: Render
void Render__22CWaterMeshBaseResourceFPC7matrix4fPCQ25x_std56vector_P10CAnimTimer_Q25x_std24allocator_P10CAnimTimer__(CWaterMeshBaseResource* self, const matrix4& world, const TimerList* timers, float alpha) {
    int flags = (_g_Game->renderFlags & 0x30000) == 0x30000 ? 4 : 0;
    CAnimTimer* timer = 0;
    if (timers && timers->last > timers->first)
        timer = timers->first[0];
    const void* renderer = self->Renderer();
    for (unsigned int i = 0; i < self->renderCount; ++i) {
        int index = DeferredAllocMatrices__16CMaterialManagerFi(_g_pMaterialManager, 1);
        matrix4& matrix = _g_pMaterialManager->matrices[index];
        matrix = world;
        matrix.Translate(self->vertices[i]);
        DeferredBegin__16CMaterialManagerFPC19CDeferredRenderBasei(_g_pMaterialManager, renderer, self->material);
        _g_pMaterialManager->deferred->alpha = alpha;
        _g_pMaterialManager->deferred->timer = timer;
        _g_pMaterialManager->deferred->flags = flags;
        _g_pMaterialManager->deferred->unknown8 = 0;
        _g_pMaterialManager->deferred->unknown12 = 1;
        _g_pMaterialManager->deferred->unknown16 = 0;
        _g_pMaterialManager->deferred->matrix = index;
        _g_pMaterialManager->deferred->matrixCount = 1;
        _g_pMaterialManager->deferred->unknown20 = 0;
        void* mesh = self->mesh;
        _g_pMaterialManager->deferred->mesh = mesh;
        DeferredEnd__16CMaterialManagerFv(_g_pMaterialManager);
    }
}

// 0x8020E47C: constructor of CWaterMeshBase
CWaterMeshBase* __ct__14CWaterMeshBaseFv(CWaterMeshBase* self) {
    __ct__5CMeshFv(self);
    self->functions = __vt__14CWaterMeshBase;
    self->resource = 0;
    return self;
}

// 0x8020E4C0: destructor of CWaterMeshBase
void __dt__14CWaterMeshBaseFv(CWaterMeshBase* self, int inCharge) {
    self->functions = __vt__14CWaterMeshBase;
    if (self->resource) {
        if (--self->resource->references == 0)
            delete self->resource;
        self->resource = 0;
    }
    __dt__5CMeshFv(self, inCharge);
}

// 0x8020E554: SetProperties
void SetProperties__14CWaterMeshBaseFPC6CActorii(CWaterMeshBase* self, CWaterActor* actor, int width, int height) {
    self->resource->SetProperties(actor->amplitude, actor->speed, actor->scale, width, height);
    self->resource->CreateWaterSurfaces(*actor->level, actor->World(), actor->detail, actor->scale);
}

// 0x8020E638: Render
void fn_8020E638(CWaterMeshBase* self, const matrix4& world, float alpha) {
    self->resource->mesh = self;
    self->resource->Render(world, self->timers, alpha);
}

// 0x8020E67C: Update
void Update__14CWaterMeshBaseFfPfPf(CWaterMeshBase* self) {
    if (self->resource)
        self->resource->Update();
}

// 0x8020E6BC: SetMaterial
void fn_8020E6BC(CWaterMeshBase* self, int material) {
    if (self->resource)
        self->resource->material = material;
}

// 0x8020E6D0: GetMaterial
int fn_8020E6D0(const CWaterMeshBase* self) {
    if (self->resource)
        return self->resource->material;
    return -1;
}

// 0x8020E6EC: GetMaterialCount
int fn_8020E6EC(const CWaterMeshBase* self) { return self->resource ? 1 : 0; }

// 0x8020E704: CollideVertex
int fn_8020E704(CWaterMeshBase* self, Contact& contact, const vector3& from, const vector3& to, float radius) {
    int vertex;
    return self->resource->CollideVertex(vertex, contact, from, to, radius);
}

// 0x8020E750: SnapPointToSurface
int fn_8020E750(CWaterMeshBase* self, vector3& point) { return self->resource->SnapPointToSurface(point); }

// 0x8020E788: PerturbSurface
void fn_8020E788(CWaterMeshBase* self, const vector3& point) { self->resource->PerturbSurface(point); }
}

// 0x8020E7C0
CWaterMeshBaseResource::CWaterMeshBaseResource(int, void* mesh_)
    : references(0), mesh(mesh_), rows(0), renderCount(0), count(0), vertices(0), unknown284(0.75f), unknown288(1.0f), unknown292(0.0f),
      unknown296(1.0f), width(0), height(0), unknown308(1) {
    material = -1;
}

// 0x8020E830
CWaterMeshBaseResource::CWaterMeshBaseResource(void* mesh_)
    : references(0), mesh(mesh_), rows(0), renderCount(0), count(0), vertices(0), unknown284(0.75f), unknown288(1.0f), unknown292(0.0f),
      unknown296(1.0f), width(0), height(0), unknown308(1) {
    material = -1;
}

extern "C" {
void Destroy__22CWaterMeshBaseResourceFv(CWaterMeshBaseResource*);

extern const float lbl_8028A570[] = {0.0f, -10000.0f};
extern const char lbl_8028A578[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_8028A5A4[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_8028A5C0[] = "Filename not saved in release builds.";

}

// 0x8020E8A0
CWaterMeshBaseResource::~CWaterMeshBaseResource() { Destroy__22CWaterMeshBaseResourceFv(this); }

extern "C" {
// 0x8020E8EC: SetProperties
void SetProperties__22CWaterMeshBaseResourceFfffii(CWaterMeshBaseResource* self, float a, float b, float c, int width, int height) {
    self->unknown288 = a;
    self->unknown292 = b;
    self->unknown296 = c;
    self->width = fn_80225DFC(4, width / 16);
    self->height = fn_80225DFC(4, height / 16);
}

// 0x8020E984: Destroy
void Destroy__22CWaterMeshBaseResourceFv(CWaterMeshBaseResource* self) {
    delete[] self->rows;
    self->rows = 0;
    delete[] self->vertices;
    self->vertices = 0;
}

// 0x8020E9D8: Initialize
void Initialize__22CWaterMeshBaseResourceFv(CWaterMeshBaseResource* self) {
    self->references = 0;
    self->material = -1;
}

// 0x8020E9EC: Update
void Update__22CWaterMeshBaseResourceFf(CWaterMeshBaseResource* self) { self->Slot4(); }
}

// ---- Interest manager ----

template <class T> class CActorList : public x_std::list<safe_ptr<T> > {};
typedef CActorList<CActor> InterestList;
// Position in the list of all actors of a level.
struct ActorIterator {
    CActor* current;
    ActorIterator(CActor* actor) : current(actor) {}
    CActor* operator*() const { return current; }
    bool operator!=(const CActor* other) const { return current != other; }
};
class CInterestManager : public InterestList {
public:
    float bestInterest;                     // 20
    vector3 position;                       // 24
    int found;                              // 36
    CActor* actor;                          // 40
    safe_ptr<CActor> current;               // 44
    safe_ptr<CActor> previous;              // 56
    int unknown68;
    vector2 limits;                         // 72
    float limitScale;                       // 80
    int unknown84;
    float time;                             // 88
    CInterestManager();
};

extern "C" {
void _dt_safe_ptr(safe_ptr<CActor>*, int);
void _dt_InterestList(InterestList*, int);
void fn_80255538(InterestList*, CActor*);       // Add__19CActorList<6CActor>FP6CActor
void fn_802256C0(ActorIterator*);               // to the next actor
int FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(
    const CLevel*, CCollision&, const CActor*, int mask, const vector3& from, const vector3& move, float radius);

void ProcessMasterList__16CInterestManagerFv(CInterestManager*);
float EvaluateInterestLevel__16CInterestManagerFP6CActorf(CInterestManager*, CActor*, float);

// 0x8020EA20: Initialize
void Initialize__16CInterestManagerFP6CActori7vector2i(CInterestManager* self, CActor* actor, int unknown68, vector2 limits, int unknown84) {
    self->unknown68 = unknown68;
    self->actor = actor;
    self->limits.Set(limits.x * 0.0174532924f, limits.y * 0.0174532924f);
    self->unknown84 = unknown84;
    self->clear();
    for (ActorIterator it(actor->level->actors->First()); it != 0; fn_802256C0(&it)) {
        if ((*it)->Interest())
            fn_80255538(self, *it);
    }
}

// 0x8020EB00: Update
void Update__16CInterestManagerFf(CInterestManager* self, float) {
    self->bestInterest = 0.0f;
    self->found = 0;
    self->previous = self->current;
    ProcessMasterList__16CInterestManagerFv(self);
    if (self->found) {
        if (self->previous != self->current)
            self->time = 0.0f;
        vector3 from = self->actor->position;
        vector3 move = self->current->position;
        move = move - from;
        CCollision collision;
        if (FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(
                self->actor->level, collision, self->actor, 3, from, move, 0.1f)) {
            CActor* blocker = collision.actor;
            if (blocker != self->current)
                self->found = 0;
        }
    }
    if (self->found) {
        if (self->current)
            self->position = self->current->position;
    } else if (self->current) {
        self->current = static_cast<CActor*>(0);
        self->previous = static_cast<CActor*>(0);
    }
}

// 0x8020ECE0: ProcessMasterList
void ProcessMasterList__16CInterestManagerFv(CInterestManager* self) {
    CActor* best = 0;
    InterestList::iterator it;
    for (it = self->begin(); it != self->end();) {
        int gone = 0;
        CActor* actor = *it;
        if (actor) {
            if (actor->visible) {
                float interest = EvaluateInterestLevel__16CInterestManagerFP6CActorf(self, actor, actor->Interest()->distance);
                if (interest > self->bestInterest) {
                    self->bestInterest = interest;
                    best = actor;
                }
            }
        } else {
            gone = 1;
        }
        if (gone)
            it = self->erase(it);
        else
            ++it;
    }
    if (best) {
        self->current.link(best);
        self->found = 1;
    }
}

// 0x8020EE10: EvaluateInterestLevel
float EvaluateInterestLevel__16CInterestManagerFP6CActorf(CInterestManager* self, CActor* actor, float range) {
    if (actor == self->actor)
        return 0.0f;
    vector3 target = actor->position;
    vector3 offset;
    offset = target - self->actor->position;
    float distance = offset.Length();
    if (distance > range)
        return 0.0f;
    vector3 angles = self->actor->Angles();
    float horizontal = x_sqrt__Ff(offset.x * offset.x + offset.z * offset.z);
    float pitch = x_MinAngleDiff__Fff(-x_atan2__Fff(offset.y, horizontal), angles.x);
    float yaw = x_MinAngleDiff__Fff(x_atan2__Fff(offset.x, offset.z), angles.y + 3.14159274f);
    vector2 limits = self->limits;
    limits *= self->limitScale;
    if (yaw > limits.y)
        return 0.0f;
    if (yaw < -limits.y)
        return 0.0f;
    if (pitch > limits.x)
        return 0.0f;
    if (pitch < -limits.x)
        return 0.0f;
    return 1.0f - distance / range;
}

extern const char lbl_8028A600[] = "Blocking on an async load for CRC=%x.\n";

// 0x8020F000
}
CInterestManager::CInterestManager() {
    actor = 0;
    current.link(0);
    bestInterest = 0.0f;
    limits.x = 1.57079637f;
    limits.y = 2.26892805f;
    limitScale = 1.0f;
}

extern "C" {
// 0x8020F08C: destructor of CInterestManager
void __dt__16CInterestManagerFv(CInterestManager* self, int inCharge) {
    _dt_safe_ptr(&self->previous, 2);
    _dt_safe_ptr(&self->current, 2);
    _dt_InterestList(self, 0);
    if (inCharge & 1)
        __builtin_delete(self);
}
}

// ---- Free follow camera ----

// An actor that the camera follows, with the way to do it.
struct ActorToFollowInfo {
    int attenuated;
    int temporary;                          // 4
    int unknown8;
    float weight;                           // 12
    vector3 position;                       // 16
    int removed;                            // 28
};
// List of the actors to follow. The members are calls to the copies in x_std.
class FollowMap {
public:
    struct node {
        node* next;
    };
    struct iterator {
        node* position;
        iterator& operator++() {
            position = position->next;
            return *this;
        }
        bool operator!=(const iterator& other) const { return position != other.position; }
    };
    FollowMap(const x_std::allocator<ActorToFollowInfo>& allocator = x_std::allocator<ActorToFollowInfo>());
    iterator begin();
    iterator end();
    iterator erase(iterator);
    int size() const;
private:
    int words[5];
};

// Values that all free follow cameras start with.
struct FollowCameraParameters {
    float radius1;
    float radius2;                          // 4
    float radius3;                          // 8
    float radius4;                          // 12
    float unknown16;
    float distanceBelow;                    // 20
    float distanceAbove;                    // 24
    float unknown28;
    float unknown32;
    float unknown36;
    float unknown40;
    float unknown44;
    float unknown48;
    float unknown52;
};

extern "C" void FloatBlend__FffRffi(float current, float target, float& result, float rate, int ticks);    // FloatBlend__FffRffi

// Rays from a camera to a ring of points around what it looks at.
class CTerrainAvoidanceCone {
public:
    const CLevel* level;
    vector3 apex;                           // 4
    vector3 base;                           // 16
    float baseRadius;                       // 28
    float apexRadius;                       // 32
    int againstTerrain;                     // 36
    int unshifted;                          // 40
    int count;                              // 44
    vector3 points[32];                     // 48
    int debug;                              // 432
    int mask;                               // 436
    CTerrainAvoidanceCone();
    void SetDebug(int debug_) { debug = debug_; }
    void SetAxis(vector3 apex_, vector3 base_) {
        apex = apex_;
        base = base_;
    }
};

class CThirdPersonCamera;
class CCameraBehavior : public CActor {
public:
    CCameraBehavior(const char*, const char*, const char*);
};
class CFreeFollowCameraBehavior : public CCameraBehavior {
public:
    char unknown612[8];
    float unknown620;
    float unknown624;
    char unknown628[24];
    float unknown652;
    char unknown656[8];
    int debug;                              // 664
    char unknown668[52];
    vector3 toLookatPoint;                  // 720
    vector3 forward;                        // 732
    float unknown744;
    float unknown748;
    float unknown752;
    float unknown756;
    float yawSpeed;
    float unknown764;
    float unknown768;
    float heightOffset;                     // 772
    int yawWanted;                          // 776
    float desiredYaw;                       // 780
    unsigned int yawFlags;                  // 784
    vector3 previousMovements[10];          // 788
    char unknown908[40];
    int collisionCount;                     // 948
    vector3 lastMovement;                   // 952
    int unknown964;
    CCollision lastCollision;               // 968
    float lookatBlend;                      // 1072
    float desiredLookatBlend;
    float lookatBlendTime;
    int maintainingRelativeVector;          // 1084
    vector3 relativeVector;                 // 1088
    float relativeDistance;                 // 1100
    float unknown1104;
    float unknown1108;
    float relativeTurn;
    float unknown1116;
    float relativeHeight;
    int maintainingLookatVector;            // 1124
    vector3 lookatVector;                   // 1128
    float radius1;                          // 1140
    float radius2;                          // 1144
    float radius3;                          // 1148
    float radius4;                          // 1152
    float desiredRadius1;                   // 1156
    float desiredRadius2;                   // 1160
    float desiredRadius3;                   // 1164
    float desiredRadius4;                   // 1168
    float distanceBelow;                    // 1172
    float distanceAbove;                    // 1176
    float desiredBelow;                     // 1180
    float desiredAbove;                     // 1184
    float overrideBelow;                    // 1188
    float overrideAbove;                    // 1192
    float unknown1196;
    float unknown1200;
    float verticalBlend;                    // 1204
    float desiredVerticalBlend;             // 1208
    CTerrainAvoidanceCone cone;             // 1212
    float occludedTime;                     // 1652
    int unknown1656[5];
    vector3 unknown1676;
    float unknown1688;
    float unknown1692;
    vector3 lookatPrevious;                 // 1696
    vector3 lookatCurrent;                  // 1708
    FollowMap followed;                     // 1720
    vector3 followPull;                     // 1740
    float pullWeight;                       // 1752
    float desiredPullWeight;                // 1756
    float additionalRadius;                 // 1760
    float desiredAdditionalRadius;          // 1764
    int unknown1768;
    float followDistance;                   // 1772
    int fixedHeight;                        // 1776
    vector3 unknown1780;
    vector3 unknown1792;
    float unknown1804;
    int unknown1808;
    float unknown1812;
    float unknown1816;

    CFreeFollowCameraBehavior(const char*, const char*, const char*);
    virtual void Slot1();
    const CActor* CameraFocusActor() const;
    void ZeroRelativeVector() {
        maintainingRelativeVector = 0;
        relativeVector.SetZero();
    }
    void ZeroLookatVector() {
        maintainingLookatVector = 0;
        lookatVector.SetZero();
    }
    float Radius1() const { return radius1 + additionalRadius + unknown1816; }
    // Turn and height from the user while the camera keeps a vector to the focus actor.
    void UpdateDesiredTurn() {
        float target = 0.0f;
        float rate = 0.02f;
        if (unknown748 != 0.0f && unknown1108 != 0.0f) {
            target = unknown748 * (unknown1108 * 0.0174532924f);
            rate = 0.2f;
        }
        FloatBlend__FffRffi(relativeTurn, target, relativeTurn, rate, 1);
    }
    void UpdateDesiredYOffset() {
        float target = 0.0f;
        if (unknown752 != 0.0f && unknown1116 != 0.0f)
            target = -unknown752 * unknown1116;
        FloatBlend__FffRffi(relativeHeight, target, relativeHeight, 0.1f, 1);
    }
    float Distance() const { return unknown744; }
    void CalculateCommonDeltas();
    void UpdatePositionVerticalBlendSpeed();
    void MarkActorsToBeEnded();
    void RemoveEndedActorsToKeepInView();
    void UpdateActorsToKeepInViewPositions();
    void BlendActorPullWeightTowardDesired() { FloatBlend__FffRffi(pullWeight, desiredPullWeight, pullWeight, 0.1f, 1); }
    void BlendAdditionalRadiusTowardsDesired() { FloatBlend__FffRffi(additionalRadius, desiredAdditionalRadius, additionalRadius, 0.1f, 1); }
    void CalculateDesiredAdditionalRadius();
    void CalculateCurrentFinalLookatPosition();
    void AdvanceRadii() {
        FloatBlend__FffRffi(radius1, desiredRadius1, radius1, 0.1f, 1);
        FloatBlend__FffRffi(radius2, desiredRadius2, radius2, 0.1f, 1);
        FloatBlend__FffRffi(radius3, desiredRadius3, radius3, 0.1f, 1);
        FloatBlend__FffRffi(radius4, desiredRadius4, radius4, 0.1f, 1);
    }
    void AdvanceVerticalDifferenceRangeExtents() {
        float below = desiredBelow;
        if (overrideBelow != -1.0f)
            below = overrideBelow;
        float above = desiredAbove;
        if (overrideAbove != -1.0f)
            above = overrideAbove;
        FloatBlend__FffRffi(distanceBelow, below, distanceBelow, 0.1f, 1);
        FloatBlend__FffRffi(distanceAbove, above, distanceAbove, 0.1f, 1);
    }
    float DesiredDistanceFromFollowPoint(float distance) const;
    bool IsWithinRadius1(float distance) const { return distance < Radius1(); }
    float Radius4() const { return radius4 + additionalRadius + unknown1816; }
};

// The camera of a player.
class CThirdPersonCamera : public CActor {
public:
    char unknown612[744];
    vector3 lookatPoint;                    // 1356
    char unknown1368[108];
    unsigned int cameraFlags;               // 1476
    char unknown1480[240];
    int unknown1720;
    char unknown1724[60];
    safe_ptr<CActor> focusActor;            // 1784
    char unknown1796[16];
    unsigned int unknown1812;
    int locked;                             // 1816
    vector3 LookatPoint() const { return lookatPoint; }
    bool CanTurn() const {
        bool result = false;
        if (unknown1720 <= 0 || (cameraFlags & 32))
            result = true;
        return result;
    }
    bool IsLocked() const {
        bool result = true;
        if (!locked)
            result = false;
        return result;
    }
};

extern "C" {
int x_sprintf__FPcPCce(char* out, const char* format, ...);
CThirdPersonCamera* GetThirdPersonCamera__15CCameraBehaviorCFv(const CActor*);     // GetThirdPersonCamera__15CCameraBehaviorCFv
CThirdPersonCamera* Camera__15CCameraBehaviorCFv(const CActor*);     // Camera__15CCameraBehaviorCFv
vector3 FocusActorPosition__18CThirdPersonCameraCFv(const CActor*);                 // FocusActorPosition__18CThirdPersonCameraCFv
vector3 LinearVector3Blend__FRC7vector3RC7vector3fi(const vector3& current, const vector3& target, float rate, int ticks);  // LinearVector3Blend
void SetCollision__6CActorFfi(CActor*, float, int);
void AddSphereParts__18CCollisionGeometryFif(CCollisionGeometry*, float, int);  // AddSphereParts
void AddPhysics__6CActorFv(CActor*);
void SetMass__13CBasicPhysicsFf(CBasicPhysics*, float);
void SetCollides__6CActorFi(CActor*, int);
void reserve__Q25x_std46vector_7vector3_Q25x_std19allocator_7vector3__FUi(void*, unsigned int);              // reserve
void reserve__Q25x_std32vector_f_Q25x_std12allocator_f__FUi(void*, unsigned int);              // reserve
CActor* Actor__72CActorInfoList_6CActor_Q225CFreeFollowCameraBehavior17ActorToFollowInfo_FRCQ35x_std196list_Q25x_std74pair_17safe_ptr_6CActor__Q225CFreeFollowCameraBehavior17ActorToFollowInfo__Q25x_std95allocator_Q25x_std74pair_17safe_ptr_6CActor__Q225CFreeFollowCameraBehavior17ActorToFollowInfo___8iterator(const FollowMap::iterator&);    // Actor
ActorToFollowInfo* FollowInfo(const FollowMap::iterator&);

extern int lbl_8031F4A4[];                          // directions of the dome
extern int lbl_8031F4B4[];                          // distances of the dome points
extern FollowCameraParameters lbl_8030A0DC;
extern float lbl_802A63D4;                          // radius of the occlusion test
extern int kCollisionAvoidanceTypes;                            // collision mask of the occlusion test
extern const char __vt__25CFreeFollowCameraBehavior[];

float ActorWeight__25CFreeFollowCameraBehaviorFPC6CActor(const CFreeFollowCameraBehavior*, const CActor*);
float Radius2__25CFreeFollowCameraBehaviorCFv(const CFreeFollowCameraBehavior*);
float Radius3__25CFreeFollowCameraBehaviorCFv(const CFreeFollowCameraBehavior*);
vector3 AdjustMovementForOccludingGeometry__25CFreeFollowCameraBehaviorF7vector3(const CFreeFollowCameraBehavior*, const vector3 movement);
}

inline const CActor* CFreeFollowCameraBehavior::CameraFocusActor() const {
    const CActor* focus = 0;
    if (Camera__15CCameraBehaviorCFv(this))
        focus = GetThirdPersonCamera__15CCameraBehaviorCFv(this)->focusActor;
    return focus;
}
inline float CFreeFollowCameraBehavior::DesiredDistanceFromFollowPoint(float distance) const {
    if (distance < Radius2__25CFreeFollowCameraBehaviorCFv(this))
        return Radius2__25CFreeFollowCameraBehaviorCFv(this);
    if (distance < Radius3__25CFreeFollowCameraBehaviorCFv(this))
        return distance;
    return Radius3__25CFreeFollowCameraBehaviorCFv(this);
}


extern "C" void Initialize__25CFreeFollowCameraBehaviorFv(CFreeFollowCameraBehavior*);

// 0x8020F0EC
CFreeFollowCameraBehavior::CFreeFollowCameraBehavior(const char* a, const char* b, const char* c) : CCameraBehavior(a, b, c) {
    Initialize__25CFreeFollowCameraBehaviorFv(this);
}

extern "C" {
extern const char lbl_8028A638[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_8028A664[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_8028A680[] = "Filename not saved in release builds.";

// 0x8020F154: Initialize
void Initialize__25CFreeFollowCameraBehaviorFv(CFreeFollowCameraBehavior* self) {
    self->unknown1656[0] = 0;
    self->unknown768 = 0.0f;
    self->heightOffset = 0.0f;
    self->yawFlags = 0;
    self->unknown1804 = 0.0f;
    self->unknown1812 = 0.0f;
    self->unknown1816 = 0.0f;
    self->additionalRadius = 0.0f;
    self->desiredAdditionalRadius = 0.0f;
    self->lookatBlendTime = 0.0f;
    self->collisionCount = 0;
    self->ZeroRelativeVector();
    self->ZeroLookatVector();
    self->unknown1104 = 0.1f;
    if (Camera__15CCameraBehaviorCFv(self)) {
        self->lookatPrevious = Camera__15CCameraBehaviorCFv(self)->LookatPoint();
        self->lookatCurrent = Camera__15CCameraBehaviorCFv(self)->LookatPoint();
    } else {
        self->lookatPrevious.SetZero();
        self->lookatCurrent.SetZero();
    }
    self->followPull.SetZero();
    self->unknown1768 = 0;
    self->fixedHeight = 0;
    self->pullWeight = 0.0f;
    self->desiredPullWeight = 0.0f;
    self->unknown756 = 0.0f;
    self->unknown748 = 0.0f;
    self->unknown752 = 0.0f;
    self->yawSpeed = 0.0f;
    self->unknown764 = 0.0f;
    self->unknown1780.SetZero();
    self->unknown1792.SetZero();
    self->yawWanted = 0;
    self->desiredYaw = 0.0f;
    self->unknown1196 = lbl_8030A0DC.unknown44;
    self->unknown1200 = lbl_8030A0DC.unknown32;
    self->radius1 = lbl_8030A0DC.radius1;
    self->radius2 = lbl_8030A0DC.radius2;
    self->radius3 = lbl_8030A0DC.radius3;
    self->radius4 = lbl_8030A0DC.radius4;
    self->desiredRadius1 = lbl_8030A0DC.radius1;
    self->desiredRadius2 = lbl_8030A0DC.radius2;
    self->desiredRadius3 = lbl_8030A0DC.radius3;
    self->desiredRadius4 = lbl_8030A0DC.radius4;
    self->distanceBelow = lbl_8030A0DC.distanceBelow;
    self->distanceAbove = lbl_8030A0DC.distanceAbove;
    self->overrideAbove = self->overrideBelow = -1.0f;
    self->desiredBelow = self->distanceBelow;
    self->desiredAbove = self->distanceAbove;
    self->occludedTime = 0.0f;
    self->unknown1688 = 0.0f;
    self->unknown1676.SetZero();
    self->desiredLookatBlend = self->lookatBlend = 0.05f;
    self->verticalBlend = lbl_8030A0DC.unknown28;
    self->desiredVerticalBlend = lbl_8030A0DC.unknown28;
    self->followDistance = 10.0f;
    self->unknown620 = 0.0f;
    self->unknown624 = 0.0f;
    SetCollision__6CActorFfi(self, lbl_802A63D4, 0);
    AddSphereParts__18CCollisionGeometryFif(self->collision, 0.0f, 1);
    CCollisionPart* part = self->collision->parts[0];
    part->SetRadius(lbl_802A63D4);
    part->offset = vector3(0.0f, 0.0f, 0.0f);
    part->unknown49 = 1;
    part->unknown48 = 1;
    AddPhysics__6CActorFv(self);
    SetMass__13CBasicPhysicsFf(self->physics, 10.0f);
    self->physics->unknown12 = 0.0f;
    self->physics->unknown20 = 0.0f;
    self->physics->unknown24 = 0.01f;
    kCollisionAvoidanceTypes = _g_Game->collisionMasks->player | 0x102;
    SetCollides__6CActorFi(self, 1);
    self->ClearFlags(0x10);
    self->collisionMask = kCollisionAvoidanceTypes;
    self->unknown115 = 1;
    reserve__Q25x_std46vector_7vector3_Q25x_std19allocator_7vector3__FUi(lbl_8031F4A4, 1000);
    reserve__Q25x_std32vector_f_Q25x_std12allocator_f__FUi(lbl_8031F4B4, 1000);
}

extern const float lbl_8028A6C0 = 0.0f;

// 0x8020F4F4: removes the actors that are followed for a time
void fn_8020F4F4(CFreeFollowCameraBehavior* self) {
    for (FollowMap::iterator it = self->followed.begin(); it != self->followed.end();) {
        int remove = 0;
        if (Actor__72CActorInfoList_6CActor_Q225CFreeFollowCameraBehavior17ActorToFollowInfo_FRCQ35x_std196list_Q25x_std74pair_17safe_ptr_6CActor__Q225CFreeFollowCameraBehavior17ActorToFollowInfo__Q25x_std95allocator_Q25x_std74pair_17safe_ptr_6CActor__Q225CFreeFollowCameraBehavior17ActorToFollowInfo___8iterator(it)) {
            ActorToFollowInfo info = *FollowInfo(it);
            if (!info.temporary)
                remove = 1;
        }
        if (remove)
            it = self->followed.erase(it);
        else
            ++it;
    }
}

// 0x8020F628: ActorWeight
float ActorWeight__25CFreeFollowCameraBehaviorFPC6CActor(const CFreeFollowCameraBehavior* self, const CActor* actor) {
    float weight = 0.0f;
    if (GetThirdPersonCamera__15CCameraBehaviorCFv(self)->focusActor) {
        vector3 offset = actor->position;
        offset -= FocusActorPosition__18CThirdPersonCameraCFv(GetThirdPersonCamera__15CCameraBehaviorCFv(self));
        float full = self->followDistance * 0.4f;
        float distance = offset.Length();
        if (distance < self->followDistance) {
            if (distance < full) {
                weight = 1.0f;
            } else {
                float range = self->followDistance - full;
                float over = distance - full;
                weight = 1.0f - over / range;
            }
        }
    }
    return weight;
}

// 0x8020F748: UpdateActorsToKeepInViewWeights
void UpdateActorsToKeepInViewWeights__25CFreeFollowCameraBehaviorFv(CFreeFollowCameraBehavior* self) {
    for (FollowMap::iterator it = self->followed.begin(); it != self->followed.end(); ++it) {
        ActorToFollowInfo* info = FollowInfo(it);
        float weight = 0.0f;
        float rate = 0.03f;
        if (!info->removed) {
            const CActor* actor = Actor__72CActorInfoList_6CActor_Q225CFreeFollowCameraBehavior17ActorToFollowInfo_FRCQ35x_std196list_Q25x_std74pair_17safe_ptr_6CActor__Q225CFreeFollowCameraBehavior17ActorToFollowInfo__Q25x_std95allocator_Q25x_std74pair_17safe_ptr_6CActor__Q225CFreeFollowCameraBehavior17ActorToFollowInfo___8iterator(it);
            if (!info->attenuated)
                weight = 1.0f;
            else if (actor)
                weight = ActorWeight__25CFreeFollowCameraBehaviorFPC6CActor(self, actor);
        } else {
            rate = 0.1f;
        }
        FloatBlend__FffRffi(info->weight, weight, info->weight, rate, 1);
    }
}

// 0x8020F860: CalculateActorsToKeepInViewPull
void CalculateActorsToKeepInViewPull__25CFreeFollowCameraBehaviorFv(CFreeFollowCameraBehavior* self) {
    vector3 total(0.0f, 0.0f, 0.0f);
    vector3 pull(0.0f, 0.0f, 0.0f);
    int count = 0;
    if (GetThirdPersonCamera__15CCameraBehaviorCFv(self)->focusActor) {
        FollowMap::iterator it;
        for (it = self->followed.begin(); it != self->followed.end(); ++it) {
            ActorToFollowInfo* info = FollowInfo(it);
            if (info->attenuated) {
                count++;
                vector3 offset = info->position;
                offset -= FocusActorPosition__18CThirdPersonCameraCFv(GetThirdPersonCamera__15CCameraBehaviorCFv(self));
                offset *= info->weight;
                offset *= 0.5f;
                total += offset;
            }
        }
        if (count) {
            if (count > 1)
                total *= 2.0f / count;
            pull = total;
            pull.y *= 0.25f;
        }
    }
    self->followPull = LinearVector3Blend__FRC7vector3RC7vector3fi(self->followPull, pull, 0.2f, 1);
    self->followPull *= self->pullWeight;
}

// 0x8020FB00: ActorsToKeepInViewDebugInfo
void ActorsToKeepInViewDebugInfo__25CFreeFollowCameraBehaviorFv(CFreeFollowCameraBehavior* self) {
    char text[56];
    FollowMap::iterator it;
    for (it = self->followed.begin(); it != self->followed.end(); ++it) {
        ActorToFollowInfo* info = FollowInfo(it);
        const CActor* actor = Actor__72CActorInfoList_6CActor_Q225CFreeFollowCameraBehavior17ActorToFollowInfo_FRCQ35x_std196list_Q25x_std74pair_17safe_ptr_6CActor__Q225CFreeFollowCameraBehavior17ActorToFollowInfo__Q25x_std95allocator_Q25x_std74pair_17safe_ptr_6CActor__Q225CFreeFollowCameraBehavior17ActorToFollowInfo___8iterator(it);
        if (actor)
            x_sprintf__FPcPCce(text, "%s wt:%6.3f %s", actor->name, info->weight, info->attenuated ? "" : "NA");
        else
            x_sprintf__FPcPCce(text, "NULL wt:%6.3f %s", info->weight, info->attenuated ? "" : "NA");
    }
}

// 0x8020FC24: Radius2
float Radius2__25CFreeFollowCameraBehaviorCFv(const CFreeFollowCameraBehavior* self) {
    float radius = self->radius2;
    const CActor* focus = self->CameraFocusActor();
    if (focus && !self->followed.size()) {
        vector3 movement = FocusActorPosition__18CThirdPersonCameraCFv(GetThirdPersonCamera__15CCameraBehaviorCFv(self));
        movement -= focus->previousPosition;
        movement.y = 0.0f;
        if (movement.LengthSquared() <= 0.0f)
            radius = (self->radius3 - self->radius2) * 0.5f + self->radius2;
    }
    return radius + self->additionalRadius + self->unknown1816;
}

// 0x8020FD30: Radius3
float Radius3__25CFreeFollowCameraBehaviorCFv(const CFreeFollowCameraBehavior* self) {
    float radius = self->radius3;
    const CActor* focus = self->CameraFocusActor();
    if (focus && !self->followed.size()) {
        vector3 movement = FocusActorPosition__18CThirdPersonCameraCFv(GetThirdPersonCamera__15CCameraBehaviorCFv(self));
        movement -= focus->previousPosition;
        movement.y = 0.0f;
        if (movement.LengthSquared() <= 0.0f)
            radius = (self->radius3 - self->radius2) * 0.5f + self->radius2;
    }
    return radius + self->additionalRadius + self->unknown1816;
}
}

extern "C" {
void fn_802164CC(CTerrainAvoidanceCone*, float, int, int, int);     // SetParameters
void SetBaseRadius__21CTerrainAvoidanceConeFf(CTerrainAvoidanceCone*, float);    // SetBaseRadius
void SetApexRadius__21CTerrainAvoidanceConeFf(CTerrainAvoidanceCone*, float);    // SetApexRadius
int GetAverageBasePoint__21CTerrainAvoidanceConeFR7vector3(CTerrainAvoidanceCone*, vector3&);  // GetAverageBasePoint
vector3 ForwardInWorld__6CActorCFv(const CActor*);
vector3 ZAxisInWorld__6CActorCFv(const CActor*);
const vector3& fn_800D22FC(const CActor*);
vector3 SourcePosition__10CCollisionCFv(const CCollision*);
vector3 RotateAboutPosition__15CCameraBehaviorCFRC7vector3RC7vector3RCf(const CActor*, const vector3& position, const vector3& pivot, const float& angle);  // RotateAboutPosition
float LineValueAtGivenX__Ffffff(float x0, float y0, float x1, float y1, float x);     // LineValueAtGivenX
extern const vector3 m_ZeroVector__6CActor;
extern const float lbl_8026D6B8;                    // time of one frame

// 0x8020FE3C: GetTAConeApex
vector3 GetTAConeApex__25CFreeFollowCameraBehaviorFv(CFreeFollowCameraBehavior* self) {
    vector3 apex = self->lookatPrevious;
    if (Camera__15CCameraBehaviorCFv(self)) {
        apex = Camera__15CCameraBehaviorCFv(self)->LookatPoint();
        if (GetThirdPersonCamera__15CCameraBehaviorCFv(self)->focusActor) {
            vector3 from = static_cast<CActor*>(GetThirdPersonCamera__15CCameraBehaviorCFv(self)->focusActor)->position;
            CCollision collision;
            const CActor* focus;
            vector3 move = ForwardInWorld__6CActorCFv(GetThirdPersonCamera__15CCameraBehaviorCFv(self)->focusActor) *
                -(focus = GetThirdPersonCamera__15CCameraBehaviorCFv(self)->focusActor, fn_800D22FC(focus).Dot(ZAxisInWorld__6CActorCFv(focus)));
            if (move.LengthSquared() > 0.001f &&
                FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(
                    self->level, collision, 0, kCollisionAvoidanceTypes, from, move, 0.0f))
                apex = SourcePosition__10CCollisionCFv(&collision);
            else
                apex = from + move;
        }
    }
    return apex;
}

// 0x80210090: TAConeBaseRadius
float TAConeBaseRadius__25CFreeFollowCameraBehaviorCFv(const CFreeFollowCameraBehavior* self) {
    float radius = 0.85f;
    if (self->CameraFocusActor()) {
        float speed = Lesser(1.0f, self->CameraFocusActor()->Velocity().Length() / 6.0f);
        radius = 0.85f + speed * 0.65f;
    }
    return radius;
}

// 0x80210194: CalculateTerrainAvoidanceHintVector
int CalculateTerrainAvoidanceHintVector__25CFreeFollowCameraBehaviorFR7vector3RC7vector3f(CFreeFollowCameraBehavior* self, vector3& hint, const vector3& position, float) {
    const float scale = 0.25f;
    int found = 0;
    hint.SetZero();
    self->cone.level = self->level;
    self->cone.SetDebug(self->debug);
    fn_802164CC(&self->cone, 0.75f, 1, 5, 0);
    vector3 apex = GetTAConeApex__25CFreeFollowCameraBehaviorFv(self);
    self->cone.SetAxis(apex, position);
    float radius = TAConeBaseRadius__25CFreeFollowCameraBehaviorCFv(self);
    SetBaseRadius__21CTerrainAvoidanceConeFf(&self->cone, radius);
    SetApexRadius__21CTerrainAvoidanceConeFf(&self->cone, radius * 0.35f);
    vector3 point;
    switch (GetAverageBasePoint__21CTerrainAvoidanceConeFR7vector3(&self->cone, point)) {
    case 1:
        found = 1;
        hint = point;
        hint -= position;
        break;
    case 0: {
        found = 1;
        vector3 offset = point;
        offset -= position;
        hint = offset;
        break;
    }
    case 2:
        break;
    default:
        found = 0;
        break;
    }
    hint *= scale;
    return found;
}

extern const float lbl_8028A760 = 0.0f;

// 0x802103DC: TestForOcclusion
int TestForOcclusion__25CFreeFollowCameraBehaviorCFv(const CFreeFollowCameraBehavior* self) {
    if (self->CameraFocusActor() && !GetThirdPersonCamera__15CCameraBehaviorCFv(self)->IsLocked() && self->CameraFocusActor()->IsCollidable() &&
        Camera__15CCameraBehaviorCFv(self)->IsCollidable()) {
        CCollision collision;
        vector3 from = self->position;
        vector3 to = self->CameraFocusActor()->position;
        if (self->unknown1656[0] == 1) {
            vector3 swap = from;
            from = to;
            to = swap;
        }
        vector3 move = to;
        move -= from;
        if (FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(
                self->level, collision, 0, kCollisionAvoidanceTypes, from, move, 0.0f))
            return 1;
    }
    return 0;
}

// 0x80210670: PointToFollow
vector3 PointToFollow__25CFreeFollowCameraBehaviorFv(CFreeFollowCameraBehavior* self) {
    const CActor* focus = self->CameraFocusActor();
    vector3 point = Camera__15CCameraBehaviorCFv(self)->LookatPoint();
    if (self->followed.size())
        point = self->lookatCurrent;
    else if (focus)
        point = FocusActorPosition__18CThirdPersonCameraCFv(GetThirdPersonCamera__15CCameraBehaviorCFv(self));
    return point;
}

float CalculatePosBlendFromActorCameraDistance__25CFreeFollowCameraBehaviorCFf(const CFreeFollowCameraBehavior*, float);

// 0x80210778: CalculateDesiredPosition
vector3 CalculateDesiredPosition__25CFreeFollowCameraBehaviorFf(CFreeFollowCameraBehavior* self, float time) {
    vector3 desired;
    vector3 offset;
    vector3 position;
    vector3 follow = PointToFollow__25CFreeFollowCameraBehaviorFv(self);
    position = self->position;
    offset = self->position;
    offset.x -= follow.x;
    offset.y = 0.0f;
    offset.z -= follow.z;
    desired = self->position;
    float distance = offset.Length();
    if (distance == 0.0f) {
        vector3 away(0.0f, 0.0f, 1.0f);
        away += follow;
        return away;
    }
    offset.SetLength(self->DesiredDistanceFromFollowPoint(distance));
    desired = follow;
    desired += offset;
    desired.y = self->DesiredYCoordinate(follow.y, distance);
    float blend;
    if (self->followed.size())
        blend = 0.1f;
    else
        blend = CalculatePosBlendFromActorCameraDistance__25CFreeFollowCameraBehaviorCFf(self, distance);
    int ticks = static_cast<int>(time / lbl_8026D6B8);
    const vector3& start = self->position;
    float y = desired.y;
    desired.y = 0.0f;
    vector3 from = start;
    from.y = 0.0f;
    vector3 next = LinearVector3Blend__FRC7vector3RC7vector3fi(from, desired, blend, ticks);
    FloatBlend__FffRffi(start.y, y, next.y, self->verticalBlend, ticks);
    return next;
}

// 0x80210A90: DesiredPositionVerticalBlendSpeed
float DesiredPositionVerticalBlendSpeed__25CFreeFollowCameraBehaviorCFf(const CFreeFollowCameraBehavior* self, float difference) {
    float speed = lbl_8030A0DC.unknown28;
    if (self->unknown752 != 0.0f) {
        speed = 0.1f;
    } else if (self->Distance() < Radius2__25CFreeFollowCameraBehaviorCFv(self)) {
        speed = 0.1f;
    } else if (GetThirdPersonCamera__15CCameraBehaviorCFv(self)->focusActor) {
        if (static_cast<CActor*>(GetThirdPersonCamera__15CCameraBehaviorCFv(self)->focusActor)->Velocity().LengthSquared() > 0.01f) {
            if (difference > self->unknown1200) {
                if (difference < lbl_8030A0DC.unknown36)
                    speed = LineValueAtGivenX__Ffffff(self->unknown1200, lbl_8030A0DC.unknown28, lbl_8030A0DC.unknown36, lbl_8030A0DC.unknown40, difference);
                else
                    speed = lbl_8030A0DC.unknown40;
            } else if (difference < self->unknown1196) {
                if (difference > lbl_8030A0DC.unknown48)
                    speed = LineValueAtGivenX__Ffffff(self->unknown1196, lbl_8030A0DC.unknown28, lbl_8030A0DC.unknown48, lbl_8030A0DC.unknown52, difference);
                else
                    speed = lbl_8030A0DC.unknown52;
            }
        }
    }
    return speed;
}

// 0x80210BEC: CalculatePosBlendFromActorCameraDistance
float CalculatePosBlendFromActorCameraDistance__25CFreeFollowCameraBehaviorCFf(const CFreeFollowCameraBehavior* self, float distance) {
    if (distance < self->Radius1())
        return 1.0f;
    if (distance < Radius2__25CFreeFollowCameraBehaviorCFv(self)) {
        float blend = lbl_8030A0DC.unknown16;
        float slope = blend / (self->Radius1() - Radius2__25CFreeFollowCameraBehaviorCFv(self));
        return (distance - self->Radius1()) * slope + lbl_8030A0DC.unknown16;
    }
    if (distance < Radius3__25CFreeFollowCameraBehaviorCFv(self))
        return 0.0f;
    if (distance < self->Radius4()) {
        float blend = lbl_8030A0DC.unknown16;
        float slope = blend / (self->Radius4() - Radius3__25CFreeFollowCameraBehaviorCFv(self));
        return (distance - Radius3__25CFreeFollowCameraBehaviorCFv(self)) * slope;
    }
    return lbl_8030A0DC.unknown16;
}

// 0x80210D28: PivotPointForSpin
vector3 PivotPointForSpin__25CFreeFollowCameraBehaviorCFv(const CFreeFollowCameraBehavior* self) {
    vector3 pivot;
    const CThirdPersonCamera* camera = GetThirdPersonCamera__15CCameraBehaviorCFv(self);
    if (camera) {
        if (camera->focusActor) {
            pivot = FocusActorPosition__18CThirdPersonCameraCFv(camera);
            pivot.y += 0.5f;
        } else {
            pivot = camera->LookatPoint();
        }
    } else {
        pivot = Camera__15CCameraBehaviorCFv(self)->LookatPoint();
    }
    return pivot;
}

// 0x80210E54: TestForSpinBlocked
int TestForSpinBlocked__25CFreeFollowCameraBehaviorCFf(const CFreeFollowCameraBehavior* self, float angle) {
    int blocked = 0;
    vector3 pivot = self->CameraFocusActor()->position;
    vector3 target = RotateAboutPosition__15CCameraBehaviorCFRC7vector3RC7vector3RCf(self, self->position, pivot, angle);
    CCollision collision;
    vector3 from = pivot;
    vector3 move = target;
    move -= from;
    if (FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(
            self->level, collision, self->CameraFocusActor(), kCollisionAvoidanceTypes, from, move, 0.15f)) {
        float twice = angle * 2.0f;
        target = RotateAboutPosition__15CCameraBehaviorCFRC7vector3RC7vector3RCf(self, self->position, pivot, twice);
        from = pivot;
        move = target;
        move -= from;
        if (FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(
                self->level, collision, self->CameraFocusActor(), kCollisionAvoidanceTypes, from, move, 0.15f))
            blocked = 1;
    }
    return blocked;
}

// 0x802110AC: MovementDueToYawChange
vector3 MovementDueToYawChange__25CFreeFollowCameraBehaviorFff(const CFreeFollowCameraBehavior* self, float speed, float time) {
    vector3 movement(0.0f, 0.0f, 0.0f);
    if (time != 0.0f) {
        vector3 pivot = PivotPointForSpin__25CFreeFollowCameraBehaviorCFv(self);
        vector3 offset = self->position;
        offset -= pivot;
        movement = RotateAboutPosition__15CCameraBehaviorCFRC7vector3RC7vector3RCf(self, self->position, pivot, time * speed);
        movement -= self->position;
    }
    return movement;
}
}

// Room for the collision that a movement collects.
struct CCollisionSubspace {
    int unknown0[6];
    char* begin;                            // 24
    char* next;                             // 28
    char* end;                              // 32
    char data[4000];                        // 36
};

extern "C" {
extern float fMAX_OCCLUSION_TIME_ALLOWED;                          // time that the view may stay blocked
vector3 NewBruteForceOcclusionResolution__25CFreeFollowCameraBehaviorFv(CFreeFollowCameraBehavior*);    // NewBruteForceOcclusionResolution
vector3 CalculateDesiredPositionVectorRelativeToFocusActor__25CFreeFollowCameraBehaviorFv(CFreeFollowCameraBehavior*);
float fn_800D55A0(const CActor*, const vector3& point);
void Move__6CActorFR18CCollisionSubspace(CActor*, CCollisionSubspace&);

// 0x802111F4: DoNextPosition
void DoNextPosition__25CFreeFollowCameraBehaviorFf(CFreeFollowCameraBehavior* self, float time) {
    vector3 hint(0.0f, 0.0f, 0.0f);
    vector3 turned(0.0f, 0.0f, 0.0f);
    vector3 wanted = self->position;
    if (self->occludedTime > fMAX_OCCLUSION_TIME_ALLOWED) {
        self->unknown1676 = NewBruteForceOcclusionResolution__25CFreeFollowCameraBehaviorFv(self);
        if (self->unknown1676 == vector3(0.0f, 0.0f, 0.0f))
            return;
        const vector3& place = self->position;
        self->unknown1688 = self->unknown1692 = (self->unknown1676 - place).Length() / 5.0f;
        self->occludedTime = 0.0f;
    }
    if (self->unknown1688 > 0.0f) {
        self->unknown1688 -= time;
        const vector3& place = self->position;
        vector3 move = self->unknown1676 - place;
        float amount = 1.0f - self->unknown1688 / self->unknown1692;
        wanted += move * amount;
        if (move.Length() < 0.005)
            self->unknown1688 = 0.0f;
    } else {
        if (self->maintainingRelativeVector)
            wanted = CalculateDesiredPositionVectorRelativeToFocusActor__25CFreeFollowCameraBehaviorFv(self);
        else
            wanted = CalculateDesiredPosition__25CFreeFollowCameraBehaviorFf(self, time);
    }
    wanted += self->unknown1780;
    turned = MovementDueToYawChange__25CFreeFollowCameraBehaviorFff(self, time, self->yawSpeed);
    if (Camera__15CCameraBehaviorCFv(self)->IsCollidable() && self->CameraFocusActor()) {
        if (!CalculateTerrainAvoidanceHintVector__25CFreeFollowCameraBehaviorFR7vector3RC7vector3f(self, hint, wanted, time))
            hint.SetZero();
    }
    wanted += hint;
    if (GetThirdPersonCamera__15CCameraBehaviorCFv(self)->focusActor) {
        const float push = 0.1f;
        const CActor* leader = GetThirdPersonCamera__15CCameraBehaviorCFv(self)->focusActor;
        vector3 heading = leader->Velocity();
        heading.y = 0.0f;
        float speed = heading.Length();
        if (speed > 0.001f) {
            heading /= speed;
            vector3 direction = wanted - FocusActorPosition__18CThirdPersonCameraCFv(GetThirdPersonCamera__15CCameraBehaviorCFv(self));
            direction.Normalize();
            float amount = Greater(0.0f, direction.Dot(heading));
            const CActor* focus = GetThirdPersonCamera__15CCameraBehaviorCFv(self)->focusActor;
            float side = fn_800D55A0(focus, FocusActorPosition__18CThirdPersonCameraCFv(GetThirdPersonCamera__15CCameraBehaviorCFv(self)) + direction) > 0.0f ? -1.0f : 1.0f;
            vector3 across = direction.Cross(vector3(0.0f, 1.0f, 0.0f));
            wanted += across * push * amount * side;
        }
    }
    vector3 movement = wanted;
    movement -= self->position;
    movement += turned;
    self->unknown1808 = 0;
    if ((self->unknown748 != 0.0f || self->unknown752 != 0.0f) && (self->yawFlags & 2))
        movement = AdjustMovementForOccludingGeometry__25CFreeFollowCameraBehaviorF7vector3(self, movement);
    if (self->IsCollidable() && self->unknown1688 <= 0.0f) {
        CCollision collision;
        if (FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(
                self->level, collision, 0, kCollisionAvoidanceTypes, FocusActorPosition__18CThirdPersonCameraCFv(GetThirdPersonCamera__15CCameraBehaviorCFv(self)),
                movement + self->position - FocusActorPosition__18CThirdPersonCameraCFv(GetThirdPersonCamera__15CCameraBehaviorCFv(self)), 0.1f))
            return;
    }
    self->collisionCount = 0;
    vector3& total = self->movement;
    total += movement;
    vector3 before = self->position;                    // the original keeps this copy, nothing reads it
    self->lastMovement = movement;
    CCollisionSubspace subspace;
    subspace.begin = subspace.data;
    subspace.next = subspace.data;
    subspace.end = subspace.data + sizeof(subspace.data);
    Move__6CActorFR18CCollisionSubspace(self, subspace);
    if (self->debug) {
        char text[64];
        x_sprintf__FPcPCce(text, "FF Collisions : %d", self->collisionCount);
    }
}
}

extern "C" {
vector3 FocusActorTrackingPosition__18CThirdPersonCameraFv(const CActor*);                 // position that the camera looks at
void NormalizedScreenCoordinates(const CActor* camera, const vector3& point, float* x, float* y, float width, float height);

// 0x80211BE8: AdjustMovementForOccludingGeometry
vector3 AdjustMovementForOccludingGeometry__25CFreeFollowCameraBehaviorF7vector3(const CFreeFollowCameraBehavior* self, const vector3 movement) {
    const CThirdPersonCamera* camera = Camera__15CCameraBehaviorCFv(self);
    vector3 adjusted = movement;
    vector3 from = camera->LookatPoint();
    vector3 move = self->position;
    move += adjusted;
    move -= from;
    CCollision collision;
    if (FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(
            self->level, collision, 0, kCollisionAvoidanceTypes, from, move, lbl_802A63D4)) {
        adjusted = SourcePosition__10CCollisionCFv(&collision);
        if (self->IsWithinRadius1((adjusted - camera->LookatPoint()).Length()))
            return movement;
        adjusted -= self->position;
    }
    return adjusted;
}

// 0x80211E08: UpdateLookatYBlend
void UpdateLookatYBlend__25CFreeFollowCameraBehaviorFf(CFreeFollowCameraBehavior* self, float time) {
    const CActor* focus = GetThirdPersonCamera__15CCameraBehaviorCFv(self)->focusActor;
    if (focus) {
        float y = 0.0f;
        NormalizedScreenCoordinates(Camera__15CCameraBehaviorCFv(self), FocusActorPosition__18CThirdPersonCameraCFv(GetThirdPersonCamera__15CCameraBehaviorCFv(self)), 0, &y, 1.0f, 1.0f);
        int outside = 1;
        if (y < 1.0f && y > -0.9f)
            outside = 0;
        float weight = y;
        weight *= weight;
        weight *= weight;
        if (outside) {
            self->desiredLookatBlend = Greater(weight * 0.5f, self->desiredLookatBlend);
            self->lookatBlendTime = 1.0f;
        } else if (self->lookatBlendTime <= 0.0f) {
            self->desiredLookatBlend = 0.01f;
        } else if (Absolute(focus->Velocity().y) < 0.001f) {
            self->lookatBlendTime -= time;
        }
    } else {
        self->desiredLookatBlend = 0.5f;
    }
    if (self->unknown1804 > 0.0f)
        self->desiredLookatBlend = self->unknown1804;
    FloatBlend__FffRffi(self->lookatBlend, self->desiredLookatBlend, self->lookatBlend, 0.03f, 1);
    self->lookatBlend = Greater(0.0f, Lesser(1.0f, self->lookatBlend));
}

// 0x80212000: AverageNonAttenuatedActorsToFollow
vector3 fn_80212000(CFreeFollowCameraBehavior* self) {
    vector3 center(0.0f, 0.0f, 0.0f);
    int count = 0;
    FollowMap::iterator it = self->followed.begin();
    for (; it != self->followed.end(); ++it) {
        ActorToFollowInfo* info = FollowInfo(it);
        if (!info->attenuated) {
            count++;
            center += info->position;
        }
    }
    if (count)
        center /= count;
    vector3 average = center;
    for (it = self->followed.begin(); it != self->followed.end(); ++it) {
        ActorToFollowInfo* info = FollowInfo(it);
        if (!info->attenuated) {
            vector3 offset = info->position;
            offset -= average;
            offset *= info->weight;
            average += offset;
        }
    }
    return average;
}

// 0x8021227C: CalculateCurrentDefaultLookatPosition
void CalculateCurrentDefaultLookatPosition__25CFreeFollowCameraBehaviorFv(CFreeFollowCameraBehavior* self) {
    vector3 point = Camera__15CCameraBehaviorCFv(self)->LookatPoint();
    if (self->followed.size()) {
        if (self->CameraFocusActor()) {
            vector3 center = const_cast<CActor*>(self->CameraFocusActor())->FollowPosition();
            point = center;
            for (FollowMap::iterator it = self->followed.begin(); it != self->followed.end(); ++it) {
                ActorToFollowInfo* info = FollowInfo(it);
                if (!info->attenuated) {
                    vector3 offset = info->position;
                    offset -= center;
                    offset *= info->weight * 0.5f;
                    point += offset;
                }
            }
        } else {
            point = fn_80212000(self);
        }
    } else if (self->CameraFocusActor()) {
        point = FocusActorTrackingPosition__18CThirdPersonCameraFv(GetThirdPersonCamera__15CCameraBehaviorCFv(self));
    }
    if (!(Camera__15CCameraBehaviorCFv(self)->cameraFlags & 16))
        FloatBlend__FffRffi(self->lookatPrevious.y, point.y, point.y, self->lookatBlend, 1);
    self->lookatPrevious = point;
}
}

struct CCollisionResponse {
    int unknown0;
    int unknown4[2];
    vector3 movement;                       // 12
    int handled;                            // 24
};
class CDebugI;

extern "C" {
extern const char lbl_8028A808[] = "FFollow(Ave)";

void HandleCollisionToActor__6CActorFR6CActorR10CCollisionR18CCollisionResponse(CActor*, CActor&, CCollision&, CCollisionResponse&);
void GetBouncedMovement__10CCollisionCFR7vector3(const CCollision*, vector3&);
float FloatCosBlend__Fffff(float a, float b, float x, float end);    // FloatCosBlend
void PrintToScreen(CDebugI&, float x, float y, const char* format, ...);
vector3 WorldDirection__6CActorCFRC7vector3(const CActor*, const vector3&);
extern CDebugI lbl_80309C0C;

// 0x8021256C: HandleCollisionToActor
void HandleCollisionToActor__25CFreeFollowCameraBehaviorFR6CActorR10CCollisionR18CCollisionResponse(CFreeFollowCameraBehavior* self, CActor& other, CCollision& collision, CCollisionResponse& response) {
    HandleCollisionToActor__6CActorFR6CActorR10CCollisionR18CCollisionResponse(self, other, collision, response);
    vector3 movement;
    GetBouncedMovement__10CCollisionCFR7vector3(&collision, movement);
    const vector3& normal = collision.normal;
    float along = movement.Dot(normal);
    movement += normal * (along * 0.0f - along);
    if (movement.Dot(self->lastMovement) >= 0.0f) {
        response.handled = 1;
        response.movement = movement;
    } else {
        response.handled = 1;
        response.movement.SetZero();
        response.unknown0 = 0;
    }
    self->collisionCount++;
    self->lastCollision = collision;
}

// 0x802126EC: UpdateYawSpeed
void UpdateYawSpeed__25CFreeFollowCameraBehaviorFff(CFreeFollowCameraBehavior* self, float time, float input) {
    float speed = 0.0f;
    if (self->yawWanted) {
        int turning = 1;
        vector3 offset = self->position;
        offset -= Camera__15CCameraBehaviorCFv(self)->LookatPoint();
        float yaw = x_ModAngle2__Ff(offset.Yaw());
        float difference = x_ModAngle2__Ff(x_ModAngle2__Ff(self->desiredYaw) - yaw);
        speed = 8.72664642f;
        if (Absolute(difference) < 0.05f) {
            self->yawWanted = 0;
            speed = 0.0f;
            turning = 0;
        } else if (Absolute(difference) < 1.57079637f) {
            speed *= FloatCosBlend__Fffff(0.0f, 1.0f, Absolute(difference), 1.57079637f);
            turning = 0;
        }
        if (difference < 0.0f)
            speed = -speed;
        FloatBlend__FffRffi(self->yawSpeed, speed, self->yawSpeed, turning ? 0.15f : 1.0f, static_cast<int>(time / lbl_8026D6B8));
        if ((self->yawFlags & 1) && TestForSpinBlocked__25CFreeFollowCameraBehaviorCFf(self, speed * 0.25f))
            self->yawWanted = 0;
    } else {
        if (Camera__15CCameraBehaviorCFv(self)->CanTurn() && self->CameraFocusActor() && !self->maintainingRelativeVector)
            speed = self->unknown748 * input;
        else
            speed = 0.0f;
        if (speed != 0.0f && TestForSpinBlocked__25CFreeFollowCameraBehaviorCFf(self, speed * 0.15f))
            speed = 0.0f;
        if (speed != 0.0f && self->yawSpeed == 0.0f)
            Camera__15CCameraBehaviorCFv(self)->TurnedByUser();
        FloatBlend__FffRffi(self->yawSpeed, speed, self->yawSpeed, 0.75f, static_cast<int>(time / lbl_8026D6B8));
    }
    if (self->debug)
        PrintToScreen(lbl_80309C0C, 10.0f, 360.0f, "Des. Yaw Spd : %6.3f", self->yawSpeed);
}

extern const float lbl_8028A85C = 0.1f;
}
extern "C" {
void EnableNoCameraCollisionFaceFlags(CCameraBehavior*);
void fn_8011701C(CCameraBehavior*);                 // DisableNoCameraCollisionFaceFlags
void Update__15CCameraBehaviorFf(CCameraBehavior*, float time);     // Update__15CCameraBehaviorFf
void AddPositionToCamera__15CCameraBehaviorFRC7vector3Q214CBlendedCamera17ePositionPriorityiPc(CCameraBehavior*, const vector3& position, int priority, int, const char* name);   // AddPositionToCamera
void AddLookAtPosition__14CBlendedCameraFRC7vector3fQ214CBlendedCamera17ePositionPriorityiPCc(CActor* camera, const vector3& point, float weight, int priority, int, const char* name);
void fn_8011531C(CActor* camera);                   // HandleUserInducedMovementEnding__14CBlendedCameraFv
const char* fs__FPCce(const char* format, ...);
void fn_80215500(CFreeFollowCameraBehavior*);
int fn_80215428(const CFreeFollowCameraBehavior*);  // JustFinishedUserInducedSpin
vector3 DesiredLookatMaintainingRelativeVector__25CFreeFollowCameraBehaviorFv(CFreeFollowCameraBehavior*);    // DesiredLookatMaintainingRelativeVector
void fn_80213328(CFreeFollowCameraBehavior*);
void CalculateUserDesiredYOffset__25CFreeFollowCameraBehaviorFv(CFreeFollowCameraBehavior*, float time);
extern float lbl_802A6438;                          // degrees that the user can turn in a second
}

inline void CFreeFollowCameraBehavior::CalculateCommonDeltas() {
    toLookatPoint = Camera__15CCameraBehaviorCFv(this)->LookatPoint();
    toLookatPoint -= position;
    forward = toLookatPoint;
    forward.y = 0.0f;
    unknown744 = forward.Length();
}
inline void CFreeFollowCameraBehavior::UpdatePositionVerticalBlendSpeed() {
    const vector3& place = position;
    vector3 follow = PointToFollow__25CFreeFollowCameraBehaviorFv(this);
    desiredVerticalBlend = DesiredPositionVerticalBlendSpeed__25CFreeFollowCameraBehaviorCFf(this, place.y - follow.y);
    FloatBlend__FffRffi(verticalBlend, desiredVerticalBlend, verticalBlend, 0.1f, 1);
}
inline void CFreeFollowCameraBehavior::MarkActorsToBeEnded() {
    if (followed.size()) {
        for (FollowMap::iterator it = followed.begin(); it != followed.end(); ++it) {
            ActorToFollowInfo* info = FollowInfo(it);
            if (!Actor__72CActorInfoList_6CActor_Q225CFreeFollowCameraBehavior17ActorToFollowInfo_FRCQ35x_std196list_Q25x_std74pair_17safe_ptr_6CActor__Q225CFreeFollowCameraBehavior17ActorToFollowInfo__Q25x_std95allocator_Q25x_std74pair_17safe_ptr_6CActor__Q225CFreeFollowCameraBehavior17ActorToFollowInfo___8iterator(it))
                info->removed = 1;
        }
    }
}
inline void CFreeFollowCameraBehavior::RemoveEndedActorsToKeepInView() {
    if (followed.size()) {
        for (FollowMap::iterator it = followed.begin(); it != followed.end();) {
            ActorToFollowInfo* info = FollowInfo(it);
            bool ended = info->removed && info->weight == 0.0f;
            if (ended)
                it = followed.erase(it);
            else
                ++it;
        }
    }
}
inline void CFreeFollowCameraBehavior::UpdateActorsToKeepInViewPositions() {
    for (FollowMap::iterator it = followed.begin(); it != followed.end(); ++it) {
        ActorToFollowInfo* info = FollowInfo(it);
        if (!info->removed) {
            CActor* actor = Actor__72CActorInfoList_6CActor_Q225CFreeFollowCameraBehavior17ActorToFollowInfo_FRCQ35x_std196list_Q25x_std74pair_17safe_ptr_6CActor__Q225CFreeFollowCameraBehavior17ActorToFollowInfo__Q25x_std95allocator_Q25x_std74pair_17safe_ptr_6CActor__Q225CFreeFollowCameraBehavior17ActorToFollowInfo___8iterator(it);
            if (actor)
                info->position = actor->FollowPosition();
        }
    }
}
inline void CFreeFollowCameraBehavior::CalculateDesiredAdditionalRadius() {
    if (followed.size()) {
        vector3 offset = lookatCurrent;
        offset -= lookatPrevious;
        desiredAdditionalRadius = offset.Length();
        desiredAdditionalRadius += 2.0f * Absolute(offset.y);
    } else {
        desiredAdditionalRadius = 0.0f;
    }
}
inline void CFreeFollowCameraBehavior::CalculateCurrentFinalLookatPosition() {
    if (maintainingLookatVector) {
        lookatCurrent = DesiredLookatMaintainingRelativeVector__25CFreeFollowCameraBehaviorFv(this);
    } else {
        lookatCurrent = lookatPrevious;
        lookatCurrent += followPull;
    }
}

extern "C" {
// 0x80212A38: Update
void Update__25CFreeFollowCameraBehaviorFf(CFreeFollowCameraBehavior* self, float time) {
    float extra = self->unknown756 != 0.0f ? time - self->unknown756 : 0.0f;
    if (extra > 0.005f)
        time = self->unknown756 + extra * 0.05f;
    self->CalculateCommonDeltas();
    SetCollides__6CActorFi(self, Camera__15CCameraBehaviorCFv(self)->IsCollidable());
    EnableNoCameraCollisionFaceFlags(self);
    Update__15CCameraBehaviorFf(self, time);
    self->UpdatePositionVerticalBlendSpeed();
    self->MarkActorsToBeEnded();
    self->RemoveEndedActorsToKeepInView();
    UpdateActorsToKeepInViewWeights__25CFreeFollowCameraBehaviorFv(self);
    self->UpdateActorsToKeepInViewPositions();
    if (self->unknown1768)
        ActorsToKeepInViewDebugInfo__25CFreeFollowCameraBehaviorFv(self);
    self->BlendActorPullWeightTowardDesired();
    self->BlendAdditionalRadiusTowardsDesired();
    fn_80215500(self);
    if (self->debug)
        fs__FPCce("User Add. Rad. : %6.3f", self->unknown1816);
    UpdateLookatYBlend__25CFreeFollowCameraBehaviorFf(self, time);
    CalculateCurrentDefaultLookatPosition__25CFreeFollowCameraBehaviorFv(self);
    CalculateActorsToKeepInViewPull__25CFreeFollowCameraBehaviorFv(self);
    self->CalculateDesiredAdditionalRadius();
    self->CalculateCurrentFinalLookatPosition();
    if (GetThirdPersonCamera__15CCameraBehaviorCFv(self)->unknown1812 & 2) {
        const float near = 4.0f;
        vector3 offset = FocusActorPosition__18CThirdPersonCameraCFv(GetThirdPersonCamera__15CCameraBehaviorCFv(self)) - self->position;
        int close = offset.LengthSquared() < near;
        if (time != 0.0f) {
            int occluded = TestForOcclusion__25CFreeFollowCameraBehaviorCFv(self);
            if (self->unknown1688 <= 0.0f && (occluded || close)) {
                self->occludedTime += time;
                PrintToScreen(lbl_80309C0C, 10.0f, 320.0f, "Occluded time:%6.3f", self->occludedTime);
            } else {
                self->occludedTime = 0.0f;
            }
            if (!occluded) {
                if (!self->unknown1656[0])
                    self->unknown1656[0] = 1;
                else
                    self->unknown1656[0] = 0;
            }
            UpdateYawSpeed__25CFreeFollowCameraBehaviorFff(self, time, lbl_802A6438 * 0.0174532924f);
            CalculateUserDesiredYOffset__25CFreeFollowCameraBehaviorFv(self, time);
        }
        if (self->TimeScale() * self->unknown652 != 0.0f)
            DoNextPosition__25CFreeFollowCameraBehaviorFf(self, time);
        self->AdvanceRadii();
        self->AdvanceVerticalDifferenceRangeExtents();
        AddPositionToCamera__15CCameraBehaviorFRC7vector3Q214CBlendedCamera17ePositionPriorityiPc(self, self->position, 1, 0, "FFollow");
        if (fn_80215428(self))
            fn_8011531C(Camera__15CCameraBehaviorCFv(self));
    }
    fn_8011701C(self);
    self->unknown1780 = LinearVector3Blend__FRC7vector3RC7vector3fi(self->unknown1780, self->unknown1792, 0.1f, 1);
    self->unknown1792.SetZero();
    self->unknown756 = time;
    self->unknown764 = self->yawSpeed;
    fn_80213328(self);
    AddLookAtPosition__14CBlendedCameraFRC7vector3fQ214CBlendedCamera17ePositionPriorityiPCc(Camera__15CCameraBehaviorCFv(self), self->lookatCurrent, 1.0f, 1, 0, lbl_8028A808);
    self->unknown1804 = 0.0f;
}
}

extern "C" {

// 0x80213328: AdjustLookatToAvoidCameraFlip
void fn_80213328(CFreeFollowCameraBehavior* self) {
    if (GetThirdPersonCamera__15CCameraBehaviorCFv(self)->focusActor) {
        const vector3& place = self->position;
        const vector3& ahead = self->forward;
        vector3 lookat = self->lookatCurrent;
        lookat -= place;
        lookat.y = 0.0f;
        if (ahead.Dot(lookat) < 0.0f) {
            vector3 focus = static_cast<CActor*>(GetThirdPersonCamera__15CCameraBehaviorCFv(self)->focusActor)->position;
            focus.x -= place.x;
            focus.z -= place.z;
            focus.y = 0.0f;
            if (focus.Dot(ahead) > 0.0f)
                self->lookatCurrent = Camera__15CCameraBehaviorCFv(self)->LookatPoint();
        }
    }
}

// 0x802134AC: CalculateUserDesiredYOffset
void CalculateUserDesiredYOffset__25CFreeFollowCameraBehaviorFv(CFreeFollowCameraBehavior* self, float time) {
    const float highest = 5.0f;
    const float lowest = -3.3f;
    const float speed = 10.0f;
    if (self->unknown752 != 0.0f && !self->unknown1808) {
        if (self->unknown752 < 0.0f) {
            float step = time * speed;
            self->unknown768 = Lesser(highest, self->unknown768 + step * Absolute(self->unknown752));
        } else {
            float step = time * speed;
            self->unknown768 = Greater(lowest, self->unknown768 - step * Absolute(self->unknown752));
        }
        Camera__15CCameraBehaviorCFv(self)->cameraFlags |= 64;
    }
    self->heightOffset = self->unknown768;
}

// 0x80213590: CalculateDesiredPositionVectorRelativeToFocusActor
vector3 CalculateDesiredPositionVectorRelativeToFocusActor__25CFreeFollowCameraBehaviorFv(CFreeFollowCameraBehavior* self) {
    const CActor* focus = GetThirdPersonCamera__15CCameraBehaviorCFv(self)->focusActor;
    self->UpdateDesiredTurn();
    self->UpdateDesiredYOffset();
    vector3 offset = self->position;
    offset -= focus->position;
    vector3 wanted = WorldDirection__6CActorCFRC7vector3(focus, self->relativeVector);
    wanted.RotateY(self->relativeTurn);
    // The game builds the end point and both colours, but the drawing itself is not in this version.
    if (self->debug) {
        vector3 end = focus->position;
        end += wanted;
        xcolor lineColor(255, 0, 0);
        xcolor pointColor(255, 0, 0);
    }
    vector3 current = offset;
    if (!current.Normalize())
        current = wanted;
    float cosine = current.Dot(wanted);
    float angle = x_acos__Ff(cosine);
    float amount = Greater(0.0f, Lesser(1.0f, 1.0f - Greater(0.0f, cosine)));
    vector3 axis = current.Cross(wanted);
    quaternion turn(axis, angle * (self->unknown1104 * amount));
    offset.SetLength(self->relativeDistance);
    vector3 position = turn * offset;
    position.y += self->relativeHeight;
    position += focus->position;
    return position;
}

extern const float lbl_8028A8F4 = 0.0f;
}
