// Vexx (GJXP51) - CActor: everything in a level that has a place
// Range: .text 0x800BA1C4 - 0x800D6FF0
//
// The last constants are in actor_constants.cpp.
#pragma implementation "actor_class"
#include "game/actor_private.hpp"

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
extern "C" {
CActor::dynamic_cast_info_type m_dynamic_cast_info__6CActor = {0};  // the type information of CActor: it has no base class
int s_IsFirstReduce = 1;
int s_ReleasedAngularPhysics = 0;
int s_ReleasedDrawInfos = 0;
int _IsDoingBaseUpdate = 0;
}
extern "C" CAngularPhysics* s_pReserveAngularPhysics;
extern "C" CActorDrawInfo* s_pReserveDrawInfo;

// Deletes the parts that have only default values.
// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
void CActor::ReduceMemory() {
    if (m_motion.IsSet()) {
        static CActorMotion NoMotion;
        if (s_IsFirstReduce) {
            s_IsFirstReduce = 0;
            NoMotion.m_kind = 1;
        }
        if (!IsKind(*this, 32) && x_memcmp(m_motion.Get(), &NoMotion, sizeof(NoMotion)) == 0)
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
// The move of one push. Nothing reads it after it is written. The stack shows 16 bytes, of which only the vector is written. INFERRED
struct PushRecord {
    vector3 m_move;
    float m_unknown12;
};
struct UpdateCounters {
    char unknown0[24];
    int m_actors; // 24
};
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

// ---- Movement, hierarchy, regions and rendering

struct CVertexColor;
struct CBox {
    vector3 low, high;
    CBox() {}
    CBox(const float* s) {
        low.x = s[0] - s[3];
        low.y = s[1] - s[3];
        low.z = s[2] - s[3];
        high.x = s[0] + s[3];
        high.y = s[1] + s[3];
        high.z = s[2] + s[3];
    }
};
extern "C" {
int FindClosestSolidCollisionOnScale__6CLevelCFR10CCollisionPC6CActorRC7vector3(const CLevel*, CCollision&, const CActor*, const vector3&);
int FindClosestSolidCollision__6CLevelCFR10CCollisionRC6CActorRC7vector3(const CLevel*, CCollision&, const CActor&, const vector3&);
int FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(
    const CLevel*, CCollision&, const CActor*, int, const vector3&, const vector3&, float);
void HandleMoveCollision__6CLevelFR6CActorR6CActorR10CCollisionR18CCollisionResponse(CLevel*, CActor&, CActor&, CCollision&, CCollisionResponse&);
void Enclose__Q212Intersection4CBoxFRC6sphereRC7vector3(CBox*, const vector3& sphere, const vector3& move);
void ListCollidingActors__6CLevelCFR22CQuickVector_P6CActor_RCQ212Intersection4CBoxi(const CLevel*, CActorArray&, const CBox&, int mask);
int FindClosestSolidCollision__6CLevelCFR10CCollisionRC6CActorRC7vector3RC22CQuickVector_P6CActor_(const CLevel*, CCollision&, const CActor&, const vector3& move, const CActorArray&);  // first collision on the way
void HandleGhostCollisions__6CLevelFR6CActorRC7vector3RC22CQuickVector_P6CActor_PC6CActor(CLevel*, CActor*, const vector3& move, const CActorArray&, CActor* hit);
int FindClosestSolidCollisionOnTurn__6CLevelCFR10CCollisionR7vector3PC6CActorRC10quaternionRC22CQuickVector_P6CActor_(const CLevel*, CCollision&, vector3& move, const CActor*, const quaternion&, const CActorArray&);  // FindClosestSolidCollisionOnTurn
void ListActors__20CActorCollisionGridsCFR22CQuickVector_P6CActor_RC7vector3i(void* grid, CActorArray&, const vector3&, int);
void FindRegions__6CLevelCFR20CActorList_7CRegion_RC7vector3PC18CCollisionSubspacePC6CActor(CLevel*, ActorRefList&, const vector3&, CCollisionSubspace&, CActor*);
void DRAW_Triangles__FiPC7vector3PC5colorPC7vector2PC7vector3(int count, const vector3*, const CVertexColor* colors, const vector2*, const vector3*);

void DrawShadowAsMaterial__FiRC7vector3ff(int, const vector3&, float, float);
void DrawShadowAsMesh__FRC6CActorP9CGeometryRC7vector3PC10CCollisionff(const CActor&, CGeometry*, const vector3&, const CCollision*, float, float);
}
struct RenderStatistics { char field0[24]; int checks; };
extern "C" RenderStatistics ActorRenders__18DebugEventCounters;
struct RenderCounter { void Add(int) __asm__("sym_addCount"); int field0[5]; };
extern "C" RenderCounter SimpleShadowsRenderedCounter__13GameProfiling, SimpleShadowsCulledCounter__13GameProfiling;
struct RenderOptions { int field0[9]; int shadows; };
extern "C" RenderOptions Rendering__13DebugSettings;

static inline float Infinity() { return 1e30f; }
static inline vector3 RealInertia(const vector3* inertia) {
    vector3 result;
    result.x = inertia && inertia->x > 0.0f ? inertia->x : Infinity();
    result.y = inertia && inertia->y > 0.0f ? inertia->y : Infinity();
    result.z = inertia && inertia->z > 0.0f ? inertia->z : Infinity();
    return result;
}

// CActor::ResolveCollisionFromSpinningObject: `other` touches `this`, which turns.
CActor::SpinResult CActor::ResolveCollisionFromSpinningObject(CActor& self, CActor& other, const vector3& point, const vector3& normal, int) {
    const float one = 1.0f;
    SpinResult result;
    result.unknown0 = result.unknown4 = 0;
    vector3 axisX = self.XAxisInWorld();
    vector3 axisY = self.YAxisInWorld();
    vector3 axisZ = self.ZAxisInWorld();
    vector3 offset = point - PositionOf(self);
    vector3 local(offset.Dot(axisX), offset.Dot(axisY), offset.Dot(axisZ));
    vector3 radii(x_sqrt__Ff(local.y * local.y + local.z * local.z),
                  x_sqrt__Ff(local.x * local.x + local.z * local.z),
                  x_sqrt__Ff(local.x * local.x + local.y * local.y));
    float mass = Mass(other) == 0.0f ? Infinity() : Mass(other);
    vector3 inertia = RealInertia(&self.m_angularPhysics->m_inertia);
    float speed = Velocity(other).Dot(normal);
    vector3 spin = self.m_angularPhysics->m_velocity;
    // Direction in which the point moves when it turns around each axis.
    vector3 turnX = radii.x <= 0.0f ? CActor::m_ZeroVector : Cross(axisX, offset - axisX * offset.Dot(axisX)) * (one / radii.x);
    vector3 turnY = radii.y <= 0.0f ? CActor::m_ZeroVector : Cross(axisY, offset - axisY * offset.Dot(axisY)) * (one / radii.y);
    vector3 turnZ = radii.z <= 0.0f ? CActor::m_ZeroVector : Cross(axisZ, offset - axisZ * offset.Dot(axisZ)) * (one / radii.z);
    vector3 along(turnX.Dot(normal), turnY.Dot(normal), turnZ.Dot(normal));
    vector3 arm(along.x * radii.x, along.y * radii.y, along.z * radii.z);
    float surface = spin.Dot(arm);
    float ratio = mass * (arm.x * arm.x / inertia.x + arm.y * arm.y / inertia.y + arm.z * arm.z / inertia.z);
    float newSpeed = (speed * (ratio - 1.0f) + 2.0f * surface) / (ratio + 1.0f);
    float change = speed - newSpeed;
    vector3 newSpin(mass * arm.x / inertia.x * change + spin.x,
                    mass * arm.y / inertia.y * change + spin.y,
                    mass * arm.z / inertia.z * change + spin.z);
    if (speed * surface <= 0.0f || Abs(speed) >= Abs(surface)) {
        if (mass != Infinity() && other.m_physics)
            other.m_physics->m_velocity += normal * (newSpeed * other.m_physics->m_elasticity - speed);
        if (!HasPrivate(self, 4)) {
            if (inertia.x != Infinity()) self.m_angularPhysics->m_velocity.x = newSpin.x;
            if (inertia.y != Infinity()) self.m_angularPhysics->m_velocity.y = newSpin.y;
            if (inertia.z != Infinity()) self.m_angularPhysics->m_velocity.z = newSpin.z;
        }
    }
    result.m_isImmovable = 0;
    return result;
}

// CActor::BounceBack
// Returns what the physics returns, or -1 when this actor cannot be pushed (the callers in fn_80175a7c use the value).
// `factor` holds the friction of the material first and that of this actor later: retail keeps the two in one register (f0),
// apart from `friction` (f1). Same lever as Nudge__6CActorFR6CActorRC10CCollisioni.
float CActor::BounceBack(CActor& other, const CCollision& collision) {
    float result = -1.0f;
    if (m_physics && m_physics->m_inverseMass != 0.0f) {
        float friction;
        float factor;
        if (collision.m_material && (factor = collision.m_material->m_friction) >= 0.0f) friction = factor;
        else friction = Friction(other);
        factor = m_physics->m_friction;
        friction *= factor;
        float bounce = Elasticity(other) * m_physics->m_elasticity;
        result = m_physics->BounceBack(other.m_physics, collision.m_contact.m_normal, friction, bounce);
    }
    return result;
}

// CActor::HandleEntryByActor
void CActor::HandleEntryByActor(CActor& actor) {
    if (m_isActive) {
        HandleCause(11, &actor, 0);
        if (m_isActive && IsKind(actor, 8)) HandleCause(12, &actor, 0);
    }
    if (CheckedDamager(*this) && HasPublic(*this, 2) && CheckedDamager(*this)->DoesDamageTo(actor))
        NestedDamager(*this)->ApplyEntryDamage(*this, actor);
}

// CActor::UseStep
void CActor::UseStep(int use) {
    if (use && !CheckedStepper(*this)) Replace(EditSpecialties(*this)->m_stepper, new CGroundStepper);
    if (CheckedStepper(*this)) FindStepper(*this)->m_isUsed = use;
}

void CActor::UseGroundInfo(int use) {
    if (use) {
        if (!CheckedGroundInfo(*this)) Replace(EditSpecialties(*this)->m_groundInfo, new CGroundInfo);
        GroundInfo(*this)->m_isActive = 1;
    } else if (CheckedGroundInfo(*this)) FindGround(*this)->m_isActive = 0;
}

static inline int NormalizeHorizontal(vector3& v) {
    v.y = 0.0f;
    float length = v.x * v.x + v.z * v.z;
    int valid = length >= 1e-25f;
    if (valid) {
        float scale = x_1oversqrt__Ff(length);
        v.x *= scale;
        v.z *= scale;
    }
    return valid;
}

// CActor::HandleFailedStep
int CActor::HandleFailedStep(int tries, const CCollision& collision, vector3& move) {
    int again = 0;
    if (tries <= 2) {
        vector3 normal = collision.m_contact.m_normal;
        if (NormalizeHorizontal(normal)) {
            if (collision.m_contact.m_normal.Dot(move) <= 0.0f) {
                move.y = 0.0f;
                float along = move.Dot(normal);
                move += normal * (along * -0.01f - along);
                again = 1;
            } else Clear(move);
        } else Clear(move);
    } else Clear(move);
    return again;
}


// Collects the solid actors within `reach` of an actor.
static inline void CollectActors(const CActor& actor, CCollisionSubspace& space, float reach) {
    space.m_bounds.Set(PositionOf(actor), reach);
    const CLevel& level = *actor.m_level;
    int mask = actor.m_collidesWith | actor.m_onlyTouches;
    if (actor.m_settings & 32) mask |= 128;
    space.SetActors(level, mask);
}

void CActor::MoveWithStepping(CCollisionSubspace& space) {
    // INFERRED: a value that nothing reads. Retail copies the parameters and takes two addresses before the first test: a trace of a test that
    // left no instructions, as in MoveWithoutStepping. What was tested, and why, is a guess; a port can drop it.
    CGroundStepper* stepper = DirectStepper(*this);
    if (stepper) stepper = 0;
    const CGroundStepper* info = ActiveStepper(*this);
    if (!info) {
        MoveWithoutStepping(space);
        return;
    }
    vector3 up(0.0f, 0.0f, 0.0f);
    vector3 down(0.0f, 0.0f, 0.0f);
    float distance = m_movement.Length();
    up.y = info->m_up;
    down.y = -info->m_down;
    float reach = distance;
    reach += x_std::max(up.LengthSquared(), down.LengthSquared());
    if (m_motion.Get()) {
        reach += m_motion->m_wallHeight;
        if (Has(m_floatingPhysics) && m_floatingPhysics->m_buoyancy != 1.0f) reach += 0.3f;
    }
    if (ActorsOf(space).empty()) CollectActors(*this, space, m_radius + reach + 0.2f);
    vector3 start = PositionOf(*this);
    vector3 raised = start;
    CCollision collision;
    vector3 move = m_movement;
    Clear(m_movement);
    int climbs = 1;
    int walks = 1;
    int steps = 1;
    if (FindClosestSolidCollision__6CLevelCFR10CCollisionRC6CActorRC7vector3RC22CQuickVector_P6CActor_(m_level, collision, *this, move, ActorsOf(space))) {
        if (!HasPublic(*collision.m_target, 256) || collision.m_contact.m_fraction >= 0.95f) {
            CCollisionResponse response;
            HandleMoveCollision__6CLevelFR6CActorR6CActorR10CCollisionR18CCollisionResponse(
                m_level, *this, *collision.m_target, collision, response);
            if (collision.m_contact.m_fraction >= 0.001f) HandleGhostCollisions__6CLevelFR6CActorRC7vector3RC22CQuickVector_P6CActor_PC6CActor(m_level, this, move * collision.m_contact.m_fraction, ActorsOf(space), collision.m_target);
            MoveTo(*this, collision.SourcePosition());
            int again = HandleFailedStep(1, collision, move);
            if (IsSame(move, CActor::m_ZeroVector)) {
                climbs = 0;
                walks = 0;
            } else if (again) {
                climbs = 1;
                walks = 1;
            } else {
                steps = 0;
                walks = 0;
                m_movement = move;
                MoveWithoutStepping(space);
            }
        }
    } else {
        HandleGhostCollisions__6CLevelFR6CActorRC7vector3RC22CQuickVector_P6CActor_PC6CActor(m_level, this, move, ActorsOf(space), 0);
        climbs = 0;
        walks = 0;
        MoveTo(*this, PositionOf(*this) + move);
    }
    if (climbs) {
        up.y += move.y;
        move.y = 0.0f;
        float part = 0.98f;
        if (FindClosestSolidCollision__6CLevelCFR10CCollisionRC6CActorRC7vector3RC22CQuickVector_P6CActor_(m_level, collision, *this, up, ActorsOf(space))) part *= collision.m_contact.m_fraction;
        up *= part;
        raised += up;
        MoveTo(*this, raised);
    } else Clear(up);
    int again;
    int tries = 0;
    do {
        again = 0;
        if (walks) {
            vector3 ahead = move;
            float length = x_std::max(StrideOf(*info), distance);
            if (SetLength(ahead, length) && !(Abs(ahead.x) <= 0.0001f && Abs(ahead.z) <= 0.0001f)) {
                if (FindClosestSolidCollision__6CLevelCFR10CCollisionRC6CActorRC7vector3RC22CQuickVector_P6CActor_(m_level, collision, *this, ahead, ActorsOf(space))) {
                    MoveTo(*this, start);
                    ++tries;
                    if (collision.m_contact.m_fraction * length <= distance) {
                        CCollisionResponse response;
                        HandleMoveCollision__6CLevelFR6CActorR6CActorR10CCollisionR18CCollisionResponse(
                            m_level, *this, *collision.m_target, collision, response);
                    }
                    again = HandleFailedStep(tries, collision, move);
                    if (IsSame(move, CActor::m_ZeroVector)) again = 0;
                    else if (!again) {
                        steps = 0;
                        m_movement = move;
                        MoveWithoutStepping(space);
                    }
                } else {
                    MoveTo(*this, PositionOf(*this) + move);
                    HandleGhostCollisions__6CLevelFR6CActorRC7vector3RC22CQuickVector_P6CActor_PC6CActor(m_level, this, move, ActorsOf(space), 0);
                }
            }
        }
        if (steps && !again) {
            down -= up;
            if (FindClosestSolidCollision__6CLevelCFR10CCollisionRC6CActorRC7vector3RC22CQuickVector_P6CActor_(m_level, collision, *this, down, ActorsOf(space))) {
                if (HasPublic(*collision.m_target, 256)) {
                    CCollisionResponse response;
                    HandleMoveCollision__6CLevelFR6CActorR6CActorR10CCollisionR18CCollisionResponse(
                        m_level, *this, *collision.m_target, collision, response);
                    if (collision.m_contact.m_fraction >= 0.001f) HandleGhostCollisions__6CLevelFR6CActorRC7vector3RC22CQuickVector_P6CActor_PC6CActor(m_level, this, down * collision.m_contact.m_fraction, ActorsOf(space), collision.m_target);
                    MoveTo(*this, collision.SourcePosition());
                } else {
                    CCollisionResponse response;
                    ++tries;
                    HandleMoveCollision__6CLevelFR6CActorR6CActorR10CCollisionR18CCollisionResponse(
                        m_level, *this, *collision.m_target, collision, response);
                    if (collision.m_contact.m_fraction >= 0.001f) HandleGhostCollisions__6CLevelFR6CActorRC7vector3RC22CQuickVector_P6CActor_PC6CActor(m_level, this, move * collision.m_contact.m_fraction, ActorsOf(space), collision.m_target);
                    MoveTo(*this, start);
                    again = HandleFailedStep(tries, collision, move);
                    if (IsSame(move, CActor::m_ZeroVector)) again = 0;
                    else if (!again) {
                        steps = 0;
                        m_movement = move;
                        MoveWithoutStepping(space);
                    }
                }
            } else {
                down = up;
                Negate(down);
                HandleGhostCollisions__6CLevelFR6CActorRC7vector3RC22CQuickVector_P6CActor_PC6CActor(m_level, this, down, ActorsOf(space), 0);
                if (!unknown112) MoveTo(*this, PositionOf(*this) + down);
            }
        }
        if (again) MoveTo(*this, raised);
    } while (again);
}

static inline void Bounce(vector3& move, const vector3& normal, float elasticity) {
    float along = move.Dot(normal);
    move += normal * (along * elasticity - along);
}

void CActor::MoveWithoutStepping(CCollisionSubspace& space) {
    // INFERRED: a value that nothing reads. Retail copies `space` before `this` and takes the addresses of the movement and the place before the
    // first test: a trace of a test of something in `space` whose result left no instructions. What was tested, and why, is a guess; a port can drop it.
    CActor** first = space.m_actors.first;
    if (first) first = 0;
    if (ActorsOf(space).empty()) CollectActors(*this, space, m_radius + EditMovement(*this).Length() + 0.2f);
    CCollisionResponse response;
    vector3 move = m_movement;
    Clear(m_movement);
    vector3 target = PositionOf(*this) + move;
    vector3 lastNormal;
    int hits = 0;
    float lastFraction = 1.0f;
    CActor* items[100];
    CActorBuffer passed(items, 100);
    CCollision collision;
    while (response.m_isBlocked) {
        int moved = Move(move, collision, response, &space);
        if (moved) SetBlocked(response, 0);
        else if (unknown112) SetBlocked(response, 0);
        else if (IsHeld(*this)) SetBlocked(response, 0);
        else {
            ++hits;
            if (IsImmovable(*this)) {
                CActor* other = collision.m_target;
                if (ActorsOf(space).remove(other) > 0) {
                    passed.push_back(other);
                    SetBlocked(response, 1);
                } else SetBlocked(response, 0);
                if (HasMass(*other)) {
                    vector3 push = move;
                    push *= 1.0f - collision.m_contact.m_fraction;
                    CCollisionResponse otherResponse;
                    CCollision otherCollision;
                    other->m_privateSettings |= 0x80000;
                    if (!other->Move(push, otherCollision, otherResponse, 0))
                        other->GetShoved(push * (1.1f - otherCollision.m_contact.m_fraction), this, &collision.m_contact.m_normal);
                }
            } else if (HasVelocity(response)) move = VelocityOf(response);
            else {
                collision.GetBouncedMovement(move);
                const vector3& normal = collision.m_contact.m_normal;
                float elasticity = Elasticity(*this);
                Bounce(move, normal, elasticity);
            }
            UseTry(response);
            if (collision.m_contact.m_fraction <= 0.001f && lastFraction <= 0.001f) {
                const vector3& normal = collision.m_contact.m_normal;
                // INFERRED: a value that nothing reads. Retail loads the 0.01 in a block before the sum, a trace of a test at this place that left no
                // instructions (the PS2 build calls CContact::Normal() here). The name and the test are guesses; a port can drop it.
                float nudge = 0.01f;
                if (hits) nudge = 0.0f;
                vector3 away = lastNormal + normal;
                if (SetLength(away, 0.01f)) move += away;
            }
            lastNormal = collision.m_contact.m_normal;
            lastFraction = collision.m_contact.m_fraction;
        }
    }
    if (IsImmovable(*this) && hits > 0) {
        if (!unknown112) MoveTo(*this, target);
        for (CActor** it = passed.begin(); it != passed.end(); ++it) ActorsOf(space).push_back(*it);
    }
}

void CActor::Move(CCollisionSubspace& space) {
    if (DirectStepper(*this)) MoveWithStepping(space);
    else if (!IsSolid(*this)) {
        MoveTo(*this, PositionOf(*this) + m_movement);
        Clear(m_movement);
    } else MoveWithoutStepping(space);
}

// 0x800C4654 (2408 bytes)
int CActor::Move(const vector3& move, CCollision& collision, CCollisionResponse& response, CCollisionSubspace* space) {
    // INFERRED: a loop that never runs, as in Scale. What stood there is a guess; a port can drop it.
    for (float wait = 0.0f; wait != 0.0f; wait = 0.0f) { }
    int hit = 0;
    static int RecursionCount = 0;
    if (RecursionCount > 5) {
        response.m_isBlocked = 0;
        return 1;
    }
    vector3 step = move;
    float shortest = _g_Game->m_timeStep * 0.06f;
    int zeros = 0;
    if (Abs(step.x) < shortest) {
        step.x = 0.0f;
        ++zeros;
    }
    if (Abs(step.y) < shortest) {
        step.y = 0.0f;
        ++zeros;
    }
    if (Abs(step.z) < shortest) {
        step.z = 0.0f;
        ++zeros;
    }
    if (zeros > 2) return 1;
    if (!IsSolid(*this)) {
        MoveTo(*this, PositionOf(*this) + move);
        return 1;
    }
    vector3 start = PositionOf(*this);
    ++RecursionCount;
    CActor* passengers[20];
    int passengerCount = 0;
    for (CActor* it = FirstPassenger(*this); it; it = NextPassenger(*it)) {
        if (passengerCount < 20 && IsSolid(*it)) {
            it->SetCollides(0);
            passengers[passengerCount++] = it;
        }
    }
    CActor* linked[20];
    int linkedCount = 0;
    if (Has(m_connections) && !m_connections->m_drivenParts.IsEmpty()) {
        CMachineConnection** end = Last(m_connections->m_drivenParts);
        for (CMachineConnection** it = First(m_connections->m_drivenParts); it != end; ++it) {
            CActor* actor = (*it)->m_actor.Get();
            if (actor && linkedCount < 20 && IsSolid(*actor)) {
                actor->SetCollides(0);
                linked[linkedCount++] = actor;
            }
        }
    }
    CActor* items[1000];
    CActorBuffer nearby(items, 1000);
    if (!space) {
        CBox box;
        Enclose__Q212Intersection4CBoxFRC6sphereRC7vector3(&box, m_position, step);
        const CLevel* level = m_level;
        int mask = m_collidesWith | m_onlyTouches;
        if (m_settings & 32) mask |= 128;
        ListCollidingActors__6CLevelCFR22CQuickVector_P6CActor_RCQ212Intersection4CBoxi(level, nearby, box, mask);
    }
    CActorArray* actors;
    if (space) actors = &ActorsOf(*space);
    else actors = &nearby;
    hit = FindClosestSolidCollision__6CLevelCFR10CCollisionRC6CActorRC7vector3RC22CQuickVector_P6CActor_(m_level, collision, *this, step, *actors);
    {
        vector3 before = PositionOf(*this);
        if (!hit) {
            if (m_physics) m_physics->m_force = CActor::m_ZeroVector;
            HandleGhostCollisions__6CLevelFR6CActorRC7vector3RC22CQuickVector_P6CActor_PC6CActor(m_level, this, step, *actors, 0);
            if (!unknown112 && IsSame(before, PositionOf(*this))) MoveTo(*this, PositionOf(*this) + step);
            if (_IsDoingBaseUpdate) Clear(s_update.m_gravityStep);
        } else {
            hit = 1;
            if (_IsDoingBaseUpdate) {
                const vector3& normal = collision.m_contact.m_normal;
            float along = s_update.m_gravityStep.Dot(normal);
                EditVelocity(*this) -= normal * (along * (1.0f - collision.m_contact.m_fraction));
            }
            step *= collision.m_contact.m_fraction;
            HandleMoveCollision__6CLevelFR6CActorR6CActorR10CCollisionR18CCollisionResponse(
                m_level, *this, *collision.m_target, collision, response);
            if (collision.m_contact.m_fraction > 0.0f) {
                if (collision.m_contact.m_fraction >= 0.001f || HasPrivate(*this, 0x8000)) HandleGhostCollisions__6CLevelFR6CActorRC7vector3RC22CQuickVector_P6CActor_PC6CActor(m_level, this, step, *actors, collision.m_target);
                if (!unknown112 && IsSame(before, PositionOf(*this))) MoveTo(*this, collision.SourcePosition());
            }
        }
    }
    if (m_settings & 32) CheckForSpecialRegionConsiderations(start, actors->first, actors->last);
    vector3 moved = PositionOf(*this) - start;
    if (passengerCount > 0) {
        int collides = IsSolid(*this);
        SetCollides(0);
        for (int i = 0; i < passengerCount; ++i) {
            CActor* passenger = passengers[i];
            passenger->SetCollides(1);
            if (!HasPublic(*this, 0x400000)) {
                CCollisionResponse passengerResponse;
                CCollision passengerCollision;
                if (!passenger->Move(moved, passengerCollision, passengerResponse, 0)) {
                    float length = passengerCollision.LeftOverMovement().Length();
                    vector3 slide = passengerCollision.UnitTangent();
                    slide *= length;
                    passenger->m_movement += slide;
                }
            }
        }
        SetCollides(collides);
    }
    for (int i = 0; i < linkedCount; ++i) linked[i]->SetCollides(1);
    --RecursionCount;
    return !hit;
}

// INFERRED: three constants that nothing reads (0x802677AC), between the constants of CActor::Move and of CActor::GetShoved. They are the
// constants of GetShoved once more, in the same order: the trace of a function that stood here, used the same three numbers and whose
// code the original linker removed. Which function it was is not known (the PS2 build has CContact::Fraction() at this place); a port can drop them.
extern "C" const float lbl_802677AC[3] = { 0.0f, 1e30f, 0.01f };

// CActor::Move(const vector3&, CCollisionSubspace*, int)
static inline int MoveSimply(CActor& actor, const vector3& move, CCollisionSubspace* space, int flags) {
    CCollision collision;
    CCollisionResponse response;
    response.m_flags = flags;
    return actor.Move(move, collision, response, space);
}

void CActor::GetShoved(const vector3& shove, CActor* by, const vector3* normal) {
    if (!IsHeld(*this) && HasMass(*this)) {
        m_privateSettings |= 0x4000;
        m_shovedBy.Link(by);
        float along = shove.Dot(m_shove);
        m_shove += shove;
        if (normal) m_shove -= *normal * 0.01f;
        if (along < 0.0f && m_settings & 4096) {
            if (by) {
                if (!(by->m_settings & 2048)) return;
                by->HandleCrushingOther(*this);
            }
            HandleBeingCrushed(by);
        } else {
            if (MoveSimply(*this, m_shove, 0, 1))
                Clear(m_shove);
        }
    }
}

// INFERRED: a turn that goes on from `a` through `b`; the game calls it with a part of a turn as `amount`.
static inline quaternion Blend(const quaternion& from, const quaternion& to, float amount) {
    quaternion result;
    quaternion a = from;
    quaternion b = to;
    if (Dot(a, b) <= 0.0f) Negate(b);
    result.x = amount * (b.x - a.x) + b.x;
    result.y = amount * (b.y - a.y) + b.y;
    result.z = amount * (b.z - a.z) + b.z;
    result.w = amount * (b.w - a.w) + b.w;
    SetLengthTo1(result);
    return result;
}
static inline float AngleBetween(const vector3& a, const vector3& b) {
    float lengths = a.Length() * b.Length();
    if (lengths == 0.0f) return 0.0f;
    float cosine = a.Dot(b) / lengths;
    if (cosine > 1.0f) cosine = 1.0f;
    else if (cosine < -1.0f) cosine = -1.0f;
    return x_acos__Ff(cosine);
}
static inline bool HasValue(const void* p) { return p != 0; }
// 0x800C5214 (6652 bytes)
int CActor::Turn(const quaternion* target, const radian3* angles, CCollisionSubspace* space, int flags, CCollision* result, int* active) {
    static int RecursionCount = 0;
    int hit = 0;
    if (CanTurn(*this)) {
        if (!IsSolid(*this)) {
            if (target) ::SetRotation(*this, *target);
            else if (angles) AddRotation(*this, *angles);
        } else {
            int byQuaternion = HasValue(target);
            if (!byQuaternion && angles->x == 0.0f && angles->y == 0.0f && angles->z == 0.0f) return 1;
            quaternion from;
            if (byQuaternion) from = QuaternionOf(m_rotation);
            else from = quaternion(AnglesOf(m_rotation));
            quaternion inverse = from;
            inverse.w = -inverse.w;
            vector3 probe(10.0f, 0.0f, 10.0f);
            vector3 local = LocalDirection(probe);
            if (active) *active = 0;
            if (RecursionCount > 5) {
                if (active) *active = 0;
                return 1;
            }
            ++RecursionCount;
            RefreshMatrices(*this);
            matrix4 before = m_worldToObject;
            CActor* passengers[20];
            int count = 0;
            for (CActor* it = FirstPassenger(*this); it; it = NextPassenger(*it)) {
                if (count < 20 && IsSolid(*it)) {
                    it->SetCollides(0);
                    passengers[count++] = it;
                }
            }
            if (HasPrivate(*this, 4)) {
                if (byQuaternion) ::SetRotation(*this, *target);
                else {
                    radian3 now = AnglesOf(m_rotation);
                    now.x = x_ModAngle__Ff(now.x + angles->x);
                    now.y = x_ModAngle__Ff(now.y + angles->y);
                    now.z = x_ModAngle__Ff(now.z + angles->z);
                    ::SetRotation(*this, now);
                }
            } else {
                quaternion turn;
                if (byQuaternion) turn = inverse * *target;
                else ::SetTurn(turn, *angles);
                quaternion whole = turn;
                vector3 move;
                CActorBuffer nearby;
                CCollision collision;
                quaternion part;
                CActor* items[1000];
                nearby.Attach(items, 1000);
                CActorArray* actors = &nearby;
                if (!space) {
                    CBox box(&m_position.x);
                    const CLevel* level = m_level;
                    int mask = m_collidesWith | m_onlyTouches;
                    if (m_settings & 32) mask |= 128;
                    ListCollidingActors__6CLevelCFR22CQuickVector_P6CActor_RCQ212Intersection4CBoxi(level, *actors, box, mask);
                } else actors = &ActorsOf(*space);
                CActorBuffer removed;
                CActor* removedItems[100];
                removed.Attach(removedItems, 100);
                int tries = 0;
                int again;
                float fraction;
                do {
                    hit = FindClosestSolidCollisionOnTurn__6CLevelCFR10CCollisionR7vector3PC6CActorRC10quaternionRC22CQuickVector_P6CActor_(m_level, collision, move, this, turn, *actors);
                    again = 0;
                    if (hit) {
                        move *= collision.m_contact.m_fraction;
                        fraction = collision.m_contact.m_fraction;
                        ++tries;
                        hit = 1;
                        quaternion none;
                        ::Identity(none);
                        part = Blend(none, turn, fraction);
                        CCollisionResponse response;
                        response.m_flags = flags;
                        HandleMoveCollision__6CLevelFR6CActorR6CActorR10CCollisionR18CCollisionResponse(
                            m_level, *this, *collision.m_target, collision, response);
                        if (result) *result = collision;
                        if (active) *active = response.m_isBlocked;
                        if (IsImmovable(*this)) {
                            CActor* other = collision.m_target;
                            if (actors->remove(other) > 0) {
                                again = 1;
                                removed.push_back(other);
                            }
                            if (HasMass(*other)) {
                                CCollisionResponse response;
                                CCollision otherCollision;
                                quaternion rest = Blend(none, turn, 1.0f - collision.m_contact.m_fraction);
                                vector3 where = UnscaledLocalPosition(PositionOf(*other));
                                vector3 place = UnscaledWorldPosition(rest * where);
                                vector3 push = place - PositionOf(*other);
                                other->m_privateSettings |= 0x80000;
                                other->Move(push, otherCollision, response, 0);
                                MoveTo(*other, place);
                            }
                        } else if (flags) {
                            vector3 left;
                            collision.GetLeftOverMovement(left);
                            left += collision.Normal() * 0.1f;
                            collision.m_target->GetShoved(left, this, &collision.Normal());
                        }
                    } else {
                        fraction = 1.0f;
                        if (Has(m_angularPhysics)) Clear(m_angularPhysics->m_force);
                        part = turn;
                    }
                } while (again && tries <= 3);
                if (IsImmovable(*this) && tries > 0) {
                    part = whole;
                    for (CActor** it = removed.begin(); it != removed.end(); ++it) actors->push_back(*it);
                }
                if (byQuaternion) {
                    quaternion now = part * QuaternionOf(m_rotation);
                    SetLengthTo1(now);
                    ::SetRotation(*this, now);
                } else {
                    radian3 now = AnglesOf(m_rotation);
                    now.x = x_ModAngle__Ff(now.x + fraction * angles->x);
                    now.y = x_ModAngle__Ff(now.y + fraction * angles->y);
                    now.z = x_ModAngle__Ff(now.z + fraction * angles->z);
                    ::SetRotation(*this, now);
                }
            }
            if (count > 0) {
                int collides = IsSolid(*this);
                SetCollides(0);
                vector3 now = WorldDirection(local);
                now.y = 0.0f;
                float angle = AngleBetween(probe, now);
                vector3 side = Cross(probe, CLevel::YAxis());
                if (side.Dot(now) > 0.0f) angle = -angle;
                for (int i = 0; i < count; ++i) {
                    CActor* passenger = passengers[i];
                    passenger->SetCollides(1);
                    if (!HasPublic(*this, 0x400000)) {
                        vector3 move = WorldPosition(before * PositionOf(*passenger)) - PositionOf(*passenger);
                        CCollisionResponse response;
                        CCollision collision;
                        if (!passenger->Move(move, collision, response, 0)) {
                            float length = collision.LeftOverMovement().Length();
                            vector3 slide = collision.UnitTangent();
                            slide *= length;
                            passenger->m_movement += slide;
                        }
                        radian3 facing = AnglesOf(passenger->m_rotation);
                        facing.y = x_ModAngle__Ff(facing.y + angle);
                        ::SetRotation(*passenger, facing);
                    }
                }
                SetCollides(collides);
            }
            --RecursionCount;
        }
    }
    return !hit;
}

int CActor::Scale(const vector3& scale, int flags, CCollision* result) {
    // INFERRED: a loop that never runs. Retail shows two traces of code that left no instructions here: it loads the counter only after all
    // parameters are copied, and the constant 0.0 comes first among the constants of this function (0x802677E0), before the 0.01 that
    // the code reads first. A loop on a float that starts at 0 gives both (the PS2 build has the first-time setup of the counter here).
    // What stood there is a guess; a port can drop it.
    for (float wait = 0.0f; wait != 0.0f; wait = 0.0f) { }
    static int _RecursionCount = 0;
    if (_RecursionCount > 5) return 1;
    if (!IsSolid(*this)) {
        ScaleTo(*this, scale);
        return 1;
    }
    ++_RecursionCount;
    int count = 0;
    CActor* passengers[20];
    vector3 places[20];
    for (CActor* actor = FirstPassenger(*this); actor; actor = NextPassenger(*actor)) {
        if (count < 20 && IsSolid(*actor)) {
            actor->SetCollides(0);
            passengers[count] = actor;
            places[count] = LocalPosition(actor->m_position);
            ++count;
        }
    }
    int hit;
    const vector3& size = ScaleOf(*this);
    vector3 factor(scale.x / size.x, scale.y / size.y, scale.z / size.z);
    {
        CCollision collision;
        hit = FindClosestSolidCollisionOnScale__6CLevelCFR10CCollisionPC6CActorRC7vector3(m_level, collision, this, factor);
        if (hit) {
            hit = 1;
            factor *= collision.m_contact.m_fraction;
            ScaleTo(*this, factor.x * size.x, factor.y * size.y, factor.z * size.z);
            Clear(collision.SetMovement());
            CCollisionResponse response;
            response.m_flags = flags;
            HandleMoveCollision__6CLevelFR6CActorR6CActorR10CCollisionR18CCollisionResponse(m_level, *this, *collision.m_target, collision, response);
            if (result) *result = collision;
        } else ScaleTo(*this, scale);
        HandleScaleCollisions(factor, flags, collision.m_target);
    }
    if (count > 0) {
        int collidable = IsSolid(*this);
        SetCollides(0);
        for (int i = 0; i < count; ++i) {
            CActor* actor = passengers[i];
            actor->SetCollides(1);
            vector3 target = WorldPosition(places[i]);
            vector3 move = target - PositionOf(*actor);
            CCollisionResponse response;
            CCollision other;
            actor->Move(move, other, response, 0);
        }
        SetCollides(collidable);
    }
    --_RecursionCount;
    return hit == 0;
}


void CActor::CheckForSpecialRegionConsiderations(const vector3& destination, const CActor* const* first, const CActor* const* last) {
    if (m_settings & 32 && Has(m_floatingPhysics) && unknown105 & 32 && m_floatingPhysics->m_buoyancy != 1.0f && HasMass(*this)
        && m_floatingPhysics->m_density != 0.0f
        && (m_floatingPhysics->m_jumpSpeed == 0.0f || Velocity(*this).LengthSquared() <= m_floatingPhysics->m_jumpSpeed * m_floatingPhysics->m_jumpSpeed)
        && destination.y < PositionOf(*this).y) {
        int inside = 0;
        if (first) {
            for (const CActor* const* it = first; !inside && it != last; ++it) {
                const CActor* region = *it;
                if (IsKind(*region, 128) && region->m_isOn && Density(*region) > 0.0f)
                    inside = static_cast<const CRegion*>(region)->ContainsPoint(PositionOf(*this));
            }
        }
        if (!inside) {
            EditVelocity(*this).y *= m_floatingPhysics->m_buoyancy;
            float limit = m_floatingPhysics->m_jumpSpeed;
            if (limit == 0.0f) limit = m_floatingPhysics->m_buoyancy * 0.5f;
            if (Abs(Velocity(*this).y) <= limit) {
                vector3 old = PositionOf(*this);
                vector3 move = old - destination;
                vector3 point = old;
                point.y -= (point.y - destination.y) * 0.75f;
                int found = 0;
                const ActorRefList* regions = RegionsOf(*this);
                if (regions) {
                    for (RegionListIterator it = FirstRegion(*regions); !found && it != EndOfRegions(*regions); ++it) {
                        CActor* region = sym_regionActor(it);
                        if (region && Density(*region) > 0.0f && static_cast<const CRegion*>(region)->ContainsPoint(point)) found = 1;
                    }
                }
                CCollision collision;
                int inWater = found;  // retail tests a copy
                if (inWater) {
                    MoveTo(*this, destination);
                    if (FindClosestSolidCollision__6CLevelCFR10CCollisionRC6CActorRC7vector3(m_level, collision, *this, move))
                        MoveTo(*this, destination + move * collision.m_contact.m_fraction);
                    else MoveTo(*this, point);
                } else {
                    MoveTo(*this, destination);
                    point.y = destination.y;
                    move = point - destination;
                    if (FindClosestSolidCollision__6CLevelCFR10CCollisionRC6CActorRC7vector3(m_level, collision, *this, move))
                        MoveTo(*this, destination + move * collision.m_contact.m_fraction);
                    else MoveTo(*this, point);
                }
            }
        }
    }
}

// EstimateDepth: how deep a point is in the water
float EstimateDepth(const vector3& point, const CActor* const* first, const CActor* const* last) {
    float depth = 0.0f;
    if (first) {
        const CActor* upper = 0;
        const CActor* lower = 0;
        vector3 above = point;
        above.y += 0.3f;
        for (const CActor* const* it = first; !upper && it != last; ++it) {
            const CActor* region = *it;
            if (IsKind(*region, 128) && region->m_isOn && Density(*region) > 0.0f) {
                if (!upper && static_cast<const CRegion*>(region)->ContainsPoint(above)) upper = region;
                if (!lower && static_cast<const CRegion*>(region)->ContainsPoint(point)) lower = region;
            }
            if (upper) depth = 0.3f;
            else if (!lower) depth = 0.0f;
            else {
                float high = 0.3f - 0.01f;
                float low = 0.01f;
                vector3 test = point;
                int tries = 5;
                do {
                    depth = (high + low) * 0.5f;
                    test.y = point.y + depth;
                    if (static_cast<const CRegion*>(lower)->ContainsPoint(test)) low = depth + 0.01f;
                    else high = depth - 0.01f;
                } while (--tries > 0 && low < high);
            }
        }
    }
    return depth;
}

// CActor::CheckRegions
void CActor::CheckRegions(CCollisionSubspace& space) {
    vector3 position = m_position;
    int outside = 0;
    if (ActorsOf(space).last <= ActorsOf(space).first || position.x < space.m_bounds.m_low.x || position.x > space.m_bounds.m_high.x || position.z < space.m_bounds.m_low.z
        || position.z > space.m_bounds.m_high.z || position.y < space.m_bounds.m_low.y || position.y > space.m_bounds.m_high.y)
        outside = 1;
    CActor* added[40];
    CActor* removed[40];
    int addedCount = 0;
    int removedCount = 0;
    EditAssociates(*this);
    int wasInWater = (unknown105 & 32) != 0;
    unknown105 &= ~48;
    ActorRefList& regions = m_associates->m_regions;
    if (RegionCount(*this) > 0) {
        for (RegionListIterator it = FirstRegion(regions); it != EndOfRegions(regions); ++it) removed[removedCount++] = Actor__20CActorList_7CRegion_FRCQ35x_std66list_17safe_ptr_6CActor__Q25x_std30allocator_17safe_ptr_6CActor___8iterator(it);
    }
    regions.clear();
    if (outside) {
        ActorsOf(space).clear();
        ListActors__20CActorCollisionGridsCFR22CQuickVector_P6CActor_RC7vector3i(m_level->m_collisionGrids, ActorsOf(space), position, 128);
    }
    FindRegions__6CLevelCFR20CActorList_7CRegion_RC7vector3PC18CCollisionSubspacePC6CActor(m_level, regions, m_position, space, this);
    int inWater = 0;
    for (RegionListIterator it = FirstRegion(regions); it != EndOfRegions(regions); ++it) {
        CActor* region = Actor__20CActorList_7CRegion_FRCQ35x_std66list_17safe_ptr_6CActor__Q25x_std30allocator_17safe_ptr_6CActor___8iterator(it);
        int known = 0;
        for (int i = 0; i < removedCount; ++i) {
            if (region == removed[i]) {
                known = 1;
                removed[i] = removed[removedCount - 1];
                --removedCount;
            }
            if (Density(*region) > 0.0f) inWater = 1;
        }
        if (!known) added[addedCount++] = region;
    }
    if (inWater) unknown105 |= 32;
    if (Has(m_floatingPhysics)) {
        if (inWater) {
            unknown105 |= 32;
            float depth = m_floatingPhysics->m_buoyancy != 1.0f ? EstimateDepth(position, ActorsOf(space).first, ActorsOf(space).last) : 0.0f;
            m_floatingPhysics->m_depth = depth;
            if (depth > 0.0f && depth <= 0.12f) unknown105 |= 16;
        } else m_floatingPhysics->m_depth = 0.0f;
    }
    if (inWater && !wasInWater && Has(m_floatingPhysics)) EditVelocity(*this).y *= m_floatingPhysics->m_splash;
    for (int i = 0; i < removedCount; ++i) {
        CActor* region = removed[i];
        if (region) {
            HandleExitFromRegion(static_cast<CRegion&>(*region));
            region->HandleExitByActor(*this);
        }
    }
    for (int i = 0; i < addedCount; ++i) {
        CActor* region = added[i];
        HandleEntryIntoRegion(static_cast<CRegion&>(*region));
        region->HandleEntryByActor(*this);
    }
}

// CActor::UpdateChildren
void CActor::UpdateChildren(float dt) {
    for (CActorSiblings::iterator it = m_children.begin(); m_isActive && it != m_children.end(); it.m_actor = static_cast<CActorSiblingLinks*>(it.m_actor)->m_next)
        if (IsLive(*it.m_actor)) it.m_actor->Update(dt);
}

void CActor::SuppressParticles(int suppress) {
    if (m_particlesAreSuppressed != suppress) {
        if (suppress) {
            for (ParticlePlace it = firstParticle(&m_followingParticles); it != lastParticle(&m_followingParticles); ++it) (*it).m_emitter->SetRenderDisabled(1);
            m_particlesAreSuppressed = 1;
        } else if (IsShown(*this) && m_isActive) {
            for (ParticlePlace it = firstParticle(&m_followingParticles); it != lastParticle(&m_followingParticles); ++it) (*it).m_emitter->SetRenderDisabled(0);
            m_particlesAreSuppressed = 0;
        }
    }
}

static inline float Distance(const vector3& a, const vector3& b) {
    vector3 offset(a.x - b.x, a.y - b.y, a.z - b.z);
    return offset.Length();
}

// CActor::Render
void CActor::Render() {
    CGame* game = _g_Game;
    CMesh* geometry = DirectMesh(*this);
    CActor* camera = reinterpret_cast<CActor*>(m_level->m_renderCamera);
    // Two separate early returns with the same tail: the compiler joins the tails after the second scheduling pass, and that decides the order
    // of the loads before the Render call (see the playbook, "tail joined after sched2").
    if (!geometry) {
        if (!IsEmpty(m_children)) RenderChildren();
        return;
    }
    if (!camera) {
        ++ActorRenders__18DebugEventCounters.checks;
        RefreshMatrices(*this);
        matrix4 buffer;
        const matrix4& matrix = RenderMatrix(buffer);
        geometry->Render(matrix, unknown464);
        if (!IsEmpty(m_children)) RenderChildren();
        return;
    }
    float distance = Distance(m_position, camera->m_position);
    int hasMaterials = 0;
    int renderFlags = 0;
    int oldFlags = 0;
    float alpha = 1.0f;
    float oldAlpha = 0.0f;
    int hasAlpha = 0;
    if (m_drawInfo.IsSet()) {
        alpha = m_drawInfo->m_alpha;
        if (alpha != 1.0f) {
            oldAlpha = game->m_alpha;
            hasAlpha = 1;
        }
        renderFlags = m_drawInfo->m_renderFlags;
        if (renderFlags) oldFlags = game->m_renderFlags;
        if (m_drawInfo->m_materialChanges && !m_drawInfo->m_materialChanges->empty()) hasMaterials = 1;
    }
    if (!HasPrivate(*this, 8192) && !(distance <= m_normalDrawDistance)) {
        oldAlpha = game->m_alpha;
        hasAlpha = 1;
        alpha *= (m_maximumDrawDistance - distance) / (m_maximumDrawDistance - m_normalDrawDistance);
    }
    if (hasAlpha && alpha < 0.00390625f) return;
    ++ActorRenders__18DebugEventCounters.checks;
    RefreshMatrices(*this);
    if (renderFlags) {
        int flags = 0;
        if (renderFlags & 1) flags |= 0x5000000;
        if (renderFlags & 2) flags |= 0x50000;
        else flags |= 0x30000;
        game->SetGlobalRenderFlags(flags);
    }
    if (hasAlpha) game->SetAlpha(alpha * oldAlpha);
    geometry->unknown12 = distance;
    if (hasMaterials) {
        CMaterialChanges* changes = m_drawInfo->m_materialChanges;
        for (CMaterialChange* it = changes->first; it != changes->last; ++it) geometry->SetMaterialVisibility(it->index, it->value);
    }
    {
        matrix4 buffer;
        const matrix4& matrix = RenderMatrix(buffer);
        geometry->Render(matrix, unknown464);
    }
    if (hasMaterials) {
        CMaterialChanges* changes = m_drawInfo->m_materialChanges;
        for (CMaterialChange* it = changes->first; it != changes->last; ++it) geometry->SetMaterialVisibility(it->index, 1.0f);
    }
    if (renderFlags) game->SetGlobalRenderFlags(oldFlags);
    if (hasAlpha) game->SetAlpha(oldAlpha);
    if (ShadowOf(*this) && HasPrivate(*this, 16) && !HasPublic(*this, 0x10000) && HasPublic(*this, 0x200000) && Rendering__13DebugSettings.shadows) {
        int drawn = 0;
        if (distance <= _g_Game->m_settings->unknown52.high && camera->IsFacing2D(m_position)) {
            RenderShadow(distance);
            drawn = 1;
        }
        SimpleShadowsRenderedCounter__13GameProfiling.Add(drawn);
        SimpleShadowsCulledCounter__13GameProfiling.Add(!drawn);
    }
    if (!IsEmpty(m_children)) RenderChildren();
}

struct CVertexColor {
    unsigned char r, g, b, a;
    CVertexColor(int r_, int g_, int b_, int a_) {
        a = a_;
        r = r_;
        g = g_;
        b = b_;
    }
};

// DrawShadowAsMaterial
void DrawShadowAsMaterial__FiRC7vector3ff(int material, const vector3& position, float width, float length) {
    float x = width * 0.5f;
    float z = length * 0.5f;
    vector3 points[6];
    vector2 places[6];
    CVertexColor white(255, 255, 255, 255);
    CVertexColor colors[6] = {white, white, white, white, white, white};
    vector3 up(0.0f, 1.0f, 0.0f);
    vector3 normals[6] = {up, up, up, up, up, up};
    points[2] = vector3(position.x - x, position.y, position.z - z);
    places[2] = vector2(0.0f, 0.0f);
    points[1] = vector3(position.x + x, position.y, position.z - z);
    places[1] = vector2(1.0f, 0.0f);
    points[0] = vector3(position.x + x, position.y, position.z + z);
    places[0] = vector2(1.0f, 1.0f);
    points[5] = vector3(position.x - x, position.y, position.z - z);
    places[5] = vector2(0.0f, 0.0f);
    points[4] = vector3(position.x + x, position.y, position.z + z);
    places[4] = vector2(1.0f, 1.0f);
    points[3] = vector3(position.x - x, position.y, position.z + z);
    places[3] = vector2(0.0f, 1.0f);
    _g_pMaterialManager->ActivateMaterial(material, 0, 0.0f, 0);
    DRAW_Triangles__FiPC7vector3PC5colorPC7vector2PC7vector3(6, points, colors, places, normals);
}

static inline float Clamp(float value, float low, float high) {
    if (value <= low) return low;
    if (value >= high) return high;
    return value;
}

// DrawShadowAsMesh
void DrawShadowAsMesh__FRC6CActorP9CGeometryRC7vector3PC10CCollisionff(const CActor& actor, CGeometry* mesh, const vector3& position, const CCollision* collision, float width, float length) {
    matrix4 matrix;
    matrix.Identity();
    ScaleColumns(matrix, vector3(width, 1.0f, length));
    if (collision) {
        const vector3& normal = collision->m_contact.m_normal;
        float flat = x_sqrt__Ff(normal.x * normal.x + normal.z * normal.z);
        float pitch = -x_atan2__Fff(normal.y, flat);
        float yaw = x_atan2__Fff(normal.x, normal.z);
        matrix4 rotation;
        SetAngles(rotation, radian3(Clamp(pitch + 1.5707964f, -0.7853982f, 0.7853982f), yaw, 0.0f));
        PreMultiply(matrix, rotation);
    }
    matrix.SetTranslation(position);
    mesh->Render(&matrix, actor.unknown464);
}

// CActor::RenderShadow
void CActor::RenderShadow(float distance) {
    CGame* game = _g_Game;
    CActorShadow* shadow = ShadowOf(*this);
    CCollision collision;
    if (FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(
            m_level, collision, this, 258, m_position, vector3(0.0f, -shadow->m_height, 0.0f), 0.0f)) {
        vector3 point = collision.SourcePosition();
        point.y += 0.02f;
        float scale = x_std::max(collision.m_contact.m_fraction * (shadow->m_strength - 1.0f) + 1.0f, 0.0f);
        float length = shadow->m_width * scale * m_scale.x;
        float width = shadow->m_length * scale * m_scale.z;
        CGeometry* mesh = game->ShadowMesh(0);
        if (mesh) {
            float alpha = game->m_alpha;
            int faded = 0;
            const CGameSettings* settings = game->m_settings;
            if (distance > settings->unknown52.low && settings->unknown52.low < settings->unknown52.high) {
                faded = 1;
                game->SetAlpha(1.0f - (distance - settings->unknown52.low) / (settings->unknown52.high - settings->unknown52.low));
            }
            DrawShadowAsMesh__FRC6CActorP9CGeometryRC7vector3PC10CCollisionff(*this, mesh, point, &collision, length, width);
            if (faded) game->SetAlpha(alpha);
        } else {
            int material = game->ShadowMaterial(0);
            if (material >= 0) DrawShadowAsMaterial__FiRC7vector3ff(material, point, length, width);
            else game->LogWarning("WARNING: Actor '%s' was told to render with a shadow.  There aren't any shadow meshes or shadow materials\n", m_name.c_str());
        }
    }
}

// CActor::RenderMatrix
const matrix4& CActor::RenderMatrix(matrix4& out) const {
    const matrix4* result;
    if (m_height == 0.0f) result = &m_objectToWorld;
    else {
        out = m_objectToWorld;
        vector3 offset(0.0f, m_height, 0.0f);
        offset = out.RotateVector(offset);
        out.AddTranslate(offset);
        result = &out;
    }
    return *result;
}

// CActor::RenderChildren
void CActor::RenderChildren() {
    if (m_isActive && IsShown(*this)) {
        for (CActorSiblings::iterator it = m_children.begin(); it != m_children.end(); it.m_actor = static_cast<CActorSiblingLinks*>(it.m_actor)->m_next)
            if (IsShown(*it.m_actor)) it.m_actor->Render();
    }
}

// Parts of the level file that say what an actor is. A part is made only if the file gives it a value that is not the usual one.
extern "C" {
extern const float lbl_80267CC8;       // the factor for "TurnOn"
extern CAngularPhysics* s_pReserveAngularPhysics;      // parts in reserve
extern CActorDrawInfo* s_pReserveDrawInfo;
}
static inline void Show(CActor& actor, bool on) {
    if (on) actor.AddPublicSetting(CActor::PublicSettingType(64));
    else actor.RemovePublicSetting(CActor::PublicSettingType(64));
    if (!HasPrivate(actor, 0x1000)) actor.SuppressParticles(!on);
}
static inline void SetActive(CActor& actor, int active) {
    int before = actor.m_isActive;
    actor.m_isActive = active;
    if (active != before) actor.SuppressParticles(!active);
    if (Has(actor.m_timers)) {
        if (actor.m_timers.IsNull()) actor.AddTimers();
        actor.m_timers->m_hide = 0.0f;
    }
    actor.SetUpdateGridPlacement();
    actor.SetRenderGridPlacement();
}

extern "C" {
// The properties that need no code of their own: name, kind, offset, factor
extern const CProperty MemberProperties__6CActor[] = {
    {"QRot", 20, 244, 0},  {"Scale", 18, 148, 0}, {"Id", 1, 468, 0},     {"a_fl", 4, 56, 0},   {"TurnOn", 12, 68, &lbl_80267CC8}, {"Name", 15, 116, 0},
    {"RelRot", 9, 114, 0}, {"a_ndd", 13, 96, 0},  {"a_mdd", 13, 100, 0}, {"au_d", 13, 92, 0}, {0, 0, 0, 0},
};
}

// NoAutoSpin is an ordinary static object of CActor::ParseProperty in the original. The compiler would write its cleanup, __tcf_0_Actor_cpp, before the
// function, and retail has it among the small functions. So the function holds its memory only, and the cleanup stands with the small functions.
extern "C" {
extern CAutoSpin s_noAutoSpin __asm__("NoAutoSpin_ParseProperty");
void __ct__9CAutoSpinFv(CAutoSpin*);
void __tcf_0_Actor_cpp();
int atexit(void (*function)());
}

// 0x800C9194 (6636 bytes): CActor::ParseProperty
int CActor::ParseProperty(CTextFileParser& file) {
    int handled = 0;
    int value = 0;
    int flag = 0;
    float number = 0.0f;
    if (file.GetProperty(this, MemberProperties__6CActor)) {
        handled = 1;
        if (file == "a_ndd") {
            if (m_normalDrawDistance == 0.0f) m_normalDrawDistance = _g_Game->m_settings->unknown36;
            if (m_normalDrawDistance < 0.0f) m_normalDrawDistance = 1e28f;
        } else if (file == "a_mdd") {
            if (m_maximumDrawDistance == 0.0f) m_maximumDrawDistance = _g_Game->m_settings->unknown40;
            if (m_maximumDrawDistance < 0.0f) m_maximumDrawDistance = 1e28f;
        }
        if (m_normalDrawDistance > 0.0f) m_maximumDrawDistance = x_std::max(m_maximumDrawDistance, m_normalDrawDistance);
        if (file == "au_d") {
            if (m_updateDistance == 0.0f) m_updateDistance = _g_Game->m_settings->unknown32;
            else if (m_updateDistance < 0.0f) m_updateDistance = 1e28f;
        }
    } else if (file == "Rot") {
        handled = 1;
        vector3 degrees;
        file.Get("Rot", &degrees);
        ::SetRotation(*this, radian3(degrees.x * 0.017453292f, degrees.y * 0.017453292f, degrees.z * 0.017453292f));
    } else if (file == "Pos") {
        handled = file.Get("Pos", &m_position);
    } else if (file.Get("a_gn", &value)) {
        handled = 1;
        m_gridNumber = value;
    } else if (file.GetBoolean("Invisible", &flag)) {
        handled = 1;
        Show(*this, !flag);
    } else if (m_updateInfo.ParseProperty(file)) {
        handled = 1;
    } else if (file.Get("Type", &value)) {
        handled = 1;
        m_kinds = value;
    } else if (file.Get("Collides", &value)) {
        handled = 1;
        m_collidesWith = value;
    } else if (file.Get("Touches", &value)) {
        handled = 1;
        m_onlyTouches = value;
    } else if (file.Get("Ignores", &value)) {
        handled = 1;
        m_ignores = value;
    } else if (file.Get("Counters", &value)) {
        handled = 1;
        AddCounters(value);
    } else if (file.Get("SpinX", &number)) {
        handled = 1;
        if (number != 0.0f) EditSpinPeriods(*EditSpecialties(*this))->x = number;
    } else if (file.Get("SpinY", &number)) {
        handled = 1;
        if (number != 0.0f) EditSpinPeriods(*EditSpecialties(*this))->y = number;
    } else if (file.Get("SpinZ", &number)) {
        handled = 1;
        if (number != 0.0f) EditSpinPeriods(*EditSpecialties(*this))->z = number;
    } else if (file.Get("a_mt", &value)) {
        handled = 1;
        if (value) EditSpecialties(*this)->unknown20 = value;
    } else if (file.Get("PathId", &value)) {
        handled = 1;
        if (value) EditSpecialties(*this)->m_pathId = value;
    } else if (file.GetBoolean("IsWorld", &flag)) {
        handled = 1;
        if (flag) {
            m_kinds = 2;
            m_collidesWith |= 1;
        }
    } else if (file.Get("a_son", &value)) {
        handled = 1;
        m_settings |= value;
    } else if (file.Get("a_soff", &value)) {
        handled = 1;
        m_settings &= ~value;
        if (value & 128) m_privateSettings |= 32;
        if (value & 32) m_privateSettings |= 64;
    } else if (file == "a_hif") {
        handled = 1;
        if (*file.Value()) reinterpret_cast<CHistoryItem*>(EditSpecialties(*this)->m_defaultHistory)->ParseProperty(file, "a_hif", "a_hii");
    } else if (file.Get("a_hii", &value)) {
        handled = 1;
        if (value) reinterpret_cast<CHistoryItem*>(EditSpecialties(*this)->m_defaultHistory)->ParseProperty(file, "a_hif", "a_hii");
    } else {
        if (!handled) {
            if (CheckedPlatform(*this)) handled = NestedPlatform(*this)->ParseProperty(file);
            else if (CPlatformBehaviour::IsProperty(file)) {
                CPlatformBehaviour platform;
                if (platform.ParseProperty(file) && platform.DoesSomething()) {
                    CActorSpecialties* parts = EditSpecialties(*this);
                    if (!parts->m_platform) parts->AddPlatform(platform);
                }
                handled = 1;
            }
        }
        if (!handled) {
            if (Has(m_motion)) handled = m_motion->ParseProperty(file);
            else if (CActorMotion::IsProperty(file)) {
                static CActorMotion NoMotion;
                CActorMotion motion;
                if (motion.ParseProperty(file) && x_memcmp(&motion, &NoMotion, sizeof(motion)))
                    m_motion.Set(new CActorMotion(motion));
                handled = 1;
            }
        }
        if (!handled) {
            if (AutoSpin(*this)) handled = AutoSpin(*this)->ParseProperty(file);
            else if (CAutoSpin::IsProperty(file)) {
                static int noAutoSpin[13] __asm__("NoAutoSpin_ParseProperty");  // the memory of the object
                static int isMade;
                if (!isMade) {
                    __ct__9CAutoSpinFv(&s_noAutoSpin);
                    isMade = 1;
                    atexit(__tcf_0_Actor_cpp);
                }
                CAutoSpin spin;
                if (spin.ParseProperty(file) && x_memcmp(&spin, &s_noAutoSpin, sizeof(spin)))
                    Replace(EditSpecialties(*this)->m_autoSpin, new CAutoSpin(spin));
                handled = 1;
            }
        }
        if (!handled) {
            if (Has(m_drawInfo)) handled = m_drawInfo->ParseProperty(file);
            else if (CActorDrawInfo::IsProperty(file)) {
                m_drawInfo.Set(s_pReserveDrawInfo);
                s_pReserveDrawInfo = 0;
                if (!m_drawInfo.Get()) m_drawInfo.Set(new CActorDrawInfo);
                else *m_drawInfo = CActorDrawInfo();
                handled = m_drawInfo->ParseProperty(file);
            }
        }
        if (!handled) {
            if (CheckedShadow(*this)) handled = NestedShadow(*this)->ParseProperty(file);
            else if (CActorShadow::IsProperty(file)) {
                CActorShadow shadow;
                if (shadow.ParseProperty(file) && !shadow.IsEmpty()) Replace(EditSpecialties(*this)->m_shadow, new CActorShadow(shadow));
                handled = 1;
            }
        }
        if (!handled) {
            if (m_physics) handled = m_physics->ParseProperty(file);
            else if (CBasicPhysics::IsProperty(file)) {
                static CBasicPhysics Default;
                CBasicPhysics physics;
                if (physics.ParseProperty(file) && x_memcmp(&physics, &Default, sizeof(physics)))
                    m_physics = new CBasicPhysics(physics);
                handled = 1;
            }
        }
        if (!handled) {
            if (Has(m_health)) handled = m_health->ParseProperty(file);
            else if (CActorHealth::IsProperty(file)) {
                CActorHealth health;
                if (health.ParseProperty(file) && health.m_health != 0.0f) m_health.Set(new CActorHealth(health));
                handled = 1;
            }
        }
        if (!handled) {
            if (Has(m_timers)) handled = m_timers->ParseProperty(file);
            else if (CActorTimers::IsProperty(file)) {
                CActorTimers timers;
                if (timers.ParseProperty(file) && !timers.IsEmpty()) {
                    AddTimers();
                    m_timers->ParseProperty(file);
                }
                handled = 1;
            }
            if (handled && file == "Hide") {
                if (!m_timers || m_timers->m_hide == 0.0f) ::SetActive(*this, 1);
                else SetHideTime(m_timers->m_hide);
            }
        }
        if (!handled) {
            if (Has(m_floatingPhysics)) handled = m_floatingPhysics->ParseProperty(file);
            else if (CFloatingPhysics::IsProperty(file)) {
                static CFloatingPhysics Default;
                CFloatingPhysics body;
                if (body.ParseProperty(file) && x_memcmp(&body, &Default, sizeof(body)))
                    m_floatingPhysics.Set(new CFloatingPhysics(body));
                handled = 1;
            }
        }
        if (!handled) {
            if (Has(m_angularPhysics)) handled = m_angularPhysics->ParseProperty(file);
            else if (CAngularPhysics::IsProperty(file)) {
                static CAngularPhysics NoAngularPhysics;
                CAngularPhysics spin;
                if (spin.ParseProperty(file) && !spin.IsEmpty()) {
                    m_angularPhysics.Set(s_pReserveAngularPhysics);
                    s_pReserveAngularPhysics = 0;
                    if (!m_angularPhysics.Get()) m_angularPhysics.Set(new CAngularPhysics(spin));
                    else *m_angularPhysics = spin;
                }
                handled = 1;
            }
        }
        if (!handled) {
            if (CheckedPathFollower(*this)) handled = FindPathFollower(*this)->ParseProperty(file);
            else if (CPrecisePathFollower::IsProperty(file)) {
                CPrecisePathFollower follower;
                if (follower.CPrecisePathFollower::ParseProperty(file) && !follower.IsEmpty())
                    Replace(EditSpecialties(*this)->m_pathFollower, static_cast<CPathFollower*>(new CPrecisePathFollower(follower)));
                handled = 1;
            }
        }
        if (!handled) {
            if (CheckedBouncer(*this)) handled = NestedBouncer(*this)->ParseProperty(file);
            else if (CBounceBehaviour::IsProperty(file)) {
                CBounceBehaviour bounce;
                if (bounce.ParseProperty(file)) {
                    CActorSpecialties* parts = EditSpecialties(*this);
                    if (!parts->m_bouncer) parts->AddBounce(bounce);
                }
                handled = 1;
            }
        }
        if (!handled) {
            if (CheckedDamager(*this)) handled = FindDamager(*this)->ParseProperty(file);
            else if (CDamageBehaviour::IsProperty(file)) {
                CDamageBehaviour damage;
                if (damage.ParseProperty(file)) {
                    CActorSpecialties* parts = EditSpecialties(*this);
                    if (!parts->m_damager) parts->AddDamage(damage);
                }
                handled = 1;
            }
        }
        if (!handled) {
            if (CheckedKeySequence(*this)) handled = NestedKeySequence(*this)->ParseProperty(file);
            else if (CActorKeySequence::IsProperty(file)) {
                CActorKeySequence keys;
                if (keys.ParseProperty(file) && !keys.IsEmpty()) Replace(EditSpecialties(*this)->m_keySequence, new CActorKeySequence(keys));
                handled = 1;
            }
        }
        if (!handled) {
            if (CheckedInterest(*this)) handled = NestedInterest(*this)->ParseProperty(file);
            else if (CInterest::IsProperty(file)) {
                CInterest interest;
                if (interest.ParseProperty(file) && !interest.IsEmpty()) Replace(EditSpecialties(*this)->m_interest, new CInterest(interest));
                handled = 1;
            }
        }
    }
    if (handled) m_oldParts |= 15;
    return handled;
}

// ---- The parts of an actor and its small functions

// Constants of a few small functions; the end of the file has the values.
extern "C" const float s_constants[] __asm__("lbl_80267BA4");

static inline int IsSetToCollide(const CActor* actor) {
    int isSet = 1;
    if (!(actor->m_settings & CActor::kCollides)) isSet = 0;
    return isSet;
}
static inline int Collides(const CActor* actor) {
    int result = 0;
    if (IsSetToCollide(actor) && actor->m_isActive && actor->m_collision.IsSet()) result = 1;
    return result;
}

class CBehaviour {
public:
    char unknown0[8];
    CActor* m_owner;  // 8
    char unknown12[12];
    // 24: table of virtual functions
    virtual void Slot1();
    virtual void Start();  // 2. INFERRED: the name
};

// ---- Small helpers. INFERRED: the names. They are no methods, because the compiler tells the spellings apart.
static inline const vector3& PositionOf(const CActor* actor) { return actor->m_position; }
static inline const radian3& OrientationOf(const CActor* actor) { return actor->m_orientation; }

static inline int Has(int flags, int mask) {
    if (!(flags & mask)) return 0;
    return 1;
}
static inline float Larger(float a, float b) { return a >= b ? a : b; }
static inline float Smaller(float a, float b) { return a <= b ? a : b; }
static inline void SetAll(vector3& v, float value) { v.x = v.y = v.z = value; }
static inline void Reverse(vector3& v) {
    v.x = -v.x;
    v.y = -v.y;
    v.z = -v.z;
}
static inline void AddTo(vector3& v, const vector3& change) {
    v.x += change.x;
    float y = v.y + change.y;
    float z = v.z + change.z;
    v.y = y;
    v.z = z;
}

static inline int PublicSetting(const CActor* actor, int setting) { return (actor->m_settings & setting) ? 1 : 0; }
static inline int IsKind(const CActor* actor, int kind) { return (actor->m_kinds & kind) ? 1 : 0; }
static inline int HasAngularPhysics(const CActor* actor) { return actor->m_angularPhysics ? 1 : 0; }
static inline int IsActiveWith(const CActor* actor, int setting) {
    int result = 0;
    if (PublicSetting(actor, setting) && actor->m_isActive) result = 1;
    return result;
}
static inline int CanCollide(const CActor* actor) {
    int result = 0;
    if (PublicSetting(actor, CActor::kCollides) && actor->m_isActive && actor->m_collision.IsSet()) result = 1;
    return result;
}
static inline int IsUpdated(const CActor* actor) {
    int result = 0;
    if (!actor->HasPublicSettings(CActor::kNeverUpdates) && actor->m_isActive) result = 1;
    return result;
}
static inline int IsDead(const CActor* actor) {
    int result = 0;
    if (!actor->m_health.Get() || actor->m_health->m_health <= 0.0f) result = 1;
    return result;
}
static inline int IsHeld(const CActor* actor) {
    int result = 0;
    if (actor->m_timers.IsSet() && actor->m_timers->m_hold != 0.0f) result = 1;
    return result;
}

// The parts, added first if they are missing
static inline CActorTimers* EditTimers(CActor* actor) {
    if (actor->m_timers.IsNull()) actor->AddTimers();
    return actor->m_timers.Get();
}
static inline CBasicPhysics* EditPhysics(CActor* actor) {
    if (!actor->m_physics) actor->AddPhysics();
    return actor->m_physics;
}
static inline void SetMass(CActor* actor, float mass) { EditPhysics(actor)->SetMass(mass); }
static inline CActorSpecialties* EditSpecialties(CActor* actor) {
    if (actor->m_specialties.IsNull()) actor->AddSpecialties();
    return actor->m_specialties.Get();
}
static inline CActorMode* EditMode(CActor* actor) {
    if (actor->m_mode.IsNull()) actor->AddActorMode();
    return actor->m_mode.Get();
}
static inline CActorChannelConnections* EditConnections(CActor* actor) {
    if (!actor->m_connections.Get()) actor->m_connections.Set(new CActorChannelConnections);
    return actor->m_connections.Get();
}
static inline vector3& EditVelocity(CActor* actor) { return EditPhysics(actor)->m_velocity; }

// The parts, or 0
static inline CPathFollower* FollowerOf(const CActor* actor) {
    if (!actor->m_specialties.IsNull()) return actor->m_specialties->m_pathFollower;
    return 0;
}
static inline CPathFollower* EditFollower(CActor* actor) {
    if (!actor->m_specialties.IsNull()) return actor->m_specialties->PathFollower();
    return 0;
}
static inline CCounters* CountersIn(const CActor* actor) {
    if (!actor->m_specialties.IsNull()) return actor->m_specialties->m_counters;
    return 0;
}
static inline CCounters* EditCounters(CActor* actor) {
    if (!actor->m_specialties.IsNull()) return actor->m_specialties->Counters();
    return 0;
}
static inline const CPlatformBehaviour* PlatformIn(const CActor* actor) {
    if (!actor->m_specialties.IsNull()) return actor->m_specialties->m_platform;
    return 0;
}
static inline CPlatformBehaviour* EditPlatform(CActor* actor) {
    if (!actor->m_specialties.IsNull()) return actor->m_specialties->Platform();
    return 0;
}
static inline CInventory* InventoryOf(const CActor* actor) {
    if (!actor->m_specialties.IsNull()) return static_cast<CInventory*>(actor->m_specialties->m_inventory);
    return 0;
}
static inline CBehaviours* BehavioursOf(const CActor* actor) {
    if (!actor->m_specialties.IsNull()) return actor->m_specialties->m_behaviours;
    return 0;
}
static inline CMesh* MeshIn(const CActor* actor) {
    if (actor->m_geometry) return actor->m_geometry->m_mesh;
    return 0;
}

static inline CActor* NextPassengerOf(const CActor* actor) {
    if (!actor->m_associates.IsNull()) return actor->m_associates->m_nextPassenger;
    return 0;
}
static inline CActor* PassengerOf(const CActor* actor) {
    if (!actor->m_associates.IsNull()) return actor->m_associates->m_firstPassenger;
    return 0;
}
// The same two again, as retail expands them in loops
static inline CActor* FindNextPassenger(const CActor* actor) {
    CActor* passenger;
    if (!actor->m_associates.IsNull()) passenger = actor->m_associates->m_nextPassenger;
    else passenger = 0;
    return passenger;
}
static inline CActor* FindPassenger(const CActor* actor) {
    CActor* passenger;
    if (!actor->m_associates.IsNull()) passenger = actor->m_associates->m_firstPassenger;
    else passenger = 0;
    return passenger;
}

static inline int CurrentMode(const CActor* actor) { return actor->m_mode.IsNull() ? 0 : actor->m_mode->m_current; }
static inline const CActorModeInfo* CurrentModeInfo(const CActor* actor) {
    if (!actor->m_mode.IsNull()) return actor->m_mode->m_info;
    return 0;
}
static inline const CModeProperties* ModeProperties(const CActor* actor) {
    if (!actor->m_mode.IsNull()) return static_cast<const CModeProperties*>(static_cast<const void*>(actor->m_mode->m_details));
    return 0;
}
static inline int HasModeProperty(const CActor* actor, int flag) {
    int result = 0;
    if (ModeProperties(actor) && Has(ModeProperties(actor)->m_flags, flag)) result = 1;
    return result;
}
static inline int HasModePropertyOrNone(const CActor* actor, int flag) {
    int result = 0;
    if (!ModeProperties(actor) || Has(ModeProperties(actor)->m_flags, flag)) result = 1;
    return result;
}

static inline int HasMatrixPart(const CActor* actor, int part) { return actor->m_matrixParts & part; }
static inline const matrix4& ObjectToWorld(const CActor* actor) {
    if (actor->m_oldParts) {
        actor->RecomputeMatrices(actor->m_parent ? actor->m_parent->Refresh() : 0);
        actor->m_oldParts = 0;
    }
    return actor->m_objectToWorld;
}
static inline void MoveTo(CActor* actor, const vector3& position) {
    actor->m_oldParts |= CActor::kMoved;
    actor->m_position = position;
    actor->SetGridPlacements();
}
static inline void TurnTo(CActor* actor, const radian3& angles) {
    actor->m_rotation.EditAngles() = angles;
    actor->m_oldParts |= CActor::kRotated;
}

static inline void PlaceInCollisionGrid(CActor* actor) {
    if (actor->m_level && actor->m_collision.IsSet())
        AddActor__20CActorCollisionGridsFR6CActorRPCv(actor->m_level->m_collisionGrids, actor, actor->m_collisionPlace);
    else if (actor->m_collisionPlace)
        RemoveActor__20CActorCollisionGridsFR6CActorRPCv(actor->m_level->m_collisionGrids, actor, actor->m_collisionPlace);
}
static inline int HasCollision(const CActor* actor) { return actor->m_collision.IsSet() ? 1 : 0; }
static inline void RefreshCollisionGrid(CActor* actor) {
    if (actor->m_level && HasCollision(actor))
        AddActor__20CActorCollisionGridsFR6CActorRPCv(actor->m_level->m_collisionGrids, actor, actor->m_collisionPlace);
    else if (actor->m_collisionPlace)
        RemoveActor__20CActorCollisionGridsFR6CActorRPCv(actor->m_level->m_collisionGrids, actor, actor->m_collisionPlace);
}
static inline void PlaceInRenderGrid(CActor* actor) {
    if (actor->m_level && IsActiveWith(actor, CActor::kIsRendered) && !actor->m_parent && !actor->m_administrativeParent)
        AddActor__17CActorRenderGridsFR6CActorRPCv(actor->m_level->m_renderGrids, actor, actor->m_renderPlace);
    else if (actor->m_renderPlace)
        RemoveActor__17CActorRenderGridsFR6CActorRPCv(actor->m_level->m_renderGrids, actor, actor->m_renderPlace);
}

// CActor::AddUpdateFunction, expanded
static inline void AddUpdate(CActor* actor, int priority, CActor::UpdateFunction function) {
    CActor::UpdateEntry* place = actor->m_updateFunctions.First();
    int isFound = 0;
    for (CActor::UpdateEntry* it = place; !isFound && it != actor->m_updateFunctions.Last(); ++it) {
        if (it->m_function == function) isFound = 1;
        else if (priority > it->m_priority) place = it + 1;
    }
    if (!isFound) {
        if (place == actor->m_updateFunctions.Last()) {
            CActor::UpdateEntry empty = {0, 0};
            appendUpdate(&actor->m_updateFunctions, empty);
            place = actor->m_updateFunctions.Last() - 1;
        } else {
            CActor::UpdateEntry empty = {0, 0};
            place = insertUpdate(&actor->m_updateFunctions, place, empty);
        }
        place->m_function = function;
        place->m_priority = priority;
    }
}
static inline void AddHeldPhysics(CActor* actor) {
    if (!actor->HasPrivateFlag(0x800000)) {
        AddUpdate(actor, -9, CActor::UpdateHeldPhysics);
        actor->m_privateSettings |= 0x800000;
    }
}
static inline void AddJoystick(CActor* actor) {
    if (!actor->m_joystick) {
        actor->m_joystick = new CActorJoystickInfo;
        AddUpdate(actor, -10, CActor::UpdateJoystick);
    }
}
static inline void ReportJoystick(CActor* actor) {
    CControllerDetails details;
    int frame = actor->m_level ? actor->m_level->m_frame : 0;
    actor->m_joystick->m_frame = frame;
    actor->m_joystick->m_isActive = 1;
    details.MakeAssignmentDetails(1);
    actor->HandleCause(19, 0, &details);
}

// ---- Matrices

static inline void SetIdentity(matrix4& m) {
    m.M[0][1] = m.M[0][2] = m.M[0][3] = m.M[1][0] = m.M[1][2] = m.M[1][3] = m.M[2][0] = m.M[2][1] = m.M[2][3] = m.M[3][0] = m.M[3][1] = m.M[3][2] = 0.0f;
    m.M[0][0] = m.M[1][1] = m.M[2][2] = m.M[3][3] = 1.0f;
}
static inline void Scale(matrix4& m, const vector3& scale) {
    m.M[0][0] *= scale.x;
    m.M[0][1] *= scale.y;
    m.M[0][2] *= scale.z;
    m.M[1][0] *= scale.x;
    m.M[1][1] *= scale.y;
    m.M[1][2] *= scale.z;
    m.M[2][0] *= scale.x;
    m.M[2][1] *= scale.y;
    m.M[2][2] *= scale.z;
    m.M[3][0] *= scale.x;
    m.M[3][1] *= scale.y;
    m.M[3][2] *= scale.z;
}
static inline void Place(matrix4& m, const vector3& position) {
    float x = position.x, y = position.y, z = position.z;
    m.M[3][0] = x;
    m.M[3][1] = y;
    m.M[3][2] = z;
}
static inline void SetIdentity(quaternion& q) {
    q.x = q.y = q.z = 0.0f;
    q.w = 1.0f;
}
static inline void Rotate(const matrix4& m, vector3& v) {
    v.Set(m.M[0][0] * v.x + m.M[1][0] * v.y + m.M[2][0] * v.z, m.M[0][1] * v.x + m.M[1][1] * v.y + m.M[2][1] * v.z,
          m.M[0][2] * v.x + m.M[1][2] * v.y + m.M[2][2] * v.z);
}
matrix4 operator*(const matrix4& a, const matrix4& b) __asm__("__ml__FRC7matrix4RC7matrix4");
static inline void Turn(matrix4& m, const radian3& angles) {
    matrix4 turn;
    SetAngles(turn, angles);
    m = turn * m;
}
static inline void TurnFirst(matrix4& m, const quaternion& rotation) {
    matrix4 turn;
    SetRotation(turn, rotation);
    m = m * turn;
}
// The product, where the compiler shows another order than that of operator*
static inline quaternion Combined(const quaternion& a, const quaternion& b) {
    quaternion product;
    product.w = a.w * b.w - a.x * b.x - a.y * b.y - a.z * b.z;
    product.x = a.w * b.x + a.x * b.w + a.y * b.z - a.z * b.y;
    product.y = a.w * b.y + a.y * b.w + a.z * b.x - a.x * b.z;
    product.z = a.w * b.z + a.z * b.w + a.x * b.y - a.y * b.x;
    return product;
}

// ---- Collision with the parts of other actors

static inline int IsCloser(const CCollision& a, const CCollision& b) {
    float distance = Distance__10CCollisionCFv(a);
    bool isCloser = distance < Distance__10CCollisionCFv(b);
    return isCloser;
}
static inline float LocalRadius(const CActor* actor, float radius) {
    if (actor->m_matrixParts & CActor::kScaled) radius *= 1.0f / actor->m_scale.x;
    return radius;
}
static inline int FindSphereCollision(const CActor* actor, CCollision& collision, const vector3& start, const vector3& movement, float radius) {
    int isFound = 0;
    if (CanCollide(actor) && actor->m_collision.IsSet()) {
        isFound = actor->m_collision->FindClosestBlockingCollisionFromSphere(collision, *actor, start, movement, LocalRadius(actor, radius));
        if (isFound) collision.SetSourceAndTargetInfo(0, actor, start, movement);
    }
    return isFound;
}
static inline int FindSphereCollision(const CActor* actor, CCollision& collision, const vector3& start, const vector3& movement, float radius, int faces) {
    int isFound = 0;
    if (CanCollide(actor) && actor->m_collision.IsSet()) {
        isFound = actor->m_collision->FindClosestBlockingCollisionFromSphere(collision, *actor, start, movement, LocalRadius(actor, radius), faces);
        if (isFound) collision.SetSourceAndTargetInfo(0, actor, start, movement);
    }
    return isFound;
}

int CActor::FindPartCollisionToActor(CCollision& collision, int partIndex, int solid, int withoutSolid, const CActor& other, const vector3& movement) const {
    int isFound = 0;
    const CCollisionPart* part = m_collision->m_parts[partIndex];
    if (part->m_isActive && other.m_collision.Get() && (IsKind(&other, 2) ? Has(part->m_info.m_flags, 8) : Has(part->m_info.m_flags, 16))
        && part->m_info.m_bone < 0) {
        vector3 offset = WorldDirection(part->m_info.m_position);
        vector3 start = m_position + offset;
        vector3 step = movement;
        switch (part->m_info.m_kind) {
        case CCollisionPart::KIND_OCTREE: {
            int closest = -1;
            int count = other.m_collision->m_parts.Size();
            for (int i = 0; i < count; ++i) {
                const CCollisionPart* otherPart = other.m_collision->m_parts[i];
                if (otherPart->m_isActive && Has(otherPart->m_info.m_flags, 16)
                    && (static_cast<signed char>(otherPart->m_isSolid) == solid || (static_cast<signed char>(otherPart->m_isSolid) == 0) == withoutSolid)) {
                    switch (otherPart->m_info.m_kind) {
                    case CCollisionPart::KIND_OCTREE:
                        isFound = 0;
                        break;
                    case CCollisionPart::KIND_NONE:
                    case CCollisionPart::KIND_SPHERE:
                    case CCollisionPart::KIND_BOX:
                    case CCollisionPart::KIND_CYLINDER: {
                        // The other part moves back against this one
                        const vector3& from = m_position;
                        vector3 offset = start - from;
                        vector3 center = other.WorldPosition(otherPart->m_info.m_position);
                        center -= offset;
                        vector3 back = step;
                        Reverse(back);
                        CCollision found;
                        int isHit = FindSphereCollision(this, found, center, back, otherPart->m_radius * other.m_scale.x);
                        if (isHit && (closest < 0 || IsCloser(found, collision))) {
                            closest = i;
                            found.SetSourceAndTargetInfo(&other, this, center, back);
                            found.Reverse(center);
                            collision = found;
                            collision.m_targetPart = i;
                            isFound = 1;
                        }
                        break;
                    }
                    }
                }
            }
            break;
        }
        case CCollisionPart::KIND_SPHERE:
            isFound = FindSphereCollision(&other, collision, start, step, part->m_radius * m_scale.x, 16);
            break;
        case CCollisionPart::KIND_NONE:
        case CCollisionPart::KIND_BOX:
        case CCollisionPart::KIND_CYLINDER:
            isFound = 0;
            break;
        }
        if (isFound) {
            collision.m_sourcePart = partIndex;
            collision.SetSourceAndTargetInfo(this, &other, m_position, movement);
        }
    }
    return isFound;
}

int CActor::FindClosestBlockingPartCollisionToActor(CCollision& collision, const CActor& other, const vector3& movement) const {
    int isFound = 0;
    if (CanCollide(this) && m_collision.IsSet() && CanCollide(&other) && other.m_collision.IsSet()) {
        vector3 step = movement;
        int closest = -1;
        int count = m_collision->m_parts.Size();
        for (int i = 0; i < count; ++i) {
            const CCollisionPart* part = m_collision->m_parts[i];
            if (part->m_isActive && static_cast<signed char>(part->m_isSolid)) {
                CCollision found;
                if (FindPartCollisionToActor(found, i, 1, 0, other, step)) {
                    if (closest < 0 || IsCloser(found, collision)) {
                        closest = i;
                        collision = found;
                        collision.m_sourcePart = i;
                    }
                }
            }
        }
        isFound = closest >= 0;
    }
    return isFound;
}

// ---- Particles, links and health

void CActor::EndFollowingParticles() {
    for (ParticlePlace it = firstParticle(&m_followingParticles); it != lastParticle(&m_followingParticles); ++it) {
        CEmit* emitter = (*it).m_emitter;
        switch ((*it).m_whenReleased) {
        case 0:
            emitter->Follow(0);
            emitter->SetIsAlive(0);
            break;
        case 1:
            break;
        case 2:
            emitter->m_followed.Link(0);
            emitter->m_flags &= ~0x800;
            if (Has(emitter->m_flags, 0x1000)) emitter->m_flags |= 0x400;
            else emitter->m_flags &= ~0x400;
            emitter->m_flags |= 0x200;
            emitter->m_velocity = m_ZeroVector;
            break;
        case 3:
            emitter->m_followed.Link(0);
            emitter->m_flags &= ~0x800;
            if (Has(emitter->m_flags, 0x1000)) emitter->m_flags |= 0x400;
            else emitter->m_flags &= ~0x400;
            emitter->m_velocity = m_ZeroVector;
            break;
        }
    }
    clearParticles(&m_followingParticles);
}

void CActor::TakeLinksFrom(CActor& other) {
    CLinks* links = other.m_links.Release();
    m_links.Set(links);
    if (links) {
        int count = links->m_causes.Size();
        for (int i = 0; i < count; ++i) {
            VectorOf<CLinksOfCause::Link*>& list = links->m_causes[i]->m_links;
            int linkCount = list.Size();
            for (int j = 0; j < linkCount; ++j) {
                CLinksOfCause::Link* link = list[j];
                if (link->m_target && link->m_target == other.m_id) link->m_target = 0;
            }
        }
    }
}

static inline int Handles(const CLinks* links, int cause) {
    int result = 0;
    if (cause > 31 || (links->m_handledCauses & (1 << cause))) result = 1;
    return result;
}
static inline CLinks* LinksOfType(const CActorTypeInfo* info) { return info->m_links; }

void CActor::HandleCause(short cause, CActor* other, const void* data) {
    if (m_links.IsSet() && Handles(m_links.Get(), cause))
        m_links->Trigger(cause, *m_level, other, this, data, &m_pendingLinkEvents, &m_rechargingLinkCauses);
    CLinks* links;
    if (m_typeInfo && (links = LinksOfType(m_typeInfo)) != 0 && Handles(links, cause))
        links->Trigger(cause, *m_level, other, this, data, &m_pendingLinkEvents, &m_rechargingLinkCauses);
}

void CActor::SetAnimationLinksList(CAnimationLinksList* links) {
    if (links && links->IsFilled()) {
        m_timeEvents.Set(new CTimeEvents(links));
        AddUpdate(this, -5, UpdateTimeEvents);
    }
}

static inline float MaximumHealth(const CActor* actor) { return actor->m_health.Get() ? actor->m_health->m_maximumHealth : 0.0f; }

void CActor::SetHealth(float value, int isLimited, int isReported) {
    if (!m_health.Get()) AddHealthInfo();
    CActorHealth* health = m_health.Get();
    int wasDead = IsDead(this);
    health->m_health = Larger(value, 0.0f);
    if (isLimited) health->m_health = Smaller(health->m_health, MaximumHealth(this));
    if (m_isActive && isReported && IsDead(this) && !wasDead) HandleDeath();
}

static inline int CanBeDamaged(const CActor* actor) { return !(actor->m_settings & 0x2000); }

void CActor::HandleDamage(CDamageInfo& damage, int isReported) {
    float amount = damage.m_amount;
    if (m_isActive && m_health.Get()) {
        if (amount < 0.0f) {
            m_health->m_health = Smaller(m_health->m_health - amount, m_health->m_maximumHealth);
        } else if (CanBeDamaged(this) && IsDamagedByKind(damage.m_kind)) {
            float minimum = m_health.Get() ? m_health->m_minimumDamage : 0.0f;
            if (!(amount < minimum)) {
                float stunLeft = m_health.Get() ? m_health->m_hitStunLeft : 0.0f;
                if (stunLeft == 0.0f) {
                    int wasDead = IsDead(this);
                    m_health->m_health = Larger(m_health->m_health - amount, 0.0f);
                    float stunTime = m_health.Get() ? m_health->m_hitStunTime : 0.0f;
                    AddHealthInfoIntermediate()->m_hitStunLeft = stunTime;
                    if (isReported) {
                        int hasDied = 0;
                        if (IsDead(this) && !wasDead) hasDied = 1;
                        HandleCause(20, damage.m_from, &damage);
                        if (hasDied) HandleDeath();
                    }
                }
            }
        }
    }
}

// ---- Holding, and turning on and off

void CActor::Hold(float time) {
    int wasHeld = IsHeld(this);
    if (time == 0.0f) {
        Release();
    } else {
        EditTimers(this)->m_hold = time;
        AddHeldPhysics(this);
        if (PlatformIn(this)) EditPlatform(this)->SetPosition(m_position);
        if (!wasHeld) HandleHold();
    }
}

void CActor::Release() {
    if (IsHeld(this)) {
        EditTimers(this)->m_hold = 0.0f;
        if (m_physics) {
            m_physics->m_force = m_ZeroVector;
            SetAll(m_physics->m_velocity, 0.0f);
        }
        if (HasAngularPhysics(this)) SetAll(m_angularPhysics->m_velocity, 0.0f);
        HandleRelease();
    }
}

static inline int HasFiniteMass(const CBasicPhysics* physics) {
    int result = 0;
    if (physics->m_mass > 0.0f && physics->m_mass < 1e30f) result = 1;
    return result;
}

void CActor::Fall() {
    if (!IsHeld(this)) {
        if (!(m_physics && HasFiniteMass(m_physics))) SetMass(this, 100.0f);
        if (m_physics->m_gravity == 0.0f) m_physics->m_gravity = 1.0f;
        SetPathFollower(0);
    }
}

void CActor::TurnOn() {
    if (CountersIn(this)) EditCounters(this)->Release(0);
    if (FollowerOf(this)) EditFollower(this)->Resume();
    if (!m_isOn) {
        m_isOn = 1;
        HandleCause(44, 0, 0);
    }
}

// CActor::SetActive, expanded
static inline void Activate(CActor* actor, int isActive) {
    int old = actor->m_isActive;
    actor->m_isActive = isActive;
    if (isActive != old) {
        if (isActive) actor->SuppressParticles(0);
        else actor->SuppressParticles(1);
    }
    if (actor->m_timers.IsSet()) EditTimers(actor)->m_hide = !isActive ? -1.0f : 0.0f;
    actor->SetUpdateGridPlacement();
    actor->SetRenderGridPlacement();
}

void CActor::Reset() {
    if (m_rechargingLinkCauses) clear__Q25x_std66vector_16CRechargingCause_Q25x_std29allocator_16CRechargingCause__Fv(m_rechargingLinkCauses);
    if (FollowerOf(this)) EditFollower(this)->SetResetSoon(1);
    if (PlatformIn(this)) {
        MoveTo(this, PlatformIn(this)->m_start);
        if (PlatformIn(this)->m_isHeld) Hold(-1.0f);
    } else {
        MoveTo(this, m_startPosition);
    }
    ::TurnTo(this, m_startAngles);
    ResetMachineParts();
    Activate(this, 1);
    if (CountersIn(this)) EditCounters(this)->Reset(0);
    if (m_angularPhysics) {
        SetAll(m_angularPhysics->m_velocity, 0.0f);
        SetAll(m_angularPhysics->m_force, 0.0f);
    }
    if (m_physics) {
        SetAll(m_physics->m_velocity, 0.0f);
        SetAll(m_physics->m_force, 0.0f);
    }
    SetAll(m_movement, 0.0f);
    unknown112 = 1;
    HandleCause(38, 0, 0);
}

void CActor::TurnOff() {
    if (m_isOn) {
        m_isOn = 0;
        if (CountersIn(this)) EditCounters(this)->Hold(0);
        HandleCause(45, 0, 0);
    }
    if (FollowerOf(this)) EditFollower(this)->Stop();
}


// ---- Modes

typedef void (*ModeFunction)(CActor& actor);

void CActor::SetModeFromInfo(const CActorModeInfo* info) {
    int old = CurrentMode(this);
    if (m_mode.IsSet()) m_mode->Reset();
    if (info) {
        EditMode(this)->m_current = info->m_id;
        m_mode->m_info = info;
        m_mode->m_details = 0;
        SetModeTaskList(info->m_tasks);
        CActorTypeInfo::CModeInformation* mode = 0;
        if (m_typeInfo) {
            const VectorOf<CActorTypeInfo::CModeInformation*>& modes = m_typeInfo->m_modes;
            unsigned int count = modes.Count();
            for (unsigned int i = 0; !mode && i < count; ++i)
                if (modes[i]->m_mode == info->m_id) mode = modes[i];
            if (mode) m_mode->m_details = mode->m_properties;
        }
    }
    m_mode->m_previous = m_mode->m_current == old ? m_mode->m_previous : old;
}

const CAnimationVariation* CActor::GetModeAnimation(const CActorModeInfo* info) const {
    const CAnimationVariation* result = 0;
    if (info && info->m_id && m_typeInfo && m_typeInfo->m_modes.HasItems()) {
        const VectorOf<CActorTypeInfo::CModeInformation*>& modes = m_typeInfo->m_modes;
        unsigned int modeCount = modes.Count();
        CActorTypeInfo::CModeInformation* mode = 0;
        for (unsigned int i = 0; !mode && i < modeCount; ++i)
            if (modes[i]->m_mode == info->m_id) mode = modes[i];
        if (mode) {
            const CAnimationVariation* end = mode->m_animations.Last();
            unsigned int count = mode->m_animations.Count();
            if (count > 1) {
                const CAnimationVariation* it;
                float total = 0.0f;
                for (it = mode->m_animations.First(); it != end; ++it) total += it->m_weight;
                float choice = x_frand__Fff(0.0f, total);
                for (it = mode->m_animations.First(); it != end && !result; ++it) {
                    choice -= it->m_weight;
                    if (choice <= 0.0f) result = it;
                }
            } else if (count == 1) {
                result = mode->m_animations.First();
            }
        }
    }
    return result;
}

static inline const char* CurrentModeName(const CActor* actor) {
    return actor->m_mode.Get() ? (actor->m_mode->m_info ? actor->m_mode->m_info->m_name : lbl_80267608) : lbl_80267608;
}
static inline int IsModeLocked(const CActor* actor) {
    int result = 0;
    if (actor->m_mode.IsSet() && actor->m_mode->m_isLocked) result = 1;
    return result;
}
static inline int CallsModeFunctions(const CActor* actor) {
    int result = 0;
    if (actor->m_mode.IsSet() && actor->m_mode->m_isManaged && actor->GetIsActive()) result = 1;
    return result;
}
static inline ModeFunction LeaveFunction(const CActor* actor) { return CurrentModeInfo(actor) ? CurrentModeInfo(actor)->m_leave : 0; }
static inline ModeFunction EnterFunction(const CActor* actor) { return CurrentModeInfo(actor) ? CurrentModeInfo(actor)->m_enter : 0; }
static inline int Priority(const CActorModeInfo* info) { return info->m_priority; }

int CActor::SetMode(int id, int checksPriority) {
    int isSet = 0;
    int isSame = 0;
    const char* previousName = CurrentModeName(this);
    ModeFunction leave = LeaveFunction(this);
    if (id == CurrentMode(this)) {
        isSet = 1;
        isSame = 1;
    } else if (!IsModeLocked(this)) {
        if (id == 0) {
            if (leave && CallsModeFunctions(this)) leave(*this);
            SetModeFromInfo(0);
            isSet = 1;
        } else {
            const CActorModeInfo* info = ModeInfo(id);
            int isFound = info ? 1 : 0;
            if (isFound) {
                if (!checksPriority || !CurrentModeInfo(this) || Priority(info) >= Priority(CurrentModeInfo(this))) {
                    isSet = 1;
                    if (leave && CallsModeFunctions(this)) leave(*this);
                    ParticlePlace it = firstParticle(&m_followingParticles);
                    while (it != lastParticle(&m_followingParticles)) {
                        if ((*it).m_endsWithMode) {
                            CEmit* emitter = (*it).m_emitter;
                            ++it;
                            emitter->SetIsAlive(0);
                        } else {
                            ++it;
                        }
                    }
                    SetModeFromInfo(info);
                    PlayAnyModeAnimation();
                    ModeFunction enter = EnterFunction(this);
                    if (enter && CallsModeFunctions(this)) enter(*this);
                }
            }
        }
    }
    if (!isSet && !ModeTable()) {
        EditMode(this)->m_current = id;
        isSet = 1;
    }
    if (isSet && !isSame) HandleModeChange(previousName);
    return isSet;
}

void CActor::HandleModeChange(const char* previousName) {
    HandleCause(5, 0, previousName);
    CActorSiblings::iterator it = m_children.begin();
    for (it = m_children.begin(); it != m_children.end(); it.m_actor = static_cast<CActorSiblingLinks*>(it.m_actor)->m_next)
        it.m_actor->HandleCause(31, this, previousName);
    if (m_connections.IsSet() && m_connections->m_drivenParts.HasItems()) {
        for (CMachineConnection** it = m_connections->m_drivenParts.First(); it != m_connections->m_drivenParts.Last(); ++it) {
            CActor* driven = (*it)->m_actor.Get();
            if (driven) driven->HandleCause(31, this, previousName);
        }
    }
}

// CActor::ModeInfo, expanded
static inline const CActorModeInfo* FindModeInfo(const CActor* actor, int id) {
    const CActorModeInfo* result = 0;
    const CActorModeInfoList* list = actor->ModeHierarchy();
    const CActorModeInfo* info;
    if (!list) info = actor->ModeTable();
    else info = list->m_infos;
    while (!result && (info || list)) {
        if (!info->m_id) {
            info = 0;
            if (list) {
                list = list->m_next;
                if (list) info = list->m_infos;
            }
        } else {
            if (info->m_id == id) result = info;
            ++info;
        }
    }
    if (result && result->HasFlag(1)) result = 0;
    return result;
}

const char* CActor::ModeName(int id) const {
    const CActorModeInfo* info = FindModeInfo(this, id);
    if (info) return info->m_name;
    return lbl_80267608;
}

// ---- Inventory, counters, behaviours and passengers

void CActor::SetInventory(CInventory* inventory) {
    if (inventory != InventoryOf(this)) {
        if (InventoryOf(this)) SetInventoryOf(EditSpecialties(this), 0);
        if (inventory) SetInventoryOf(EditSpecialties(this), inventory);
    }
}

// The data of cause 18
struct CounterChange {
    CounterChange(int counter, int before, int after) : m_counter(counter), m_before(before), m_after(after) {}

    int m_counter;
    int m_before;
    int m_after;
};
static inline const CCounters* ReadCounters(const CActor* actor) { return CountersIn(actor); }

void CActor::AddCounters(int count) {
    if (!count) {
        if (CountersIn(this)) Replace(EditSpecialties(this)->m_counters, static_cast<CCounters*>(0));
    } else {
        Replace(EditSpecialties(this)->m_counters, new CCounters(count));
    }
}

void CActor::AddToCounter(int counter, int amount) {
    if (ReadCounters(this) && ReadCounters(this)->At(counter).m_kind == 0) {
        int before = ReadCounters(this)->At(counter).m_value;
        int after = before + amount;
        EditCounters(this)->At(counter).m_value = after;
        CounterChange change(counter, before, after);
        HandleCause(18, 0, &change);
    }
}

void CActor::SetCounter(int counter, int value) {
    if (ReadCounters(this) && ReadCounters(this)->At(counter).m_kind == 0) {
        int before = ReadCounters(this)->At(counter).m_value;
        EditCounters(this)->At(counter).m_value = value;
        CounterChange change(counter, before, value);
        HandleCause(18, 0, &change);
    }
}

void CActor::ToggleCounter(int counter) {
    if (ReadCounters(this) && ReadCounters(this)->At(counter).m_kind == 0) {
        int before = ReadCounters(this)->At(counter).m_value;
        int after = !before;
        EditCounters(this)->At(counter).m_value = after;
        CounterChange change(counter, before, after);
        HandleCause(18, 0, &change);
    }
}

CBehaviours* CActor::SetBehaviours() {
    if (!BehavioursOf(this)) {
        Replace(EditSpecialties(this)->m_behaviours, new CBehaviours);
        AddUpdate(this, -10, UpdateBehaviours);
    }
    return EditSpecialties(this)->m_behaviours;
}

void CActor::AddPassenger(CActor* actor) {
    if (actor) {
        int isFound = 0;
        CActor* passenger = FindPassenger(this);
        while (!isFound && passenger) {
            isFound = passenger == actor;
            passenger = FindNextPassenger(passenger);
        }
        if (!isFound) {
            CActor* first = PassengerOf(this);
            actor->AddAssociatesIntermediate()->m_nextPassenger = first;
            AddAssociatesIntermediate()->m_firstPassenger = actor;
        }
    }
}

static inline void SetNextPassenger(CActor* actor, CActor* next) { actor->AddAssociatesIntermediate()->m_nextPassenger = next; }

void CActor::RemovePassenger(CActor* actor) {
    if (actor) {
        int isFound = 0;
        CActor* next = NextPassengerOf(actor);
        CActor* previous = 0;
        if (actor == PassengerOf(this)) {
            isFound = 1;
        } else {
            CActor* passenger = FindPassenger(this);
            while (passenger) {
                if (FindNextPassenger(passenger) == actor) {
                    previous = passenger;
                    isFound = 1;
                }
                passenger = FindNextPassenger(passenger);
                if (isFound) break;
            }
        }
        if (isFound) {
            if (!previous) AddAssociatesIntermediate()->m_firstPassenger = next;
            else previous->AddAssociatesIntermediate()->m_nextPassenger = next;
            SetNextPassenger(actor, 0);
            CActor* carrier = actor->m_associates.Get() ? actor->m_associates->m_carrier.Get() : 0;
            if (carrier == this) {
                if (!actor->m_associates.Get()) actor->AddAssociates();
                actor->m_associates->m_carrier.Link(0);
            }
        }
    }
}

// ---- Machines

void CActor::SetDrivingMachinePart(CActor* part) {
    EditConnections(this)->m_drivingMachinePart.Link(part);
    if (part) AddHeldPhysics(this);
}

void CActor::AddChannelConnection(CMachineConnection* connection) {
    if (connection) {
        addConnection(&EditConnections(this)->m_channels, connection);
        CActor* driven = connection->m_actor.Get();
        if (driven) {
            VectorOf<ActorRef>& drivers = EditConnections(driven)->m_channelDrivers;
            ActorRef* first = drivers.First();
            ActorRef* last = drivers.Last();
            const CActor* actor = this;
            int isFound = find_P17safe_ptr_6CActor__P6CActor___5x_stdFP17safe_ptr_6CActor_P17safe_ptr_6CActor_RCP6CActor(first, last, actor) != driven->m_connections->m_channelDrivers.Last() ? 1 : 0;
            if (!isFound) static_cast<ActorRefs&>(driven->m_connections->m_channelDrivers).push_back(SafeActor(this));
        }
    }
}

// ---- Particles and places on the mesh

CEmit* CActor::SpawnParticle(const char* name, ParticleRelationshipType relationship, int follows, int endsWithMode, int hasOffset, int isInActorSpace,
                             const vector3& position, const radian3& angles, const int hotPoint, unsigned int data) {
    matrix4 matrix;
    SetIdentity(matrix);
    if (hasOffset) {
        if (follows) {
            if (isInActorSpace) {
                SetAngles(matrix, angles);
                matrix.SetTranslation(position);
            } else {
                SetAngles(matrix, angles);
                if (hotPoint == -1) {
                    matrix.SetTranslation(position);
                } else {
                    matrix4 place;
                    GetHotPoint(hotPoint, place);
                    matrix.SetTranslation(place.GetTranslation());
                }
            }
        } else if (isInActorSpace) {
            matrix = ObjectToWorld(this);
            ::Turn(matrix, angles);
            const vector3& base = m_position;
            vector3 start = base + WorldDirection(position);
            matrix.SetTranslation(start);
        } else if (hotPoint == -1) {
            SetAngles(matrix, angles);
            const vector3& base = m_position;
            vector3 start(base.x + position.x, base.y + position.y, base.z + position.z);
            matrix.SetTranslation(start);
        } else {
            GetHotPoint(hotPoint, matrix);
        }
    } else if (!follows) {
        if (isInActorSpace) {
            if (hotPoint == -1) matrix = ObjectToWorld(this);
            else GetHotPoint(hotPoint, matrix);
        } else if (hotPoint == -1) {
            Place(matrix, m_position);
        } else {
            matrix4 place;
            GetHotPoint(hotPoint, place);
            matrix.SetTranslation(place.GetTranslation());
        }
    }
    CSpawnParticleVars vars;
    vars.m_actor.link(this);
    vars.m_hotPoint = hotPoint;
    vars.m_follows = follows;
    vars.m_isPositionOnly = isInActorSpace == 0;
    vars.m_trackingId = m_specialties.Get() ? m_specialties->m_trackingId : 0;
    vars.m_data = data;
    CEmit* emitter = m_level->m_particles->SpawnParticle(name, 1, matrix, &vars);
    if (emitter) {
        if (m_particlesAreSuppressed && relationship != 1 && Has(emitter->m_flags, 1)) emitter->SetRenderDisabled(1);
        int isFound = 0;
        for (ParticlePlace it = firstParticle(&m_followingParticles); !isFound && it != lastParticle(&m_followingParticles); ++it) {
            if ((*it).m_emitter == emitter) {
                (*it).m_endsWithMode = endsWithMode;
                isFound = 1;
                (*it).m_whenReleased = relationship;
            }
        }
        if (relationship == 1) {
            emitter->m_followed.Link(0);
            emitter->m_flags &= ~0x800;
            if (Has(emitter->m_flags, 0x1000)) emitter->m_flags |= 0x400;
            else emitter->m_flags &= ~0x400;
            RemoveFollowingParticle(emitter);
        }
    }
    return emitter;
}

static inline void SetAnglesOf(CMachineConnection& connection, const radian3& angles) { connection.m_angles = angles; }

void ConstrainByFormulaConnection(CActor& actor, CMachineConnection& connection, float time) {
    CActor* driven = connection.m_actor.Get();
    CMachinePartFormula& formula = connection.m_formula;
    float timeLeft = formula.Update(time);
    formula.ApplyValue(formula.Value(actor, connection.m_position, connection.m_angles, timeLeft), *driven, connection.m_drivenPosition);
    if (formula.m_kind != 2) {
        connection.m_drivenPosition = driven->m_position;
        connection.m_position = actor.m_position;
        connection.m_angles = actor.m_rotation.Angles();
    }
}

void CActor::GetHotPoint(int number, matrix4& matrix) const {
    SetIdentity(matrix);
    if (number < m_typeInfo->HotPointCount() && number >= 0) {
        const CHotPoint* point = m_typeInfo->HotPoint(number);
        if (point) {
            if (point->m_bone >= 0 && MeshIn(this) && MeshIn(this)->m_kind == 2 && IsUpdated(this)) {
                if (m_geometry) {
                    m_geometry->GetHotPoint(number, matrix);
                    const matrix4& toWorld = ObjectToWorld(this);
                    matrix = MultiplyAffine(toWorld, matrix);
                    matrix.AddTranslate(toWorld.TransformNoTranslate(vector3(0.0f, m_height, 0.0f)));
                }
            } else {
                vector3 position = m_position;
                matrix.AddTranslate(point->m_position);
                if (HasMatrixPart(this, kScaled)) ::Scale(matrix, m_scale);
                if (HasMatrixPart(this, kRotated)) {
                    if (m_rotation.m_isQuaternion) TurnFirst(matrix, m_rotation.m_quaternion);
                    else ::Turn(matrix, m_rotation.Angles());
                }
                if (HasMatrixPart(this, kOriented)) ::Turn(matrix, m_orientation);
                matrix.AddTranslate(position);
            }
        }
    }
}

void CActor::GetCollisionHotPoint(int number, matrix4& matrix) const {
    SetIdentity(matrix);
    if (number < m_typeInfo->HotPointCount() && number >= 0) {
        const CHotPoint* point = m_typeInfo->HotPoint(number);
        if (point) {
            if (point->m_bone >= 0 && MeshIn(this) && MeshIn(this)->m_kind == 2 && IsUpdated(this)) {
                if (m_geometry) {
                    m_geometry->GetCollisionHotPoint(number, matrix);
                    const matrix4& toWorld = ObjectToWorld(this);
                    matrix = MultiplyAffine(toWorld, matrix);
                    matrix.AddTranslate(toWorld.TransformNoTranslate(vector3(0.0f, m_height, 0.0f)));
                }
            } else {
                vector3 position = m_position;
                matrix.AddTranslate(point->m_position);
                if (HasMatrixPart(this, kScaled)) ::Scale(matrix, m_scale);
                if (HasMatrixPart(this, kRotated)) {
                    if (m_rotation.m_isQuaternion) TurnFirst(matrix, m_rotation.m_quaternion);
                    else ::Turn(matrix, m_rotation.m_angles);
                }
                if (HasMatrixPart(this, kOriented)) ::Turn(matrix, m_orientation);
                matrix.AddTranslate(position);
            }
        }
    }
}

// ---- What the type of the actor needs from its class: the numbers of the modes, which the file gives by name

void CActor::CreateModeTableLookup() {
    CActorTypeInfo* type = const_cast<CActorTypeInfo*>(m_typeInfo);
    const CActorModeInfoList* list = ModeHierarchy();
    const CActorModeInfo* info;
    if (!list) info = ModeTable();
    else info = list->m_infos;
    if (info && type && !type->m_modesAreFound) {
        while (info || list) {
            if (!info->m_id) {
                info = 0;
                if (list) {
                    list = list->m_next;
                    if (list) info = list->m_infos;
                }
            } else if (info->HasFlag(1)) {
                ++info;
            } else {
                const CActorModeInfo* next = info + 1;
                if (info->m_name) {
                    VectorOf<CActorTypeInfo::CModeInformation*>& modes = type->m_modes;
                    int isFound = 0;
                    unsigned int count = modes.Count();
                    for (unsigned int i = 0; i < count && !isFound; ++i) {
                        CActorTypeInfo::CModeInformation* mode = modes[i];
                        if (x_stricmp(mode->m_name, info->m_name) == 0) {
                            if (!mode->m_mode) mode->m_mode = info->m_id;
                            isFound = 1;
                        }
                    }
                    if (!isFound) Print__7CDebugIFiPCce(&lbl_80309C00, 0, "Actor '%s' Mode '%s' was not found\n", type->m_className, info->m_name);
                }
                info = next;
            }
        }
        type->m_modesAreFound = 1;
    }
}

void CActor::CreateAnimationTransitions() {
    CActorTypeInfo* type = const_cast<CActorTypeInfo*>(m_typeInfo);
    const CActorModeInfoList* list = ModeHierarchy();
    const CActorModeInfo* info;
    if (!list) info = ModeTable();
    else info = list->m_infos;
    if (info && type && !type->m_transitionsAreFound) {
        while (info || list) {
            if (!info->m_id) {
                info = 0;
                if (list) {
                    list = list->m_next;
                    if (list) info = list->m_infos;
                }
            } else if (info->HasFlag(1)) {
                ++info;
            } else {
                const CActorModeInfo* next = info + 1;
                if (info->m_name) {
                    VectorOf<CActorTypeInfo::CTransition*>& transitions = type->m_transitions;
                    unsigned int count = transitions.Count();
                    for (unsigned int i = 0; i < count; ++i) {
                        CActorTypeInfo::CTransition* transition = transitions[i];
                        if (x_stricmp(transition->m_name, info->m_name) == 0) {
                            if (!transition->m_mode) transition->m_mode = info->m_id;
                        }
                        VectorOf<CActorTypeInfo::CTransitionTarget>& targets = transition->m_targets;
                        CActorTypeInfo::CTransitionTarget* end = targets.Last();
                        for (CActorTypeInfo::CTransitionTarget* target = targets.First(); target != end; ++target) {
                            if (x_stricmp(target->m_name, info->m_name) == 0) {
                                if (!target->m_mode) target->m_mode = info->m_id;
                            }
                        }
                    }
                }
                info = next;
            }
        }
        type->m_transitionsAreFound = 1;
    }
}

void CActor::LoadMorphExpressions() {
    if (m_typeInfo) {
        int count = m_typeInfo->m_morphs.Size();
        if (count && m_geometry && m_geometry->m_mesh) {
            CStreamFileNamesList names(count);
            for (int i = 0; i < count; ++i) StringOf(names.m_names[i].m_morph) = StringOf(m_typeInfo->m_morphs[i]->m_file);
            m_geometry->m_mesh->LoadMorphExpressionStreams(&names);
        }
    }
}

// ---- Machine parts

void CActor::ResetMachineParts() {
    if (m_connections.IsSet() && m_connections->m_channels.HasItems()) {
        CMachineConnection** end = m_connections->m_channels.Last();
        for (CMachineConnection** it = m_connections->m_channels.First(); it != end; ++it) {
            CMachineConnection* connection = *it;
            if (connection->m_formula.m_kind != 2) {
                CActor* driven = connection->m_actor.Get();
                connection->m_drivenPosition = driven->m_position;
                connection->m_position = m_position;
                connection->m_angles = m_rotation.Angles();
            }
        }
    }
}

static inline void Destroy(CMachineConnection* connection) { delete connection; }
static inline int IsFinished(const CMachinePartFormula& formula) { return formula.m_timeLeft < 0.0f; }

void CActor::DriveMachineParts(float time) {
    if (m_connections.IsSet() && m_connections->m_drivenParts.HasItems()) {
        CMachineConnection** it = m_connections->m_drivenParts.First();
        while (it != m_connections->m_drivenParts.Last()) {
            CMachineConnection* connection = *it;
            CActor* driven = connection->m_actor.Get();
            if (!driven) {
                Destroy(*it);
                it = eraseConnection(&m_connections->m_drivenParts, it);
            } else {
                DriveMachinePart(*connection, time), ++it;
            }
        }
    }
    if (m_connections.IsSet() && m_connections->m_channels.HasItems()) {
        CMachineConnection** it = m_connections->m_channels.First();
        while (it != m_connections->m_channels.Last()) {
            CMachineConnection* connection = *it;
            int isDone = 0;
            CActor* driven = connection->m_actor.Get();
            if (!driven) {
                isDone = 1;
            } else {
                ConstrainByFormulaConnection(*this, *connection, time);
                if (IsFinished(connection->m_formula)) isDone = 1;
            }
            if (isDone) {
                Destroy(connection);
                it = eraseConnection(&m_connections->m_channels, it);
            } else {
                ++it;
            }
        }
    }
}

// ---- Animation

static inline int AnimationCount(const CMesh* mesh) { return mesh->m_animations ? mesh->m_animations->m_count : 0; }
static inline int NeedsAnimation(const CActor* actor, int animation, int playMode) {
    int result = 0;
    if (actor->m_geometry) {
        if (!actor->m_geometry->m_isLoaded) {
            result = 1;
        } else {
            CMesh* mesh = actor->m_geometry->m_mesh;
            if (mesh && animation != -1 && animation <= AnimationCount(mesh)
                && (actor->m_restartsAnimations || mesh->GetCurrentAnimation() != animation
                    || (mesh->GetCurrentAnimation() == animation && mesh->GetCurrentAnimationPlayMode() != playMode)
                    || (mesh->GetCurrentAnimation() == animation && mesh->GetAnimReachedEnd())))
                result = 1;
        }
    }
    return result;
}

int CActor::SetAnimation(int animation, float speed, Anim::ePlayMode playMode, CMesh::eBlendType blend, float duration, int, int) {
    int isNew = NeedsAnimation(this, animation, playMode);
    if (isNew) {
        int flags = 0;
        if (HasModeProperty(this, 16)) flags |= 1;
        if (HasModeProperty(this, 32)) flags |= 2;
        if (HasModeProperty(this, 64)) flags |= 4;
        if (HasModeProperty(this, 1)) flags |= 8;
        if (HasModeProperty(this, 2)) flags |= 16;
        if (HasModePropertyOrNone(this, 4)) flags |= 32;
        m_geometry->SetAnimation(CAnimData(animation, playMode, flags, speed, blend, duration, 0));
        m_animationHasEnded = 0;
        m_animationLoops = playMode == 0;
    }
    return isNew;
}

const CAnimationVariation* CActor::AnyModeAnimationFor(int mode) const {
    const CAnimationVariation* result = 0;
    const CActorModeInfo* info = FindModeInfo(this, mode);
    if (info) result = GetModeAnimation(info);
    return result;
}

int CActor::PlayAnyModeAnimation() {
    const CAnimationVariation* animation = 0;
    if (CurrentModeInfo(this)) animation = GetModeAnimation(CurrentModeInfo(this));
    if (animation) {
        CMesh::eBlendType blend;
        int first, second;
        float duration;
        GetTransitionDataBasedOnModeChange(blend, duration, first, second);
        SetAnimation(animation->m_animation, animation->m_speed, animation->m_playMode, blend, duration, first, second);
    }
    return animation ? 1 : 0;
}

// ---- Path

void CActor::SetPath(const CPath* path) {
    if (!path) {
        if (m_specialties.IsSet()) EditSpecialties(this)->m_path = path;
    } else {
        EditSpecialties(this)->m_path = path;
    }
    if (FollowerOf(this)) EditFollower(this)->SetPath(PathOf(path));
}

void CActor::SetPathFollower(CPathFollower* follower) {
    if (!follower) {
        if (m_specialties.IsSet()) Replace(EditSpecialties(this)->m_pathFollower, follower);
    } else {
        Replace(EditSpecialties(this)->m_pathFollower, follower);
    }
    if (FollowerOf(this)) EditFollower(this)->SetPath(PathOf(m_specialties.Get() ? m_specialties->m_path : 0));
}

void CActor::SetupPath(const CPath* path) {
    SetPath(path);
    if (path) {
        if (!FollowerOf(this)) Replace(EditSpecialties(this)->m_pathFollower, static_cast<CPathFollower*>(new CPrecisePathFollower));
        EditFollower(this)->SetPath(PathOf(path));
        EditFollower(this)->Start(*this);
    }
}

// ---- Joystick

void CActor::SetJoystick(const CJoystick& joystick) {
    AddJoystick(this);
    m_joystick->SetNumber(joystick.m_number);
    ReportJoystick(this);
}

void CActor::SetJoysticks() {
    AddJoystick(this);
    m_joystick->SetMultiple();
    ReportJoystick(this);
}

void CActor::SetInUseJoysticks() {
    AddJoystick(this);
    m_joystick->SetInUse();
    ReportJoystick(this);
}

static inline CMesh* MeshOf(const CGeometry* geometry) { return geometry->m_mesh; }  // INFERRED: probably a member
static inline CMesh* FindMesh(const CActor* actor) { return actor->m_geometry ? MeshOf(actor->m_geometry) : 0; }
static inline void TurnToWorld(const CActor* actor, vector3& direction) {
    const matrix4& matrix = ObjectToWorld(actor);
    if (actor->m_matrixParts != CActor::kMoved) Rotate(matrix, direction);
}

void CActor::HandleRootTranslate(const vector3& translation) {
    if (FindMesh(this)) {
        vector3 movement = translation;
        TurnToWorld(this, movement);
        AddTo(m_movement, movement);
    }
}

static inline int Number(const CActorJoystickInfo* joystick) { return joystick->m_joystick.m_number; }
static inline int JoystickNumber(const CActor* actor) { return actor->m_joystick ? Number(actor->m_joystick) : 8; }
static inline int IsStopped(const CControllers* clock, int player) { return clock->m_stoppedPlayers & (1 << player); }

void CActor::ActivateRumble(float strength, float) {
    if (JoystickNumber(this) <= 7) {
        const CControllers* clock = _g_Game->m_controllers;
        if (!IsStopped(clock, JoystickNumber(this)))
            RumblePlay__13CInputManagerFiiff(JoystickNumber(this), 0, _g_Game->m_controllers->m_seconds * _g_Game->m_controllers->m_scale * strength);
    }
}

#pragma implementation
#pragma interface




// CActor::dynamic_cast_info__6CActorCFv, slot 1 of the method table. It stays a plain function: the compiler puts the method table into the
// unit that defines the first virtual function, and retail has the table in another place.
extern "C" inline const CActor::dynamic_cast_info_type* dynamic_cast_info__6CActorCFv() {
    return &m_dynamic_cast_info__6CActor;
}

inline int CActor::dynamic_cast_type_is_in_hierarchy(const dynamic_cast_info_type* type, const dynamic_cast_info_type* current) {
    return type == current || (current && dynamic_cast_type_is_in_hierarchy(type, current->m_parent));
}

extern "C" inline const matrix4* Refresh__6CActorCFv(const CActor* self) {
    if (self->m_oldParts) {
        self->RecomputeMatrices(self->m_parent ? self->m_parent->Refresh() : 0);
        self->m_oldParts = 0;
    }
    return &self->m_objectToWorld;
}

// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
extern "C" inline const vector3* GetPosition__6CActorCFv(const CActor* self) {
    return &self->m_position;
}

// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
extern "C" inline const vector3* CurrentVelocity__6CActorCFv(const CActor* self) {
    const vector3* velocity;
    if (self->m_physics) velocity = &self->m_physics->m_velocity;
    else velocity = &CActor::m_ZeroVector;
    return velocity;
}

// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
extern "C" inline CActorHealth* AddHealthInfoIntermediate__6CActorFv(CActor* self) {
    if (!self->m_health.Get()) self->AddHealthInfo();
    return self->m_health.Get();
}

// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
extern "C" inline int HasPublicSettings__6CActorCFUi(const CActor* self, unsigned int settings) {
    return (self->m_settings & settings) ? 1 : 0;
}

inline vector3 CActor::CameraTrackingPosition() {
    return m_position;
}

// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
extern "C" inline const vector3* GetScale__6CActorCFv(const CActor* self) {
    return &self->m_scale;
}

// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
extern "C" inline unsigned char GetIsActive__6CActorCFv(const CActor* self) {
    return self->m_isActive;
}

inline int CActor::ShouldPlaySound(int) const {
    return 1;
}

extern "C" inline CActorAssociates* AddAssociatesIntermediate(CActor* self) {
    if (!self->m_associates.Get()) self->AddAssociates();
    return self->m_associates.Get();
}

// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
extern "C" inline CActorSpecialties* AddSpecialtiesIntermediate__6CActorFv(CActor* self) {
    if (!self->m_specialties.Get()) self->AddSpecialties();
    return self->m_specialties.Get();
}

inline int CActor::JoystickIsActive() const {
    const CActorJoystickInfo* joystick = m_joystick;
    int result = 0;
    if (joystick->m_isActive && !joystick->m_isMultiple) result = !joystick->m_isInUse;
    return result;
}

inline int CActor::JoysticksAreActive() const {
    return m_joystick->m_isActive && m_joystick->m_isMultiple;
}

inline int CActor::InUseJoysticksAreActive() const {
    return m_joystick->m_isActive && m_joystick->m_isInUse;
}

inline int CActor::GroundInfoIsActive() const {
    return m_specialties->m_groundInfo->m_isActive;
}

inline int CActor::LastJoystickId() const {
    if (m_joystick) return m_joystick->m_joystick.m_number;
    return 8;
}

inline void CActor::SetDefaultHistory(unsigned int item) {
    if (!m_specialties.Get()) AddSpecialties();
    SetHistoryItem__12CHistoryItemFUi(m_specialties->m_defaultHistory, item);
}

inline CActor* CActor::Make(const char* name, const char* className, const char* geometryFileName) {
    return new CActor(name, className, geometryFileName);
}

inline void CActor::HandlePortalCrossed(CPortal*, CActor*) {
    int hasAssociates = m_associates.IsSet();
    if (hasAssociates)
        m_associates->m_regions.clear();
}

inline void CActor::HandleImpendingPortalCrossing(CPortal*) {
    EndFollowingParticles();
}

inline CActor* CActor::DrivingMachinePart() const {
    if (m_connections.Get()) return m_connections->m_drivingMachinePart.Get();
    return 0;
}

inline void CActor::LoadGeometry(const char* fileName, int waits) {
    if (!fileName || !*fileName) return;
    UnloadGeometry();
    const char* streamFiles = m_typeInfo ? m_typeInfo->unknown76 : 0;
    SetGeometry(__ct__9CGeometryFP6CActorPCcPC20CStreamFileNamesList(
        CGeometry::operator new(56), this, fileName, streamFiles));
    if (waits)
        while (!ResourcesAreLoaded()) _STDIO_Synchronize();
}

inline void CActor::UnloadGeometry() {
    if (m_geometry) {
        RemoveComplexCollisionGeometry();
        SetGeometry(0);
    }
}

inline int CActor::ResourcesAreLoaded() const {
    if (m_geometry) return m_geometry->m_isLoaded;
    return !*GeometryFileName();
}

inline void CActor::RemoveComplexCollisionGeometry() {
    int hasCollision = m_collision.IsSet();
    if (hasCollision) {
        for (int i = m_collision->m_parts.Size() - 1; i >= 0; --i)
            if (m_collision->m_parts.At(i)->m_info.m_kind == 4) m_collision->RemovePart(i);
        RefreshCollisionGeometry();
        RefreshWorldSphere();
    }
}

inline void CActor::HandleMeshLoaded(CGeometry* geometry) {
    SetGeometry(geometry);
    if (Mesh()) {
        const CBounds* bounds = Bounds();
        if (bounds) Mesh()->SetBounds(&bounds->m_center);
    }
    AddComplexCollisionGeometry();
    if (ActorCanSkipTurningCollisions__FRC6CActor(*this)) m_privateSettings |= 4;
    CreateMeshHotPoints();
}

inline void CActor::HandleAnimationsLoaded(CGeometry* geometry) {
    SetGeometry(geometry);
    CreateAnimationTransitions();
    LoadMorphExpressions();
}

inline void CActor::HandleAllResourcesLoaded(CGeometry* geometry) {
    SetGeometry(geometry);
    RemoveGridPlacements();
    RefreshCollisionGeometry();
    RefreshWorldSphere();
    SetGridPlacements();
}

inline void CActor::ForceRefresh() {
    m_oldParts |= kEveryPart;
}



inline void CActor::AttachChild(CActor* child) {
    pushChild(&m_children, child);
    child->m_parent = this;
}

inline void CActor::AttachAdministrativeChild(CActor* child) {
    pushChild(&m_children, child);
    child->m_administrativeParent = this;
}

inline void CActor::DetachChild(CActor* child) {
    eraseChild(&m_children, child, 0);
    child->m_administrativeParent = child->m_parent = 0;
}

inline void CActor::AddChild(CActor* child) {
    if (m_level) m_level->SpawnActor(child, this);
    else {
        pushChild(&m_children, child);
        child->m_parent = this;
    }
}

inline void CActor::RemoveChild(CActor* child) {
    if (m_level) m_level->RemoveActor(child);
    else {
        eraseChild(&m_children, child, 0);
        child->m_administrativeParent = child->m_parent = 0;
    }
}

inline CActor* CActor::GetChild(unsigned int index) const {
    CActorSiblings::iterator it = const_cast<CActorSiblings&>(m_children).begin();
    while (index && it != const_cast<CActorSiblings&>(m_children).end()) {
        it.m_actor = static_cast<CActorSiblingLinks*>(it.m_actor)->m_next;
        --index;
    }
    return it.m_actor;
}

inline void CActor::HandleHey(CActor&, CActor*, const char*, float) {}

inline CMesh* CActor::Mesh() {
    if (m_geometry) return m_geometry->m_mesh;
    return 0;
}

inline const CMesh* CActor::Mesh() const {
    return m_geometry ? m_geometry->m_mesh : 0;
}

inline const void* CActor::Skeleton() const {
    CGeometry* geometry = m_geometry;
    const void* result = 0;
    CMesh* mesh = geometry ? geometry->m_mesh : 0;
    if (mesh && mesh->m_kind == 2) {
        CMesh* current = m_geometry ? m_geometry->m_mesh : 0;
        result = static_cast<CSkeletonMesh*>(current)->m_resource + 80;
    }
    return result;
}

inline CActor* CActor::RootOwner() const {
    const CActor* actor = this;
    while (actor->m_parent) actor = actor->m_parent;
    return const_cast<CActor*>(actor);
}

static inline float clampScale(const float& value, float minimum) {
    return x_std::max(value, minimum);
}

inline void CActor::SetPosition(float x, float y, float z) {
    m_oldParts |= kMoved;
    m_position.Set(x, y, z);
    SetGridPlacements();
}

inline void CActor::SetPosition(const vector3& position) {
    m_oldParts |= kMoved;
    m_position = position;
    SetGridPlacements();
}

inline vector3 CActor::BasePosition() const {
    vector3 result = m_position;
    result.y += m_height * GetScale()->y;
    return result;
}

inline void CActor::SetRotations(float x, float y, float z) {
    m_rotation.EditAngles().Set(x, y, z);
    m_oldParts |= kRotated;
}

inline void CActor::SetRotations(const radian3& angles) {
    m_rotation.EditAngles() = angles;
    m_oldParts |= kRotated;
}

inline void CActor::SetOrientation(const radian3& angles) {
    m_orientation = angles;
    m_oldParts |= kOriented;
}

inline void CActor::GetUnscaledWorldDirection(vector3& direction) const {
    if (m_oldParts) {
        RecomputeMatrices(m_parent ? m_parent->Refresh() : 0);
        m_oldParts = 0;
    }
    const matrix4& matrix = m_objectToWorld;
    if (m_matrixParts & kScaled) {
        direction.x /= m_scale.x;
        direction.y /= m_scale.y;
        direction.z /= m_scale.z;
    }
    float x = direction.x, y = direction.y, z = direction.z;
    direction.x = matrix.M[0][0] * x + matrix.M[1][0] * y + matrix.M[2][0] * z;
    direction.y = matrix.M[0][1] * x + matrix.M[1][1] * y + matrix.M[2][1] * z;
    direction.z = matrix.M[0][2] * x + matrix.M[1][2] * y + matrix.M[2][2] * z;
}

inline void CActor::GetRotations(radian3* angles) const {
    *angles = m_rotation.Angles();
}

inline void CActor::SetRotation(const quaternion& rotation) {
    m_rotation.Set(rotation);
    m_oldParts |= kRotated;
}

inline void CActor::ResetScale() {
    m_scale.Set(s_constants[38], s_constants[38], s_constants[38]);
    m_oldParts |= kScaled;
    RefreshWorldSphere();
}

inline void CActor::SetScale(float x, float y, float z) {
    m_scale.x = clampScale(x, s_constants[39]);
    m_scale.y = clampScale(y, s_constants[39]);
    m_scale.z = clampScale(z, s_constants[39]);
    m_oldParts |= kScaled;
    RefreshWorldSphere();
}

inline void CActor::SetScale(const vector3& scale) {
    m_scale.x = clampScale(scale.x, s_constants[40]);
    m_scale.y = clampScale(scale.y, s_constants[40]);
    m_scale.z = clampScale(scale.z, s_constants[40]);
    m_oldParts |= kScaled;
    RefreshWorldSphere();
}

static inline int CollidesAlready(const CActor* actor) {
    if (!(actor->m_privateSettings & 32)) return 0;
    return 1;
}

inline void CActor::SetActive(int isActive) {
    int old = m_isActive;
    m_isActive = isActive;
    if (isActive != old) {
        if (isActive) SuppressParticles(0);
        else SuppressParticles(1);
    }
    if (m_timers.IsSet()) {
        if (m_timers.IsNull()) AddTimers();
        m_timers->m_hide = isActive ? s_constants[42] : s_constants[43];
    }
    SetUpdateGridPlacement();
    SetRenderGridPlacement();
}

inline void CActor::SetCollision(float radius, int isSphere) {
    if (!m_collision.Get()) m_collision.Set(new CCollisionGeometry);
    m_collision->Clear();
    if (isSphere) m_collision->AddSpherePart(radius);
    m_collision->m_radius = radius;
    if ((m_collidesWith | m_onlyTouches) && !CollidesAlready(this)) SetCollides(1);
    RefreshWorldSphere();
}

static inline CPlatformBehaviour* PlatformOf(CActor& actor) {
    if (!actor.m_specialties.Get()) return 0;
    return actor.m_specialties->Platform();
}
static inline CBounceBehaviour* BouncerOf(CActor& actor) {
    if (!actor.m_specialties.Get()) return 0;
    return actor.m_specialties->Bouncer();
}
static inline CDamageBehaviour* DamagerOf(CActor& actor) {
    if (!actor.m_specialties.Get()) return 0;
    return actor.m_specialties->Damager();
}
static inline int KeepsParticles(const CActor* actor) {
    if (!(actor->m_privateSettings & CActor::kParticlesAreIndependent)) return 0;
    return 1;
}
static inline float larger(float x, float y) { return x >= y ? x : y; }

inline void CActor::AddUpdateFunction(int priority, UpdateFunction function) {
    UpdateEntry* place = m_updateFunctions.First();
    int isFound = 0;
    for (UpdateEntry* it = place; !isFound && it != m_updateFunctions.Last(); ++it) {
        if (it->m_function == function) isFound = 1;
        else if (priority > it->m_priority) place = it + 1;
    }
    if (!isFound) {
        if (place == m_updateFunctions.Last()) {
            UpdateEntry empty = {0, 0};
            appendUpdate(&m_updateFunctions, empty);
            place = m_updateFunctions.Last() - 1;
        } else {
            UpdateEntry empty = {0, 0};
            place = insertUpdate(&m_updateFunctions, place, empty);
        }
        place->m_function = function;
        place->m_priority = priority;
    }
}

inline void CActor::UpdateHealth(CActor& actor, float time) {
    float& timer = actor.m_health->m_hitStunLeft;
    if (timer > 0.0f) {
        timer -= time;
        if (timer < 0.0f) timer = 0.0f;
    }
}

inline void CActor::UpdateActorMode(CActor& actor, float time) {
    int runs = 0;
    if (actor.m_mode.IsSet() && actor.m_mode->m_isUpdated && actor.GetIsActive()) runs = 1;
    if (runs) actor.UpdateMode(time);
}

inline void CActor::UpdateBehaviours(CActor& actor, float time) {
    actor.SetBehaviours()->Update(time);
}

inline void CActor::UpdatePlatformBehaviour(CActor& actor, float time) {
    CPlatformBehaviour* platform = PlatformOf(actor);
    int sagWasReached = platform->SagWasReached();
    int hasReturned = platform->HasReturned();
    platform->Update(actor, time);
    int changes = 0;
    if (!sagWasReached && platform->SagWasReached()) changes |= 1;
    if (!hasReturned && platform->HasReturned()) changes |= 2;
    if (changes) actor.HandleCause(35, 0, &changes);
}

inline void CActor::UpdateBouncer(CActor& actor, float time) {
    CBounceBehaviour* bouncer = BouncerOf(actor);
    if (bouncer->m_timeLeft > 0.0f) bouncer->m_timeLeft = larger(0.0f, bouncer->m_timeLeft - time);
}

inline void CActor::UpdateDamager(CActor& actor, float time) {
    CDamageBehaviour* damager = DamagerOf(actor);
    if (damager->m_timeLeft > 0.0f) damager->m_timeLeft = larger(0.0f, damager->m_timeLeft - time);
}

inline void CActor::UpdateTimeEvents(CActor& actor, float time) {
    if (actor.m_timeEvents.IsSet()) updateEvents(actor.m_timeEvents.Get(), actor, time);
}

inline void CActor::HandleChangeInUpdateStatus(int isUpdated) {
    if (isUpdated) {
        if (m_sounds.IsSet()) unsuppressSound(m_sounds.Get());
        int change = 1;
        HandleCause(8, 0, &change);
    } else {
        if (m_sounds.IsSet()) m_sounds->SuppressSound(CSounds::kSuppressedByUpdate);
        int change = 2;
        HandleCause(8, 0, &change);
    }
}

inline void CActor::HandleChangeInRenderStatus(int isRendered) {
    int isSuppressed = 0;
    if (!isRendered && !KeepsParticles(this)) isSuppressed = 1;
    SuppressParticles(isSuppressed);
}

static inline int ContactKind(const CActor& actor, int special, int normal) {
    return actor.HasSetting(256) ? special : normal;
}

inline int CActor::DetermineCollisionStatus(const CActor& from, const CActor& to, const CCollision& collision) {
    int result = 0;
    float y = collision.m_contact.m_normal.y;
    float faceY = collision.FaceNormal().y;
    if (y >= s_floorSlope || faceY >= s_floorSlope)
        result = static_cast<unsigned char>(ContactKind(to, 3, 2));
    else if (y >= s_steepSlope || faceY >= s_steepSlope)
        result = static_cast<unsigned char>(ContactKind(to, 12, 8));
    return result;
}

inline int CActor::HandleCollisionFromParticle(CParticle&, const CCollision&) { return 1; }
inline void CActor::HandleEntryIntoRegion(CRegion&) {}
inline void CActor::HandleExitFromRegion(CRegion&) {}

inline void CActor::HandleNudge(unsigned int nudge, float) {
    if (nudge) m_isNudged = 1;
}

inline void CActor::HandleSpawnedParticle(CParticle&, const char*) {}

inline vector3 CActor::ForwardInWorld() const { return UnscaledWorldDirection(m_Forward); }
inline vector3 CActor::BackwardInWorld() const { return UnscaledWorldDirection(m_Backward); }
inline vector3 CActor::RightwardInWorld() const { return UnscaledWorldDirection(m_Rightward); }
inline vector3 CActor::LeftwardInWorld() const { return UnscaledWorldDirection(m_Leftward); }
inline vector3 CActor::UpwardInWorld() const { return UnscaledWorldDirection(m_Upward); }

inline void CActor::HandleExitByActor(CActor& other) {
    if (m_isActive) HandleCause(13, &other, 0);
}

inline int CActor::Move(const vector3& movement, CCollisionSubspace* subspace, int flags) {
    CCollision collision;
    CCollisionResponse response;
    response.m_flags = flags;
    return Move(movement, collision, response, subspace);
}

inline void CActor::ClearShove() {
    vector3* shove = &m_shove;
    shove->x = shove->y = shove->z = lbl_80267C74;
}

inline void CActor::HandleBeingCrushed(CActor*) {}
inline void CActor::HandleCrushingOther(CActor&) {}

inline void CActor::SetRendered(int isRendered) {
    if (isRendered) AddPublicSetting(kIsRendered);
    else RemovePublicSetting(kIsRendered);
    int isIndependent = HasPrivateSetting(kParticlesAreIndependent);
    if (!isIndependent) SuppressParticles(!isRendered);
}

extern "C" inline void __tcf_0_Actor_cpp() { s_noAutoSpin.~CAutoSpin(); }

// The sphere in the scale of the geometry
static inline float RadiusInActor(const CActor* actor, float radius, const float& one) {
    if (actor->m_matrixParts & CActor::kScaled) radius *= one / actor->m_scale.x;
    return radius;
}

inline int CActor::FindClosestBlockingCollisionFromSphere(CCollision& collision, const vector3& start, const vector3& movement, float radius) const {
    int isFound = 0;
    if (Collides(this) && m_collision.IsSet()) {
        isFound = m_collision->FindClosestBlockingCollisionFromSphere(collision, *this, start, movement, RadiusInActor(this, radius, lbl_80267C78));
        if (isFound) collision.SetSourceAndTargetInfo(0, this, start, movement);
    }
    return isFound;
}

inline int CActor::FindClosestBlockingCollisionFromSphere(CCollision& collision, const vector3& start, const vector3& movement, float radius,
                                                          unsigned int faces) const {
    int isFound = 0;
    if (Collides(this) && m_collision.IsSet()) {
        isFound = m_collision->FindClosestBlockingCollisionFromSphere(collision, *this, start, movement, RadiusInActor(this, radius, lbl_80267C7C), faces);
        if (isFound) collision.SetSourceAndTargetInfo(0, this, start, movement);
    }
    return isFound;
}

inline void CActor::HandleScaleCollisions(const vector3& scale, int isNew, const CActor* ignored) {
    if (Collides(this) && m_collision.IsSet()) m_level->HandleScaleCollisions(*this, scale, isNew, ignored);
}

inline int CActor::ClosestPartWhichIntersectsSphere(vector3& hit, const vector3& center, float radius, unsigned int faces) const {
    int part = -1;
    if (Collides(this) && m_collision.Get()) {
        vector3 local = LocalPosition(center);
        part = m_collision->ClosestPartWhichIntersectsSphere(hit, local, radius / m_scale.x, *this, faces);
    }
    if (part >= 0) hit = WorldPosition(hit);
    return part;
}

inline int CActor::SendMessageTo(CActor* to, int message, const void* first, const void* second) {
    return SendMessageFrom(to, message, first, second);
}

inline int CActor::SendMessageFrom(CActor* to, int message, const void* first, const void* second) {
    int isHandled = 0;
    if (to) isHandled = to->HandleMessage(this, message, first, second);
    return isHandled;
}

inline int CActor::HandleMessage(CActor*, int, const void*, const void*) { return 0; }

inline void CActor::End() {
    EndFollowingParticles();
    if (!m_hasEnded) {
        m_isActive = 0;
        m_hasEnded = 1;
        if (m_level) m_level->EndActor(this);
        RemoveGridPlacements();
    }
}

inline void CActor::SetTimer(float time) {
    if (!m_timers.Get()) AddTimers();
    m_timers->m_time = time;
}

// Both retail functions return immediately.
inline void CActor::HandleTimer() {}
inline void CActor::HandleTimerN(int) {}

inline void CActor::AddLinks() {
    if (!m_links.Get()) m_links.Set(new CLinks);
}

static inline CMesh* MeshOf(const CActor* actor) {
    if (actor->m_geometry) return MeshOf(actor->m_geometry);
    return 0;
}

inline void* CActor::GetCurrentAnimationFile() {
    return MeshOf(this)->GetCurrentAnimationFile();
}

inline float CActor::PreviousAnimationTime() const {
    return m_timeEvents.Get() ? m_timeEvents->m_previousAnimation : lbl_80267C8C;
}
inline float CActor::CurrentAnimationTime() const {
    return m_timeEvents.Get() ? m_timeEvents->m_currentAnimation : lbl_80267C90;
}
inline float CActor::PreviousActorTime() const {
    return m_timeEvents.Get() ? m_timeEvents->m_previousTime : lbl_80267C94;
}
inline float CActor::CurrentActorTime() const {
    return m_timeEvents.Get() ? m_timeEvents->m_currentTime : lbl_80267C98;
}
inline int CActor::ProcessingAnimationTimeLinks() const {
    return m_timeEvents.Get() ? m_timeEvents->m_mode == 2 : 0;
}

inline void CActor::HandleTriggeredLinkEvent(unsigned char, CActor*) {}
inline void CActor::HandleDeath() { HandleCause(22, 0, 0); }

static inline float smaller(float x, float y) { return x <= y ? x : y; }
static inline CActorHealth* HealthOf(const CActor* actor) {
    if (!actor->m_health.Get()) return 0;
    return actor->m_health.Get();
}
static inline float MaximumHealthOf(const CActor* actor) {
    if (actor->m_health.Get()) return actor->m_health->m_maximumHealth;
    float none = lbl_80267C9C;
    float& result = none;
    return result;
}

inline void CActor::GainHealth(float amount, int isLimited, const CCollision*) {
    if (!m_isActive || !HealthOf(this) || !(amount > lbl_80267C9C)) return;
    CActorHealth* health = m_health.Get();
    health->m_health += amount;
    if (isLimited) health->m_health = smaller(health->m_health, MaximumHealthOf(this));
}

inline void CActor::HandleHold() { HandleCause(26, 0, 0); }
inline void CActor::HandleRelease() { HandleCause(37, 0, 0); }

inline int CActor::CanBePickedUp(const CActor& other) const {
    return HasKind(kCanBePickedUp) && other.HasKind(kCanPickUp);
}
inline int CActor::CanPickUp(const CActor& other) const {
    return HasKind(kCanPickUp) && other.HasKind(kCanBePickedUp);
}

inline void CActor::PickUp(CActor& other) {
    other.HandleBeingPickedUp(*this);
    HandlePickUp(other);
}
inline void CActor::HandlePickUp(CActor& other) { HandleCause(34, &other, 0); }
inline void CActor::HandleBeingPickedUp(CActor& other) { HandleCause(33, &other, 0); }
inline void CActor::HandleNotBeingPickedUp(CActor& other) { HandleCause(30, &other, 0); }

inline int CActor::LoadSound(const CSoundInfo& sound, int option) {
    int result = 0;
    if (!SubsystemControl__13DebugSettings[1]) {
        if (!m_sounds.Get()) m_sounds.Set(new CSounds);
        result = LoadSound__7CSoundsFRC10CSoundInfoii(m_sounds.Get(), sound, option, 1);
    }
    return result;
}

inline void CActor::HandlePlayedSound(const CSoundInfo&, int, int count, int isEnabled) {
    if (isEnabled && count > 0) m_privateSettings |= 0x200000;
}

inline const CActorModeInfo* CActor::ModeTable() const {
    return m_typeInfo ? m_typeInfo->m_modeTable : 0;
}
inline const CActorModeInfoList* CActor::ModeHierarchy() const { return 0; }

static inline const char* NameOf(const CActorMode* mode) {
    if (mode->m_info) return mode->m_info->m_name;
    return lbl_80267608;
}

inline void CActor::ResetModeInfo() {
    if (m_mode.IsSet()) m_mode->Reset();
}

inline const char* CActor::ModeName() const {
    const char* name;
    if (m_mode.Get()) name = NameOf(m_mode.Get());
    else name = lbl_80267608;
    return name;
}

inline int CActor::HasAnyModeFlags(int flags) const {
    if (m_mode.Get()) return m_mode->HasFlag(flags);
    return 0;
}

inline void CActor::SetModeUpdated(int isUpdated) {
    CActorMode* mode = m_mode.Get();
    if (!mode) {
        if (isUpdated) return;
        AddActorMode();
        mode = m_mode.Get();
    }
    mode->m_isUpdated = isUpdated;
}

inline void CActor::SetModeIsManaged(int isManaged) {
    CActorMode* mode = m_mode.Get();
    if (!mode) {
        if (isManaged) return;
        AddActorMode();
        mode = m_mode.Get();
    }
    mode->m_isManaged = isManaged;
}

inline void CActor::SetModeTaskList(const ModeTask* tasks) {
    m_mode->m_firstTask = tasks;
    m_mode->m_task = tasks;
}

inline int CActor::SetMode(int id) {
    return SetMode(id, 0);
}

inline int CActor::SetMode(const char* name) {
    return SetMode(name, 0);
}

inline int CActor::SetMode(const char* name, int option) {
    int result = 0;
    if (name) {
        const CActorModeInfo* info = ModeInfo(name);
        if (info) result = SetMode(info->m_id, option);
    }
    return result;
}

inline const CActorModeInfo* CActor::ModeInfo(int id) const {
    const CActorModeInfo* result = 0;
    const CActorModeInfoList* list = ModeHierarchy();
    const CActorModeInfo* info;
    if (!list) info = ModeTable();
    else info = list->m_infos;
    while (!result && (info || list)) {
        if (!info->m_id) {
            info = 0;
            if (list) {
                list = list->m_next;
                if (list) info = list->m_infos;
            }
        } else {
            if (info->m_id == id) result = info;
            ++info;
        }
    }
    if (result && result->HasFlag(1)) result = 0;
    return result;
}

inline const CActorModeInfo* CActor::ModeInfo(const char* name) const {
    const CActorModeInfo* result = 0;
    const CActorModeInfoList* list = ModeHierarchy();
    const CActorModeInfo* info;
    if (!list) info = ModeTable();
    else info = list->m_infos;
    while (!result && (info || list)) {
        if (!info->m_id) {
            info = 0;
            if (list) {
                list = list->m_next;
                if (list) info = list->m_infos;
            }
        } else {
            if (!x_stricmp(info->m_name, name)) result = info;
            ++info;
        }
    }
    if (result && result->HasFlag(1)) result = 0;
    return result;
}



static inline CCounters* CountersOf(CActor* actor) {
    if (!actor->m_specialties.IsNull()) return actor->m_specialties->Counters();
    return 0;
}
static inline CPlatformBehaviour* PlatformOf(CActor* actor) {
    if (!actor->m_specialties.IsNull()) return actor->m_specialties->Platform();
    return 0;
}
static inline CActor* FirstPassengerOf(CActor* actor) {
    if (!actor->m_associates.IsNull()) return actor->m_associates->FirstPassenger();
    return 0;
}

inline void CActor::HoldCounter(int counter) {
    int isMissing = m_specialties.IsNull();
    CCounters* counters = isMissing ? 0 : m_specialties->Counters();
    if (counters) CountersOf(this)->Hold(counter);
}

inline void CActor::ReleaseCounter(int counter) {
    int isMissing = m_specialties.IsNull();
    CCounters* counters = isMissing ? 0 : m_specialties->Counters();
    if (counters) CountersOf(this)->Release(counter);
}

inline CBehaviour* CActor::AddBehaviour(CBehaviour* behaviour, int starts) {
    if (!behaviour->m_owner) behaviour->m_owner = this;
    addBehaviour(SetBehaviours(), behaviour);
    if (starts) behaviour->Start();
    return behaviour;
}

inline void CActor::SetCarrier(CActor* carrier) {
    CActor* old = m_associates.Get() ? m_associates->m_carrier.Get() : 0;
    if (old != carrier) {
        if (!m_associates.Get()) AddAssociates();
        if (old) {
            m_associates->m_carrier.Link(0);
            old->RemovePassenger(this);
        }
        m_associates->m_carrier.Link(carrier);
        if (carrier) m_associates->m_carrier->AddPassenger(this);
    }
}

inline void CActor::RemoveAllPassengers() {
    for (;;) {
        int isMissing = m_associates.IsNull();
        CActor* first = isMissing ? 0 : m_associates->FirstPassenger();
        if (!first) break;
        RemovePassenger(FirstPassengerOf(this));
    }
}

inline CActor* CActor::CheckForSpecialCarrier() const { return 0; }

inline void CActor::HandleCarrierChange(CActor* from, CActor* to) {
    if (from != to) {
        if (from) from->HandlePassengerDisembarks(this);
        if (to && (to->m_settings & kCarriesPassengers)) to->HandlePassengerEmbarks(this);
    }
}

inline void CActor::HandlePassengerEmbarks(CActor* passenger) {
    if (m_isActive) {
        HandleCause(10, passenger, 0);
        int isMissing = m_specialties.IsNull();
        CPlatformBehaviour* platform = isMissing ? 0 : m_specialties->Platform();
        if (platform) PlatformOf(this)->HandlePassengerEmbarks(*this, passenger);
    }
}

inline void CActor::HandlePassengerDisembarks(CActor* passenger) {
    if (m_isActive) {
        HandleCause(9, passenger, 0);
        int isMissing = m_specialties.IsNull();
        CPlatformBehaviour* platform = isMissing ? 0 : m_specialties->Platform();
        if (platform) PlatformOf(this)->HandlePassengerDisembarks(*this, passenger);
    }
}

inline int CActor::DrivenMachinePartCount() const {
    int count;
    if (m_connections.Get()) count = m_connections->m_drivenParts.Size();
    else count = 0;
    return count;
}

inline CActor* CActor::DrivenMachinePart(int index) const {
    return m_connections->m_drivenParts.At(index)->m_actor.Get();
}

inline void CActor::AddDrivenMachinePart(CMachineConnection* part) {
    if (part) {
        if (!m_connections.Get()) m_connections.Set(new CActorChannelConnections);
        push_back__Q25x_std72vector_P18CMachineConnection_Q25x_std32allocator_P18CMachineConnection__FRCP18CMachineConnection(
            &m_connections->m_drivenParts, part);
    }
}

inline CMachineConnection* CActor::FindMachineConnection(CActor* actor) const {
    CMachineConnection* result = 0;
    if (m_connections.IsSet()) {
        for (CMachineConnection** it = m_connections->m_drivenParts.First();
             !result && it != m_connections->m_drivenParts.Last(); ++it) {
            if ((*it)->m_actor.Get() == actor) result = *it;
        }
    }
    return result;
}

inline int CActor::RemoveDrivenMachinePart(CActor* actor) {
    int isRemoved = 0;
    if (m_connections.IsSet()) {
        CMachineConnection** it = m_connections->m_drivenParts.First();
        while (it != m_connections->m_drivenParts.Last()) {
            if ((*it)->m_actor.Get() == actor) {
                isRemoved = 1;
                delete *it;
                it = eraseConnection(&m_connections->m_drivenParts, it);
            } else {
                ++it;
            }
        }
    }
    return isRemoved;
}

inline int CActor::ChannelConnectionCount() const {
    int count;
    if (m_connections.Get()) count = m_connections->m_channels.Size();
    else count = 0;
    return count;
}

inline CMachineConnection* CActor::ChannelConnection(int index) {
    return m_connections->m_channels.At(index);
}

inline void CActor::RemoveChannelConnection(int index) {
    CMachineConnection** it = m_connections->m_channels.First() + index;
    CMachineConnection* connection = *it;
    CActor* target = connection->m_actor.Get();
    eraseConnection(&m_connections->m_channels, it);
    delete connection;
    if (!HasChannelConnectionThatDrives(target)) target->RemoveChannelDriver(this);
}

inline int CActor::HasChannelConnectionThatDrives(const CActor* actor) const {
    int isFound = 0;
    if (actor && m_connections.IsSet()) {
        for (CMachineConnection** it = m_connections->m_channels.First();
             it != m_connections->m_channels.Last() && !isFound; ++it)
            isFound = (*it)->m_actor.Get() == actor;
    }
    return isFound;
}

inline int CActor::ChannelDriverCount() const {
    int count;
    if (m_connections.Get()) count = m_connections->m_channelDrivers.Size();
    else count = 0;
    return count;
}

inline CActor* CActor::ChannelDriver(int index) const {
    if (m_connections.Get()) return m_connections->m_channelDrivers.m_first[index]();
    return 0;
}

inline void CActor::RemoveChannelDriver(const CActor* driver) {
    if (m_connections.IsSet() && driver) {
        ActorRef* it = findDriver(m_connections->m_channelDrivers.First(), m_connections->m_channelDrivers.Last(), driver);
        if (it != m_connections->m_channelDrivers.Last()) eraseDriver(&m_connections->m_channelDrivers, it);
    }
}

inline char* CActor::Summarize(char* text, int) const { return text; }
inline const char* CActor::IdText() const { return lbl_80267608; }
inline int CActor::ShouldCollideWith(const CActor&) const { return 1; }

inline CActor* CActor::SpawnActor(const char* className, const char* name, const vector3* localOffset, const vector3* worldOffset) {
    vector3 position = m_position;
    if (localOffset) position += WorldDirection(*localOffset);
    if (worldOffset) position += *worldOffset;
    CActor* actor = m_level->SpawnActor(m_specialties.Get() ? m_specialties->m_trackingId : 0, className, name, position, 0);
    HandleSpawnedActor(*actor);
    return actor;
}

inline void CActor::HandleSpawnedActor(CActor& spawner) {
    AddAssociatesIntermediate()->m_spawned.Link(&spawner);
    HandleCause(41, this, 0);
    spawner.HandleBeingSpawned(*this);
}
inline void CActor::HandleBeingSpawned(CActor&) {}

inline void CActor::CreateMeshHotPoints() {
    if (MeshOf(this) && m_typeInfo && m_typeInfo->m_attachPoints) {
        CMesh* mesh = MeshOf(this);
        mesh->SetHotPoints(m_typeInfo->m_attachPoints, m_typeInfo->HotPointCount());
    }
}

inline void CActor::HandleEndOfAnimation() { HandleCause(16, 0, 0); }
inline void CActor::HandleBeingAddedToLevel() {}
inline void CActor::HandleBeingRemovedFromLevel() { RemoveGridPlacements(); }

inline int CActor::CanFacilitateNavigationLink(const CActor& other, const CNavLink& link, int step) const {
    return other.CanCrossNavigationLink(link, step);
}
inline int CActor::CanCrossNavigationLink(const CNavLink&, int) const { return 0; }
inline int CActor::DriveMachinePart(CMachineConnection& connection, float) { return connection.Update(); }

inline int CActor::IsFacing(const vector3& position) const { return LocalPosition(position).z < lbl_80267CA0; }

inline int CActor::IsFacing2D(const vector3& position) const {
    vector3 forward = UnscaledWorldDirection(m_Forward);
    forward.y = lbl_80267CA4;
    return forward.Dot(position - PositionOf(this)) > lbl_80267CA4;
}

inline float CActor::YawTo(const vector3& position) const { return YawTo(position.x, position.z); }
extern "C" inline float YawTo__6CActorCFff(const CActor* self, float x, float z) {
    float yaw = self->WorldYawTo(x, z);
    return x_MinAngleDiff__Fff(yaw, self->m_rotation.Angles().y + OrientationOf(self).y);
}
inline float CActor::YawTo(const CActor& other) const { return YawTo(other.m_position.x, other.m_position.z); }
inline float CActor::WorldYawTo(const vector3& position) const { return WorldYawTo(position.x, position.z); }
inline float CActor::WorldYawTo(float x, float z) const { return x_atan2__Fff(PositionOf(this).x - x, PositionOf(this).z - z); }
inline float CActor::PitchTo(const vector3& position) const {
    return x_MinAngleDiff__Fff(WorldPitchTo(position), m_rotation.Angles().x);
}
inline float CActor::PitchTo(const CActor& other) const {
    return x_MinAngleDiff__Fff(WorldPitchTo(other.m_position), m_rotation.Angles().x);
}
inline float CActor::WorldPitchTo(const vector3& position) const {
    float dx = position.x - PositionOf(this).x;
    float dy = position.y - PositionOf(this).y;
    float dz = position.z - PositionOf(this).z;
    return x_atan2__Fff(dy, x_sqrt__Ff(dx * dx + dz * dz));
}

inline int CActor::SetAnimation(const CAnimationVariation& animation, CMesh::eBlendType blend, float duration, int first, int second) {
    return SetAnimation(animation.m_animation, animation.m_speed, animation.m_playMode, blend, duration, first, second);
}

inline int CActor::PlayMorph(const CMorphExpressionData& morph) {
    int isPlayed = 0;
    if (m_geometry && m_geometry->m_mesh && morph.m_morph >= 0 && morph.m_morph < m_typeInfo->m_morphs.Size()) {
        CMesh* mesh = m_geometry->m_mesh;
        isPlayed = mesh->SetMorphLayerAnimation(morph) != -1 ? 1 : 0;
    }
    return isPlayed;
}

inline int CActor::GetMorphIndex(const char* name) const {
    int index = -1;
    if (m_typeInfo) index = m_typeInfo->GetMorphIndex(name);
    return index;
}

static inline int CurrentModeOf(const CActor* actor) { return actor->m_mode.Get() ? actor->m_mode->m_current : 0; }

inline int CActor::PlayAnyModeAnimationFrom(int mode) {
    const CAnimationVariation* animation = AnyModeAnimationFor(mode);
    if (animation) {
        CMesh::eBlendType blend;
        int first, second;
        float duration;
        GetAnimationTransitionInfo(CurrentModeOf(this), mode, blend, duration, first, second);
        SetAnimation(animation->m_animation, animation->m_speed, animation->m_playMode, blend, duration, first, second);
    }
    return animation ? 1 : 0;
}

inline void CActor::GetAnimationTransitionInfo(int from, int to, CMesh::eBlendType& blend, float& duration, int& first, int& second) const {
    if (m_typeInfo->m_blend.m_isValid) {
        blend = m_typeInfo->m_blend.m_blend;
        duration = m_typeInfo->m_blend.m_duration;
        first = m_typeInfo->m_blend.m_first;
        second = m_typeInfo->m_blend.m_second;
    } else {
        blend = CMesh::kDefaultBlend;
        duration = lbl_80267CA8;
        first = 0;
        second = 0;
    }
    if (m_typeInfo && m_typeInfo->m_transitions.HasItems()) {
        CActorTypeInfo::CTransition** lastTransition = m_typeInfo->m_transitions.Last();
        int isFound = 0;
        for (CActorTypeInfo::CTransition** it = m_typeInfo->m_transitions.First(); it != lastTransition && !isFound; ++it) {
            if ((*it)->m_mode == from) {
                CActorTypeInfo::CTransitionTarget* lastTarget = (*it)->m_targets.Last();
                for (CActorTypeInfo::CTransitionTarget* target = (*it)->m_targets.First(); target != lastTarget && !isFound; ++target) {
                    if (target->m_mode == to) {
                        blend = target->m_blend;
                        duration = target->m_duration;
                        first = target->m_first;
                        second = target->m_second;
                        isFound = 1;
                    }
                }
            }
        }
    }
}

inline void CActor::GetTransitionDataBasedOnModeChange(CMesh::eBlendType& blend, float& duration, int& first, int& second) const {
    int isMissing = m_mode.IsNull();
    GetAnimationTransitionInfo(isMissing ? 0 : m_mode->m_previous, isMissing ? 0 : m_mode->m_current, blend, duration, first, second);
}

inline CActor* CActor::Region(int index) const {
    CActor* result = 0;
    const void* regions = m_associates.Get() ? &m_associates->m_regions : 0;
    if (regions) {
        for (RegionIterator it = beginRegions(regions); !result && it != endRegions(regions); ++it) {
            CActor* region = regionActor(it);
            if (region) {
                if (!index) result = region;
                else --index;
            }
        }
    }
    return result;
}

inline void CActor::HandleFingeredActor(CActor* other) { AddAssociatesIntermediate()->m_fingered.Link(other); }

static inline CPathFollower* PathFollowerOf(const CActor* actor) {
    if (!actor->m_specialties.IsNull()) return actor->m_specialties->m_pathFollower;
    return 0;
}

inline int CActor::ArrivalNode() const {
    int isMissing = m_specialties.IsNull();
    CPathFollower* follower = isMissing ? 0 : m_specialties->m_pathFollower;
    if (follower) return PathFollowerOf(this)->m_node;
    return -1;
}
inline int CActor::DepartureNode() const {
    int isMissing = m_specialties.IsNull();
    CPathFollower* follower = isMissing ? 0 : m_specialties->m_pathFollower;
    if (follower) return PathFollowerOf(this)->m_leftNode;
    return -1;
}
inline int CActor::RecentArrivalNode() const {
    int isMissing = m_specialties.IsNull();
    CPathFollower* follower = isMissing ? 0 : m_specialties->m_pathFollower;
    if (follower) return PathFollowerOf(this)->m_nodeNow;
    return -1;
}
inline int CActor::RecentDepartureNode() const {
    int isMissing = m_specialties.IsNull();
    CPathFollower* follower = isMissing ? 0 : m_specialties->m_pathFollower;
    if (follower) return PathFollowerOf(this)->m_leftNodeNow;
    return -1;
}

inline void CActor::AddFollowingParticle(CEmit* emitter) {
    CParticleOwnedByActor particle(emitter);
    appendParticle(&m_followingParticles, particle);
    if (!HasPrivateFlag(0x400000)) {
        m_level->RemoveFromRenderList(*this);
        m_privateSettings |= 0x400000;
    }
}

inline void CActor::RemoveFollowingParticle(CEmit* emitter) {
    ParticleIterator place;
    for (ParticleIterator it = beginParticles(&m_followingParticles); it != endParticles(&m_followingParticles); ++it) {
        if (it.m_node->m_particle.m_emitter == emitter) {
            place = it;
            eraseParticle(&m_followingParticles, place);
            return;
        }
    }
}

// The same function as a virtual function. The place that it erases has a copy constructor, which keeps the two iterators apart on the stack.
inline void CActor::ParticleFollowingRemove(CEmit* emitter) {
    ErasedParticle place;
    for (ParticleIterator it = beginParticles(&m_followingParticles); it != endParticles(&m_followingParticles); ++it) {
        if (it.m_node->m_particle.m_emitter == emitter) {
            place.m_node = it.m_node;
            eraseParticle(&m_followingParticles, place);
            return;
        }
    }
}

inline const CJoystick& CActor::Joystick() const { return m_joystick->m_joystick; }
inline CJoystick& CActor::Joystick() { return m_joystick->m_joystick; }

inline void CActor::SetJoystickNumber(int number) {
    if (!number) {
        ReleaseJoystick();
    } else {
        CJoystick joystick;
        joystick.m_number = number - 1;
        SetJoystick(joystick);
    }
}

inline void CActor::ReleaseJoystick() {
    if (m_joystick) {
        m_joystick->m_isActive = 0;
        CControllerDetails details;
        details.MakeAssignmentDetails(0);
        HandleCause(19, 0, &details);
    }
}

inline void CActor::RestoreJoystick() {
    if (!m_joystick) {
        CJoystick joystick;
        joystick.m_number = 0;
        SetJoystick(joystick);
    } else {
        m_joystick->m_isActive = 1;
        int frame = m_level ? m_level->m_frame : 0;
        m_joystick->m_frame = frame;
        CControllerDetails details;
        details.MakeAssignmentDetails(1);
        HandleCause(19, 0, &details);
    }
}

inline const char* CActor::ChooseActorTypeName(const char* name) {
    if (name && name[0] == '<') {
        _g_Game->LogWarning("Actor placeholder not recognized: %s", name);
        name = 0;
    }
    return name;
}
inline const char* CActor::ChooseParticleName(const char* name) {
    if (name && name[0] == '<') {
        _g_Game->LogWarning("Particle placeholder not recognized: %s", name);
        name = 0;
    }
    return name;
}

// ---- Places in the grids of the level, collision and rotation

static inline float TimeLeft(const CActor* actor) { return !actor->m_timers.Get() ? (actor->m_isActive ? 0.0f : -1.0f) : actor->m_timers->m_hide; }

void CActor::SetUpdateGridPlacement() {
    if (m_level && (IsUpdated(this) || TimeLeft(this) > 0.0f) && !m_parent) {
        float distance;
        if (HasPublicSettings(0x80000)) distance = 9.999999e+27f;
        else distance = m_updateDistance;
        AddActor__17CActorUpdateGridsFR6CActorfRPCv(m_level->m_updateGrids, this, distance, m_updatePlace);
    } else if (m_updatePlace) {
        RemoveActor__17CActorUpdateGridsFR6CActorRPCv(m_level->m_updateGrids, this, m_updatePlace);
    }
}

void CActor::SetGridPlacements() {
    PlaceInCollisionGrid(this);
    PlaceInRenderGrid(this);
    SetUpdateGridPlacement();
}

static inline int HasMatrixPartNow(const CActor* actor, int part) { return (actor->m_matrixParts | actor->m_oldParts) & part; }
static inline quaternion RotationOf(const CActor* actor) {
    return actor->m_rotation.m_isQuaternion ? actor->m_rotation.m_quaternion : quaternion(actor->m_rotation.m_angles);
}

quaternion CActor::NetRotation() const {
    quaternion result;
    if (HasMatrixPartNow(this, kRotated)) {
        result = RotationOf(this);
    } else {
        SetIdentity(result);
    }
    if (HasMatrixPartNow(this, kOriented)) {
        quaternion orientation(m_orientation);
        result = Combined(orientation, result);
    }
    return result;
}

void CActor::SetCollides(int collides) {
    if (collides != CanCollide(this)) {
        if (collides) {
            AddPublicSetting(kCollides);
            PlaceInCollisionGrid(this);
        } else {
            RemovePublicSetting(kCollides);
        }
    }
}

void CActor::RefreshWorldSphere() {
    if (!m_collision.Get()) {
        m_radius = 0.0f;
    } else {
        m_radius = m_collision->m_radius * m_scale.x;
        RefreshCollisionGrid(this);
    }
}

void CActor::RefreshCollisionGeometry() {
    if (m_collision.IsSet()) {
        m_collision->SetRadius();
        if (HasPrivateFlag(0x100000) && m_typeInfo) {
            const CBounds& bounds = m_typeInfo->m_bounds;
            const vector3& center = bounds.m_center;
            float sizeSquared = (bounds.m_size.x * bounds.m_size.x + bounds.m_size.y * bounds.m_size.y + bounds.m_size.z * bounds.m_size.z) * 0.25f;
            float centerSquared = center.x * center.x + center.y * center.y + center.z * center.z;
            float distance = x_sqrt__Ff(centerSquared);
            float radius = x_sqrt__Ff(sizeSquared) + distance;
            if (radius > m_collision->m_radius) m_collision->m_radius = radius;
        }
        RefreshWorldSphere();
    }
}

void CActor::SetMovementTowards(const vector3& position) {
    if (m_isActive && !IsHeld(this)) {
        if (CanCollide(this)) {
            const vector3& from = m_position;
            vector3& movement = m_movement;
            AddTo(movement, position - from);
        } else {
            MoveTo(this, position);
        }
    }
}

static inline int CanTurn(const CActor* actor) {
    int result = 0;
    if (!IsHeld(actor) && (actor->m_settings & 0x8000)) result = 1;
    return result;
}

void CActor::TurnTo(const radian3& angles) {
    if (m_isActive && CanTurn(this)) {
        if (CanCollide(this)) {
            radian3 change = angles;
            Subtract(change, m_rotation.Angles());
            Turn(0, &change, 0, 1, 0, 0);
        } else {
            ::TurnTo(this, angles);
        }
    }
}

void CActor::TurnTo(const quaternion& rotation) {
    if (m_isActive && CanTurn(this)) {
        if (CanCollide(this)) {
            Turn(&rotation, 0, 0, 1, 0, 0);
        } else {
            m_rotation.Set(rotation);
            m_oldParts |= kRotated;
        }
    }
}

// ---- Parts, type and settings

void CActor::AddTimers() {
    if (!m_timers.Get()) {
        m_timers.Set(new CActorTimers);
        AddUpdate(this, -10, UpdateTimers);
    }
}

void CActor::SetGeometry(CGeometry* geometry) {
    if (m_geometry && m_geometry != geometry) {
        delete m_geometry;
        m_geometry = 0;
    }
    if (geometry && m_geometry != geometry) {
        m_geometry = geometry;
        AddUpdate(this, -6, UpdateGeometry);
    }
}

void CActor::AddActorMode() {
    if (!m_mode.Get()) {
        m_mode.Set(new CActorMode);
        AddUpdate(this, -10, UpdateActorMode);
    }
}

// The actor keeps the names only while they are not the ones of its type.
void CActor::SetActorTypeInfo(const CActorTypeInfo* info) {
    if (m_typeInfo != info) {
        if (m_typeInfo) {
            if (HasPrivateFlag(0x10000)) {
                m_className = reinterpret_cast<const OwnedString&>(m_typeInfo->m_className);
                m_privateSettings &= ~0x10000;
            }
            m_typeInfo->RemoveReference();
            m_typeInfo = 0;
        }
        if (info) {
            m_typeInfo = info;
            info->AddReference();
            if (x_stricmp(m_className.c_str(), info->m_className) == 0) {
                m_privateSettings |= 0x10000;
                m_className.clear();
                m_className.reserve(0);
            }
            if (x_stricmp(m_geometryFileName.c_str(), info->m_geometryName) == 0) {
                m_privateSettings |= 0x20000;
                m_geometryFileName.clear();
                m_geometryFileName.reserve(0);
            }
        }
    }
}

static inline float MassOf(const CActor* actor) { return actor->m_physics ? actor->m_physics->m_mass : 0.0f; }
static inline const vector3& VelocityOf(const CActor* actor) { return actor->m_physics ? actor->m_physics->m_velocity : CActor::m_ZeroVector; }

void CActor::HandleForceEvent(int event, CActor*, const vector3& force) {
    switch (event) {
    case 0:
        EditVelocity(this) = VelocityOf(this) + force;
        break;
    case 1:
        m_movement += force;
        break;
    case 2:
        if (MassOf(this) > 0.0f) EditVelocity(this) = VelocityOf(this) + force * (1.0f / MassOf(this));
        break;
    }
}

void CActor::AddPublicSetting(PublicSettingType setting) {
    m_settings |= setting;
    if (setting & (kNeverUpdates | 0x80000)) SetUpdateGridPlacement();
    if (setting & kIsRendered) PlaceInRenderGrid(this);
}

void CActor::SetPublicSettings(unsigned int settings) {
    int old = m_settings;
    m_settings = settings;
    if (((old ^ m_settings) & (kNeverUpdates | 0x80000)) != 0) SetUpdateGridPlacement();
    if (((old ^ m_settings) & kIsRendered) != 0) PlaceInRenderGrid(this);
}

void CActor::RemovePublicSetting(PublicSettingType setting) {
    m_settings &= ~setting;
    if (setting & (kNeverUpdates | 0x80000)) SetUpdateGridPlacement();
    if (setting & kIsRendered) PlaceInRenderGrid(this);
}

// Of an inline function in a resource header whose separate copy the original linker removed
extern const char lbl_80267B60[] = "Blocking on an async load for CRC=%x.\n";



inline int CActor::AnimationLoopNumber() const {
    int loops = 0;
    CMesh* mesh = m_geometry ? m_geometry->m_mesh : 0;
    if (mesh) loops = m_animationLoops;
    return loops;
}

static inline const CLinks* TypeLinksOf(const CActor* actor) {
    if (actor->m_typeInfo) return actor->m_typeInfo->m_links;
    return 0;
}

inline int CActor::FindFirstCause(short cause, CLinkCauseIterator& it) const {
    const CLinks* links = m_links.Get();
    const CLinks* typeLinks = TypeLinksOf(this);
    if (!it.Begin(links, cause)) it.Begin(typeLinks, cause);
    return it.IsValid();
}

inline int CActor::FindNextCause(CLinkCauseIterator& it) const {
    if (it.m_current) {
        ++it;
        if (!it.m_current) {
            const CLinks* links = m_links.Get();
            if (it.m_links == links) it.Begin(TypeLinksOf(this), it.m_cause);
        }
    }
    return it.IsValid();
}

inline void CActor::InitializeBoneOverride(int bone, BoneOverride function, void* context, int isActive) const {
    m_geometry->InitializeBoneOverride(bone, function, context, isActive);
}
inline void CActor::DeactivateOverrideBone(int bone) const { m_geometry->DeactivateOverrideBone(bone); }
inline void CActor::ActivateOverrideBone(int bone) const { m_geometry->ActivateOverrideBone(bone); }



static inline int IsRendered(const CActor* actor) {
    int result = 0;
    if (actor->HasSetting(CActor::kIsRendered) && actor->m_isActive) result = 1;
    return result;
}

inline void CActor::RemoveUpdateGridPlacement() {
    if (m_updatePlace) RemoveActor__17CActorUpdateGridsFR6CActorRPCv(m_level->m_updateGrids, this, m_updatePlace);
}

inline void CActor::RemoveRenderGridPlacement() {
    if (m_renderPlace) RemoveActor__17CActorRenderGridsFR6CActorRPCv(m_level->m_renderGrids, this, m_renderPlace);
}

inline void CActor::SetCollisionGridPlacement() {
    if (m_level && m_collision.IsSet())
        AddActor__20CActorCollisionGridsFR6CActorRPCv(m_level->m_collisionGrids, this, m_collisionPlace);
    else if (m_collisionPlace)
        RemoveActor__20CActorCollisionGridsFR6CActorRPCv(m_level->m_collisionGrids, this, m_collisionPlace);
}

inline void CActor::SetRenderOrder(signed char renderOrder) {
    m_renderOrder = renderOrder;
    SetRenderGridPlacement();
}

inline void CActor::SetRenderGridPlacement() {
    if (m_level && IsRendered(this) && !m_parent && !m_administrativeParent)
        AddActor__17CActorRenderGridsFR6CActorRPCv(m_level->m_renderGrids, this, m_renderPlace);
    else if (m_renderPlace)
        RemoveActor__17CActorRenderGridsFR6CActorRPCv(m_level->m_renderGrids, this, m_renderPlace);
}

inline void CActor::RemoveGridPlacements() {
    if (m_collisionPlace)
        RemoveActor__20CActorCollisionGridsFR6CActorRPCv(m_level->m_collisionGrids, this, m_collisionPlace);
    if (m_renderPlace) RemoveActor__17CActorRenderGridsFR6CActorRPCv(m_level->m_renderGrids, this, m_renderPlace);
    if (m_updatePlace) RemoveActor__17CActorUpdateGridsFR6CActorRPCv(m_level->m_updateGrids, this, m_updatePlace);
}

inline void CActor::SetAnimationMultiplier(float multiplier, int) {
    if (m_geometry) m_geometry->SetAnimationMultiplier(multiplier);
}

inline float CActor::AnimationMultiplier() const {
    if (m_geometry) return m_geometry->AnimationMultiplier();
    return lbl_80267CAC;
}

inline int CActor::MaterialIndex(const char* name) const {
    CMesh* mesh = m_geometry ? m_geometry->m_mesh : 0;
    if (!mesh) return -1;
    return mesh->GetLocalMaterialIndexByName(name);
}

inline void CActor::SetMaterialVisibility(int material, float visibility) {
    if (material < 0) return;
    int isNew = 1;
    if (m_drawInfo.IsSet() && m_drawInfo->m_materialChanges) {
        MaterialChange* change = Find__16CMaterialChangesFi(m_drawInfo->m_materialChanges, material);
        if (change) {
            change->m_value = visibility;
            isNew = 0;
        }
    }
    if (isNew) {
        if (!m_drawInfo.Get()) AddDrawInfo();
        MaterialChange change;
        change.m_material = material;
        change.m_value = visibility;
        Add__14CActorDrawInfoFRC15CMaterialChange(m_drawInfo.Get(), change);
    }
}

inline void CActor::SetMaterialPlayAndHoldAtFrame(int material, int frame) {
    if (MeshOf(this)) MeshOf(this)->SetMaterialPlayAndHoldAtFrame(material, frame);
}

inline float CActor::Strength() const { return lbl_80267CB8; }
inline void CActor::SetStrength(float) {}

// INFERRED: that this is a function of its own. With the static object in Color, the compiler writes Color before the others.
static inline const fcolor3& Black() {
    static fcolor3 black(0);
    return black;
}
inline fcolor3 CActor::Color() const {
    return Black();
}
inline void CActor::SetColor(const fcolor3&) {}

inline const CBounds* CActor::Bounds() const {
    const CBounds* result = 0;
    if (m_typeInfo) result = &m_typeInfo->m_bounds;
    return result;
}

static inline void Replace(CTumblingPhysics*& place, CTumblingPhysics* part) {
    delete place;
    place = part;
}
inline void CActor::AddTumblingPhysics() {
    int isMissing = m_specialties.IsNull();
    CTumblingPhysics* tumbling = isMissing ? 0 : m_specialties->m_tumblingPhysics;
    if (!tumbling) {
        if (m_specialties.IsNull()) AddSpecialties();
        Replace(m_specialties->m_tumblingPhysics, new CTumblingPhysics);
    }
}

inline void CActor::AddPhysics() {
    if (!m_physics) m_physics = new CBasicPhysics;
}
inline void CActor::AddAssociates() {
    if (!m_associates.Get()) m_associates.Set(new CActorAssociates);
}
extern "C" inline void AddSpecialties__6CActorFv(CActor* self) {
    if (!self->m_specialties.Get()) self->m_specialties.Set(new CActorSpecialties);
}
inline void CActor::AddFloatingPhysics() {
    if (!m_floatingPhysics.Get()) m_floatingPhysics.Set(new CFloatingPhysics);
}
inline void CActor::AddDrawInfo() {
    if (!m_drawInfo.Get()) m_drawInfo.Set(new CActorDrawInfo);
}
inline void CActor::AddHealthInfo() {
    if (!m_health.Get()) m_health.Set(new CActorHealth);
}
inline float CActor::Alpha() const { 
    if (m_drawInfo.Get()) return m_drawInfo->m_alpha;
    return lbl_80267CBC;
 }

inline void CActor::SetAlpha(float alpha) {
    if (!m_drawInfo.Get()) {
        if (alpha != lbl_80267CC0) {
            m_drawInfo.Set(new CActorDrawInfo);
            m_drawInfo->m_alpha = alpha;
        }
    } else {
        m_drawInfo->m_alpha = alpha;
    }
}

inline void CActor::SetGravityEffect(float gravity) {
    if (!m_physics) {
        if (gravity != lbl_80267CC4) {
            m_physics = new CBasicPhysics;
            m_physics->m_gravity = gravity;
        }
    } else {
        m_physics->m_gravity = gravity;
    }
}

inline int CActor::IsDamagedByKind(int kind) const {
    int isDamaged = 0;
    if (m_health.IsSet()) {
        int kinds = m_health->m_damageKinds;
        int first = 1;
        if (!kinds || (kinds & (first << kind))) isDamaged = 1;
    }
    return isDamaged;
}

inline void CActor::SetTrackingId(const void* id) {
    if (m_specialties.IsSet()) {
        m_specialties->m_trackingId = id;
    } else if (id) {
        if (m_specialties.IsNull()) AddSpecialties();
        m_specialties->m_trackingId = id;
    }
}

inline void CActor::SetNormalDrawDistance(float distance) {
    m_normalDrawDistance = distance;
    if (m_level && IsRendered(this) && !m_parent && !m_administrativeParent)
        AddActor__17CActorRenderGridsFR6CActorRPCv(m_level->m_renderGrids, this, m_renderPlace);
    else if (m_renderPlace)
        RemoveActor__17CActorRenderGridsFR6CActorRPCv(m_level->m_renderGrids, this, m_renderPlace);
}
inline void CActor::SetMaxDrawDistance(float distance) {
    m_maximumDrawDistance = distance;
    if (m_level && IsRendered(this) && !m_parent && !m_administrativeParent)
        AddActor__17CActorRenderGridsFR6CActorRPCv(m_level->m_renderGrids, this, m_renderPlace);
    else if (m_renderPlace)
        RemoveActor__17CActorRenderGridsFR6CActorRPCv(m_level->m_renderGrids, this, m_renderPlace);
}
// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
inline void CActor::SetUpdateDistance(float distance) {
    m_updateDistance = distance;
    SetUpdateGridPlacement();
}

// A short name is in the actor only when it is not the name of its type.
inline const char* CActor::ClassName() const {
    if (HasPrivateFlag(0x10000)) return m_typeInfo ? m_typeInfo->m_className : lbl_80267608;
    return m_className;
}
inline const char* CActor::GeometryFileName() const {
    if (HasPrivateFlag(0x20000)) return m_typeInfo ? m_typeInfo->m_geometryName : lbl_80267608;
    return m_geometryFileName;
}

inline int CActor::GetInformationAboutSoundToBePlayed(unsigned int& kind, vector3& offset, const CSoundInfo&) const {
    int isFound = 0;
    CGroundInfo* ground = m_specialties.Get() ? m_specialties->m_groundInfo : 0;
    if (ground && ground->m_isValid) {
        offset = ground->TouchPoint() - PositionOf(this);
        kind = ground->m_soundKind;
        isFound = 1;
    }
    return isFound;
}

inline void CActor::UpdateDuringPerformance(float time) { CActor::Update(time); }

inline void CActor::SetNeverUpdates(int never) {
    if (never) m_settings |= kNeverUpdates;
    else m_settings &= ~kNeverUpdates;
    SetUpdateGridPlacement();
}

// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
inline void CActor::DeleteSounds() { m_sounds.Set(0); }

// ---- The static objects. The compiler makes the initializer of the file from them.

const vector3 CActor::m_XAxis(s_one, s_zero, s_zero);
const vector3 CActor::m_YAxis(s_zero, s_one, s_zero);
const vector3 CActor::m_ZAxis(s_zero, s_zero, s_one);
const vector3 CActor::m_Forward(s_zero, s_zero, s_minusOne);
const vector3 CActor::m_Backward(s_zero, s_zero, s_one);
const vector3 CActor::m_Rightward(s_one, s_zero, s_zero);
const vector3 CActor::m_Leftward(s_minusOne, s_zero, s_zero);
const vector3 CActor::m_Upward(s_zero, s_one, s_zero);
const vector3 CActor::m_Downward(s_zero, s_minusOne, s_zero);
const vector3 CActor::m_ZeroVector(s_zero, s_zero, s_zero);
CActor::CTotalCount CActor::m_TotalCount;

const radian3 s_noTurn(s_zero, s_zero, s_zero);
UpdateState s_update;
Cosine s_floorSlope(s_floorAngle);
Cosine s_steepSlope(s_steepAngle);

// The constants of the static objects. The definitions have names of their own (the symbols are the same), because the compiler
// would put the value of a constant that it can see into a second place, after the table below.
extern "C" {
extern const float s_oneValue __asm__("lbl_80267B88") = 1.0f;
extern const float s_zeroValue __asm__("lbl_80267B8C") = 0.0f;
extern const float s_minusOneValue __asm__("lbl_80267B90") = -1.0f;
extern const float s_floorAngleValue __asm__("lbl_80267B94") = 1.0471976f;
extern const float s_steepAngleValue __asm__("lbl_80267B98") = 2.6179938f;
// Read by the copy of the constructor of quaternion that the linker kept (engine_quaternion_spline_trees.cpp)
extern const float lbl_80267B9C = 0.5f;
extern const float lbl_80267BA0 = 0.0f;
}
// The original linker removed functions that nothing calls, but it kept their constants. They stand between the constants of the
// static objects and those of the small functions, which read a few values here.
const float s_constants[] = {
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
    -1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1e30f, 0.0f, 0.0f,
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
    0.0f, 0.0f, 1.0f, 0.0f, 1.0f, 0.0f, 9.999999e27f, 0.0f, 1.0f, 0.01f,
    0.01f, 0.01f, 0.0f, -1.0f, 1e30f, 0.0f, 1e30f,
};

// INFERRED: nothing reads it; retail leaves room for it here
int lbl_8030A048[3];
