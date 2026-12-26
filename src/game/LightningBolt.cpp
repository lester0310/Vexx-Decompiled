// Lightning between two actors, 0x800E0D24 - 0x800E2014. A main branch of up to 200 nodes runs from one actor to the other and
// can grow side branches. Each branch is drawn as a swoosh.
// INFERRED: the member names. The class and most function names come from the PS2 build.
extern "C" {
float x_1oversqrt__Ff(float);
float x_sin__Ff(float);
float x_frand__Fff(float low, float high);
int x_rand2__Fii(int low, int high);
float x_round__Fff(float value, float step);
void* __nw__FUi(unsigned int);
void __builtin_vec_delete(void*);
}
struct vector3 {
    float x, y, z;
    vector3() {}
    vector3(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}
    void Set(float x_, float y_, float z_) {
        x = x_;
        y = y_;
        z = z_;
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
    void Negate() {
        x = -x;
        y = -y;
        z = -z;
    }
    float Dot(const vector3& other) const { return x * other.x + y * other.y + z * other.z; }
    float LengthSquared() const { return x * x + y * y + z * z; }
    // Without the second try for a very short vector.
    bool NormalizeFast() {
        float square = LengthSquared();
        bool valid = square >= 1e-25f;
        if (valid)
            *this *= x_1oversqrt__Ff(square);
        return valid;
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
inline vector3 operator+(const vector3& a, const vector3& b) { return vector3(a.x + b.x, a.y + b.y, a.z + b.z); }
inline vector3 operator-(const vector3& a, const vector3& b) { return vector3(a.x - b.x, a.y - b.y, a.z - b.z); }
inline vector3 operator*(const vector3& a, float scale) { return vector3(a.x * scale, a.y * scale, a.z * scale); }
struct matrix4 {
    float rows[4][4];
    vector3 Position() const { return vector3(rows[3][0], rows[3][1], rows[3][2]); }
};
inline float x_abs(float value) { return value < 0.0f ? -value : value; }

namespace x_std {
extern void (*x_std_deallocator_function)(void*);
struct allocator {
    allocator() {}
};
class string {
public:
    string() : data(m_EmptyData) {}
    ~string() {
        if (data != m_EmptyData)
            Delete();
    }
    const char* c_str() const { return data; }
private:
    void Delete();
    static char* m_EmptyData;
    char* data;
};
template <class T> class vector {
public:
    vector(unsigned int count, const T& value = T(), const allocator& source = allocator());
    vector(const vector&);
    ~vector();
    int size() const { return last - first; }
    T& operator[](unsigned int i) const { return first[i]; }
    T* begin() const { return first; }
private:
    allocator alloc;
    T* first;
    T* last;
    T* capacity;
};
template <class T> class list {
public:
    struct link {
        link* next;
        link* previous;
        link() : next(0), previous(0) {}
    };
    struct node : link {
        T value;                            // 8
    };
    struct iterator {
        link* position;
        T& operator*() const { return static_cast<node*>(position)->value; }
        iterator& operator++() {
            position = position->next;
            return *this;
        }
        bool operator!=(const iterator& other) const { return position != other.position; }
    };
    list(const allocator& source = allocator()) : root(source) {
        root.links.next = &root.links;
        root.links.previous = &root.links;
        count = 0;
    }
    ~list() {
        while (count != 0)
            pop_front();
    }
    iterator begin();
    iterator end();
    iterator erase(iterator);
    T& front();
    bool empty() const;
    void push_back(const T&);
    void remove(const T&);
    void pop_front() {
        link* entry = root.links.next;
        if (entry != &root.links) {
            link* next = entry->next;
            link* previous = entry->previous;
            next->previous = previous;
            previous->next = next;
            --count;
            if (x_std_deallocator_function)
                x_std_deallocator_function(entry);
            else if (entry)
                __builtin_vec_delete(entry);
        }
    }
private:
    struct Root {
        allocator alloc;
        link links;                         // 4
        Root(const allocator& source) : alloc(source) {}
    };
    int word0;
    Root root;                              // 4
    unsigned int count;                     // 16
};
template <class Iterator, class Function> Function for_each(Iterator first, Iterator last, Function function);
template <class Iterator, class Test> Iterator find_if(Iterator first, Iterator last, Test test);
template <class T> const T& max(const T& a, const T& b);
}

template <class T> class safe_ptr {
public:
    safe_ptr(T* target = 0);
    ~safe_ptr();
    T* operator->() const;
    T* link(T* target);
    safe_ptr* previous;
    safe_ptr* next;
    T* target;
};

class CSwoosh {
public:
    char field0[84];
    int dead;                               // 84
    char field58[292];
    int paused;                             // 380
    void DropInNewPoint(float time, const vector3& position, float angle, const vector3& scale);
};
class CParticle {
public:
    char field0[280];
    CSwoosh* swoosh;                        // 280
    void SetIsAlive(int alive);
};
#include "game/level.hpp"
class CTextFileParser;
struct CProperty { const char* name; int type; int offset; const float* scale; };

class CActor {
public:
    char field0[72];
    vector3 position;                       // 72
    int field54;
    CLevel* level;                          // 88
    char field5C[236];
    matrix4 world __attribute__((aligned(8)));  // 328
    char field188[216];
    CActor(const char* name, const char* type, const char* tag);
    virtual const char* ClassName() const;
#define UNUSED6(n) virtual void n##0(); virtual void n##1(); virtual void n##2(); virtual void n##3(); virtual void n##4(); virtual void n##5();
    UNUSED6(a) UNUSED6(b) UNUSED6(c) UNUSED6(d) UNUSED6(e) UNUSED6(f) UNUSED6(g) UNUSED6(h)
    virtual void i0(); virtual void i1(); virtual void i2(); virtual void i3(); virtual void i4();
    virtual void Remove();                  // INFERRED name: slot 55, called when an end of the lightning is gone
    virtual ~CActor();                      // INFERRED slot
};

class CLightning : public CActor {
public:
    class CBranch {
    public:
        class CBranchNode {
        public:
            vector3 position;
            vector3 offset;                 // 12: added to the direction of the branch
            vector3 offsetStep;             // 24
            float length;                   // 36: distance from the node before
            float lengthStep;               // 40
            int steps;                      // 44: updates until the next random target
            CBranchNode();
        };
        x_std::vector<CBranchNode> nodes;
        vector3 direction;                  // 16
        CParticle* particle;                // 28
        CSwoosh* swoosh;                    // 32
        int count;                          // 36: nodes in use
        int lifetime;                       // 40: -1 for the main branch
        int node;                           // 44: node of the main branch where this one starts, or -1
        CBranch(int size, int count_, int lifetime_, int node_, const vector3& direction_);
        CBranch(int size);
    };
    struct CConnects {                      // INFERRED name
        CActor* actor;
        CConnects(CActor* actor_) : actor(actor_) {}
    };

    x_std::string swooshName;               // 616
    x_std::list<CBranch> branches;          // 620
    safe_ptr<CActor> from;                  // 640
    safe_ptr<CActor> to;                    // 652
    int fromHotPoint;                       // 664
    int toHotPoint;                         // 668
    vector3 fromPosition;                   // 672
    vector3 toPosition;                     // 684
    float waveHeight;                       // 696
    float spread;                           // 700
    float length;                           // 704: distance between two nodes
    float lengthSpread;                     // 708
    int minSteps;                           // 712
    int spawnedCount;                       // 716
    int minLifetime, maxLifetime;           // 720
    int minNodes, maxNodes;                 // 728
    int spawnBranches;                      // 736

    static x_std::list<CLightning*> instances;

    CLightning(const char* name, const char* type, const char* tag);
    virtual const char* ClassName() const;  // defined in another file, so the table of virtual functions is there too
    virtual ~CLightning();
    void Update(float time);
    void UpdateBranch(CBranch& branch);
    void SwooshifyBranch(float time, CBranch& branch);
    void End();
    void SetSpawnedBranchNumSegmentRange(int low, int high);
    static void KillSwoosh(CBranch& branch);
    const vector3& From() const { return fromHotPoint >= 0 ? fromPosition : from->position; }
    const vector3& To() const { return toHotPoint >= 0 ? toPosition : to->position; }
};
namespace x_std {
template <> list<CLightning::CBranch>::list(const allocator&);
template <> list<CLightning::CBranch>::~list();
}

extern "C" {
void SetPosition__6CActorFRC7vector3(CActor*, const vector3&);
void GetHotPoint__6CActorCFiR7matrix4(const CActor*, int, matrix4&);
void Update__6CActorFf(CActor*, float);
void End__6CActorFv(CActor*);
void Begin__6CActorFv(CActor*);
void HandleChangeInUpdateStatus__6CActorFi(CActor*, int);
int ParseProperty__6CActorFR15CTextFileParser(CActor*, CTextFileParser&);
int GetProperty__15CTextFileParserFPvPC9CProperty(CTextFileParser&, void*, const CProperty*);
CParticle* SpawnParticle__6CActorFPCcQ26CActor24ParticleRelationshipTypeiiiiRC7vector3RC7radian3iUi(
    CActor*, const char* name, int relationship, int, int, int, int, const vector3& position, const vector3& angles, int, unsigned int);

// Strings of the inline functions in x_debug.hpp.
extern const char lbl_80268A58[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_80268A84[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_80268AA0[] = "Filename not saved in release builds.";
extern const char lbl_80268AC8[] = "";
// Default values. The constructor has its own copies; link_events_part2 reads these.
extern const float lbl_80268ACC[] = {1.0f};
extern const float lbl_80268AD0[] = {1.0471976f};
extern const float lbl_80268AD4[] = {0.35f};
extern const float lbl_80268AD8[] = {0.15f};
extern const int lbl_80268ADC[] = {5};
extern const int lbl_80268AE0[] = {20};
extern const int lbl_80268AE4[] = {120};
extern const int lbl_80268AE8[] = {20};
extern const int lbl_80268AEC[] = {80};
extern const CProperty MemberProperties__10CLightning[] = {{0, 0, 0, 0}};
}

x_std::list<CLightning*> CLightning::instances;
static vector3 sOne(1.0f, 1.0f, 1.0f);
static vector3 sZero(0.0f, 0.0f, 0.0f);
static vector3 sZeroAngles(0.0f, 0.0f, 0.0f);

inline CLightning::CBranch::CBranch(int size, int count_, int lifetime_, int node_, const vector3& direction_)
    : nodes(size), direction(direction_), particle(0), swoosh(0), count(count_), lifetime(lifetime_), node(node_) {}
inline CLightning::CBranch::CBranch(int size)
    : nodes(size), direction(0.0f, 0.0f, 0.0f), particle(0), swoosh(0), count(0), lifetime(-1), node(-1) {}

// 0x800E0D24 (384 bytes)
CLightning::CLightning(const char* name, const char* type, const char* tag)
    : CActor(name, type, tag), fromHotPoint(-1), toHotPoint(-1), fromPosition(0.0f, 0.0f, 0.0f), toPosition(0.0f, 0.0f, 0.0f),
      waveHeight(1.0f), spread(x_sin__Ff(1.0471976f)), length(0.35f), lengthSpread(0.15f), minSteps(5), spawnedCount(0),
      minLifetime(20), maxLifetime(120), minNodes(20), maxNodes(80), spawnBranches(0) {
    instances.push_back(this);
    branches.push_back(CBranch(200));
}

// 0x800E0EA4 (840 bytes)
void CLightning::Update(float time) {
    bool ended = false;
    if (from.target == 0 || to.target == 0 || branches.empty())
        ended = true;
    if (ended) {
        Remove();
        return;
    }
    SetPosition__6CActorFRC7vector3(this, from->position);
    CBranch& main = branches.front();
    if (fromHotPoint >= 0) {
        matrix4 matrix;
        GetHotPoint__6CActorCFiR7matrix4(from.operator->(), fromHotPoint, matrix);
        fromPosition = matrix.Position();
    }
    if (toHotPoint >= 0) {
        matrix4 matrix;
        GetHotPoint__6CActorCFiR7matrix4(to.operator->(), toHotPoint, matrix);
        toPosition = matrix.Position();
    }
    main.direction = To();
    main.direction -= From();
    main.direction.NormalizeFast();
    x_std::list<CBranch>::iterator it = branches.begin();
    x_std::list<CBranch>::iterator end = branches.end();
    while (it != end) {
        CBranch& branch = *it;
        if (branch.lifetime == 0 || branch.node >= main.count) {
            it = branches.erase(it);
            if (branch.node >= 0)
                --spawnedCount;
            else
                main.count = -1;
            KillSwoosh(branch);
        } else {
            UpdateBranch(branch);
            SwooshifyBranch(time, branch);
            if (branch.lifetime > 0)
                --branch.lifetime;
            ++it;
        }
    }
    Update__6CActorFf(this, time);
}

// INFERRED helper: the reference parameters give retail's order of the two loads.
inline float Quotient(const float& a, const float& b) { return a / b; }

// 0x800E11EC (1732 bytes)
void CLightning::UpdateBranch(CBranch& branch) {
    static const float turn = x_sin__Ff(0.17453292f);
    int last = branch.nodes.size();
    CBranch::CBranchNode* first = branch.nodes.begin();
    if (branch.node < 0) {
        first->position = From();
        last = branch.nodes.size() - 1;
    } else {
        first->position = branches.front().nodes[branch.node].position;
        branch.direction = branches.front().direction;
    }
    vector3 back = branch.direction;
    back.Negate();
    float plane = -To().Dot(back);
    float distance = 0.0f;                  // INFERRED: nothing reads the 0, but retail keeps the address of the constant here
    int i;
    for (i = 1; i < last; ++i) {
        CBranch::CBranchNode& node = branch.nodes[i];
        if (spawnBranches && branch.node < 0 && spawnedCount <= 2 && x_rand2__Fii(0, 99) <= 4) {
            int count = x_rand2__Fii(minNodes, maxNodes);
            int lifetime = x_rand2__Fii(minLifetime, maxLifetime);
            CBranch spawned(count, count, lifetime, i, branch.direction);
            branches.push_back(spawned);
            ++spawnedCount;
        }
        float x, y, z;                      // the random target first, then the new offset
        if (node.steps == 0) {
            x = x_frand__Fff(-spread, spread);
            y = x_frand__Fff(-spread, spread);
            z = x_frand__Fff(-spread, spread);
            float changeX = x - node.offset.x;
            float changeY = y - node.offset.y;
            float changeZ = z - node.offset.z;
            float most = x_std::max(x_abs(changeX), x_std::max(x_abs(changeY), x_abs(changeZ)));
            float steps = x_std::max(x_std::max(x_round__Fff(Quotient(most, turn), 1.0f), 1.0f), (float)minSteps);
            float scale = 1.0f / steps;
            node.offsetStep.x = changeX * scale;
            node.offsetStep.y = changeY * scale;
            node.offsetStep.z = changeZ * scale;
            distance = length + x_frand__Fff(-lengthSpread, lengthSpread);
            if (node.length < 1e-5f) {
                node.length = distance;
                node.lengthStep = 0.0f;
            } else
                node.lengthStep = (distance - node.length) * scale;
            node.steps = (int)steps;
        }
        x = node.offset.x + node.offsetStep.x;
        y = node.offset.y + node.offsetStep.y;
        z = node.offset.z + node.offsetStep.z;
        vector3 step = branch.direction;
        step.x += x;
        step.y += y;
        step.z += z;
        step.Normalize();
        distance = node.length + node.lengthStep;
        step *= distance;
        node.position = branch.nodes[i - 1].position;
        node.position += step;
        --node.steps;
        if (node.position.Dot(back) < -plane)
            break;
        node.offset.Set(x, y, z);
        node.length = distance;
    }
    if (branch.node < 0) {
        branch.nodes[i].position = To();
        branch.count = i + 1;
    } else
        branch.count = i;
}

// 0x800E18B0 (448 bytes)
void CLightning::SwooshifyBranch(float time, CBranch& branch) {
    KillSwoosh(branch);
    branch.particle = SpawnParticle__6CActorFPCcQ26CActor24ParticleRelationshipTypeiiiiRC7vector3RC7radian3iUi(
        this, swooshName.c_str(), 1, 0, 0, 0, 0, sZero, sZeroAngles, -1, 0);
    if (branch.particle) {
        branch.swoosh = branch.particle->swoosh;
        branch.swoosh->paused = 1;
        float angle = 0.0f;
        float now = level->m_time;
        float step = 3.1415927f / branch.count;
        int i;
        for (i = 0; i < branch.count; ++i) {
            if (branch.node < 0 && waveHeight != 0.0f) {
                branch.nodes[i].position.y += x_sin__Ff(angle) * waveHeight;
                angle += step;
            }
            now += time;
            branch.swoosh->DropInNewPoint(now, branch.nodes[i].position, 0.0f, sOne);
        }
        branch.swoosh->DropInNewPoint(now + time, branch.nodes[i - 1].position, 0.0f, sOne);
    }
}

// String of the inline functions that wait for a resource.
extern "C" { extern const char lbl_80268B4C[] = "Blocking on an async load for CRC=%x.\n"; }

// The inline functions after this point belong to this file: normal globals in .text after the static initializer, not linkonce copies.
#pragma implementation
#pragma interface

// INFERRED: the first word is not read by any code in retail; it probably belonged to an inline function that the original linker removed.
// A static array is written after the constants of the static initializer, which is retail's order.
static const float sNodeZero[2] = {0.0f, 0.0f};

// 0x800E1BA4 (76 bytes)
inline CLightning::CBranch::CBranchNode::CBranchNode() {
    float zero = sNodeZero[1];
    position.Set(zero, zero, zero);
    offset.Set(zero, zero, zero);
    offsetStep.Set(zero, zero, zero);
    length = zero;
    lengthStep = zero;
    steps = 0;
}

// 0x800E1BF0 (152 bytes)
inline CLightning::~CLightning() { instances.remove(this); }

extern "C" {
// 0x800E1C88 (72 bytes): Make__10CLightningFPCcPCcPCc
inline CLightning* Make__10CLightningFPCcPCcPCc(const char* name, const char* type, const char* tag) { return new CLightning(name, type, tag); }

// 0x800E1CD0 (104 bytes): ParseProperty__10CLightningFR15CTextFileParser
inline int ParseProperty__10CLightningFR15CTextFileParser(CLightning* self, CTextFileParser& parser) {
    int found = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, MemberProperties__10CLightning))
        found = 1;
    else if (ParseProperty__6CActorFR15CTextFileParser(self, parser))
        found = 1;
    return found;
}

// 0x800E1D38 (64 bytes): Begin__10CLightningFv
inline void Begin__10CLightningFv(CLightning* self) {
    Begin__6CActorFv(self);
    SetPosition__6CActorFRC7vector3(self, self->from->position);
}
}

// 0x800E1D78 (132 bytes)
inline void CLightning::End() {
    from.link(0);
    to.link(0);
    x_std::for_each(branches.begin(), branches.end(), KillSwoosh);
    End__6CActorFv(this);
}

extern "C" {
// 0x800E1DFC (160 bytes): FindFirstInstance__10CLightningFPC6CActor
inline CLightning* FindFirstInstance__10CLightningFPC6CActor(CActor* actor) {
    x_std::list<CLightning*>& instances = CLightning::instances;
    x_std::list<CLightning*>::iterator end = instances.end();
    x_std::list<CLightning*>::iterator it = x_std::find_if(instances.begin(), end, CLightning::CConnects(actor));
    return it != end ? *it : 0;
}

// 0x800E1E9C (64 bytes): SetActors__10CLightningFP6CActorP6CActor
inline void SetActors__10CLightningFP6CActorP6CActor(CLightning* self, CActor* from, CActor* to) {
    self->from.link(from);
    self->to.link(to);
}

// 0x800E1EDC (12 bytes): SetSpawnedBranchLifetimeRange__10CLightningFii
inline void SetSpawnedBranchLifetimeRange__10CLightningFii(CLightning* self, int low, int high) {
    self->minLifetime = low;
    self->maxLifetime = high;
}
}

// 0x800E1EE8 (12 bytes)
inline void CLightning::SetSpawnedBranchNumSegmentRange(int low, int high) {
    minNodes = low;
    maxNodes = high;
}

// 0x800E1EF4 (80 bytes)
inline void CLightning::KillSwoosh(CBranch& branch) {
    if (branch.particle) {
        branch.particle->SetIsAlive(0);
        branch.swoosh->dead = 1;
        branch.particle = 0;
    }
}

extern "C" {
// 0x800E1F44 (120 bytes). Ends the swooshes when the argument is 0.
// Name INFERRED (not recovered): describes what the code does.
inline void HandleChangeInUpdateStatus__10CLightningFi(CLightning* self, int active) {
    if (!active)
        x_std::for_each(self->branches.begin(), self->branches.end(), CLightning::KillSwoosh);
    HandleChangeInUpdateStatus__6CActorFi(self, active);
}
}
