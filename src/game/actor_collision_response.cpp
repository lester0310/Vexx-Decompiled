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
    m_type = type;
    m_tag = tag;
    if (++m_TotalCount.m_count > m_TotalCount.m_highest)
        m_TotalCount.m_highest = m_TotalCount.m_count;
}

// 0x800BA420 (620 bytes): Initialize__6CActorFv
void CActor::Initialize() {
    m_isActive = 1;
    m_byte48 = 0;
    m_byte49 = 0;
    m_value464 = 0.0f;
    m_word468 = 0;
    m_move.SetAll(0.0f);
    m_vector296.SetAll(0.0f);
    m_center.SetAll(0.0f);
    m_vector180.Set(0.0f, 0.0f, 0.0f);
    m_byte113 = 1;
    m_value192 = 0.0f;
    m_level = 0;
    m_byte41 = 0;
    m_byte40 = 0;
    m_typeInfo = 0;
    m_byte109 = 0;
    m_hasEnded = 0;
    m_byte110 = 0;
    m_byte111 = 0;
    m_byte112 = 0;
    m_byte115 = 0;
    m_joystick = 0;
    m_loops = 0;
    m_word556 = 0;
    m_word560 = 0;
    m_word564 = 0;
    m_half42 = 0;
    m_half44 = 0;
    m_isMatrixOld = 0;
    m_byte104 = 0;
    m_matrixFlags |= 8;
    m_byte105 = 0;
    m_word568 = 0;
    m_pendingEvents = 0;
    m_pending480 = 0;
    m_physics = 0;
    m_value96 = _g_Game->m_settings->m_value36;
    m_value100 = _g_Game->m_settings->m_value40;
    m_value92 = _g_Game->m_settings->m_value32;
    ResetModeInfo();
    m_geometry = 0;
    m_sphere.Zero();
    m_vector196.SetAll(0.0f);
    m_vector208.SetAll(0.0f);
    m_vector220.Set(0.0f, 0.0f, 0.0f);
    m_orientation.Set(0.0f, 0.0f, 0.0f);
    m_world.Identity();
    m_inverseWorld.Identity();
    ForceRefresh();
    m_parent = 0;
    m_owner = 0;
    m_word456 = 0;
    m_word460 = 0;
    ResetScale();
    m_kinds = 0;
    m_mask540 = 0;
    m_mask544 = 0;
    m_word548 = 0;
    m_word56 = 0;
    m_word60 = 0;
    m_flags = 0xFEA2845F;
    m_byte114 = 0;
    m_byte107 = 0;
    m_options = 0;
}

// 0x800BA68C (748 bytes): __dt__6CActorFv
CActor::~CActor() {
    SetActorTypeInfo(0);
    SetCarrier(0);
    RemoveAllPassengers();
    RemoveAllRegions();
    SetParent(0);
    m_children.clear(true);
    SetInventory(0);
    delete m_joystick;
    m_joystick = 0;
    if (m_connections.IsSet()) {
        while (!m_connections->m_connections.IsEmpty()) {
            CMachineConnection* connection = m_connections->m_connections.back();
            m_connections->m_connections.pop_back();
            CActor* driver = connection->m_driver;
            delete connection;
            if (driver)
                driver->RemoveChannelDriver(this);
        }
    }
    CGameClassAllocator::operator delete(m_physics);
    m_physics = 0;
    delete m_pendingEvents;
    m_pendingEvents = 0;
    delete m_pending480;
    m_pending480 = 0;
    --m_TotalCount.m_count;
}

extern "C" {
static inline int HasFlag(const CCollisionPart* part, int flag) { return (part->m_info.m_flags & flag) ? 1 : 0; }

// 0x800BA978 (256 bytes): ActorCanSkipTurningCollisions__FRC6CActor
// ActorCanSkipTurningCollisions: every part is a sphere at the origin or has flag 4
int ActorCanSkipTurningCollisions__FRC6CActor(const CActor& actor) {
    int result = 1;
    const CCollisionGeometry* collision = actor.m_collision.Get();
    if (collision) {
        int count = collision->m_parts.size();
        for (int i = 0; result && i < count; i++) {
            const CCollisionPart* part = collision->m_parts[i];
            if (!(part->m_info.m_kind == 1 && part->m_info.m_position == CActor::CopyOfZeroVector())) {
                if (!HasFlag(part, 4))
                    result = 0;
            }
        }
    }
    return result;
}
}

// 0x800BAA78 (624 bytes): AddComplexCollisionGeometry__6CActorFv
extern "C" const unsigned char* CollisionPartMeshProxyInfo__14CActorTypeInfoCFv(const CActorTypeInfo*);

void CActor::AddComplexCollisionGeometry() {
    if (m_geometry && m_geometry->Holder()->m_octree) {
        const unsigned char* proxy = m_typeInfo ? CollisionPartMeshProxyInfo__14CActorTypeInfoCFv(m_typeInfo) : 0;
        int isNeeded = 0;
        if ((m_kinds || (m_mask540 | m_mask544)) && (!m_collision.Get() || m_collision->m_parts.empty() || proxy))
            isNeeded = 1;
        if (isNeeded) {
            if (!m_collision.Get())
                SetCollision(0.0f, 0);
            CCollisionPart* part = m_collision->AddPart(new COctreeCollisionPart(m_geometry->Holder()->m_octree));
            part->SetRadius();
            if (proxy) {
                CCollisionPart::CPartInfo attributes = part->m_info;
                attributes.m_flags = proxy[29];
                part->m_info = attributes;
            }
            RefreshCollisionGeometry();
        }
    }
}

