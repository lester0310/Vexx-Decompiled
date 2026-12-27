// Vexx (GJXP51): actor_collision_response
// Range: 0x800BA1C4 - 0x800C23E4 (33312 bytes, 40 functions). An empty body is a stub: that function is not written yet.
#include "game/actor_collision_response.hpp"

extern "C" {
// Strings of the inline functions in the shared headers. The code that used them is gone, but retail keeps one copy for each source file.
extern const char lbl_80267598[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_802675C4[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_802675E0[] = "Filename not saved in release builds.";
extern const char lbl_80267608[] = "";    // read by later parts of the file
}

// 0x800BA1C4 (272 bytes): __ct__6CActorFv
CActor::CActor() {
    Initialize();
    if (++m_TotalCount.m_count > m_TotalCount.m_highest)
        m_TotalCount.m_highest = m_TotalCount.m_count;
}

// 0x800BA2D4 (332 bytes): __ct__6CActorFPCcPCcPCc
CActor::CActor(const char* name, const char* type, const char* tag) {
    Initialize();
    m_name = name;
    m_className = type;
    m_geometryFileName = tag;
    if (++m_TotalCount.m_count > m_TotalCount.m_highest)
        m_TotalCount.m_highest = m_TotalCount.m_count;
}

// 0x800BA420 (620 bytes): Initialize__6CActorFv
void CActor::Initialize() {
    m_isActive = 1;
    m_hasEnded = 0;
    m_isOn = 0;
    unknown464 = 0.0f;
    m_id = 0;
    m_movement.SetAll(0.0f);
    m_shove.SetAll(0.0f);
    m_startPosition.SetAll(0.0f);
    m_startAngles.Set(0.0f, 0.0f, 0.0f);
    m_particlesAreSuppressed = 1;
    m_height = 0.0f;
    m_level = 0;
    m_updateOrder = 0;
    m_renderOrder = 0;
    m_typeInfo = 0;
    m_restartsAnimations = 0;
    m_animationHasEnded = 0;
    m_isNudged = 0;
    unknown111 = 0;
    unknown112 = 0;
    unknown115 = 0;
    m_joystick = 0;
    m_animationLoops = 0;
    m_collisionPlace = 0;
    m_renderPlace = 0;
    m_updatePlace = 0;
    m_updateIndex = 0;
    m_renderIndex = 0;
    m_oldParts = 0;
    unknown104 = 0;
    m_matrixParts |= 8;
    unknown105 = 0;
    unknown568 = 0;
    m_pendingLinkEvents = 0;
    m_rechargingLinkCauses = 0;
    m_physics = 0;
    m_normalDrawDistance = _g_Game->m_settings->unknown36;
    m_maximumDrawDistance = _g_Game->m_settings->unknown40;
    m_updateDistance = _g_Game->m_settings->unknown32;
    ResetModeInfo();
    m_geometry = 0;
    Zero__6sphereFv(&m_position);
    m_lastPosition.SetAll(0.0f);
    m_lastVelocity.SetAll(0.0f);
    unknown220.Set(0.0f, 0.0f, 0.0f);
    m_orientation.Set(0.0f, 0.0f, 0.0f);
    m_objectToWorld.Identity();
    m_worldToObject.Identity();
    ForceRefresh();
    m_parent = 0;
    m_administrativeParent = 0;
    m_nextOfSameName = 0;
    m_nextOfSameClass = 0;
    ResetScale();
    m_kinds = 0;
    m_collidesWith = 0;
    m_onlyTouches = 0;
    m_ignores = 0;
    unknown56 = 0;
    unknown60 = 0;
    m_settings = 0xFEA2845F;
    m_rotationIsRelative = 0;
    m_gridNumber = 0;
    m_privateSettings = 0;
}

// 0x800BA68C (748 bytes): __dt__6CActorFv
CActor::~CActor() {
    SetActorTypeInfo(0);
    SetCarrier(0);
    RemoveAllPassengers();
    RemoveGridPlacements();
    SetGeometry(0);
    m_children.clear(true);
    SetInventory(0);
    delete m_joystick;
    m_joystick = 0;
    if (m_connections.IsSet()) {
        while (!m_connections->m_channels.IsEmpty()) {
            CMachineConnection* connection = m_connections->m_channels.Last()[-1];
            sym_pop_back_connection(&m_connections->m_channels);
            CActor* driver = connection->m_actor.Get();
            delete connection;
            if (driver)
                driver->RemoveChannelDriver(this);
        }
    }
    CGameClassAllocator::operator delete(m_physics);
    m_physics = 0;
    delete m_pendingLinkEvents;
    m_pendingLinkEvents = 0;
    delete m_rechargingLinkCauses;
    m_rechargingLinkCauses = 0;
    --m_TotalCount.m_count;
}

extern "C" {
static inline int PartHasFlag(const CCollisionPart* part, int flag) { return (part->m_info.m_flags & flag) ? 1 : 0; }

// 0x800BA978 (256 bytes): ActorCanSkipTurningCollisions__FRC6CActor
// ActorCanSkipTurningCollisions: every part is a sphere at the origin or has flag 4
int ActorCanSkipTurningCollisions__FRC6CActor(const CActor& actor) {
    int result = 1;
    const CCollisionGeometry* collision = actor.m_collision.Get();
    if (collision) {
        int count = collision->m_parts.Size();
        for (int i = 0; result && i < count; i++) {
            const CCollisionPart* part = collision->m_parts[i];
            if (!(part->m_info.m_kind == 1 && IsSame(part->m_info.m_position, CopyOfZeroVector()))) {
                if (!PartHasFlag(part, 4))
                    result = 0;
            }
        }
    }
    return result;
}
}

// 0x800BAA78 (624 bytes): AddComplexCollisionGeometry__6CActorFv
extern "C" const CCollisionPart::CPartInfo* CollisionPartMeshProxyInfo__14CActorTypeInfoCFv(const CActorTypeInfo*);

void CActor::AddComplexCollisionGeometry() {
    if (m_geometry && ResourcesOf(*m_geometry)->m_collision) {
        const CCollisionPart::CPartInfo* proxy = m_typeInfo ? CollisionPartMeshProxyInfo__14CActorTypeInfoCFv(m_typeInfo) : 0;
        int isNeeded = 0;
        if ((m_kinds || (m_collidesWith | m_onlyTouches)) && (!m_collision.Get() || m_collision->m_parts.Count() == 0 || proxy))
            isNeeded = 1;
        if (isNeeded) {
            if (!m_collision.Get())
                SetCollision(0.0f, 0);
            CCollisionPart* part = m_collision->AddPart(new COctreeCollisionPart(ResourcesOf(*m_geometry)->m_collision));
            part->SetRadius();
            if (proxy) {
                CCollisionPart::CPartInfo attributes = part->m_info;
                attributes.m_flags = proxy->m_flags;
                part->m_info = attributes;
            }
            RefreshCollisionGeometry();
        }
    }
}

// 0x800BACE8 (2876 bytes): RecomputeMatrices__6CActorCFPC7matrix4
void CActor::RecomputeMatrices(const matrix4* parent) const {
    if (m_oldParts & kScaled) {
        if (m_scale.x == 1.0f && m_scale.y == 1.0f && m_scale.z == 1.0f)
            m_matrixParts &= ~kScaled;
        else
            m_matrixParts |= kScaled;
    }
    if (m_oldParts & kRotated) {
        if (m_rotation.m_isQuaternion) {
            const quaternion& rotation = CopyOfQuaternion(m_rotation);
            if (rotation.w == 1.0f && rotation.x == 0.0f && rotation.y == 0.0f && rotation.z == 0.0f)
                m_matrixParts &= ~kRotated;
            else
                m_matrixParts |= kRotated;
        } else {
            radian3& angles = m_rotation.m_angles;
            angles.x = x_ModAngle__Ff(angles.x);
            angles.y = x_ModAngle__Ff(angles.y);
            angles.z = x_ModAngle__Ff(angles.z);
            if (angles.y == 0.0f && angles.x == 0.0f && angles.z == 0.0f)
                m_matrixParts &= ~kRotated;
            else
                m_matrixParts |= kRotated;
        }
    }
    if (m_oldParts & kOriented) {
        if (m_orientation.x == 0.0f && m_orientation.y == 0.0f && m_orientation.z == 0.0f)
            m_matrixParts &= ~kOriented;
        else
            m_matrixParts |= kOriented;
    }
    {
        matrix4 matrix;
        matrix.Identity();
        ScaleColumns(matrix, m_scale);
        if (m_matrixParts & kRotated) {
            if (!m_rotation.m_isQuaternion) {
                matrix4 rotation;
                SetAngles(rotation, m_rotation.m_angles);
                PreMultiply(matrix, rotation);
            } else {
                matrix4 rotation;
                ::SetRotation(rotation, m_rotation.m_quaternion);
                PreMultiply(matrix, rotation);
            }
        }
        if (m_matrixParts & kOriented) {
            matrix4 rotation;
            SetAngles(rotation, m_orientation);
            PreMultiply(matrix, rotation);
        }
        matrix.SetTranslation(m_position);
        if (parent == 0)
            m_objectToWorld = matrix;
        else {
            m_objectToWorld = *parent;
            Multiply(m_objectToWorld, matrix);
        }
    }
    m_worldToObject = m_objectToWorld;
    m_worldToObject.InvertSRT();
    m_oldParts = 0;
    unsigned int count = CountOf(m_children);
    for (unsigned int i = 0; i < count; i++)
        GetChild(i)->RecomputeMatrices(&m_objectToWorld);
}

// 0x800BB824 (832 bytes): SetObjectToWorld__6CActorFRC7matrix4
void CActor::SetObjectToWorld(const matrix4& matrix) {
    m_objectToWorld = matrix;
    m_worldToObject = matrix;
    m_worldToObject.InvertSRT();
    SetPosition(matrix.GetTranslation());
    m_matrixParts = 15;
    m_oldParts = 0;
}

// 0x800BBB64 (388 bytes): WorldPosition__6CActorCFRC7vector3
vector3 CActor::WorldPosition(const vector3& position) const {
    const matrix4& matrix = ObjectToWorld(*this);
    vector3 result;
    if (m_matrixParts == kMoved) {
        result = position;
        result += m_position;
    } else
        Transform(matrix, position, result);
    return result;
}

// 0x800BBCE8 (508 bytes): UnscaledWorldPosition__6CActorCFRC7vector3
vector3 CActor::UnscaledWorldPosition(const vector3& position) const {
    const matrix4& matrix = ObjectToWorld(*this);
    vector3 result;
    if (m_matrixParts & kScaled) {
        result.x = position.x / m_scale.x;
        result.y = position.y / m_scale.y;
        result.z = position.z / m_scale.z;
        Transform(matrix, result, result);
    } else
        Transform(matrix, position, result);
    return result;
}

// 0x800BBEE4 (436 bytes): UnscaledWorldDirection__6CActorCFRC7vector3
vector3 CActor::UnscaledWorldDirection(const vector3& direction) const {
    const matrix4& matrix = ObjectToWorld(*this);
    vector3 result;
    if (m_matrixParts & kScaled) {
        result.x = direction.x / m_scale.x;
        result.y = direction.y / m_scale.y;
        result.z = direction.z / m_scale.z;
        Rotate(matrix, result, result);
    } else
        Rotate(matrix, direction, result);
    return result;
}

// 0x800BC098 (316 bytes): GetWorldPosition__6CActorCFR7vector3
void CActor::GetWorldPosition(vector3& position) const {
    const matrix4& matrix = ObjectToWorld(*this);
    if (m_matrixParts == kMoved)
        position += m_position;
    else
        Transform(matrix, position, position);
}

// 0x800BC1D4 (300 bytes): WorldDirection__6CActorCFRC7vector3
vector3 CActor::WorldDirection(const vector3& direction) const {
    const matrix4& matrix = ObjectToWorld(*this);
    if (m_matrixParts == kMoved)
        return direction;
    vector3 result;
    Rotate(matrix, direction, result);
    return result;
}

// 0x800BC300 (388 bytes): LocalPosition__6CActorCFRC7vector3
vector3 CActor::LocalPosition(const vector3& position) const {
    const matrix4& matrix = WorldToObject(*this);
    vector3 result;
    if (m_matrixParts == kMoved) {
        result = position;
        result -= m_position;
    } else
        Transform(matrix, position, result);
    return result;
}

// 0x800BC484 (448 bytes): UnscaledLocalPosition__6CActorCFRC7vector3
vector3 CActor::UnscaledLocalPosition(const vector3& position) const {
    const matrix4& matrix = WorldToObject(*this);
    vector3 result;
    if (m_matrixParts == kMoved) {
        result = position;
        result -= m_position;
    } else
        Transform(matrix, position, result);
    if (m_matrixParts & kScaled) {

        result.x *= m_scale.x;
        result.y *= m_scale.y;
        result.z *= m_scale.z;
    }
    return result;
}

// 0x800BC644 (300 bytes): LocalDirection__6CActorCFRC7vector3
vector3 CActor::LocalDirection(const vector3& direction) const {
    const matrix4& matrix = WorldToObject(*this);
    if (m_matrixParts == kMoved)
        return direction;
    vector3 result;
    Rotate(matrix, direction, result);
    return result;
}

// 0x800BC770 (372 bytes): UnscaledLocalDirection__6CActorCFRC7vector3
vector3 CActor::UnscaledLocalDirection(const vector3& direction) const {
    const matrix4& matrix = WorldToObject(*this);
    vector3 result;
    if (m_matrixParts == kMoved)
        result = direction;
    else
        Rotate(matrix, direction, result);
    if (m_matrixParts & kScaled) {

        result.x *= m_scale.x;
        result.y *= m_scale.y;
        result.z *= m_scale.z;
    }
    return result;
}

// 0x800BC8E4 (360 bytes): SetHideTime__6CActorFf
// Hides the actor for a time. 0 shows it.
// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
void CActor::SetHideTime(float time) {
    if (time == 0.0f)
        MakeActive(*this, 1);
    else {
        MakeActive(*this, 0);
        if (time > 0.0f)
            EditTimers(*this).m_hide = time;
    }
    SetUpdateGridPlacement();
    SetRenderGridPlacement();
}

// 0x800BCA4C (688 bytes): MoveAlongPath__6CActorFf
inline void RestartFollower(CPathFollower* follower, CActor* actor) {
    if (follower->m_path && follower->ResetSoon()) {
        follower->Start(*actor);
        follower->SetResetSoon(0);
    }
}

void CActor::MoveAlongPath(float time) {
    if (IsHeld(*this)) {
        RestartFollower(PathFollower(*this), this);
        time = 0.0f;
    }
    if (CheckedPathFollower(*this) && time > 0.0f) {
        CPathFollower* follower = NestedCheckedPathFollower(*this);
        int node = follower->m_nodeNow;
        int leftNode = follower->m_leftNodeNow;
        RestartFollower(follower, this);
        if (CheckedPlatform(*this)) {
            vector3 offset(0.0f, -CheckedPlatform(*this)->m_sag.m_position, 0.0f);
            follower->AdvanceActor(*this, time, &offset);
        } else
            follower->AdvanceActor(*this, time, 0);
        int newLeftNode = follower->m_leftNodeNow;
        int newNode = follower->m_nodeNow;
        if (leftNode != newLeftNode && newLeftNode != -1)
            HandleCause(21, this, 0);
        if (node != newNode && newNode != -1)
            HandleCause(17, this, 0);
    }
}

// 0x800BCCFC (228 bytes): Begin__6CActorFv
void CActor::Begin() {
    if (!HasPrivate(*this, 0x400)) {
        m_privateSettings |= 0x400;
        SetGridPlacements();
        RefreshCollisionGeometry();
        RefreshWorldSphere();
        HandleCause(39, 0, 0);
        for (CActor* child = FirstOf(m_children); child; child = NextSibling(*child)) {
            if (!HasPrivate(*child, 0x400))
                child->Begin();
        }
    }
}

// 0x800BCDE0 (2552 bytes): Setup__6CActorFv
void CActor::Setup() {
    if (!HasPrivate(*this, 0x200)) {
        CGame* game = _g_Game;
        if (IsKind(*this, 256))
            AddPublicSetting(static_cast<PublicSettingType>(256));
        if (m_typeInfo && reinterpret_cast<const unsigned int*>(m_typeInfo->unknown228)[-2] != 0) {
            AddPublicSetting(static_cast<PublicSettingType>(256));
            ::SetMass(*this, 1e30f);
            m_collidesWith |= 1;
            m_kinds = 3;
            m_privateSettings |= 0x2000;
        }
        CreateModeTableLookup();
        if (!m_hasEnded && GeometryFileName()[0] && (!HasPrivate(*this, 128) || (m_administrativeParent && IsLive(*m_administrativeParent))))
            LoadGeometry(GeometryFileName(), (m_settings & 0x20000) != 0);
        if ((!IsKind(*this, 128) && Density(*this) > 0.0f) ||
            (m_floatingPhysics.IsSet() && m_floatingPhysics->m_area > 0.0f)) {
            if (!HasPrivate(*this, 64))
                m_settings |= 32;
        }
        m_startPosition = m_position;
        m_lastPosition = m_position;
        if (m_typeInfo) {
            vector3 scale = m_scale;
            const vector3& factor = m_typeInfo->m_scale;
            scale.x *= factor.x;
            scale.y *= factor.y;
            scale.z *= factor.z;
            ScaleTo(*this, scale);
        }
        if (m_rotationIsRelative) {
            m_orientation = m_rotation.Angles();
            m_oldParts |= kOriented;
            SetAngles(m_rotation, 0.0f, 0.0f, 0.0f);
            m_oldParts |= kRotated;
        }
        m_startAngles = m_rotation.Angles();
        if (PathIdentifier(*this)) {
            CPath* path = m_level->m_paths->PathWithId(PathIdentifier(*this));
            if (!path)
                game->LogWarning("Could not find path id %i\n", m_specialties.Get() ? m_specialties->m_pathId : 0);
            else
                SetupPath(path);
        }
        if (HasPrivate(*this, 256))
            TurnOn();
        else {
            m_isOn = 1;
            TurnOff();
        }
        if (m_timers.IsSet()) {
            float hold = m_timers->m_hold;
            if (hold != 0.0f) {
                m_timers->m_hold = 0.0f;
                Hold(hold);
            }
        }
        if (CheckedPlatform(*this)) {
            CPlatformBehaviour* platform = CheckedPlatform(*this);
            platform->m_start = m_position;
            reinterpret_cast<radian3&>(platform->m_startAngles) = m_rotation.Angles();
            platform->m_isHeld = IsHeld(*this);
            platform->m_position = m_position;
        }
        if (CheckedPathFollower(*this) && !CheckedPathFollower(*this)->m_path)
            RemoveFollower(*m_specialties);
        if (IsKind(*this, 2)) {
            AddPhysics();
            m_physics->m_friction = m_level->m_properties.m_friction;
            m_physics->m_elasticity = m_level->m_properties.m_elasticity;
        }
        if (HasLoadedGeometry(*this) && ActorCanSkipTurningCollisions__FRC6CActor(*this))
            m_privateSettings |= 4;
        if (!CheckedStepper(*this) && m_motion.Get() && IsKind(*m_motion, 1)) {
            float speed = m_motion->m_stepHeight;
            if (speed > 0.0f) {
                UseGroundInfo(1);
                GroundInfo(*this)->m_lowestNormal = x_cos__Ff(1.0471976f);
                UseStep(1);
                Stepper(*this)->m_up = speed;
                Stepper(*this)->m_down = speed;
                Stepper(*this)->m_height = m_motion->m_wallHeight;
                m_privateSettings |= 8;
            }
        }
        SetGridPlacements();
        if (CheckedShadow(*this) && CheckedShadow(*this)->m_length > 0.0f)
            m_privateSettings |= 16;
        if (CheckedPlatform(*this) && Tips(*CheckedPlatform(*this)))
            game->LogWarning("Tipping is not supported in actor '%s'", m_name.c_str());
        {
            CLinkCauseIterator links;
            if (FindFirstCause(8, links))
                m_privateSettings |= 0x200000;
        }
        SetupUpdateFunctions();
        m_privateSettings |= 0x200;
    }
    for (CActor* child = FirstOf(m_children); child; child = NextSibling(*child)) {
        if (!HasPrivate(*child, 0x200))
            child->Setup();
    }
}

// 0x800BD7D8 (496 bytes): ReduceMemory__6CActorFv
struct DefaultMotion {
    int m_word0;
    int m_word4;
    int m_words8[12];
};
extern "C" {
// In the original both are a static variable of ReduceMemory: a CActorMotion with the default values, and the flag that it is constructed.
DefaultMotion lbl_80309DE4;
int lbl_80309E1C;
}
extern "C" {
const void* m_dynamic_cast_info__6CActor = 0;  // the type information of CActor: it has no base class
int s_IsFirstReduce = 1;
int s_ReleasedAngularPhysics = 0;
int s_ReleasedDrawInfos = 0;
int _IsDoingBaseUpdate = 0;
}
extern "C" CAngularPhysics* s_pReserveAngularPhysics;
extern "C" CActorDrawInfo* s_pReserveDrawInfo;
extern "C" void __ct__12CActorMotionFv(DefaultMotion*);

// Deletes the parts that have only default values.
// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
void CActor::ReduceMemory() {
    if (m_motion.IsSet()) {
        if (!lbl_80309E1C) {
            __ct__12CActorMotionFv(&lbl_80309DE4);
            lbl_80309E1C = 1;
        }
        if (s_IsFirstReduce) {
            s_IsFirstReduce = 0;
            lbl_80309DE4.m_word4 = 1;
        }
        if (!IsKind(*this, 32) && x_memcmp(m_motion.Get(), &lbl_80309DE4, 56) == 0)
            m_motion.Set(0);
    }
    if (m_angularPhysics.IsSet() && m_angularPhysics->IsEmpty()) {
        if (!s_pReserveAngularPhysics)
            s_pReserveAngularPhysics = m_angularPhysics.Release();
        else {
            ++s_ReleasedAngularPhysics;
            m_angularPhysics.Set(0);
        }
    }
    if (m_drawInfo.IsSet() && m_drawInfo->IsEmpty()) {
        if (!s_pReserveDrawInfo)
            s_pReserveDrawInfo = m_drawInfo.Release();
        else {
            ++s_ReleasedDrawInfos;
            m_drawInfo.Set(0);
        }
    }
    if (m_specialties.IsSet() && m_specialties->Reduce())
        m_specialties.Set(0);
}

// 0x800BD9C8 (6396 bytes): Update__6CActorFf
// What the parts of one update share
struct UpdateState {
    void Start(CActor& actor) {
        m_gravityStep.SetAll(0.0f);
        m_start = actor.m_position;
        m_isPushed = HasPrivate(actor, 0x4000);
    }

    vector3 m_start;       // 0: the position before the update
    vector3 m_gravityStep; // 12: the last change of the position by gravity
    int m_isPushed;        // 24
    vector3 m_push;        // 28: the direction
    float m_pushLength;    // 40
};
// The move of one push. Nothing reads it after it is written. The stack shows 16 bytes, of which only the vector is written. INFERRED
struct PushRecord {
    vector3 m_move;
    float m_unknown12;
};
struct UpdateCounters {
    char unknown0[24];
    int m_actors; // 24
};
extern UpdateState s_update __asm__("UpdateState");
extern const radian3 s_noTurn __asm__("ZeroRotations");
extern "C" int _IsDoingBaseUpdate;
extern "C" UpdateCounters ActorUpdates__18DebugEventCounters;

inline void ClearGravityStep() { s_update.m_gravityStep.SetAll(0.0f); }

// The angles for a time when a whole turn takes the given time
inline radian3 TurnIn(const vector3& times, float time) {
    float x = 0.0f, y = 0.0f, z = 0.0f;
    if (times.x != 0.0f)
        x = 6.2831855f / times.x * time;
    if (times.y != 0.0f)
        y = 6.2831855f / times.y * time;
    if (times.z != 0.0f)
        z = 6.2831855f / times.z * time;
    return radian3(x, y, z);
}

void CActor::Update(float time) {
    _IsDoingBaseUpdate = 1;
    unknown464 += time;
    ++ActorUpdates__18DebugEventCounters.m_actors;
    unknown112 = 0;
    unknown111 = m_isNudged;
    m_isNudged = 0;
    unknown104 = unknown105;
    unknown105 &= 0x30;
    CCollisionSubspace subspace;
    s_update.Start(*this);
    UpdateFunction functions[20];
    unsigned int count = 0;
    for (UpdateEntry* item = m_updateFunctions.First(); item != m_updateFunctions.Last(); ++item)
        functions[count++] = item->m_function;
    for (unsigned int i = 0; i < count; i++)
        functions[i](*this, time);
    if (Carrier(*this))
        Carrier(*this)->RemovePassenger(this);
    if (IsOnGround(*this))
        GroundInfo(*this)->m_isValid = 0;
    if (s_update.m_isPushed) {
        m_privateSettings &= ~0x4000;
        float square = m_shove.LengthSquared();
        if (square <= 0.001f)
            s_update.m_isPushed = 0;
        else {
            PushRecord push;
            push.m_move.Set(0.0f, 0.0f, 0.0f);
            s_update.m_pushLength = x_sqrt__Ff(square);
            s_update.m_push = m_shove;
            s_update.m_push *= 1.0f / s_update.m_pushLength;
            s_update.m_pushLength = x_std::min(1.0f, s_update.m_pushLength);
            float along = EditMovement(*this).Dot(s_update.m_push);
            if (along < 0.0f)
                EditMovement(*this) -= s_update.m_push * along;
            m_shove = s_update.m_push * s_update.m_pushLength;
            push.m_move = m_shove;
            EditMovement(*this) += m_shove;
            m_shove.SetAll(0.0f);
        }
    }
    if (CheckedPathFollower(*this)) {
        if (!CheckedPathFollower(*this)->m_path)
            SetPathFollower(0);
        else
            MoveAlongPath(time);
    }
    if (CheckedStepper(*this))
        MoveWithStepping(subspace);
    else if (!(IsSame(m_movement, m_ZeroVector))) {
        if (!IsSolid(*this)) {
            MoveTo(*this, PositionOf(*this) + m_movement);
            m_movement.SetAll(0.0f);
        } else
            MoveWithoutStepping(subspace);
    }
    int isTurned = 0;
    if (CanTurn(*this) && AutoSpin(*this)) {
        CAutoSpin* spin = AutoSpin(*this);
        if (spin->m_yaw.IsOn() || spin->m_pitch.IsOn() || spin->m_roll.IsOn()) {
            vector3 movement = PositionOf(*this) - s_update.m_start;
            spin->Update(*this, time, movement);
            if (spin->m_pitch.IsOn() || spin->m_roll.IsOn())
                isTurned = 1;
        }
    }
    {
        radian3 angles;
        if (!m_rotation.m_isQuaternion)
            CopyAngles(m_rotation, angles);
        else
            angles.Set(0.0f, 0.0f, 0.0f);
        unknown220 = reinterpret_cast<const vector3&>(angles);
    }
    if (CheckedSpinPeriods(*this) && CanTurn(*this) && (SpinPeriods(*this)->x != 0.0f || CheckedSpinPeriods(*this)->y != 0.0f || CheckedSpinPeriods(*this)->z != 0.0f)) {
        radian3 angles = TurnIn(*CheckedSpinPeriods(*this), time);
        int isFree = IsSolid(*this) && isTurned;
        if (isFree)
            SetCollides(0);
        int turned = Turn(0, &angles, 0, 1, 0, 0);
        if (isFree)
            SetCollides(1);
        // Nothing reads this. Retail shows that a statement stood here and left no instructions; that it kept the result of Turn is INFERRED. A port can drop it.
        isTurned = turned;
    }
    if (CheckedPlatform(*this) && Tips(*CheckedPlatform(*this))) {
        radian3 angles;
        angles.x = TipZ(*Platform(*this)) + Platform(*this)->m_startAngles.x - m_rotation.Angles().x;
        angles.y = 0.0f;
        angles.z = -TipX(*CheckedPlatform(*this)) + CheckedPlatform(*this)->m_startAngles.z - m_rotation.Angles().z;
        Turn(0, &angles, 0, 0, 0, 0);
    }
    const float half = 0.5f;  // named here: retail has this constant before those of the loop below
    if (CanTurn(*this) && m_angularPhysics.IsSet()) {
        for (CActor* passenger = FirstPassenger(*this); passenger; passenger = NextPassenger(*passenger)) {
            float weight = Weight(*passenger);
            if (weight != 0.0f) {
                vector3 force = m_level->m_properties.m_gravity * weight;
                vector3 xAxis = XAxisInWorld();
                vector3 yAxis = YAxisInWorld();
                vector3 zAxis = ZAxisInWorld();
                vector3 arm = PositionOf(*passenger) - PositionOf(*this);
                vector3 local(arm.Dot(xAxis), arm.Dot(yAxis), arm.Dot(zAxis));
                vector3 radii(x_sqrt__Ff(local.y * local.y + local.z * local.z), x_sqrt__Ff(local.x * local.x + local.z * local.z),
                              x_sqrt__Ff(local.x * local.x + local.y * local.y));
                vector3 xTurn = radii.x <= 0.0f ? m_ZeroVector : xAxis.Cross(arm - xAxis * arm.Dot(xAxis)) * (1.0f / radii.x);
                vector3 yTurn = radii.y <= 0.0f ? m_ZeroVector : yAxis.Cross(arm - yAxis * arm.Dot(yAxis)) * (1.0f / radii.y);
                vector3 zTurn = radii.z <= 0.0f ? m_ZeroVector : zAxis.Cross(arm - zAxis * arm.Dot(zAxis)) * (1.0f / radii.z);
                vector3 along(xTurn.Dot(force), yTurn.Dot(force), zTurn.Dot(force));
                EditForce(*m_angularPhysics).x += along.x * radii.x * time;
                EditForce(*m_angularPhysics).y += along.y * radii.y * time;
                EditForce(*m_angularPhysics).z += along.z * radii.z * time;
            }
        }
        m_angularPhysics->Update(m_rotation.Angles(), time);
        radian3 angles;
        const vector3& spin = m_angularPhysics->m_velocity;
        angles.x = spin.x * time;
        angles.y = spin.y * time;
        angles.z = spin.z * time;
        if (Differs(angles, s_noTurn))
            Turn(0, &angles, 0, 0, 0, 0);
    }
    if (CanTurn(*this) && CheckedTumblingPhysics(*this) && CheckedTumblingPhysics(*this)->m_rate != 0.0f) {
        float angle = CheckedTumblingPhysics(*this)->m_rate * time;
        quaternion step(CheckedTumblingPhysics(*this)->m_axis, angle * half);
        quaternion rotation = Product(step, QuaternionOf(m_rotation));
        SetLengthTo1(rotation);
        m_rotation.Set(rotation);
        m_oldParts |= kRotated;
    }
    CActor* carrier = CheckForSpecialCarrier();
    if (carrier)
        SetCarrier(carrier);
    if (Carrier(*this) != LastCarrier(*this))
        HandleCarrierChange(LastCarrier(*this), Carrier(*this));
    if (m_associates.IsSet() || CheckedCarrier(*this))
        EditAssociates(*this).m_lastCarrier.Link(Carrier(*this));
    if (CountOf(m_children)) {
        _IsDoingBaseUpdate = 0;
        UpdateChildren(time);
        _IsDoingBaseUpdate = 1;
    }
    if (m_pendingLinkEvents && !m_pendingLinkEvents->IsEmpty())
        m_pendingLinkEvents->Update(time, *m_level, this);
    if (m_rechargingLinkCauses && !m_rechargingLinkCauses->IsEmpty())
        m_rechargingLinkCauses->Update(time);
    if (m_connections.IsSet() && (!m_connections->m_channels.IsEmpty() || !m_connections->m_drivenParts.IsEmpty()))
        DriveMachineParts(_g_Game->m_timeStep);
    if (IsOnGround(*this) && !CheckedGroundInfo(*this)->m_isValid)
        FindGroundInfo(*this)->unknown68 = CheckedGroundInfo(*this)->unknown68 + 1;
    if (m_settings & 32)
        CheckRegions(subspace);
    if (s_update.m_isPushed) {
        if ((m_settings & 0x1000) && (m_shovedBy.IsNull() || (m_shovedBy->m_settings & 0x800))) {
            vector3 moved = m_position - m_lastPosition;
            float along = moved.Dot(s_update.m_push);
            if (along < s_update.m_pushLength * 0.95f) {
                GetShoved(s_update.m_push * ((s_update.m_pushLength - along) * 0.95f), m_shovedBy.Get(), 0);
                if (along < s_update.m_pushLength * 0.8f) {
                    if (m_shovedBy.IsSet())
                        m_shovedBy->HandleCrushingOther(*this);
                    HandleBeingCrushed(m_shovedBy.Get());
                }
            } else
                m_shovedBy.Link(0);
        } else
            m_shovedBy.Link(0);
    }
    if (m_sounds.IsSet())
        m_sounds->Update(m_level->Microphone(0), this);
    _IsDoingBaseUpdate = 0;
}

// 0x800BF2C4 (300 bytes): SetupUpdateFunctions__6CActorFv

void CActor::SetupUpdateFunctions() {
    AddUpdateFunction(-7, UpdateBasicPhysics);
    if (m_health.Get())
        AddUpdateFunction(-10, UpdateHealth);
    if (Platform(*this)) {
        AddUpdateFunction(-10, UpdatePlatformBehaviour);
        if (Sags(*Platform(*this)))
            AddUpdateFunction(-8, ApplyPlatformSag);
    }
    if (Bouncer(*this))
        AddUpdateFunction(-10, UpdateBouncer);
    if (Damager(*this))
        AddUpdateFunction(-10, UpdateDamager);
}

// 0x800BF3F0 (304 bytes): UpdateJoystick__6CActorFR6CActorf
// UpdateJoystick
inline int JoystickState1(const CActor& self) { return self.m_joystick && self.JoystickIsActive(); }
inline int JoystickState2(const CActor& self) { return self.m_joystick && self.JoysticksAreActive(); }
inline int JoystickState3(const CActor& self) { return self.m_joystick && self.InUseJoysticksAreActive(); }

void CActor::UpdateJoystick(CActor& self, float) {
    if (self.m_joystick->m_frame != self.m_level->m_frame) {
        if (JoystickState1(self)) {
            if (!(_g_Game->m_controllers->IsActive(self.m_joystick->m_joystick.m_number)))
                self.HandleCause(2, &self, 0);
        } else if (JoystickState2(self) || JoystickState3(self))
            self.HandleCause(2, &self, 0);
    }
}

// 0x800BF520 (368 bytes): UpdateTimers__6CActorFR6CActorf
// UpdateTimers
void CActor::UpdateTimers(CActor& self, float time) {
    CActorTimers* timers = self.m_timers.Get();
    if (timers->m_time > 0.0f) {
        timers->m_time -= time;
        if (timers->m_time <= 0.0f) {
            timers->m_time = 0.0f;
            self.HandleCause(14, 0, 0);
            self.HandleTimer();
        }
    }
    if (!timers->m_timers.IsEmpty()) {
        unsigned int count = timers->m_timers.Count();
        for (unsigned int i = 0; i < count; i++) {
            float& timer = timers->m_timers[i];
            if (timer > 0.0f) {
                timer -= time;
                if (timer <= 0.0f) {
                    timer = 0.0f;
                    self.HandleTimerN(i + 1);
                }
            }
        }
    }
    if (timers->m_hold > 0.0f) {
        timers->m_hold -= time;
        if (timers->m_hold <= 0.0f) {
            timers->m_hold = 0.001f;
            self.Release();
        }
    }
}

// 0x800BF690 (240 bytes): UpdateHeldPhysics__6CActorFR6CActorf
// UpdateHeldPhysics
void CActor::UpdateHeldPhysics(CActor& self, float) {
    if (IsHeld(self) || Holder(self)) {
        if (self.m_physics) {
            self.m_physics->m_velocity.SetAll(0.0f);
            self.m_physics->m_force = CActor::m_ZeroVector;
        }
        self.m_movement.SetAll(0.0f);
    }
}

// 0x800BF780 (180 bytes): ApplyPlatformSag__6CActorFR6CActorf
void CActor::ApplyPlatformSag(CActor& self, float) {
    if (!CheckedPathFollower(self)) {
        vector3 move(0.0f, 0.0f, 0.0f);
        float height = CheckedPlatform(self)->m_position.y - self.m_position.y;
        move.y -= CheckedPlatform(self)->m_sag.m_position - height;
        EditMovement(self) += move;
    }
}

// 0x800BF834 (1732 bytes): UpdateBasicPhysics__6CActorFR6CActorf

void CActor::UpdateBasicPhysics(CActor& self, float time) {
    if (IsMovable(self) && !Holder(self)) {
        vector3 gravity = self.m_level->m_properties.m_gravity;
        if (RegionCount(self) > 0 && (self.m_settings & 32)) {
            float scale = 1.0f;
            if (self.m_floatingPhysics.IsSet() && self.m_floatingPhysics->m_depth > 0.0f)
                scale = (self.m_floatingPhysics->m_depth - 0.1f) / (0.3f - 0.1f);
            for (ActorRefList::iterator i = self.m_associates->m_regions.begin(); i != self.m_associates->m_regions.end(); ++i) {
                CRegion* region = reinterpret_cast<CRegion*>((*i).Get());
                if (region)
                    region->ApplyTo(self, time, gravity, scale * scale);
            }
        }
        if (Falls(self) && self.m_physics && self.m_physics->m_gravity != 0.0f && HasFiniteMass(*self.m_physics)) {
            gravity *= self.m_physics->m_gravity;
            vector3 force = gravity * self.m_physics->m_mass;
            s_update.m_gravityStep = gravity * time;
            self.m_physics->m_force += force;
            if (Carrier(self) && Velocity(self).y <= 0.01f && (!CheckedStepper(self) || !CheckedStepper(self)->m_isUsed))
                EditMovement(self).y -= 0.1f;
        }
        if ((self.m_settings & 16) && self.m_physics) {
            Accelerate(*self.m_physics, time);
            if (CheckedStepper(self) && CheckedStepper(self)->m_isUsed && (!IsOnGround(self) || CheckedGroundInfo(self)->m_isValid)) {
                EditVelocity(self) -= s_update.m_gravityStep;
                ClearGravityStep();
            } else if (self.m_physics->m_velocity.y >= 0.0f)
                ClearGravityStep();
        } else
            ClearGravityStep();
        if ((self.m_settings & 8) && self.m_physics) {
            self.m_physics->CorrectSpeed();
            EditMovement(self) += self.m_physics->m_velocity * time;
        }
    }
}

// 0x800BFEF8 (476 bytes): UpdateGeometry__6CActorFR6CActorf
inline int AnimationEndsNow(const CActor& self) {
    int result = 0;
    if (!self.m_animationHasEnded && MeshOf(self)->GetAnimReachedEnd())
        result = 1;
    return result;
}

// UpdateGeometry
void CActor::UpdateGeometry(CActor& self, float time) {
    if (self.m_geometry) {
        float from = 0.0f, to = 0.0f;
        self.m_geometry->Update(time, &from, &to);
        if (to < from)
            ++self.m_animationLoops;
        if (MeshOf(self)) {
            int hasEnded = AnimationEndsNow(self);
            if (hasEnded)
                self.m_animationHasEnded = 1;
            if (self.m_timeEvents.IsSet())
                RunAnimationLinks(self, from, to);
            if (hasEnded)
                self.HandleEndOfAnimation();
            vector3 bounds;
            MeshOf(self)->GetRelativeRootTranslate(bounds);
            self.HandleRootTranslate(bounds);
        }
    }
}

// 0x800C00D4 (232 bytes): UpdateHideTime__6CActorFf
// Shows a hidden actor when its time is over.
// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
void CActor::UpdateHideTime(float time) {
    if (m_timers.IsSet() && m_timers->m_hide > 0.0f) {
        m_timers->m_hide -= time;
        if (m_timers->m_hide <= 0.0f)
            MakeActive(*this, 1);
    }
}

// 0x800C01BC (216 bytes): UpdateMode__6CActorFf
// Runs the functions of the current mode.
void CActor::UpdateMode(float time) {
    const CActorModeInfo* info = ModeInfoOf(*this);
    if (info) {
        m_mode->m_time += time;
        if (info->m_advance)
            info->m_advance(*this, time);
        int (*const* task)(CActor&) = m_mode->m_task;
        if (task) {
            if (!*task)
                m_mode->m_task = m_mode->m_firstTask;
            else if ((*task)(*this) && task == m_mode->m_task) {
                m_mode->m_task = task + 1;
                if (!*m_mode->m_task)
                    m_mode->m_task = m_mode->m_firstTask;
            }
        }
    }
}

// 0x800C0294 (336 bytes): ShouldBeCarriedBy__6CActorCFRC6CActorRC10CCollision
int CActor::ShouldBeCarriedBy(const CActor& other, const CCollision& collision) const {
    const float fastest = 0.2f;
    int result = 0;
    vector3 up(0.0f, 1.0f, 0.0f);
    int hasLanded = 0;
    if (Dot(collision.m_contact.m_normal, up) >= 0.01f) {
        if (CheckedStepper(*this) && CheckedStepper(*this)->m_isUsed)
            hasLanded = 1;
        else {
            const vector3& velocity = Velocity(*this);
            const vector3& otherVelocity = Velocity(other);
            vector3 speed(velocity.x - otherVelocity.x, velocity.y - otherVelocity.y, velocity.z - otherVelocity.z);
            const vector3& normal = collision.m_contact.m_normal;
            if (speed.x * normal.x + speed.y * normal.y + speed.z * normal.z <= fastest)
                hasLanded = 1;
        }
    }
    if (hasLanded)
        result = 1;
    return result;
}

// 0x800C03E4 (2444 bytes): HandleCollisionToActor__6CActorFR6CActorR10CCollisionR18CCollisionResponse
extern "C" {
extern float s_floorSlope __asm__("Cosine_SlopeToConsiderWall"); // the height of the normal of a floor
extern float s_steepSlope __asm__("Cosine_SlopeToConsiderCeiling");
}
inline int HitsHollowPart(const CActor& self, const CActor& other, const CCollision& collision) {
    int result = 0;
    if ((collision.m_sourcePart >= 0 && !self.m_collision->m_parts[collision.m_sourcePart]->m_isSolid) ||
        (collision.m_targetPart >= 0 && !other.m_collision->m_parts[collision.m_targetPart]->m_isSolid))
        result = 1;
    return result;
}
inline int StopsAt(CActor& self, CActor& other, const CCollision& collision) {
    int hollow = HitsHollowPart(self, other, collision);
    int result = 0;
    if (!hollow && CollidesWith(self, other))
        result = 1;
    return result;
}
inline int IsTargetPartIgnored(const CCollision& collision) {
    int result = 0;
    int part = collision.m_targetPart;
    if (part >= 0) {
        CCollisionGeometry* geometry = collision.m_target ? CollisionOf(*collision.m_target) : 0;
        if (geometry && !geometry->m_parts[part]->m_isSolid)
            result = 1;
    }
    return result;
}

// Tells a floor (2) from a steep slope (8), and marks a target with flag 256 too
inline unsigned char TouchKind(const CActor& other, const CCollision& collision) {
    float height = collision.m_contact.m_normal.y;
    unsigned char touch = 0;
    float faceHeight = collision.FaceNormal().y;
    if (height >= s_floorSlope || faceHeight >= s_floorSlope)
        touch |= HasPublic(other, 256) ? 3 : 2;
    else if (height >= s_steepSlope || faceHeight >= s_steepSlope)
        touch |= HasPublic(other, 256) ? 12 : 8;
    return touch;
}

void CActor::HandleCollisionToActor(CActor& other, CCollision& collision, CCollisionResponse& response) {
    int stops = StopsAt(*this, other, collision);
    int movesLeft = response.m_isBlocked;
    CMaterial* material = collision.m_material;
    if (stops) {
        if (IsOnGround(*this))
            GroundInfo(*this)->Consider(collision);
        unknown105 |= TouchKind(other, collision);
        if (material)
            material->Apply2(*collision.m_target, *this);
        if (CheckedBouncer(*this) && HasPublic(*this, 1) && IsReady(*CheckedBouncer(*this)) && Targets(*CheckedBouncer(*this), other.m_kinds) &&
            NestedBouncer(*this)->Bounce(*this, other, collision))
            response.m_isBlocked = 0;
    }
    if (CheckedDamager(*this) && HasPublic(*this, 2) && CheckedDamager(*this)->DoesDamageTo(other))
        NestedDamager(*this)->Apply(*this, other, _g_Game->m_timeStep);
    if (stops) {
        if (response.m_isBlocked) {
            // INFERRED: the test after the impact stands in both branches. The compiler merged the ends.
            if (response.m_flags || IsKind(*this, other.m_collidesWith)) {
                if (CActor::Nudge(*this, other, collision, response.m_flags) > 0.0f)
                    movesLeft = 1;
                else {
                    vector3 movement = collision.LeftOverMovement();
                    movesLeft = Absolute(movement.Dot(collision.UnitTangent())) >= 0.0001f;
                }
            } else {
                if (BounceBack(other, collision) > 0.0f)
                    movesLeft = 1;
                else {
                    vector3 movement = collision.LeftOverMovement();
                    movesLeft = Absolute(movement.Dot(collision.UnitTangent())) >= 0.0001f;
                }
            }
        }
        if (!IsKind(other, 2) && IsKind(other, 256) && CollidesWith(other, *this)) {
            if (ShouldBeCarriedBy(other, collision))
                SetCarrier(&other);
            else
                LastCarrier(*this);
        }
    }
    const CCollision* old = m_level->m_collision;
    m_level->m_collision = &collision;
    HandleCause(1, &other, &collision);
    m_level->m_collision = old;
    if (IsKind(*this, 512) && !(other.m_kinds & 258) && m_isActive && other.m_isActive && !IsTargetPartIgnored(collision)) {
        if (CanBePickedUp(other) && other.CanPickUp(*this))
            other.PickUp(*this);
        else
            HandleNotBeingPickedUp(other);
    }
    response.m_isBlocked = movesLeft;
}

// 0x800C0D70 (788 bytes): HandleCollisionFromActor__6CActorFR6CActorRC10CCollision
inline int IsPartIgnored(const CCollision& collision) {
    int result = 0;
    int part = collision.m_sourcePart;
    if (part >= 0) {
        CCollisionGeometry* geometry = collision.m_source ? CollisionOf(*collision.m_source) : 0;
        if (geometry && !geometry->m_parts[part]->m_isSolid)
            result = 1;
    }
    return result;
}

int CActor::HandleCollisionFromActor(CActor& other, const CCollision& collision) {
    int isWanted = (other.m_kinds & m_collidesWith) ? 1 : 0;
    int result = 1;
    if (CheckedBouncer(*this) && HasPublic(*this, 1) && IsReady(*CheckedBouncer(*this)) && Targets(*CheckedBouncer(*this), other.m_kinds)) {
        NestedBouncer(*this)->Bounce(*this, other, collision);
        result = 0;
    }
    if (CheckedDamager(*this) && HasPublic(*this, 2) && CheckedDamager(*this)->DoesDamageTo(other))
        NestedDamager(*this)->Apply(*this, other, _g_Game->m_timeStep);
    if (isWanted && collision.m_material && collision.m_material->m_bouncer) {
        static_cast<const CBounceBehaviour*>(collision.m_material->m_bouncer)->Bounce(*this, other, collision);
        result = 1;
    }
    const CCollision* old = m_level->m_collision;
    m_level->m_collision = &collision;
    HandleCause(1, &other, &collision);
    m_level->m_collision = old;
    if (m_isActive && IsKind(*this, 512) && !IsPartIgnored(collision)) {
        if (CanBePickedUp(other) && other.CanPickUp(*this)) {
            result = 0;
            other.PickUp(*this);
        } else
            HandleNotBeingPickedUp(other);
    }
    return result;
}

// 0x800C1084 (276 bytes): XAxisInWorld__6CActorCFv
vector3 CActor::XAxisInWorld() const {
    vector3 axis = WorldDirection(m_XAxis);
    SetLengthTo1(axis);
    return axis;
}

// 0x800C1198 (276 bytes): YAxisInWorld__6CActorCFv
vector3 CActor::YAxisInWorld() const {
    vector3 axis = WorldDirection(m_YAxis);
    SetLengthTo1(axis);
    return axis;
}

// 0x800C12AC (276 bytes): ZAxisInWorld__6CActorCFv
vector3 CActor::ZAxisInWorld() const {
    vector3 axis = WorldDirection(m_ZAxis);
    SetLengthTo1(axis);
    return axis;
}

// 0x800C13C0 (1832 bytes): Nudge__6CActorFR6CActorRC10CCollisioni

// Lets two actors act on each other after a collision
float CActor::Nudge(CActor& self, CActor& other, const CCollision& collision, int flag) {
    float result = 0.0f;
    // One variable holds the friction of the material and then that of `self`: retail keeps both in f0 and
    // copies the first to `friction` (f1). With two values the compiler loads the first straight into f1.
    float factor;
    float friction;
    if (collision.m_material && (factor = collision.m_material->m_friction) >= 0.0f)
        friction = factor;
    else
        friction = Friction(other);
    factor = self.m_physics ? self.m_physics->m_friction : 0.0f;
    friction *= factor;
    float elasticity = Elasticity(other);
    if ((!Spins(self) && !Spins(other)) || (!Spins(self) && Spins(other) && HasPublic(other, 512))) {
        if (!(HasMass(self) && !flag) || Dominates(self, other)) {
            if (HasMass(other) && other.m_physics) {
                other.m_physics->BounceBack(self.m_physics, -collision.m_contact.m_normal, friction, elasticity);
                vector3 movement;
                collision.GetLeftOverMovement(movement);
                other.GetShoved(movement, &self, &collision.m_contact.m_normal);
            }
        } else if (!HasMass(other) || !IsKind(self, other.m_collidesWith) || IsHeld(other) || Dominates(other, self))
            result = self.BounceBack(other, collision);
        else if (other.m_physics && self.m_physics)
            result = self.m_physics->Nudge(*other.m_physics, collision.m_contact.m_normal, friction, self.m_physics->m_elasticity);
    } else if (!Spins(self) && Spins(other)) {
        if (&other != LastCarrier(self)) {
            SpinResult spin = ResolveCollisionToSpinningObject(self, other, collision.m_contact.m_touchPoint, collision.m_contact.m_normal, flag);
            if (spin.m_isImmovable) {
                vector3 movement;
                collision.GetLeftOverMovement(movement);
                other.GetShoved(movement, &self, &collision.m_contact.m_normal);
            }
        }
    } else if (Spins(self) && !Spins(other)) {
        SpinResult spin = ResolveCollisionFromSpinningObject(self, other, collision.m_contact.m_touchPoint, collision.m_contact.m_normal, flag);
        if (spin.m_isImmovable) {
            vector3 movement;
            collision.GetLeftOverMovement(movement);
            other.GetShoved(movement, &self, &collision.m_contact.m_normal);
        }
    }
    return result;
}

// 0x800C1AE8 (2300 bytes): ResolveCollisionToSpinningObject
// Replaces 0, for an axis that does not turn, by a very large value
inline vector3 InertiaOf(const vector3* inertia) {
    vector3 result;
    result.x = (inertia && inertia->x > 0.0f) ? inertia->x : 1e30f;
    result.y = (inertia && inertia->y > 0.0f) ? inertia->y : 1e30f;
    result.z = (inertia && inertia->z > 0.0f) ? inertia->z : 1e30f;
    return result;
}
// Lets an actor hit an actor that spins around its own axes
CActor::SpinResult CActor::ResolveCollisionToSpinningObject(CActor& self, CActor& other, const vector3& position, const vector3& normal, int) {
    const float one = 1.0f;
    SpinResult result;
    result.unknown0 = 0;
    result.unknown4 = 0;
    vector3 xAxis = other.XAxisInWorld();
    vector3 yAxis = other.YAxisInWorld();
    vector3 zAxis = other.ZAxisInWorld();
    const vector3& center = other.m_position;
    vector3 arm(position.x - center.x, position.y - center.y, position.z - center.z);
    vector3 local(arm.Dot(xAxis), arm.Dot(yAxis), arm.Dot(zAxis));
    vector3 radii(x_sqrt__Ff(local.y * local.y + local.z * local.z), x_sqrt__Ff(local.x * local.x + local.z * local.z),
                  x_sqrt__Ff(local.x * local.x + local.y * local.y));
    float mass;
    if (Mass(self) == 0.0f)
        mass = 1e30f;
    else
        mass = self.m_physics ? self.m_physics->m_mass : 0.0f;
    vector3 inertia = InertiaOf(&other.m_angularPhysics->m_inertia);
    float speed = Velocity(self).Dot(normal);
    vector3 spin = other.m_angularPhysics->m_velocity;
    // The direction in which the point moves when it turns around each axis
    vector3 xTurn = radii.x <= 0.0f ? CActor::m_ZeroVector : xAxis.Cross(arm - xAxis * arm.Dot(xAxis)) * (one / radii.x);
    vector3 yTurn = radii.y <= 0.0f ? CActor::m_ZeroVector : yAxis.Cross(arm - yAxis * arm.Dot(yAxis)) * (one / radii.y);
    vector3 zTurn = radii.z <= 0.0f ? CActor::m_ZeroVector : zAxis.Cross(arm - zAxis * arm.Dot(zAxis)) * (one / radii.z);
    vector3 along(xTurn.Dot(normal), yTurn.Dot(normal), zTurn.Dot(normal));
    vector3 lever(along.x * radii.x, along.y * radii.y, along.z * radii.z);
    float ratio = mass * (lever.x * lever.x / inertia.x + lever.y * lever.y / inertia.y + lever.z * lever.z / inertia.z);
    float spinSpeed = spin.x * lever.x + spin.y * lever.y + spin.z * lever.z;
    float newSpeed = (speed * (ratio - 1.0f) + 2.0f * spinSpeed) / (ratio + 1.0f);
    vector3 newSpin(mass * lever.x / inertia.x * (speed - newSpeed) + spin.x, mass * lever.y / inertia.y * (speed - newSpeed) + spin.y,
                    mass * lever.z / inertia.z * (speed - newSpeed) + spin.z);
    if (speed * spinSpeed <= 0.0f || Absolute(speed) >= Absolute(spinSpeed)) {
        if (mass != 1e30f && self.m_physics)
            self.m_physics->m_velocity += normal * (newSpeed * self.m_physics->m_elasticity - speed);
        if (inertia.x != 1e30f)
            other.m_angularPhysics->m_velocity.x = newSpin.x;
        if (inertia.y != 1e30f)
            other.m_angularPhysics->m_velocity.y = newSpin.y;
        if (inertia.z != 1e30f)
            other.m_angularPhysics->m_velocity.z = newSpin.z;
    } else if (Carrier(self) == &other && mass != 1e30f) {
        float time = _g_Game->m_timeStep;
        if (inertia.x != 1e30f)
            EditForce(*other.m_angularPhysics).x += self.m_level->m_properties.m_gravity.Dot(xTurn) * mass * radii.x * time;
        if (inertia.y != 1e30f)
            EditForce(*other.m_angularPhysics).y += self.m_level->m_properties.m_gravity.Dot(yTurn) * mass * radii.y * time;
        if (inertia.z != 1e30f)
            EditForce(*other.m_angularPhysics).z += self.m_level->m_properties.m_gravity.Dot(zTurn) * mass * radii.z * time;
    }
    result.m_isImmovable = mass >= 1e30f;
    return result;
}

