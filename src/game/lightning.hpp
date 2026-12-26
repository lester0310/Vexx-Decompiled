#ifndef GAME_LIGHTNING_HPP
#define GAME_LIGHTNING_HPP
// CLightning: a lightning between two actors. Class and most function names are from the PS2 build. INFERRED: the member names.

#pragma interface  // LightningBolt.cpp writes the method table

#include "game/x_std_string.hpp"
#include "game/actor.hpp"
#include "game/property_parser.hpp"

class CParticle;
class CSwoosh;

// The library has the functions of these templates.
extern "C" void __builtin_vec_delete(void*);
#pragma interface "lightning_inlines"
namespace x_std {
extern void (*x_std_deallocator_function)(void*);
struct allocator {
    allocator() {}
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
#pragma interface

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
        const CActor* actor;
        CConnects(const CActor* actor_);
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
    static const CProperty MemberProperties[];

    CLightning(const char* name, const char* className, const char* geometryFileName);
    virtual void Update(float time);                          // 2
    virtual void HandleChangeInUpdateStatus(int isUpdated);  // 16
    virtual int ParseProperty(CTextFileParser& parser);       // 46
    virtual void Begin();                                     // 50
    virtual void End();                                       // 55
    virtual ~CLightning();                                    // 91

    static CLightning* Make(const char* name, const char* className, const char* geometryFileName);
    static CLightning* FindFirstInstance(const CActor* actor);
    void SetActors(CActor* newFrom, CActor* newTo);
    void SetSpawnedBranchLifetimeRange(int low, int high);
    void UpdateBranch(CBranch& branch);
    void SwooshifyBranch(float time, CBranch& branch);
    void SetSpawnedBranchNumSegmentRange(int low, int high);
    static void KillSwoosh(CBranch& branch);
    const vector3& From() const;
    const vector3& To() const;
};
namespace x_std {
template <> list<CLightning::CBranch>::list(const allocator&);
template <> list<CLightning::CBranch>::~list();
}

// Only used in place: the name keeps the compiler from writing separate copies.
#pragma interface "lightning_inlines"
inline CLightning::CBranch::CBranch(int size, int count_, int lifetime_, int node_, const vector3& direction_)
    : nodes(size), direction(direction_), particle(0), swoosh(0), count(count_), lifetime(lifetime_), node(node_) {}
inline CLightning::CBranch::CBranch(int size)
    : nodes(size), direction(0.0f, 0.0f, 0.0f), particle(0), swoosh(0), count(0), lifetime(-1), node(-1) {}
inline CLightning::CConnects::CConnects(const CActor* actor_) : actor(actor_) {}
inline const vector3& CLightning::From() const { return fromHotPoint >= 0 ? fromPosition : from->m_position; }
inline const vector3& CLightning::To() const { return toHotPoint >= 0 ? toPosition : to->m_position; }
#pragma interface

#endif