// 0x800BACE8 (2876 bytes): RecomputeMatrices__6CActorCFPC7matrix4
void CActor::RecomputeMatrices(const matrix4* parent) const {
    if (m_isMatrixOld & kScaled) {
        if (m_scale.x == 1.0f && m_scale.y == 1.0f && m_scale.z == 1.0f)
            m_matrixFlags &= ~kScaled;
        else
            m_matrixFlags |= kScaled;
    }
    if (m_isMatrixOld & kRotated) {
        if (m_rotation.m_isQuaternion) {
            const quaternion& rotation = m_rotation.CopyOfQuaternion();
            if (rotation.w == 1.0f && rotation.x == 0.0f && rotation.y == 0.0f && rotation.z == 0.0f)
                m_matrixFlags &= ~kRotated;
            else
                m_matrixFlags |= kRotated;
        } else {
            vector3& angles = m_rotation.m_angles;
            angles.x = x_ModAngle__Ff(angles.x);
            angles.y = x_ModAngle__Ff(angles.y);
            angles.z = x_ModAngle__Ff(angles.z);
            if (angles.y == 0.0f && angles.x == 0.0f && angles.z == 0.0f)
                m_matrixFlags &= ~kRotated;
            else
                m_matrixFlags |= kRotated;
        }
    }
    if (m_isMatrixOld & kOriented) {
        if (m_orientation.x == 0.0f && m_orientation.y == 0.0f && m_orientation.z == 0.0f)
            m_matrixFlags &= ~kOriented;
        else
            m_matrixFlags |= kOriented;
    }
    {
        matrix4 matrix;
        matrix.Identity();
        matrix.Scale(m_scale);
        if (m_matrixFlags & kRotated) {
            if (!m_rotation.m_isQuaternion) {
                matrix4 rotation;
                rotation.SetupEulerRotate(m_rotation.m_angles);
                matrix.PreMultiply(rotation);
            } else {
                matrix4 rotation;
                rotation.SetupRotate(m_rotation.m_quaternion);
                matrix.PreMultiply(rotation);
            }
        }
        if (m_matrixFlags & kOriented) {
            matrix4 rotation;
            rotation.SetupEulerRotate(m_orientation);
            matrix.PreMultiply(rotation);
        }
        matrix.SetTranslation(m_sphere.m_center);
        if (parent == 0)
            m_world = matrix;
        else {
            m_world = *parent;
            m_world *= matrix;
        }
    }
    m_inverseWorld = m_world;
    m_inverseWorld.InvertSRT();
    m_isMatrixOld = 0;
    unsigned int count = m_children.Count();
    for (unsigned int i = 0; i < count; i++)
        Child(i)->RecomputeMatrices(&m_world);
}

// 0x800BB824 (832 bytes): SetObjectToWorld__6CActorFRC7matrix4
void CActor::SetObjectToWorld(const matrix4& matrix) {
    m_world = matrix;
    m_inverseWorld = matrix;
    m_inverseWorld.InvertSRT();
    SetPosition(matrix.Translation());
    m_matrixFlags = 15;
    m_isMatrixOld = 0;
}

// 0x800BBB64 (388 bytes): WorldPosition__6CActorCFRC7vector3
vector3 CActor::WorldPosition(const vector3& position) const {
    const matrix4& matrix = ObjectToWorld();
    vector3 result;
    if (m_matrixFlags == kMoved) {
        result = position;
        result += m_sphere.m_center;
    } else
        matrix.Transform(position, result);
    return result;
}

// 0x800BBCE8 (508 bytes): UnscaledWorldPosition__6CActorCFRC7vector3
vector3 CActor::UnscaledWorldPosition(const vector3& position) const {
    const matrix4& matrix = ObjectToWorld();
    vector3 result;
    if (m_matrixFlags & kScaled) {
        result.x = position.x / m_scale.x;
        result.y = position.y / m_scale.y;
        result.z = position.z / m_scale.z;
        matrix.Transform(result, result);
    } else
        matrix.Transform(position, result);
    return result;
}

// 0x800BBEE4 (436 bytes): UnscaledWorldDirection__6CActorCFRC7vector3
vector3 CActor::UnscaledWorldDirection(const vector3& direction) const {
    const matrix4& matrix = ObjectToWorld();
    vector3 result;
    if (m_matrixFlags & kScaled) {
        result.x = direction.x / m_scale.x;
        result.y = direction.y / m_scale.y;
        result.z = direction.z / m_scale.z;
        matrix.Rotate(result, result);
    } else
        matrix.Rotate(direction, result);
    return result;
}

// 0x800BC098 (316 bytes): GetWorldPosition__6CActorCFR7vector3
void CActor::GetWorldPosition(vector3& position) const {
    const matrix4& matrix = ObjectToWorld();
    if (m_matrixFlags == kMoved)
        position += m_sphere.m_center;
    else
        matrix.Transform(position, position);
}

// 0x800BC1D4 (300 bytes): WorldDirection__6CActorCFRC7vector3
vector3 CActor::WorldDirection(const vector3& direction) const {
    const matrix4& matrix = ObjectToWorld();
    if (m_matrixFlags == kMoved)
        return direction;
    vector3 result;
    matrix.Rotate(direction, result);
    return result;
}

// 0x800BC300 (388 bytes): LocalPosition__6CActorCFRC7vector3
vector3 CActor::LocalPosition(const vector3& position) const {
    const matrix4& matrix = WorldToObject();
    vector3 result;
    if (m_matrixFlags == kMoved) {
        result = position;
        result -= m_sphere.m_center;
    } else
        matrix.Transform(position, result);
    return result;
}

// 0x800BC484 (448 bytes): UnscaledLocalPosition__6CActorCFRC7vector3
vector3 CActor::UnscaledLocalPosition(const vector3& position) const {
    const matrix4& matrix = WorldToObject();
    vector3 result;
    if (m_matrixFlags == kMoved) {
        result = position;
        result -= m_sphere.m_center;
    } else
        matrix.Transform(position, result);
    if (m_matrixFlags & kScaled) {

        result.x *= m_scale.x;
        result.y *= m_scale.y;
        result.z *= m_scale.z;
    }
    return result;
}

// 0x800BC644 (300 bytes): LocalDirection__6CActorCFRC7vector3
vector3 CActor::LocalDirection(const vector3& direction) const {
    const matrix4& matrix = WorldToObject();
    if (m_matrixFlags == kMoved)
        return direction;
    vector3 result;
    matrix.Rotate(direction, result);
    return result;
}

