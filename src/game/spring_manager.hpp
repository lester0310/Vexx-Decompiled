#ifndef GAME_SPRING_MANAGER_HPP
#define GAME_SPRING_MANAGER_HPP
// CSpringManager: an actor that hangs other actors, such as the planks of a bridge, on a chain of springs. Class and function names are from the
// PS2 build, the names of the settings from its property table. Other member names are descriptive. SpringManager.cpp writes the method table.
#pragma interface
#include "game/actor.hpp"

// A point of a system of springs
class CStructuralPoint {
public:
    vector3 m_position;       // 0
    vector3 m_velocity;       // 12
    vector3 m_force;          // 24
    float m_inverseMass;      // 36: 0 for a point that does not move
    float m_damping;          // 40: of the spring to the next point
};
// SpringSystem.cpp has the functions, and an older form of the class.
class CSpringSystem {
public:
    CSpringSystem();
    ~CSpringSystem();
    void BuildChain(int count);
    void CreateSprings() __asm__("CreateSpringsForChain__13CSpringSystemFv");  // INFERRED: the name
    void ResetForces();
    void Update(float time);

    const vector3& Position(int point) const;
    void SetMass(int point, float mass);
    float Mass(int point) const;
    void SetDamping(int point, float damping);
    void SetPosition(int point, vector3 position);
    void SetForce(int point, const vector3& force);
    void Connect();

    vector3 m_gravity;             // 0
    float m_drag;                  // 12
    float m_tension;               // 16
    CStructuralPoint* m_first;     // 20: the two sets of points
    CStructuralPoint* m_second;    // 24
    CStructuralPoint* m_current;   // 28: one of the two
    CStructuralPoint* m_next;      // 32: the other one
    int m_count;                   // 36: of the points
    void* m_springs;               // 40
    int m_springCount;             // 44
};

class CSpringManager : public CActor {
public:
    struct CRegisteredActor {
        CRegisteredActor(CActor* actor, int point, float damping, float mass);

        CActor* m_actor;
        int m_point;
        float m_damping;  // 8: -1 for the default
        float m_mass;     // 12: -1 for the default
    };
    // An x_std::list of them, in the order of their points. The library has its functions.
    class CRegisteredActors {
    public:
        struct node {
            node* m_next;
            node* m_previous;
            CRegisteredActor* m_value;
        };
        struct iterator {
            CRegisteredActor*& operator*() const;
            iterator& operator++();
            bool operator!=(const iterator& other) const;

            node* m_node;
        };
        struct Allocator {
            Allocator();
        };
        CRegisteredActors(const Allocator& allocator = Allocator());
        ~CRegisteredActors();
        iterator begin();
        iterator end();
        iterator insert(iterator position, CRegisteredActor* const& actor);
        void push_front(CRegisteredActor* const& actor);
        int size() const;
        int empty() const;

    private:
        int m_words[5];
    };

    static CActor* Make(const char* name, const char* className, const char* geometryFileName);
    CSpringManager(const char* name, const char* className, const char* geometryFileName);
    virtual void Update(float time);                     // 2
    virtual void Render();                               // 5: empty
    virtual int ParseProperty(CTextFileParser& parser);  // 46
    virtual void Setup();                                // 49
    virtual ~CSpringManager();                           // 91
    void Initialize();
    void SetupSprings();
    void ApplyForcesToActors();
    void ApplyPassengerForcesToSprings();
    void RegisterActor(CActor* actor, int point, float damping, float mass);

    static const struct CProperty MemberProperties[];

    CSpringSystem m_system;      // 616
    float m_damping;             // 664: property "Damping"
    float m_gravityForce;        // 668: property "GForce"
    float m_defaultDamping;      // 672: property "DefDamp"
    float m_defaultMass;         // 676: property "DefMass"
    int m_anchorsEnds;           // 680: property "AnchorEnds"; the property table reads it as a float
    int m_isChanged;             // 684: the springs must be made again. INFERRED: the name
    float m_timeScale;           // 688: property "ScaleTime"
    float m_springTension;       // 692: property "SpringTension"
    float m_objectMassScale;     // 696: property "ObjectMassScale"; the force of a passenger
    int m_stepCount;             // 700: steps for one update
    CRegisteredActors m_actors;  // 704
};

// Small functions that are only used in place: the name keeps the compiler from writing separate copies.
#pragma interface "spring_manager_inlines"
extern "C" void x_memcpy_pointer(void*, const void*, int);
inline const vector3& CSpringSystem::Position(int point) const { return m_current[point].m_position; }
inline void CSpringSystem::SetMass(int point, float mass) {
    if (mass < 0.0001f)
        m_first[point].m_inverseMass = 0.0f;
    else
        m_first[point].m_inverseMass = 1.0f / mass;
}
inline float CSpringSystem::Mass(int point) const { return m_current[point].m_inverseMass == 0.0f ? 0.0f : 1.0f / m_current[point].m_inverseMass; }
inline void CSpringSystem::SetDamping(int point, float damping) { m_first[point].m_damping = damping; }
inline void CSpringSystem::SetPosition(int point, vector3 position) { m_first[point].m_position = position; }
inline void CSpringSystem::SetForce(int point, const vector3& force) { m_current[point].m_force = force; }
inline void CSpringSystem::Connect() {
    CreateSprings();
    x_memcpy_pointer(m_second, m_first, m_count * sizeof(CStructuralPoint));
}
inline CSpringManager::CRegisteredActor::CRegisteredActor(CActor* actor, int point, float damping, float mass)
    : m_actor(actor), m_point(point), m_damping(damping), m_mass(mass) {}
inline CSpringManager::CRegisteredActor*& CSpringManager::CRegisteredActors::iterator::operator*() const { return m_node->m_value; }
inline CSpringManager::CRegisteredActors::iterator& CSpringManager::CRegisteredActors::iterator::operator++() {
    m_node = m_node->m_next;
    return *this;
}
inline bool CSpringManager::CRegisteredActors::iterator::operator!=(const iterator& other) const { return m_node != other.m_node; }
inline CSpringManager::CRegisteredActors::Allocator::Allocator() {}
#pragma interface

#endif
