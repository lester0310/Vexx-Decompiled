// Vexx (GJXP51) - CMiniGameCameraBehavior: keeps all players of a mini game in view
// Range: 0x801ACDBC - 0x801AE064 (4776 bytes, 18 functions). Built with -mps-float.
//
// INFERRED: the file name, from the class. Owns .rodata 0x80281028-0x80281180, so all constants must stay literals.
#pragma implementation "mini_game_camera.hpp"
#include "game/camera_math.hpp"
#include "game/mini_game_camera.hpp"

extern "C" {
vector3 LinearVector3Blend__FRC7vector3RC7vector3fi(float part, const vector3& from, const vector3& to, int steps);
void PrintToScreen(void* debug, const char* format, float x, float y, ...) __asm__("print_to_screen");
extern char lbl_80309C0C[];     // CDebugI

// Texts of the inline functions in x_debug.hpp, and constants of functions that the original linker removed. No code here reads them.
extern const char lbl_80281028[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_80281054[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_80281070[] = "Filename not saved in release builds.";
extern const float lbl_80281098 = 0.0f;
extern const double lbl_802810A0 = 4503601774854144.0;       // for conversions of int to float
}

static inline float Lowest(float a, float b) { return a <= b ? a : b; }
static inline float Highest(float a, float b) { return a >= b ? a : b; }

// 0x801ACDBC (336 bytes): the box around the actors
void CMiniGameCameraBehavior::AABBAroundActorsToKeepInView(vector3& low, vector3& high) {
    CActorsToFollow::iterator it = m_actors.begin();
    const vector3* position = &CActorsToFollow::Actor(it)->m_position;
    low.x = position->x;
    low.z = position->z;
    high.x = position->x;
    high.z = position->z;
    float y = position->y;
    low.y = y;
    high.y = y;
    for (; it != m_actors.end(); ++it) {
        position = &CActorsToFollow::Actor(it)->m_position;
        low.x = Lowest(low.x, position->x);
        low.z = Lowest(low.z, position->z);
        high.x = Highest(high.x, position->x);
        high.z = Highest(high.z, position->z);
    }
}

// 0x801ACF0C (300 bytes)
void CMiniGameCameraBehavior::CalculateActorsToKeepInViewAvePosition() {
    if (m_actors.size() == 0) {
        m_averagePosition = Camera()->LookAtPosition();
    } else {
        vector3 low, high;
        AABBAroundActorsToKeepInView(low, high);
        vector3 middle = low;
        middle.x = (middle.x + high.x) * 0.5f;
        middle.y = (middle.y + high.y) * 0.5f;
        middle.z = (middle.z + high.z) * 0.5f;
        m_averagePosition = LinearVector3Blend__FRC7vector3RC7vector3fi(0.15f, m_averagePosition, middle, 1);
    }
}

// 0x801AD038 (244 bytes)
void CMiniGameCameraBehavior::UpdateActorsToKeepInViewScreenCoords() {
    if (m_actors.size() > 0) {
        float x = 0.0f;
        float y = 0.0f;
        for (CActorsToFollow::iterator it = m_actors.begin(); it != m_actors.end(); ++it) {
            CActor* actor = CActorsToFollow::Actor(it);
            Camera()->NormalizedScreenCoordinates(actor->m_position, &x, &y, 1.0f, 1.0f);
            ActorToFollowInfo& info = CActorsToFollow::Info(it);
            info.x = x;
            info.y = y;
        }
    }
}

static inline float Absolute(float value) { return value < 0.0f ? -value : value; }

// 0x801AD12C (264 bytes): how far the actors are from the middle of the screen; 1 is the border
float CMiniGameCameraBehavior::MaxActorScreenCoord() {
    float most = 0.0f;
    if (m_actors.size() > 0) {
        for (CActorsToFollow::iterator it = m_actors.begin(); it != m_actors.end(); ++it) {
            const ActorToFollowInfo& info = CActorsToFollow::Info(it);
            most = Highest(most, Absolute(info.x));
            most = Highest(most, Absolute(info.y));
        }
    }
    return most;
}

// Away from the actors when they are near the border of the screen, towards them when they are in the middle
static inline float DesiredSpeed(const CMiniGameCameraBehavior* self, float size) {
    float speed = 0.0f;
    if (size > self->m_maxScreenCoord)
        speed = (size - self->m_maxScreenCoord) / (1.0f - self->m_maxScreenCoord) * 50.0f;
    else if (size < self->m_minScreenCoord)
        speed = (1.0f - size / self->m_minScreenCoord) * -50.0f;
    return speed;
}
static inline const vector3& Velocity(const CActor* actor) { return actor->m_physics ? actor->m_physics->m_velocity : CActor::m_ZeroVector; }
static inline void SetVelocity(CActor* actor, const vector3& velocity) {
    if (!actor->m_physics)
        actor->AddPhysics();
    actor->m_physics->m_velocity = velocity;
}

// 0x801AD234 (828 bytes)
void CMiniGameCameraBehavior::UpdateVelocity(float) {
    vector3 offset = Position(this);
    offset -= Camera()->LookAtPosition();
    vector3 flat = offset;
    flat.y = 0.0f;
    vector3 move = Velocity(this);
    float size = MaxActorScreenCoord();
    float distance = flat.Length();
    float speed = DesiredSpeed(this, size);
    move = offset;
    SetLength(move, speed);
    float blend = 0.0f;
    if (size < m_minScreenCoord && distance < 8.0f) {
        float scale = 1.0f;
        if (distance < 5.0f) {
            move = offset;
            SetLength(move, 3.0f);
        } else {
            scale = (distance - 5.0f) / 3.0f;
        }
        move *= scale;
        blend = scale;
    }
    SetVelocity(this, move);
}

// 0x801AD570 (484 bytes)
void CMiniGameCameraBehavior::CalculateLineOfSight() {
    if (Camera()) {
        SetPosition(Camera()->m_position);
        vector3 offset = Position(this);
        offset -= Camera()->LookAtPosition();
        m_lineOfSight = offset;
        m_lineOfSight.y = 0.0f;
        Normalize(m_lineOfSight);
        m_averagePosition = Camera()->LookAtPosition();
        m_hasLineOfSight = 1;
    }
}

static inline vector3 GetDesiredLOSHorz(const CMiniGameCameraBehavior* self) {
    vector3 direction(0.0f, 0.0f, -1.0f);
    switch (self->m_lineOfSightMode) {
    case CMiniGameCameraBehavior::LINE_OF_SIGHT_FIXED:
        break;
    case CMiniGameCameraBehavior::LINE_OF_SIGHT_OF_START:
        direction = self->m_lineOfSight;
        break;
    }
    return direction;
}
static inline float Dot(const vector3& a, const vector3& b) { return a.x * b.x + a.y * b.y + a.z * b.z; }

// 0x801AD754 (876 bytes)
void CMiniGameCameraBehavior::AdjustLineOfSight() {
    if (m_lineOfSightMode) {
        vector3 offset = Position(this);
        offset -= Camera()->LookAtPosition();
        offset.y = 0.0f;
        float distance = offset.Length();
        Normalize(offset);
        vector3 desired = GetDesiredLOSHorz(this);
        if (Dot(offset, desired) != 0.0f) {
            vector3 change = desired;
            change -= offset;
            change *= 0.1f;
            vector3 step = offset;
            step += change;
            SetLength(step, distance);
            vector3 target = Camera()->LookAtPosition();
            target += step;
            target.y = Position(this).y;
            SetPosition(target);
        }
    }
}

// 0x801ADAC0 (412 bytes): higher when the actors are far away
void CMiniGameCameraBehavior::AdjustYCoordinate() {
    const float lowest = 3.0f;
    const float highest = 12.0f;
    const float farthest = 10.0f;
    vector3 offset = Position(this);
    offset -= Camera()->LookAtPosition();
    offset.y = 0.0f;
    float distance = offset.Length();
    float y;
    if (distance >= farthest) {
        y = highest;
    } else if (distance <= lowest) {
        y = lowest;
    } else {
        float part = (distance - lowest) / (farthest - lowest);
        y = part * part * (highest - lowest) + lowest;
    }
    PrintToScreen(lbl_80309C0C, "desired y : %6.3f", 10.0f, 320.0f, y);
    vector3 position = Position(this);
    position.y = y;
    SetPosition(LinearVector3Blend__FRC7vector3RC7vector3fi(0.1f, Position(this), position, 1));
}

static inline void AddCameraLookAtPosition(CMiniGameCameraBehavior* self) {
    self->Camera()->AddLookAtPosition(self->m_averagePosition, 1.0f, Priority(1), 0, 0);
}

// 0x801ADC5C (380 bytes)
void CMiniGameCameraBehavior::Update(float time) {
    if (!m_hasLineOfSight || Camera()->m_hasNewPosition || Camera()->m_hasNewLookAt) {
        CalculateLineOfSight();
    } else if (!Camera()->m_hadNewPosition) {
        int isActive = 0;
        Camera()->m_flags |= 4;
        m_actors.Reduce();
        CalculateActorsToKeepInViewAvePosition();
        AddCameraLookAtPosition(this);
        if (time != 0.0f && Weight() != 0.0f && m_actors.size() != 0) {
            isActive = 1;
            UpdateActorsToKeepInViewScreenCoords();
            UpdateVelocity(time);
            AdjustLineOfSight();
            AdjustYCoordinate();
        }
        CCameraBehavior::Update(time);
        if (isActive)
            AddPositionToCamera(m_position, Priority(1), 0, 0);
    }
}

// Not read by any code
extern "C" const char lbl_80281134[] = "Blocking on an async load for CRC=%x.\n";
extern "C" const float lbl_8028115C = 0.0f;
extern "C" const float lbl_80281160[] = {0.7f, 0.65f};

CActor::dynamic_cast_info_type CMiniGameCameraBehavior::m_dynamic_cast_info = {&CCameraBehavior::m_dynamic_cast_info};

// 0x801ADDD8 (12 bytes)
const CActor::dynamic_cast_info_type* CMiniGameCameraBehavior::dynamic_cast_info() const { return &m_dynamic_cast_info; }

// 0x801ADDE4 (92 bytes)
CMiniGameCameraBehavior::~CMiniGameCameraBehavior() {}

// 0x801ADE40 (112 bytes): the constructor
//
// APPROVED EXCEPTION (project owner, 2026-12-26; AGENTS.md): this function has two INFERRED blocks that run once, do { } while (0), and three more
// things that only steer the compiler. The original is an ordinary constructor:
//
//     : CCameraBehavior(name, className, geometryFileName), m_maxScreenCoord(0.7f), m_minScreenCoord(0.65f), m_hasLineOfSight(0) { Initialize(); }
//
// That form gives 19 of 28 instructions, and about 370 other forms give at most 23. A port must use the ordinary constructor and drop all of this.
// What steers the compiler, with the number of exact instructions without it:
// - the outer block (24) and the inner block (20): they keep the first instructions in retail's order
// - `minimum`, which nothing reads (18): the address of the second limit is computed early
// - `Minimum`, a name of lbl_8028116C without const (21): the value is loaded after the first store
// - `no`, a variable for the 0 (24)
extern "C" {
extern char __vt__23CMiniGameCameraBehavior[];
extern float Minimum __asm__("lbl_8028116C");
void* __ct__15CCameraBehaviorFPCcPCcPCc(void* self);    // passes on the names, which stay in their registers
void* ConstructActors(CActorsToFollowList* list, const CActorsToFollowList::Allocator* allocator)
    __asm__("__ct__Q25x_std192list_Q25x_std72pair_17safe_ptr_6CActor__Q223CMiniGameCameraBehavior17ActorToFollowInfo__Q25x_std93allocator_Q25x_std72pair_17safe_ptr_6CActor__Q223CMiniGameCameraBehavior17ActorToFollowInfo___FRCQ25x_std93allocator_Q25x_std72pair_17safe_ptr_6CActor__Q223CMiniGameCameraBehavior17ActorToFollowInfo__");

struct MethodTableOwner {
    char unknown0[608];
    const void* m_methodTable;
};

void* __ct__23CMiniGameCameraBehaviorFPCcPCcPCc(CMiniGameCameraBehavior* self) {
    CActorsToFollowList::Allocator allocator;
    __ct__15CCameraBehaviorFPCcPCcPCc(self);
    float first = 0.7f;
    float* maximum = &self->m_maxScreenCoord;
    float* minimum = &Minimum;
    do {
        const void* methodTable = __vt__23CMiniGameCameraBehavior;
        do {
            int no = 0;
            reinterpret_cast<MethodTableOwner*>(self)->m_methodTable = methodTable;
            *maximum = first;
            self->m_minScreenCoord = Minimum;
            self->m_hasLineOfSight = no;
            ConstructActors(&self->m_actors, &allocator);
            self->Initialize();
        } while (0);
    } while (0);
    (void)minimum;
    return self;
}

// The second limit. It stands behind the constant that the compiler writes for the constructor.
extern const float lbl_8028116C = 0.65f;
}

// 0x801ADEB0 (108 bytes)
void CMiniGameCameraBehavior::Initialize() {
    m_lineOfSightMode = LINE_OF_SIGHT_OF_START;
    m_lineOfSight.Set(0.0f, 0.0f, -1.0f);
    unknown740.Set(0.0f, 0.0f, -1.0f);
    SetAll(m_averagePosition, 0.0f);
    AddPhysics();
}

// 0x801ADF1C (96 bytes)
int CMiniGameCameraBehavior::AddActorToKeepInView(CActor* actor) {
    int isAdded = 0;
    if (!m_actors.Has(actor) && !actor->m_hasEnded) {
        m_actors.Add(actor);
        isAdded = 1;
    }
    return isAdded;
}

// 0x801ADF7C (84 bytes)
int CMiniGameCameraBehavior::RemoveActorToKeepInView(CActor* actor) {
    int isRemoved = 0;
    if (m_actors.Has(actor)) {
        m_actors.Erase(actor);
        isRemoved = 1;
    }
    return isRemoved;
}

// 0x801ADFD0 (36 bytes)
void CMiniGameCameraBehavior::RemoveAllActorsToKeepInView() { m_actors.clear(); }

// 0x801ADFF4 (52 bytes)
void CMiniGameCameraBehavior::TurnOn() {
    CCameraBehavior::TurnOn();
    m_hasLineOfSight = 0;
}

// 0x801AE028 (60 bytes)
void CMiniGameCameraBehavior::Setup() {
    CCameraBehavior::Setup();
    SetMass__13CBasicPhysicsFf(m_physics, 1.0f);
}

// Constants of functions that the original linker removed; nothing reads them.
extern "C" {
extern const float lbl_8028117C = 0.0f;
extern const float lbl_80281180 = 1.0f;
extern const float lbl_80281184 = 50.0f;
extern const float lbl_80281188 = -50.0f;
extern const float lbl_8028118C = 1.0f;
extern const float lbl_80281190 = 0.0f;
extern const float lbl_80281194 = -1.0f;
}