// 0x800BC770 (372 bytes): UnscaledLocalDirection__6CActorCFRC7vector3
vector3 CActor::UnscaledLocalDirection(const vector3& direction) const {
    const matrix4& matrix = WorldToObject();
    vector3 result;
    if (m_matrixFlags == kMoved)
        result = direction;
    else
        matrix.Rotate(direction, result);
    if (m_matrixFlags & kScaled) {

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
        SetActive(1);
    else {
        SetActive(0);
        if (time > 0.0f)
            EditTimers().m_hide = time;
    }
    SetUpdateGridPlacement();
    SetRenderGridPlacement();
}

// 0x800BCA4C (688 bytes): MoveAlongPath__6CActorFf
inline void StopFollower(CPathFollower* follower, CActor* actor) {
    if (follower->m_isOn && follower->IsMoving()) {
        follower->Leave(actor);
        follower->Stop(0);
    }
}

void CActor::UpdatePath(float time) {
    if (IsHeld()) {
        StopFollower(PathFollower(), this);
        time = 0.0f;
    }
    if (CheckedPathFollower() && time > 0.0f) {
        CPathFollower* follower = NestedCheckedPathFollower();
        int node = follower->m_node;
        int segment = follower->m_segment;
        StopFollower(follower, this);
        if (CheckedPlatform()) {
            vector3 offset(0.0f, -CheckedPlatform()->m_sag, 0.0f);
            follower->Update(this, time, &offset);
        } else
            follower->Update(this, time, 0);
        int newSegment = follower->m_segment;
        int newNode = follower->m_node;
        if (segment != newSegment && newSegment != -1)
            HandleEvent(21, this, 0);
        if (node != newNode && newNode != -1)
            HandleEvent(17, this, 0);
    }
}

// 0x800BCCFC (228 bytes): Begin__6CActorFv
void CActor::Begin() {
    if (!HasOption(0x400)) {
        m_options |= 0x400;
        SetGridPlacements();
        RefreshCollisionGeometry();
        RefreshWorldSphere();
        HandleEvent(39, 0, 0);
        for (CActor* child = m_children.First(); child; child = child->m_nextSibling) {
            if (!child->HasOption(0x400))
                child->DoBegin();
        }
    }
}

// 0x800BCDE0 (2552 bytes): Setup__6CActorFv
void CActor::Setup() {
    if (!HasOption(0x200)) {
        CGame* game = _g_Game;
        if (HasKind(256))
            AddPublicSetting(256);
        if (m_typeInfo && !m_typeInfo->m_name228.empty()) {
            AddPublicSetting(256);
            SetMass(1e30f);
            m_mask540 |= 1;
            m_kinds = 3;
            m_options |= 0x2000;
        }
        CreateModeTableLookup();
        if (!m_byte48 && GeometryFileName()[0] && (!HasOption(128) || (m_owner && m_owner->IsLive())))
            LoadGeometry(GeometryFileName(), (m_flags & 0x20000) != 0);
        if ((!HasKind(128) && FloatingValue24() > 0.0f) ||
            (m_floating.IsSet() && m_floating->m_value4 > 0.0f)) {
            if (!HasOption(64))
                m_flags |= 32;
        }
        m_center = m_sphere.m_center;
        m_vector196 = m_sphere.m_center;
        if (m_typeInfo) {
            vector3 scale = m_scale;
            const vector3& factor = m_typeInfo->m_scale;
            scale.x *= factor.x;
            scale.y *= factor.y;
            scale.z *= factor.z;
            SetScale(scale);
        }
        if (m_byte114) {
            m_orientation = m_rotation.Angles();
            m_isMatrixOld |= kOriented;
            m_rotation.SetAngles(0.0f, 0.0f, 0.0f);
            m_isMatrixOld |= kRotated;
        }
        m_vector180 = m_rotation.Angles();
        if (PathIdentifier()) {
            CPath* path = m_level->m_paths->PathWithId(PathIdentifier());
            if (!path)
                game->LogWarning("Could not find path id %i\n", m_specialties.Get() ? m_specialties->m_path : 0);
            else
                FollowPath(path);
        }
        if (HasOption(256))
            Appear();
        else {
            m_byte49 = 1;
            Disappear();
        }
        if (m_timers.IsSet()) {
            float hold = m_timers->m_hold;
            if (hold != 0.0f) {
                m_timers->m_hold = 0.0f;
                Hold(hold);
            }
        }
        if (CheckedPlatform()) {
            CPlatformBehaviour* platform = CheckedPlatform();
            platform->m_position = m_sphere.m_center;
            platform->m_angles = m_rotation.Angles();
            platform->m_isHeld = IsHeld();
            platform->m_start = m_sphere.m_center;
        }
        if (CheckedPathFollower() && !CheckedPathFollower()->m_isOn)
            m_specialties->RemoveFollower();
        if (HasKind(2)) {
            AddPhysics();
            m_physics->m_friction = m_level->m_properties.m_friction;
            m_physics->m_elasticity = m_level->m_properties.m_elasticity;
        }
        if (IsInvisible() && ActorCanSkipTurningCollisions__FRC6CActor(*this))
            m_options |= 4;
        if (!Item8() && m_motion.Get() && m_motion->HasFlag(1)) {
            float speed = m_motion->m_speed;
            if (speed > 0.0f) {
                UseGroundInfo(1);
                GroundInfo()->m_value8 = x_cos__Ff(1.0471976f);
                UseItem8(1);
                EditItem8()->m_value8 = speed;
                EditItem8()->m_value12 = speed;
                EditItem8()->m_value16 = m_motion->m_value40;
                m_options |= 8;
            }
        }
        SetGridPlacements();
        if (CheckedObject40() && CheckedObject40()->m_value4 > 0.0f)
            m_options |= 16;
        if (CheckedPlatform() && CheckedPlatform()->Tips())
            game->LogWarning("Tipping is not supported in actor '%s'", m_name.c_str());
        {
            CLinkCauseIterator links;
            if (FindCause(8, links))
                m_options |= 0x200000;
        }
        SetupUpdateFunctions();
        m_options |= 0x200;
    }
    for (CActor* child = m_children.First(); child; child = child->m_nextSibling) {
        if (!child->HasOption(0x200))
            child->DoSetup();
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
        if (!HasKind(32) && x_memcmp__FPCvT0i(m_motion.Get(), &lbl_80309DE4, 56) == 0)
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
        m_start = actor.m_sphere.m_center;
        m_isPushed = actor.HasOption(0x4000);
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
extern const vector3 s_noTurn __asm__("ZeroRotations");
extern "C" int _IsDoingBaseUpdate;
extern "C" UpdateCounters ActorUpdates__18DebugEventCounters;

inline void ClearGravityStep() { s_update.m_gravityStep.SetAll(0.0f); }

// The angles for a time when a whole turn takes the given time
inline vector3 TurnIn(const vector3& times, float time) {
    float x = 0.0f, y = 0.0f, z = 0.0f;
    if (times.x != 0.0f)
        x = 6.2831855f / times.x * time;
    if (times.y != 0.0f)
        y = 6.2831855f / times.y * time;
    if (times.z != 0.0f)
        z = 6.2831855f / times.z * time;
    return vector3(x, y, z);
}

void CActor::Update(float time) {
    _IsDoingBaseUpdate = 1;
    m_value464 += time;
    ++ActorUpdates__18DebugEventCounters.m_actors;
    m_byte112 = 0;
    m_byte111 = m_byte110;
    m_byte110 = 0;
    m_byte104 = m_byte105;
    m_byte105 &= 0x30;
    CCollisionSubspace subspace;
    s_update.Start(*this);
    UpdateFunction functions[20];
    unsigned int count = 0;
    for (UpdateFunctions::Item* item = m_updateFunctions.begin(); item != m_updateFunctions.end(); ++item)
        functions[count++] = item->m_function;
    for (unsigned int i = 0; i < count; i++)
        functions[i](*this, time);
    if (Carrier())
        Carrier()->RemovePassenger(this);
    if (IsOnGround())
        GroundInfo()->m_item20 = 0;
    if (s_update.m_isPushed) {
        m_options &= ~0x4000;
        float square = m_vector296.LengthSquared();
        if (square <= 0.001f)
            s_update.m_isPushed = 0;
        else {
            PushRecord push;
            push.m_move.Set(0.0f, 0.0f, 0.0f);
            s_update.m_pushLength = x_sqrt__Ff(square);
            s_update.m_push = m_vector296;
            s_update.m_push *= 1.0f / s_update.m_pushLength;
            s_update.m_pushLength = x_std::min(1.0f, s_update.m_pushLength);
            float along = EditMove().Dot(s_update.m_push);
            if (along < 0.0f)
                EditMove() -= s_update.m_push * along;
            m_vector296 = s_update.m_push * s_update.m_pushLength;
            push.m_move = m_vector296;
            EditMove() += m_vector296;
            m_vector296.SetAll(0.0f);
        }
    }
    if (CheckedPathFollower()) {
        if (!CheckedPathFollower()->m_isOn)
            LeavePath(0);
        else
            FollowPath(time);
    }
    if (Item8())
        MoveWithStepping(subspace);
    else if (!(m_move == m_ZeroVector)) {
        if (!IsSolid()) {
            MoveTo(Position() + m_move);
            m_move.SetAll(0.0f);
        } else
            MoveWithoutStepping(subspace);
    }
    int isTurned = 0;
    if (IsUpdated() && AutoSpin()) {
        CAutoSpin* spin = AutoSpin();
        if (spin->HasWord20() || spin->HasWord4() || spin->HasWord36()) {
            vector3 movement = Position() - s_update.m_start;
            spin->Update(*this, time, movement);
            if (spin->HasWord4() || spin->HasWord36())
                isTurned = 1;
        }
    }
    {
        vector3 angles;
        if (!m_rotation.IsQuaternion())
            m_rotation.CopyAngles(angles);
        else
            angles.Set(0.0f, 0.0f, 0.0f);
        m_vector220 = angles;
    }
    if (TurnTimes() && IsUpdated() && (GetTurnTimes()->x != 0.0f || TurnTimes()->y != 0.0f || TurnTimes()->z != 0.0f)) {
        vector3 angles = TurnIn(*TurnTimes(), time);
        int isFree = IsSolid() && isTurned;
        if (isFree)
            SetCollides(0);
        int turned = Turn(0, &angles, 0, 1, 0, 0);
        if (isFree)
            SetCollides(1);
        // Nothing reads this. Retail shows that a statement stood here and left no instructions; that it kept the result of Turn is INFERRED. A port can drop it.
        isTurned = turned;
    }
    if (CheckedPlatform() && CheckedPlatform()->Tips()) {
        vector3 angles;
        angles.x = Platform()->TipX() + Platform()->m_angles.x - m_rotation.Angles().x;
        angles.y = 0.0f;
        angles.z = -CheckedPlatform()->TipZ() + CheckedPlatform()->m_angles.z - m_rotation.Angles().z;
        Turn(0, &angles, 0, 0, 0, 0);
    }
    const float half = 0.5f;  // named here: retail has this constant before those of the loop below
    if (IsUpdated() && m_angularPhysics.IsSet()) {
        for (CActor* passenger = FirstPassenger(); passenger; passenger = passenger->NextPassenger()) {
            float weight = passenger->Weight();
            if (weight != 0.0f) {
                vector3 force = m_level->m_properties.m_gravity * weight;
                vector3 xAxis = XAxisInWorld();
                vector3 yAxis = YAxisInWorld();
                vector3 zAxis = ZAxisInWorld();
                vector3 arm = passenger->Position() - Position();
                vector3 local(arm.Dot(xAxis), arm.Dot(yAxis), arm.Dot(zAxis));
                vector3 radii(x_sqrt__Ff(local.y * local.y + local.z * local.z), x_sqrt__Ff(local.x * local.x + local.z * local.z),
                              x_sqrt__Ff(local.x * local.x + local.y * local.y));
                vector3 xTurn = radii.x <= 0.0f ? m_ZeroVector : xAxis.Cross(arm - xAxis * arm.Dot(xAxis)) * (1.0f / radii.x);
                vector3 yTurn = radii.y <= 0.0f ? m_ZeroVector : yAxis.Cross(arm - yAxis * arm.Dot(yAxis)) * (1.0f / radii.y);
                vector3 zTurn = radii.z <= 0.0f ? m_ZeroVector : zAxis.Cross(arm - zAxis * arm.Dot(zAxis)) * (1.0f / radii.z);
                vector3 along(xTurn.Dot(force), yTurn.Dot(force), zTurn.Dot(force));
                m_angularPhysics->EditTorque().x += along.x * radii.x * time;
                m_angularPhysics->EditTorque().y += along.y * radii.y * time;
                m_angularPhysics->EditTorque().z += along.z * radii.z * time;
            }
        }
        m_angularPhysics->Update(m_rotation.Angles(), time);
        vector3 angles;
        const vector3& spin = m_angularPhysics->m_spin;
        angles.x = spin.x * time;
        angles.y = spin.y * time;
        angles.z = spin.z * time;
        if (angles != s_noTurn)
            Turn(0, &angles, 0, 0, 0, 0);
    }
    if (IsUpdated() && Rotor() && Rotor()->m_speed != 0.0f) {
        float angle = Rotor()->m_speed * time;
        quaternion step(Rotor()->m_axis, angle * half);
        quaternion rotation = step * m_rotation.Quaternion();
        rotation.Normalize();
        m_rotation.Set(rotation);
        m_isMatrixOld |= kRotated;
    }
    CActor* carrier = FindCarrier();
    if (carrier)
        SetCarrier(carrier);
    if (Carrier() != Actor16())
        HandleCarrierChange(Actor16(), Carrier());
    if (m_associates.IsSet() || CheckedCarrier())
        EditAssociates().m_actor16 = Carrier();
    if (m_children.Count()) {
        _IsDoingBaseUpdate = 0;
        UpdateChildren(time);
        _IsDoingBaseUpdate = 1;
    }
    if (m_pendingEvents && !m_pendingEvents->IsEmpty())
        m_pendingEvents->Update(m_level, time, this);
    if (m_pending480 && !m_pending480->IsEmpty())
        m_pending480->Update(time);
    if (m_connections.IsSet() && (!m_connections->m_connections.IsEmpty() || !m_connections->m_word16.IsEmpty()))
        UpdateConnections(_g_Game->m_timeStep);
    if (IsOnGround() && !CheckedGroundInfo()->m_item20)
        FindGroundInfo()->m_count68 = CheckedGroundInfo()->m_count68 + 1;
    if (m_flags & 32)
        UpdateRegions(subspace);
    if (s_update.m_isPushed) {
        if ((m_flags & 0x1000) && (m_actor308.IsNull() || (m_actor308->m_flags & 0x800))) {
            vector3 moved = m_sphere.m_center - m_vector196;
            float along = moved.Dot(s_update.m_push);
            if (along < s_update.m_pushLength * 0.95f) {
                GetShoved(s_update.m_push * ((s_update.m_pushLength - along) * 0.95f), m_actor308, 0);
                if (along < s_update.m_pushLength * 0.8f) {
                    if (m_actor308.IsSet())
                        m_actor308->HandlePushOf(this);
                    HandlePush(m_actor308);
                }
            } else
                m_actor308 = 0;
        } else
            m_actor308 = 0;
    }
    if (m_sounds.IsSet())
        m_sounds->Update(m_level->Microphone(0), this);
    _IsDoingBaseUpdate = 0;
}

// 0x800BF2C4 (300 bytes): SetupUpdateFunctions__6CActorFv
extern "C" void UpdateBasicPhysics__6CActorFR6CActorf(CActor& self, float time);
extern "C" void UpdateHealth__6CActorFR6CActorf(CActor& self, float time);
extern "C" void UpdatePlatformBehaviour__6CActorFR6CActorf(CActor& self, float time);
extern "C" void ApplyPlatformSag__6CActorFR6CActorf(CActor& self, float time);
extern "C" void UpdateBouncer__6CActorFR6CActorf(CActor& self, float time);
extern "C" void UpdateDamager__6CActorFR6CActorf(CActor& self, float time);

void CActor::SetupUpdateFunctions() {
    AddUpdateFunction(-7, UpdateBasicPhysics__6CActorFR6CActorf);
    if (m_health.Get())
        AddUpdateFunction(-10, UpdateHealth__6CActorFR6CActorf);
    if (Platform()) {
        AddUpdateFunction(-10, UpdatePlatformBehaviour__6CActorFR6CActorf);
        if (Platform()->Sags())
            AddUpdateFunction(-8, ApplyPlatformSag__6CActorFR6CActorf);
    }
    if (Bouncer())
        AddUpdateFunction(-10, UpdateBouncer__6CActorFR6CActorf);
    if (Damager())
        AddUpdateFunction(-10, UpdateDamager__6CActorFR6CActorf);
}

extern "C" {
// 0x800BF3F0 (304 bytes): UpdateJoystick__6CActorFR6CActorf
// UpdateJoystick
inline int JoystickState1(const CActor& self) { return self.m_joystick && self.JoystickTest1(); }
inline int JoystickState2(const CActor& self) { return self.m_joystick && self.JoystickTest2(); }
inline int JoystickState3(const CActor& self) { return self.m_joystick && self.JoystickTest3(); }

void UpdateJoystick__6CActorFR6CActorf(CActor& self, float) {
    if (self.m_joystick->m_updateNumber != self.m_level->m_frame) {
        if (JoystickState1(self)) {
            if (!(_g_Game->m_pause->HasPlayer(self.m_joystick->m_player)))
                self.HandleEvent(2, &self, 0);
        } else if (JoystickState2(self) || JoystickState3(self))
            self.HandleEvent(2, &self, 0);
    }
}
}

extern "C" {
// 0x800BF520 (368 bytes): UpdateTimers__6CActorFR6CActorf
// UpdateTimers
void UpdateTimers__6CActorFR6CActorf(CActor& self, float time) {
    CActorTimers* timers = self.m_timers.Get();
    if (timers->m_time > 0.0f) {
        timers->m_time -= time;
        if (timers->m_time <= 0.0f) {
            timers->m_time = 0.0f;
            self.HandleEvent(14, 0, 0);
            self.HandleTimer();
        }
    }
    if (!timers->m_timers.IsEmpty()) {
        unsigned int count = timers->m_timers.size();
        for (unsigned int i = 0; i < count; i++) {
            float& timer = timers->m_timers[i];
            if (timer > 0.0f) {
                timer -= time;
                if (timer <= 0.0f) {
                    timer = 0.0f;
                    self.HandleNumberedTimer(i + 1);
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
}

extern "C" {
// 0x800BF690 (240 bytes): UpdateHeldPhysics__6CActorFR6CActorf
// UpdateHeldPhysics
void UpdateHeldPhysics__6CActorFR6CActorf(CActor& self, float) {
    if (self.IsHeld() || self.Holder()) {
        if (self.m_physics) {
            self.m_physics->m_velocity.SetAll(0.0f);
            self.m_physics->m_force = CActor::m_ZeroVector;
        }
        self.m_move.SetAll(0.0f);
    }
}
}

extern "C" {
// 0x800BF780 (180 bytes): ApplyPlatformSag__6CActorFR6CActorf
void ApplyPlatformSag__6CActorFR6CActorf(CActor& self, float) {
    if (!self.CheckedPathFollower()) {
        vector3 move(0.0f, 0.0f, 0.0f);
        float height = self.CheckedPlatform()->m_start.y - self.m_sphere.m_center.y;
        move.y -= self.CheckedPlatform()->m_sag - height;
        self.EditMove() += move;
    }
}
}

extern "C" {
// 0x800BF834 (1732 bytes): UpdateBasicPhysics__6CActorFR6CActorf

void UpdateBasicPhysics__6CActorFR6CActorf(CActor& self, float time) {
    if (self.IsMovable() && !self.Holder()) {
        vector3 gravity = self.m_level->m_properties.m_gravity;
        if (self.RegionCount() > 0 && (self.m_flags & 32)) {
            float scale = 1.0f;
            if (self.m_floating.IsSet() && self.m_floating->m_depth > 0.0f)
                scale = (self.m_floating->m_depth - 0.1f) / (0.3f - 0.1f);
            for (ActorList::iterator i = self.m_associates->m_regions.begin(); i != self.m_associates->m_regions.end(); ++i) {
                CRegion* region = reinterpret_cast<CRegion*>(static_cast<CActor*>(*i));
                if (region)
                    region->ApplyTo(self, time, gravity, scale * scale);
            }
        }
        if (self.Falls() && self.m_physics && self.m_physics->m_gravity != 0.0f && self.m_physics->HasMass()) {
            gravity *= self.m_physics->m_gravity;
            vector3 force = gravity * self.m_physics->m_mass;
            s_update.m_gravityStep = gravity * time;
            self.m_physics->m_force += force;
            if (self.Carrier() && self.Velocity().y <= 0.01f && (!self.Item8() || !self.Item8()->m_isActive))
                self.EditMove().y -= 0.1f;
        }
        if ((self.m_flags & 16) && self.m_physics) {
            self.m_physics->Accelerate(time);
            if (self.Item8() && self.Item8()->m_isActive && (!self.IsOnGround() || self.CheckedGroundInfo()->m_item20)) {
                self.EditVelocity() -= s_update.m_gravityStep;
                ClearGravityStep();
            } else if (self.m_physics->m_velocity.y >= 0.0f)
                ClearGravityStep();
        } else
            ClearGravityStep();
        if ((self.m_flags & 8) && self.m_physics) {
            self.m_physics->CorrectSpeed();
            self.EditMove() += self.m_physics->m_velocity * time;
        }
    }
}
}

extern "C" {
// 0x800BFEF8 (476 bytes): UpdateGeometry__6CActorFR6CActorf
inline int AnimationEndsNow(const CActor& self) {
    int result = 0;
    if (!self.m_hasEnded && self.Mesh()->HasEnded())
        result = 1;
    return result;
}

// UpdateGeometry
void UpdateGeometry__6CActorFR6CActorf(CActor& self, float) {
    if (self.m_geometry) {
        float from = 0.0f, to = 0.0f;
        self.m_geometry->Advance(&from, &to);
        if (to < from)
            ++self.m_loops;
        if (self.Mesh()) {
            int hasEnded = AnimationEndsNow(self);
            if (hasEnded)
                self.m_hasEnded = 1;
            if (self.m_timeEvents.IsSet())
                self.UpdateTimeEvents(from, to);
            if (hasEnded)
                self.HandleAnimationEnd();
            sphere bounds;
            self.Mesh()->GetSphere(bounds);
            self.SetSphere(bounds);
        }
    }
}
}

extern "C" {
// 0x800C00D4 (232 bytes): UpdateHideTime__6CActorFf
// Shows a hidden actor when its time is over.
// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
void UpdateHideTime__6CActorFf(CActor& self, float time) {
    if (self.m_timers.IsSet() && self.m_timers->m_hide > 0.0f) {
        self.m_timers->m_hide -= time;
        if (self.m_timers->m_hide <= 0.0f)
            self.SetActive(1);
    }
}
}

extern "C" {
// 0x800C01BC (216 bytes): UpdateMode__6CActorFf
// Runs the functions of the current mode.
void UpdateMode__6CActorFf(CActor& self, float time) {
    ModeState* state = self.State();
    if (state) {
        self.m_mode->m_time += time;
        if (state->m_update)
            state->m_update(&self);
        ModeStep* step = self.m_mode->m_step;
        if (step) {
            if (!step->m_function)
                self.m_mode->m_step = self.m_mode->m_firstStep;
            else if (step->m_function(&self) && step == self.m_mode->m_step) {
                self.m_mode->m_step = step + 1;
                if (!self.m_mode->m_step->m_function)
                    self.m_mode->m_step = self.m_mode->m_firstStep;
            }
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
        if (Item8() && Item8()->m_isActive)
            hasLanded = 1;
        else {
            const vector3& velocity = Velocity();
            const vector3& otherVelocity = other.Velocity();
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
float Nudge__6CActorFR6CActorRC10CCollisioni(CActor& self, CActor& other, const CCollision& collision, int flag);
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
    if (!hollow && self.CollidesWith(other))
        result = 1;
    return result;
}
inline int IsTargetPartIgnored(const CCollision& collision) {
    int result = 0;
    int part = collision.m_targetPart;
    if (part >= 0) {
        CCollisionGeometry* geometry = collision.m_target ? collision.m_target->Collision() : 0;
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
        touch |= other.HasFlag(256) ? 3 : 2;
    else if (height >= s_steepSlope || faceHeight >= s_steepSlope)
        touch |= other.HasFlag(256) ? 12 : 8;
    return touch;
}

void CActor::HandleCollisionToActor(CActor& other, CCollision& collision, CCollisionResponse& response) {
    int stops = StopsAt(*this, other, collision);
    int movesLeft = response.m_movesLeft;
    CMaterial* material = collision.m_material;
    if (stops) {
        if (IsOnGround())
            GroundInfo()->Consider(collision);
        m_byte105 |= TouchKind(other, collision);
        if (material)
            material->HandleTouch(collision.m_target, this);
        if (CheckedBouncer() && HasFlag(1) && CheckedBouncer()->IsReady() && CheckedBouncer()->Targets(other.m_kinds) &&
            NestedBouncer()->Bounce(*this, other, collision))
            response.m_movesLeft = 0;
    }
    if (CheckedDamager() && HasFlag(2) && CheckedDamager()->DoesDamageTo(other))
        NestedDamager()->Apply(*this, other, _g_Game->m_timeStep);
    if (stops) {
        if (response.m_movesLeft) {
            // INFERRED: the test after the impact stands in both branches. The compiler merged the ends.
            if (response.m_flag || HasKind(other.m_mask540)) {
                if (Nudge__6CActorFR6CActorRC10CCollisioni(*this, other, collision, response.m_flag) > 0.0f)
                    movesLeft = 1;
                else {
                    vector3 movement = collision.LeftOverMovement();
                    movesLeft = Absolute(movement.Dot(collision.UnitTangent())) >= 0.0001f;
                }
            } else {
                if (HitActor(&other, &collision) > 0.0f)
                    movesLeft = 1;
                else {
                    vector3 movement = collision.LeftOverMovement();
                    movesLeft = Absolute(movement.Dot(collision.UnitTangent())) >= 0.0001f;
                }
            }
        }
        if (!other.HasKind(2) && other.HasKind(256) && other.CollidesWith(*this)) {
            if (IsCarriedAfter(&other, &collision))
                SetCarrier(&other);
            else
                Actor16();
        }
    }
    const CCollision* old = m_level->m_collision;
    m_level->m_collision = &collision;
    HandleEvent(1, &other, &collision);
    m_level->m_collision = old;
    if (HasKind(512) && !(other.m_kinds & 258) && m_isActive && other.m_isActive && !IsTargetPartIgnored(collision)) {
        if (WantsToGiveTo(&other) && other.WantsToTakeFrom(this))
            other.TakeFrom(this);
        else
            HandleTouch(&other);
    }
    response.m_movesLeft = movesLeft;
}

// 0x800C0D70 (788 bytes): HandleCollisionFromActor__6CActorFR6CActorRC10CCollision
inline int IsPartIgnored(const CCollision& collision) {
    int result = 0;
    int part = collision.m_sourcePart;
    if (part >= 0) {
        CCollisionGeometry* geometry = collision.m_source ? collision.m_source->Collision() : 0;
        if (geometry && !geometry->m_parts[part]->m_isSolid)
            result = 1;
    }
    return result;
}

int CActor::HandleCollisionFromActor(CActor& other, const CCollision& collision) {
    int isWanted = (other.m_kinds & m_mask540) ? 1 : 0;
    int result = 1;
    if (CheckedBouncer() && HasFlag(1) && CheckedBouncer()->IsReady() && CheckedBouncer()->Targets(other.m_kinds)) {
        NestedBouncer()->Bounce(*this, other, collision);
        result = 0;
    }
    if (CheckedDamager() && HasFlag(2) && CheckedDamager()->DoesDamageTo(other))
        NestedDamager()->Apply(*this, other, _g_Game->m_timeStep);
    if (isWanted && collision.m_material && collision.m_material->m_bouncer) {
        collision.m_material->m_bouncer->BounceConst(*this, other, collision);
        result = 1;
    }
    const CCollision* old = m_level->m_collision;
    m_level->m_collision = &collision;
    HandleEvent(1, &other, &collision);
    m_level->m_collision = old;
    if (m_isActive && HasKind(512) && !IsPartIgnored(collision)) {
        if (WantsToGiveTo(&other) && other.WantsToTakeFrom(this)) {
            result = 0;
            other.TakeFrom(this);
        } else
            HandleTouch(&other);
    }
    return result;
}

// 0x800C1084 (276 bytes): XAxisInWorld__6CActorCFv
extern "C" const vector3 m_XAxis__6CActor;

vector3 CActor::XAxisInWorld() const {
    vector3 axis = WorldDirection(m_XAxis__6CActor);
    axis.Normalize();
    return axis;
}

// 0x800C1198 (276 bytes): YAxisInWorld__6CActorCFv
extern "C" const vector3 m_YAxis__6CActor;

vector3 CActor::YAxisInWorld() const {
    vector3 axis = WorldDirection(m_YAxis__6CActor);
    axis.Normalize();
    return axis;
}

// 0x800C12AC (276 bytes): ZAxisInWorld__6CActorCFv
extern "C" const vector3 m_ZAxis__6CActor;

vector3 CActor::ZAxisInWorld() const {
    vector3 axis = WorldDirection(m_ZAxis__6CActor);
    axis.Normalize();
    return axis;
}

extern "C" {
// 0x800C13C0 (1832 bytes): Nudge__6CActorFR6CActorRC10CCollisioni
float BounceBack__13CBasicPhysicsFPC13CBasicPhysicsRC7vector3ff(CPhysics* pushed, const CPhysics* other, const vector3& normal, float friction, float elasticity);
float Nudge__13CBasicPhysicsFR13CBasicPhysicsRC7vector3ff(CPhysics* physics, CPhysics* other, const vector3& normal, float friction, float elasticity);
// What a collision with a spinning object did
struct SpinResult {
    int m_word0, m_word4;
    int m_isImmovable; // 8: the actor that hit
};
SpinResult ResolveCollisionToSpinningObject__6CActorFR6CActorR6CActorRC7vector3RC7vector3i(CActor& self, CActor& other, const vector3& position, const vector3& normal, int flag);
SpinResult ResolveCollisionFromSpinningObject__6CActorFR6CActorR6CActorRC7vector3RC7vector3i(CActor& self, CActor& other, const vector3& position, const vector3& normal, int flag);

// Lets two actors act on each other after a collision
float Nudge__6CActorFR6CActorRC10CCollisioni(CActor& self, CActor& other, const CCollision& collision, int flag) {
    float result = 0.0f;
    // One variable holds the friction of the material and then that of `self`: retail keeps both in f0 and
    // copies the first to `friction` (f1). With two values the compiler loads the first straight into f1.
    float factor;
    float friction;
    if (collision.m_material && (factor = collision.m_material->m_friction) >= 0.0f)
        friction = factor;
    else
        friction = other.Friction();
    factor = self.m_physics ? self.m_physics->m_friction : 0.0f;
    friction *= factor;
    float elasticity = other.Elasticity();
    if ((!self.Spins() && !other.Spins()) || (!self.Spins() && other.Spins() && other.HasFlag(512))) {
        if (!(self.HasMass() && !flag) || self.Dominates(other)) {
            if (other.HasMass() && other.m_physics) {
                BounceBack__13CBasicPhysicsFPC13CBasicPhysicsRC7vector3ff(other.m_physics, self.m_physics, -collision.m_contact.m_normal, friction, elasticity);
                vector3 movement;
                collision.GetLeftOverMovement(movement);
                other.GetShoved(movement, &self, &collision.m_contact.m_normal);
            }
        } else if (!other.HasMass() || !self.HasKind(other.m_mask540) || other.IsHeld() || other.Dominates(self))
            result = self.HitActor(&other, &collision);
        else if (other.m_physics && self.m_physics)
            result = Nudge__13CBasicPhysicsFR13CBasicPhysicsRC7vector3ff(self.m_physics, other.m_physics, collision.m_contact.m_normal, friction, self.m_physics->m_elasticity);
    } else if (!self.Spins() && other.Spins()) {
        if (&other != self.Actor16()) {
            SpinResult spin = ResolveCollisionToSpinningObject__6CActorFR6CActorR6CActorRC7vector3RC7vector3i(self, other, collision.m_contact.m_touchPoint, collision.m_contact.m_normal, flag);
            if (spin.m_isImmovable) {
                vector3 movement;
                collision.GetLeftOverMovement(movement);
                other.GetShoved(movement, &self, &collision.m_contact.m_normal);
            }
        }
    } else if (self.Spins() && !other.Spins()) {
        SpinResult spin = ResolveCollisionFromSpinningObject__6CActorFR6CActorR6CActorRC7vector3RC7vector3i(self, other, collision.m_contact.m_touchPoint, collision.m_contact.m_normal, flag);
        if (spin.m_isImmovable) {
            vector3 movement;
            collision.GetLeftOverMovement(movement);
            other.GetShoved(movement, &self, &collision.m_contact.m_normal);
        }
    }
    return result;
}
}

extern "C" {
// 0x800C1AE8 (2300 bytes): ResolveCollisionToSpinningObject__6CActorFR6CActorR6CActorRC7vector3RC7vector3i
// Replaces 0, for an axis that does not turn, by a very large value
inline vector3 InertiaOf(const vector3* inertia) {
    vector3 result;
    result.x = (inertia && inertia->x > 0.0f) ? inertia->x : 1e30f;
    result.y = (inertia && inertia->y > 0.0f) ? inertia->y : 1e30f;
    result.z = (inertia && inertia->z > 0.0f) ? inertia->z : 1e30f;
    return result;
}
// Lets an actor hit an actor that spins around its own axes
SpinResult ResolveCollisionToSpinningObject__6CActorFR6CActorR6CActorRC7vector3RC7vector3i(CActor& self, CActor& other, const vector3& position, const vector3& normal, int) {
    const float one = 1.0f;
    SpinResult result;
    result.m_word0 = 0;
    result.m_word4 = 0;
    vector3 xAxis = other.XAxisInWorld();
    vector3 yAxis = other.YAxisInWorld();
    vector3 zAxis = other.ZAxisInWorld();
    const vector3& center = other.m_sphere.m_center;
    vector3 arm(position.x - center.x, position.y - center.y, position.z - center.z);
    vector3 local(arm.Dot(xAxis), arm.Dot(yAxis), arm.Dot(zAxis));
    vector3 radii(x_sqrt__Ff(local.y * local.y + local.z * local.z), x_sqrt__Ff(local.x * local.x + local.z * local.z),
                  x_sqrt__Ff(local.x * local.x + local.y * local.y));
    float mass;
    if (self.Mass() == 0.0f)
        mass = 1e30f;
    else
        mass = self.m_physics ? self.m_physics->m_mass : 0.0f;
    vector3 inertia = InertiaOf(&other.m_angularPhysics->m_inertia);
    float speed = self.Velocity().Dot(normal);
    vector3 spin = other.m_angularPhysics->m_spin;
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
            other.m_angularPhysics->m_spin.x = newSpin.x;
        if (inertia.y != 1e30f)
            other.m_angularPhysics->m_spin.y = newSpin.y;
        if (inertia.z != 1e30f)
            other.m_angularPhysics->m_spin.z = newSpin.z;
    } else if (self.Carrier() == &other && mass != 1e30f) {
        float time = _g_Game->m_timeStep;
        if (inertia.x != 1e30f)
            other.m_angularPhysics->EditTorque().x += self.m_level->m_properties.m_gravity.Dot(xTurn) * mass * radii.x * time;
        if (inertia.y != 1e30f)
            other.m_angularPhysics->EditTorque().y += self.m_level->m_properties.m_gravity.Dot(yTurn) * mass * radii.y * time;
        if (inertia.z != 1e30f)
            other.m_angularPhysics->EditTorque().z += self.m_level->m_properties.m_gravity.Dot(zTurn) * mass * radii.z * time;
    }
    result.m_isImmovable = mass >= 1e30f;
    return result;
}
}

