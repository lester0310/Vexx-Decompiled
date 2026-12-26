// Spring manager, 0x800ED4F4 - 0x800EE2F4.
// INFERRED: the file name, from the class.
#pragma implementation "spring_manager.hpp"
#include "game/spring_manager.hpp"
#include "game/property_parser.hpp"

extern "C" {
float x_sqrt__Ff(float);
float x_atan2__Fff(float, float);

// Strings of the inline functions in x_debug.hpp.
extern const char lbl_80269D50[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_80269D7C[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_80269D98[] = "Filename not saved in release builds.";
extern const char lbl_80269DC0[] = "";
}

const CProperty CSpringManager::MemberProperties[] = {
    {"Damping", 13, 0x298, 0},
    {"DefDamp", 13, 0x2A0, 0},
    {"DefMass", 13, 0x2A4, 0},
    {"AnchorEnds", 13, 0x2A8, 0},
    {"GForce", 13, 0x29C, 0},
    {"ScaleTime", 13, 0x2B0, 0},
    {"SpringTension", 13, 0x2B4, 0},
    {"ObjectMassScale", 13, 0x2B8, 0},
    {0, 0, 0, 0},
};

// Division as a product with the reciprocal, as in the retail code
static inline vector3 Divided(const vector3& v, float by) { return v * (1.0f / by); }

// 0x800ED4F4 CSpringManager::SetupSprings
void CSpringManager::SetupSprings() {
    m_isChanged = 0;
    m_system.BuildChain(m_actors.size());
    CRegisteredActors::iterator it;
    for (it = m_actors.begin(); it != m_actors.end(); ++it) {
        CRegisteredActor* registered = *it;
        float mass = registered->m_mass;
        if (mass == -1.0f) mass = m_defaultMass;
        m_system.SetMass(registered->m_point, mass);
        float damping = (*it)->m_damping;
        if (damping == -1.0f) damping = m_defaultDamping;
        m_system.SetDamping((*it)->m_point, damping);
        m_system.SetPosition((*it)->m_point, (*it)->m_actor->m_position);
    }
    m_system.Connect();
    m_system.m_drag = m_damping;
    m_system.m_gravity = Divided(m_level->m_properties.m_gravity * m_gravityForce, 60.0f);
    m_system.m_tension = m_springTension;
}

// 0x800ED738 CSpringManager::ApplyForcesToActors
static inline void Clear(vector3& v) { v.x = v.y = v.z = 0.0f; }
static inline void SetMovement(CActor& actor, const vector3& movement) { actor.m_movement = movement; }
static inline void SetVelocity(CActor& actor, const vector3& velocity) {
    if (!actor.m_physics) actor.AddPhysics();
    actor.m_physics->m_velocity = velocity;
}
static inline CActor* FirstPassenger(const CActor& actor) {
    CActor* passenger = 0;
    if (actor.m_associates.Get()) passenger = actor.m_associates->FirstPassenger();
    return passenger;
}
static inline float PitchOf(const vector3& v) { float flat = x_sqrt__Ff(v.x * v.x + v.z * v.z); return -x_atan2__Fff(v.y, flat); }
void CSpringManager::ApplyForcesToActors() {
    CRegisteredActors::iterator it;
    for (it = m_actors.begin(); it != m_actors.end(); ++it) {
        vector3 before, position, after, along;
        float pitch = 0.0f, yaw = 0.0f, flat;
        int neighbours = 0;
        unsigned point = (*it)->m_point;
        CActor* actor = (*it)->m_actor;
        position = m_system.Position(point);
        SetMovement(*actor, position - actor->m_position);
        if (point) {
            before = m_system.Position(point - 1);
            neighbours |= 1;
        }
        if (point + 1 < (unsigned)m_actors.size()) {
            after = m_system.Position(point + 1);
            neighbours |= 2;
        }
        switch (neighbours) {
        case 1:
            along = position - before;
            pitch = PitchOf(along);
            yaw = -x_atan2__Fff(along.x, along.z);
            break;
        case 2:
            along = after - position;
            pitch = PitchOf(along);
            yaw = -x_atan2__Fff(along.x, along.z);
            break;
        case 3: {
            along = position - before;
            float pitchBefore = PitchOf(along);
            float yawBefore = x_atan2__Fff(along.x, along.z);
            along = after - position;
            float pitchAfter = PitchOf(along);
            float yawAfter = x_atan2__Fff(along.x, along.z);
            pitch = (pitchBefore + pitchAfter) / 2.0f;
            yaw = (-yawBefore - yawAfter) / 2.0f;
            break;
        }
        }
        radian3 rotations(pitch, -yaw, 0.0f);
        actor->SetRotations(rotations);
        SetVelocity(*actor, vector3(0.0f, 0.0f, 0.0f));
    }
}

// 0x800EDB64 CSpringManager::ApplyPassengerForcesToSprings
void CSpringManager::ApplyPassengerForcesToSprings() {
    CRegisteredActors::iterator it;
    for (it = m_actors.begin(); it != m_actors.end(); ++it) {
        CActor* actor = (*it)->m_actor;
        vector3 force;
        Clear(force);
        unsigned point = (*it)->m_point;
        if (FirstPassenger(*actor)) {
            float mass = m_system.Mass(point);
            if (mass != 0.0f) {
                force.Set(0.0f, -m_objectMassScale, 0.0f);
                if (point > 1) m_system.SetForce(point - 2, force * 0.3f);
                if (point) m_system.SetForce(point - 1, force * 0.7f);
                m_system.SetForce(point, force);
                if (point < (unsigned)m_actors.size() - 1) m_system.SetForce(point + 1, force * 0.7f);
                if (point < (unsigned)m_actors.size() - 2) m_system.SetForce(point + 2, force * 0.3f);
            }
        }
    }
}

// String of the inline functions that wait for a resource.
extern "C" const char lbl_80269ED8[] = "Blocking on an async load for CRC=%x.\n";

// 0x800EDE3C
CActor* CSpringManager::Make(const char* name, const char* className, const char* geometryFileName) {
    return new CSpringManager(name, className, geometryFileName);
}

// 0x800EDE84
CSpringManager::CSpringManager(const char* name, const char* className, const char* geometryFileName) : CActor(name, className, geometryFileName) {
    Initialize();
}

// 0x800EDEDC
CSpringManager::~CSpringManager() {
    CRegisteredActors::iterator it;
    for (it = m_actors.begin(); it != m_actors.end(); ++it) delete *it;
}

// 0x800EDFA0 CSpringManager::Initialize
void CSpringManager::Initialize() {
    SetRendered(0);
    m_kinds = 1024;
    SetCollision(0.0f, 0);
    SetCollides(0);
    m_isChanged = 1;
    m_timeScale = 2.0f;
    m_springTension = 5.0f;
    m_objectMassScale = 1.0f;
    m_stepCount = 12;
    m_damping = 0.0f;
    m_defaultDamping = 0.0f;
    m_defaultMass = 0.0f;
    m_anchorsEnds = 0;
    m_gravityForce = 0.0f;
    m_timeScale = 0.0f;
    m_springTension = 0.0f;
    m_objectMassScale = 0.0f;
}

// 0x800EE030 CSpringManager::ParseProperty
int CSpringManager::ParseProperty(CTextFileParser& parser) {
    bool parsed = false;
    if (parser.GetProperty(this, MemberProperties)) parsed = true;
    else if (CActor::ParseProperty(parser)) parsed = true;
    return parsed;
}

// 0x800EE098 CSpringManager::Setup
void CSpringManager::Setup() {
    m_kinds = 1024;
    CActor::Setup();
    SetCollides(0);
    m_isChanged = 1;
}

// 0x800EE0E0 CSpringManager::RegisterActor
void CSpringManager::RegisterActor(CActor* actor, int point, float damping, float mass) {
    if (m_isChanged) {
        CRegisteredActor* added = new CRegisteredActor(actor, point, damping, mass);
        if (m_actors.empty()) m_actors.push_front(added);
        else {
            CRegisteredActors::iterator it;
            for (it = m_actors.begin(); it != m_actors.end(); ++it)
                if ((*it)->m_point > added->m_point) break;
            m_actors.insert(it, added);
        }
    }
}

// 0x800EE210 CSpringManager::Update
void CSpringManager::Update(float time) {
    if (m_isChanged) SetupSprings();
    if (time > 0.033333335f) time = 0.033333335f;
    time *= m_timeScale;
    time *= 3.0f;
    for (int i = 0; i < m_stepCount; ++i) {
        m_system.ResetForces();
        ApplyPassengerForcesToSprings();
        m_system.Update(time / m_stepCount);
    }
    ApplyForcesToActors();
}
