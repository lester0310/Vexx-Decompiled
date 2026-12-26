// Spring system, 0x800EE2F4 - 0x800EEB20.
// INFERRED: the file name, from the class.

// Strings of the inline functions in x_debug.hpp, not used in this build
extern "C" {
extern const char lbl_80269F18[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_80269F44[] = "OS HALTED in DebugHalt()\n";
}
extern "C" {
void __builtin_delete(void*);
void __builtin_vec_delete(void*);
}
struct Vector3 { float x, y, z; Vector3() {} Vector3(float a, float b, float c) : x(a), y(b), z(c) {} void set(float a, float b, float c) { x = a; y = b; z = c; } void clear() { x = y = z = 0.0f; } void add(const Vector3& v, float s) { set(x + v.x * s, y + v.y * s, z + v.z * s); } void add(const Vector3& v) { set(x + v.x, y + v.y, z + v.z); } };
struct SpringPoint {
    Vector3 position, velocity, force;
    float mass;
    int field28;
    void* operator new[](unsigned size);
    void addForce(const Vector3& v) { force.add(v); }
};
struct Spring;
struct SpringSystem {
    Vector3 pull;
    float fieldC, field10;
    SpringPoint *first, *second, *current, *next;
    int count;
    struct Spring* springs;
    int springCount;
    const Vector3& position(int i) const { return current[i].position; }
    inline void connect();
    void setMass(int i, float mass) { if (mass < 0.0001f) first[i].mass = 0.0f; else first[i].mass = 1.0f / mass; }
    float mass(int i) const { return current[i].mass == 0.0f ? 0.0f : 1.0f / current[i].mass; }
    void setDamping(int i, float damping) { *(float*)&first[i].field28 = damping; }
    void setPosition(int i, Vector3 position) { first[i].position = position; }
    void setForce(int i, const Vector3& force) { current[i].force = force; }
};
extern "C" {
void* __nwa__FUi(unsigned);
}
inline void* SpringPoint::operator new[](unsigned size) { return __nwa__FUi(size); }
struct Spring { void* operator new[](unsigned size); int first, second; float length, strength, damping; int type; };
extern "C" {
void x_memcpy_pointer(void*, const void*, int);
float x_sqrt__Ff(float);
}
inline Vector3 operator+(const Vector3& a, const Vector3& b) { return Vector3(a.x + b.x, a.y + b.y, a.z + b.z); }
inline Vector3 operator-(const Vector3& a, const Vector3& b) { return Vector3(a.x - b.x, a.y - b.y, a.z - b.z); }
inline Vector3 operator*(const Vector3& a, float b) { return Vector3(a.x * b, a.y * b, a.z * b); }
inline float dot(const Vector3& a, const Vector3& b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
inline float length(const Vector3& a) { return x_sqrt__Ff(dot(a, a)); }
inline Vector3 operator/(const Vector3& a, float b) { return a * (1.0f / b); }
inline Vector3& operator+=(Vector3& a, const Vector3& b) { a.set(a.x + b.x, a.y + b.y, a.z + b.z); return a; }
inline Vector3& operator*=(Vector3& a, float b) { a.x *= b; a.y *= b; a.z *= b; return a; }
extern "C" {

// 0x800EE2F4 Render__14CSpringManagerFv
void Render__14CSpringManagerFv() {}

// 0x800EE2F8 CSpringSystem::ApplyForces
void ApplyForces__13CSpringSystemFfP16CStructuralPoint(SpringSystem* self, SpringPoint* points) {
    Vector3 force, velocity, along;
    int i;
    for (i = 0; i < self->count; ++i) {
        if (points[i].mass != 0.0f) points[i].force.add(self->pull, 1.0f / points[i].mass);
        points[i].force += points[i].velocity * -self->fieldC;
    }
    for (i = 0; i < self->springCount; ++i) {
        SpringPoint* first = &points[self->springs[i].first];
        SpringPoint* second = &points[self->springs[i].second];
        along = first->position - second->position;
        float distance = length(along);
        float spring = (distance - self->springs[i].length) * self->springs[i].strength;
        velocity = first->velocity - second->velocity;
        float drag = dot(velocity, along) * self->springs[i].damping / distance;
        force = along / distance;
        force = force * -(spring + drag);
        force *= self->field10;
        first->force = first->force + force;
        second->force = second->force - force;
    }
}

// 0x800EE678 CSpringSystem::Integrate
void Integrate__13CSpringSystemFfP16CStructuralPointP16CStructuralPointP16CStructuralPoint(SpringSystem* self, float seconds, SpringPoint* from, SpringPoint* rate, SpringPoint* to) {
    for (int i = 0; i < self->count; ++i) {
        to[i].velocity = from[i].velocity + rate[i].force * (seconds * from[i].mass);
        to[i].mass = from[i].mass;
        to[i].position = from[i].position + rate[i].velocity * seconds;
    }
}

// 0x800EE790 CSpringSystem::BuildChain
void BuildChain__13CSpringSystemFi(SpringSystem* self, int count) {
    self->count = count;
    self->first = new SpringPoint[count];
    self->second = new SpringPoint[self->count];
    SpringPoint* points = self->first;
    for (int i = 0; i < self->count; ++i) {
        points[i].velocity.clear();
        points[i].force.clear();
        points[i].mass = 1.0f;
    }
}

// 0x800EE864 CreateSpringsForChain__13CSpringSystemFv
static inline void addSpring(SpringSystem* self, int first, int second, float strength, float damping, int type) {
    Spring* spring = ::new Spring[self->springCount + 1];
    if (self->springs) {
        x_memcpy_pointer(spring, self->springs, self->springCount * sizeof(Spring));
        if (self->springs) __builtin_vec_delete(self->springs);
    }
    self->springs = spring;
    spring += self->springCount++;
    spring->type = type;
    spring->strength = strength;
    spring->damping = damping;
    spring->first = first;
    spring->second = second;
    Vector3 away = self->current[first].position - self->current[second].position;
    spring->length = x_sqrt__Ff(away.x * away.x + away.y * away.y + away.z * away.z);
}
void CreateSpringsForChain__13CSpringSystemFv(SpringSystem* self) {
    self->current = self->first;
    self->next = self->second;
    for (int i = 0; i < self->count - 1; ++i) addSpring(self, i, i + 1, 8.4f, *(float*)&self->first[i].field28, 1);
}

// 0x800EE9B4 CSpringSystem::CSpringSystem
SpringSystem* __ct__13CSpringSystemFv(SpringSystem* self) {
    self->first = 0;
    self->second = 0;
    self->springs = 0;
    self->count = 0;
    self->springCount = 0;
    self->fieldC = 0.4f;
    self->pull.x = 0.0f;
    self->pull.y = -0.02f;
    self->pull.z = 0.0f;
    self->field10 = 5.0f;
    return self;
}

// 0x800EEA08 CSpringSystem::~CSpringSystem
void __dt__13CSpringSystemFv(SpringSystem* self, int flags) {
    if (self->first) __builtin_vec_delete(self->first);
    if (self->second) __builtin_vec_delete(self->second);
    if (self->springs) __builtin_vec_delete(self->springs);
    if (flags & 1) __builtin_delete(self);
}

// 0x800EEA74 CSpringSystem::ResetForces
void ResetForces__13CSpringSystemFv(SpringSystem* self) {
    for (int i = 0; i < self->count; ++i) self->current[i].force.set(0.0f, 0.0f, 0.0f);
}

// Constants that no function here reads: they belong to functions that the original linker removed.
extern const float lbl_80269F88[] = {0.3f, 12.0f};

// 0x800EEABC CSpringSystem::Update
void ApplyForces__13CSpringSystemFfP16CStructuralPoint(SpringSystem* self, SpringPoint* points);
void Integrate__13CSpringSystemFfP16CStructuralPointP16CStructuralPointP16CStructuralPoint(SpringSystem* self, float seconds, SpringPoint* from, SpringPoint* at, SpringPoint* to);
void Update__13CSpringSystemFf(SpringSystem* self, float seconds) {
    ApplyForces__13CSpringSystemFfP16CStructuralPoint(self, self->current);
    Integrate__13CSpringSystemFfP16CStructuralPointP16CStructuralPointP16CStructuralPoint(self, seconds, self->current, self->current, self->next);
    SpringPoint* previous = self->current;
    self->current = self->next;
    self->next = previous;
}
}
