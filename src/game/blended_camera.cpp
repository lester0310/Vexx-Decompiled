// Vexx (GJXP51) - CBlendedCamera: a camera that blends the positions and look-at points that its behaviors ask for
// Range: 0x80113518 - 0x80115CAC (10132 bytes, 34 functions). Built with -mps-float.
#include "game/camera_core.hpp"

struct CCollisionPart {
    int m_word0;
    vector3 m_offset; // 4
    char pad16[32];
    unsigned char m_byte48; // 48
    unsigned char m_byte49; // 49
    char pad50[2];
    // 52: table of virtual functions
    virtual void Slot1();
    virtual void SetRadius(float radius);
};
struct CActorCollision {
    char pad0[12];
    CCollisionPart** m_parts; // 12
};

// Walks the actors of a level.
class CActorIterator;
extern "C" void fn_802256C0(CActorIterator* self);
class CActorIterator {
public:
    CActorIterator(const CLevel* level) {
        CLevelActors* actors = level->m_actors;
        m_actor = actors->m_count != 0 ? actors->m_first : 0;
    }
    bool HasMore() const { return m_actor != 0; }
    CActor* operator*() const { return m_actor; }
    void operator++() { fn_802256C0(this); }

    CActor* m_actor;
};

inline void* operator new(unsigned int, void* place) { return place; }
inline void* operator new[](unsigned int, void* place) { return place; }

extern "C" {
extern const void* const __vt__14CBlendedCamera[]; // virtual functions of CBlendedCamera
extern unsigned char lbl_802A63A4;       // face flags of the octree before EnableNoCameraCollisionFaceFlags()
extern float lbl_802A63D4;               // radius of the camera

float x_1oversqrt__Ff(float);
float x_acos__Ff(float);
float x_ModAngle__Ff(float);
char* x_strcpy__FPcPCc(char* to, const char* from);
void ENG_GetResolution__FRiRi(int& width, int& height);
void GetXFOV__C4viewRf(const void* view, float& angle);
void SetXFOV__4viewf(void* view, float angle);
void Pivot__4viewFQ24view6systemQ24view4axisf(void* view, int a, int b);
void __ct__7CCameraFPCcPCcPCc(CActor* self, const char* a, const char* b, const char* c); // CCamera::CCamera
void __dt__7CCameraFv(CActor* self, int flags);                                   // CCamera::~CCamera
void Update__7CCameraFf(CActor* self, float dt);                                    // CCamera::Update
void SetLookAtPoint__7CCameraFRC7vector3(CActor* self, const vector3& point);
void SetPosition__6CActorFRC7vector3(CActor* self, const vector3& position);
void SetRotations__6CActorFfff(CActor* self, float x, float y, float z);
void SetCollision__6CActorFfi(CActor* self, float radius, int a);
void SetCollides__6CActorFi(CActor* self, int collides);
void AddPhysics__6CActorFv(CActor* self);
void SetMass__13CBasicPhysicsFf(CPhysics* self, float mass);
int Move__6CActorFRC7vector3P18CCollisionSubspacei(CActor* self, const vector3& step, void* subspace, int a);
void AddSphereParts__18CCollisionGeometryFif(CActorCollision* self, int a, float b);
void Render__6CActorFv(CActor* self);
void __dt__Q25x_std108vector_Q214CBlendedCamera19CCameraBlendedPoint_Q25x_std50allocator_Q214CBlendedCamera19CCameraBlendedPoint__Fv(CCameraPoints* self, int flags); // destructor
int Setup__20CCosineInterpolationFfff(CCosineInterpolation* self, float from, float to, float duration);
vector3 LinearVector3Blend__FRC7vector3RC7vector3fi(float part, const vector3& from, const vector3& to, int steps); // blend of two vectors
vector3 LocalPosition__6CActorCFRC7vector3(const CActor* self, const vector3& position);

void Initialize__14CBlendedCameraFv(CBlendedCamera* self);
void DoNextLookAtPosition__14CBlendedCameraFf(CBlendedCamera* self, float dt);
void DoNextPosition__14CBlendedCameraFf(CBlendedCamera* self, float dt);
vector3 AverageRecentLookAtMovements__14CBlendedCameraFRC7vector3f(CBlendedCamera* self, const vector3& point, float dt);
void ApplyCurrentRoll__14CBlendedCameraFv(CBlendedCamera* self);
void UpdateCurrentRoll__14CBlendedCameraFf(CBlendedCamera* self, float dt);
void UpdateCurrentXFOV__14CBlendedCameraFf(CBlendedCamera* self, float dt);
void ZeroPreviousLookAtMovementsArray__14CBlendedCameraFv(CBlendedCamera* self);
void fn_80115C4C(CBlendedCamera* self);
void PutOnStandby__15CCameraBehaviorFv(CCameraBehavior* self);
void SetLookAtPosition__14CBlendedCameraFRC7vector3(CBlendedCamera* self, const vector3& position);
}
void EnableNoCameraCollisionFaceFlags(CBlendedCamera* self);

inline vector3 operator*(const vector3& v, float scale) { return vector3(v.x * scale, v.y * scale, v.z * scale); }
inline vector3 operator+(const vector3& a, const vector3& b) { return vector3(a.x + b.x, a.y + b.y, a.z + b.z); }
inline vector3 operator-(const vector3& a, const vector3& b) { return vector3(a.x - b.x, a.y - b.y, a.z - b.z); }
inline float Dot(const vector3& a, const vector3& b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
inline float Absolute(float value) { return value < 0.0f ? -value : value; }

inline void ResetMotion(CBlendedCamera* self) {
    self->m_value1744 = 0;
    self->m_motion.SetAll(0.0f);
}
inline float PositionWeight(const CBlendedCamera* self, const CCameraPoint& point) {
    float weight = point.m_weight;
    if (point.m_priority == 1)
        weight *= self->m_positionWeights[0];
    else if (point.m_priority == 2)
        weight *= self->m_positionWeights[1];
    else if (point.m_priority == 3)
        weight *= self->m_positionWeights[2];
    return weight;
}
inline float LookAtWeight(const CBlendedCamera* self, const CCameraPoint& point) {
    float weight = point.m_weight;
    if (point.m_priority == 1)
        weight *= self->m_lookAtWeights[0];
    else if (point.m_priority == 2)
        weight *= self->m_lookAtWeights[1];
    return weight;
}

extern "C" {
// Not read by any code
extern const float lbl_8026D2E8 = 0.0f;

void* fn_80113518(CBlendedCamera* self, const char* a, const char* b, const char* c) {
    __ct__7CCameraFPCcPCcPCc(self, a, b, c);
    SetVirtualFunctions(self, __vt__14CBlendedCamera);
    new (self->m_lookAtSteps) vector3[3];
    new (&self->m_positions) CCameraPoints(CCameraPoints::Allocator());
    new (&self->m_lookAts) CCameraPoints(CCameraPoints::Allocator());
    self->m_yawBlend.Reset();
    self->m_fovBlend.Reset();
    self->m_velocity.Set(0.0f, 0.0f, 0.0f);
    Initialize__14CBlendedCameraFv(self);
    return self;
}

void Initialize__14CBlendedCameraFv(CBlendedCamera* self) {
    SetPosition__6CActorFRC7vector3(self, vector3(0.0f, 10.0f, -10.0f));
    SetLookAtPosition__14CBlendedCameraFRC7vector3(self, vector3(0.0f, 0.0f, 0.0f));
    self->m_userControl = 0;
    self->m_previousPosition = self->Position();
    self->m_previousLookAt = self->LookAtPosition();
    self->m_lookAtVelocity.SetAll(0.0f);
    self->m_updateTime = 0.0f;
    self->m_softLookAtTime = 0.0f;
    self->m_positions.reserve(5);
    self->m_lookAts.reserve(5);
    self->m_hasForcedPosition = 0;
    self->m_hasForcedLookAt = 0;
    self->m_positionWeights[0] = 1.0f;
    self->m_positionWeights[1] = 1.0f;
    self->m_positionWeights[2] = 1.0f;
    self->m_lookAtWeights[0] = 1.0f;
    self->m_lookAtWeights[1] = 1.0f;
    self->m_lookAtWeights[2] = 1.0f;
    self->m_lookAt.SetAll(0.0f);
    self->m_controlTime = 0;
    self->m_yaw = 0.0f;
    self->m_flags = 0;
    Setup__20CCosineInterpolationFfff(&self->m_yawBlend, 0.0f, 0.0f, 0.0f);
    GetXFOV__C4viewRf(self->View(), self->m_defaultFov);
    Setup__20CCosineInterpolationFfff(&self->m_fovBlend, self->m_defaultFov, self->m_defaultFov, 0.0f);
    self->m_isLookAtFrozen = 0;
    ZeroPreviousLookAtMovementsArray__14CBlendedCameraFv(self);
    self->m_value1424 = 0;
    self->m_hasNewPosition = 0;
    self->m_hadNewPosition = 0;
    self->m_hasNewLookAt = 0;
    self->m_hadNewLookAt = 0;
    self->m_stiffness = 20.0f;
    self->m_damping = x_sqrt__Ff(20.0f) * 1.1f;
    ResetMotion(self);
    ResetMotion(self);
    self->m_velocity.SetAll(0.0f);
    self->m_lastTarget = self->Position();
    SetCollision__6CActorFfi(self, lbl_802A63D4, 0);
    AddSphereParts__18CCollisionGeometryFif(self->m_collision, 1, 0.0f);
    CCollisionPart* part = self->m_collision->m_parts[0];
    part->SetRadius(lbl_802A63D4);
    part->m_offset = vector3(0.0f, 0.0f, 0.0f);
    part->m_byte49 = 1;
    part->m_byte48 = 1;
    AddPhysics__6CActorFv(self);
    SetMass__13CBasicPhysicsFf(self->m_physics, 10.0f);
    self->m_physics->m_value12 = 0.0f;
    self->m_physics->m_value20 = 0.0f;
    self->m_physics->m_value24 = 0.1f;
    self->m_collisionMask = _g_Game->m_cameraSettings->m_collisionMask | 258;
}

void Setup__14CBlendedCameraFv(CBlendedCamera* self) {
    Setup__6CActorFv(self);
    self->m_kindByte = 127;
    self->m_viewFlags &= ~0x3C;
    RemovePublicSetting__6CActorFQ26CActor17PublicSettingType(self, 0x8000);
    self->m_stiffness = _g_Game->m_cameraSettings->m_stiffness;
    self->m_damping = _g_Game->m_cameraSettings->m_damping;
    self->m_lastTarget = self->Position();
}

// The average of the wanted positions, moved by their weights
vector3 fn_8011399C(const CBlendedCamera* self) {
    vector3 result;
    vector3 average(0.0f, 0.0f, 0.0f);
    int size = self->m_positions.size();
    if (size == 0)
        return self->m_position;
    if (size == 1)
        return self->m_positions[0].m_position;
    unsigned int i;
    int count = 0;
    for (i = 0; i < self->m_positions.size(); i++) {
        if (self->m_positions[i].m_total != 0.0f) {
            average += self->m_positions[i].m_position;
            count++;
        }
    }
    average *= 1.0f / count;
    result = average;
    if (count > 1) {
        for (i = 0; i < self->m_positions.size(); i++) {
            float weight = PositionWeight(self, self->m_positions[i]);
            if (weight != 0.0f) {
                vector3 offset, spare;
                offset = self->m_positions[i].m_position;
                offset.x = (offset.x - average.x) * weight;
                offset.y = (offset.y - average.y) * weight;
                offset.z = (offset.z - average.z) * weight;
                result += offset;
            }
        }
    }
    return result;
}

extern const char lbl_8026D31C[] = "UnSpec.";

// The average of the wanted look-at points, moved by their weights
vector3 fn_80113C80(const CBlendedCamera* self) {
    vector3 result;
    vector3 average(0.0f, 0.0f, 0.0f);
    unsigned int size = self->m_lookAts.size();
    if (size == 0)
        return self->m_lookAt;
    if (size == 1)
        return self->m_lookAts[0].m_position;
    unsigned int i;
    int count = 0;
    for (i = 0; i < size; i++) {
        if (self->m_lookAts[i].m_total != 0.0f) {
            average += self->m_lookAts[i].m_position;
            count++;
        }
    }
    average.x /= count;
    average.y /= count;
    average.z /= count;
    result = average;
    for (i = 0; i < self->m_lookAts.size(); i++) {
        float weight = self->m_lookAts[i].m_total;
        if (weight != 0.0f) {
            vector3 offset = self->m_lookAts[i].m_position;
            offset.x = (offset.x - average.x) * weight;
            offset.y = (offset.y - average.y) * weight;
            offset.z = (offset.z - average.z) * weight;
            result += offset;
        }
    }
    return result;
}

void SetLookAtPosition__14CBlendedCameraFRC7vector3(CBlendedCamera* self, const vector3& position) {
    self->m_lookAt = position;
    vector3 direction = self->m_lookAt;
    direction -= self->Position();
    if (!direction.Normalize())
        direction.z = -1.0f;
    direction.z = -direction.z;
    float pitch = direction.Pitch();
    SetRotations__6CActorFfff(self, pitch, -direction.Heading(), 0.0f);
    self->UpdateMatrix(0);
    SetLookAtPoint__7CCameraFRC7vector3(self, position);
}

// The place of a point on the screen: 0 in the middle, 1 at the border of the wanted part of the screen
void NormalizedScreenCoordinates(CBlendedCamera* self, const vector3& point, float* x, float* y, float partX, float partY) {
    vector3 local;
    vector3 forward(0.0f, 0.0f, -1.0f);
    vector3 horizontal, vertical;
    int width, height;
    ENG_GetResolution__FRiRi(width, height);
    float ratio = (float)height / (float)width;
    float angleX;
    GetXFOV__C4viewRf(self->View(), angleX);
    float angleY = angleX * ratio;
    angleX = angleX * 0.5f * partX;
    angleY *= 0.5f;
    angleY *= partY;
    if (x)
        *x = 0.0f;
    if (y)
        *y = 0.0f;
    local = LocalPosition__6CActorCFRC7vector3(self, point);
    if (x) {
        if (local.x != 0.0f || local.z != 0.0f) {
            horizontal = local;
            horizontal.y = 0.0f;
            horizontal.Normalize();
            float angle = x_acos__Ff(Dot(forward, horizontal));
            if (Absolute(angle) > angleX)
                *x = 1.0f;
            else
                *x = angle / angleX;
        } else {
            *x = 0.0f;
        }
    }
    if (y) {
        vertical = local;
        vertical.x = 0.0f;
        vertical.Normalize();
        float angle = x_acos__Ff(Dot(forward, vertical));
        if (angle > angleY)
            *y = 1.0f;
        else
            *y = angle / angleY;
        if (vertical.y < 0.0f)
            *y = -*y;
    }
}

inline vector3 BlendedPosition(const CBlendedCamera* self) {
    vector3 position;
    position = fn_8011399C(self);
    return position;
}

// Moves to the blended position with a spring.
void DoNextPosition__14CBlendedCameraFf(CBlendedCamera* self, float dt) {
    vector3 oldPosition = self->Position();
    if (!self->HasFlag(1)) {
        vector3 target = BlendedPosition(self);
        vector3 next;
        next = target;
        if (!self->HasFlag(8)) {
            if (dt != 0.0f) {
                int mode = self->m_userControl;
                if (self->m_flags & 64)
                    mode = 1;
                switch (mode) {
                case 0:
                default: {
                    vector3 offset = target - self->Position();
                    vector3 acceleration = offset * self->m_stiffness - self->m_velocity * self->m_damping;
                    self->m_velocity += acceleration * dt;
                    next = self->m_velocity * dt + self->Position();
                    if (self->m_motion.Length() / dt < 0.1f && offset.Length() > 2.0f && !self->m_hadNewPosition)
                        SetCollides__6CActorFi(self, 0);
                    break;
                }
                case 1: {
                    float rate = 1.0f / dt;
                    vector3 offset = target - self->Position();
                    vector3 targetVelocity = (target - self->m_lastTarget) * rate;
                    vector3 difference = targetVelocity - self->m_velocity;
                    vector3 acceleration = offset * self->m_stiffness + difference * 25.0f;
                    self->m_velocity += acceleration * dt;
                    next = self->m_velocity * dt + self->Position();
                    if (self->m_motion.Length() / dt < 0.1f && offset.Length() > 2.0f && !self->m_hadNewPosition)
                        SetCollides__6CActorFi(self, 0);
                    break;
                }
                }
                self->m_lastTarget = target;
            }
            self->m_value1744 = 0;
            Move__6CActorFRC7vector3P18CCollisionSubspacei(self, next - self->Position(), 0, 0);
        } else {
            SetPosition__6CActorFRC7vector3(self, target);
            self->m_velocity.SetAll(0.0f);
            self->m_lastTarget = target;
        }
    }
    self->m_motion = self->Position();
    self->m_motion -= oldPosition;
    self->m_positions.clear();
}

void DoNextLookAtPosition__14CBlendedCameraFf(CBlendedCamera* self, float dt) {
    self->m_previousLookAt = self->LookAtPosition();
    if (!self->IsLookAtFrozen()) {
        vector3 point = fn_80113C80(self);
        vector3 target = point;
        if (!self->HasFlag(16)) {
            if (self->m_softLookAtTime > 0.0f)
                point = LinearVector3Blend__FRC7vector3RC7vector3fi(0.07f, self->m_previousLookAt, point, 1);
            target = AverageRecentLookAtMovements__14CBlendedCameraFRC7vector3f(self, point, dt);
        } else {
            ZeroPreviousLookAtMovementsArray__14CBlendedCameraFv(self);
        }
        SetLookAtPosition__14CBlendedCameraFRC7vector3(self, target);
    }
    self->m_lookAts.clear();
    if (dt > 0.0f)
        self->m_lookAtVelocity = (self->LookAtPosition() - self->m_previousLookAt) * (1.0f / dt);
}

void Update__14CBlendedCameraFf(CBlendedCamera* self, float dt) {
    EnableNoCameraCollisionFaceFlags(self);
    for (unsigned int i = 0; i < self->m_positions.size(); i++)
        self->m_positions[i].m_total = PositionWeight(self, self->m_positions[i]);
    for (unsigned int i = 0; i < self->m_lookAts.size(); i++)
        self->m_lookAts[i].m_total = LookAtWeight(self, self->m_lookAts[i]);
    if (self->HasFlag(4) || self->HasFlag(2))
        SetCollides__6CActorFi(self, 0);
    else
        SetCollides__6CActorFi(self, 1);
    DoNextPosition__14CBlendedCameraFf(self, dt);
    DoNextLookAtPosition__14CBlendedCameraFf(self, dt);
    self->m_flags &= ~0x1C;
    self->m_flags &= ~0x40;
    self->m_positionWeights[0] = 1.0f;
    self->m_positionWeights[1] = 1.0f;
    self->m_positionWeights[2] = 1.0f;
    self->m_lookAtWeights[0] = 1.0f;
    self->m_lookAtWeights[1] = 1.0f;
    self->m_lookAtWeights[2] = 1.0f;
    Update__7CCameraFf(self, dt);
    UpdateCurrentXFOV__14CBlendedCameraFf(self, dt);
    UpdateCurrentRoll__14CBlendedCameraFf(self, dt);
    ApplyCurrentRoll__14CBlendedCameraFv(self);
    self->m_updateTime = dt;
    self->m_hadNewPosition = self->m_hasNewPosition;
    self->m_hasNewPosition = 0;
    self->m_hadNewLookAt = self->m_hasNewLookAt;
    self->m_hasNewLookAt = 0;
    self->m_hasForcedPosition = 0;
    self->m_hasForcedLookAt = 0;
    self->m_softLookAtTime -= dt;
    fn_80115C4C(self);
    self->m_controlTime = 0;
}

// Makes the step to a new look-at point smaller: the average with the last three steps, and slower for a slow point.
vector3 AverageRecentLookAtMovements__14CBlendedCameraFRC7vector3f(CBlendedCamera* self, const vector3& point, float dt) {
    static const float kFullSpeed = 3.0f;
    float height = point.y;
    vector3 offset = point;
    offset -= self->LookAtPosition();
    const int number = (int)(self->m_level->m_updateNumber % 3u);
    vector3 change = point;
    change -= self->m_lastLookAt;
    float speed = change.Length();
    if (dt != 0.0f)
        speed *= 1.0f / dt;
    float part = speed / kFullSpeed;
    part = Largest(0.25f, part);
    part = Smallest(part, 1.0f);
    vector3 sum(0.0f, 0.0f, 0.0f);
    for (int i = 0; i < 3; i++)
        sum += self->m_lookAtSteps[i];
    vector3 step = sum;
    step += offset;
    step /= 4.0f;
    step *= part;
    if (step.LengthSquared() > offset.LengthSquared())
        step = offset;
    self->m_lookAtSteps[number] = step;
    vector3 result = self->LookAtPosition();
    result += step;
    result.y = height;
    self->m_lastLookAt = point;
    return result;
}

// Turns off the behaviors with cinematic priority
void PutCameraInfluencersOnStandby__14CBlendedCameraFv(CBlendedCamera* self) {
    for (CActorIterator it(self->m_level); it.HasMore(); ++it) {
        CCameraBehavior* behavior = ActorCast<CCameraBehavior, &m_dynamic_cast_info__15CCameraBehavior>(*it);
        if (behavior && behavior->Slot102() && behavior->m_isOn)
            PutOnStandby__15CCameraBehaviorFv(behavior);
    }
}

// Lets the behaviors that wait turn on again
void fn_8011531C(CBlendedCamera* self) {
    self->m_userControl = 0;
    for (CActorIterator it(self->m_level); it.HasMore(); ++it) {
        CCameraBehavior* behavior = ActorCast<CCameraBehavior, &m_dynamic_cast_info__15CCameraBehavior>(*it);
        if (behavior && behavior->Slot102() && behavior->IsWaiting())
            behavior->Slot98();
    }
}

// Not read by any code
extern const char lbl_8026D39C[] = "Blocking on an async load for CRC=%x.\n";

float fn_80115460(const CBlendedCamera* self) { return self->m_yaw; }

void fn_80115468() {}

const TypeInfo* fn_8011546C() { return &lbl_802A6388; }

void fn_80115478(CBlendedCamera* self, const vector3& position) { SetPosition__6CActorFRC7vector3(self, position); }

void __dt__14CBlendedCameraFv(CBlendedCamera* self, int flags) {
    SetVirtualFunctions(self, __vt__14CBlendedCamera);
    __dt__Q25x_std108vector_Q214CBlendedCamera19CCameraBlendedPoint_Q25x_std50allocator_Q214CBlendedCamera19CCameraBlendedPoint__Fv(&self->m_lookAts, 2);
    __dt__Q25x_std108vector_Q214CBlendedCamera19CCameraBlendedPoint_Q25x_std50allocator_Q214CBlendedCamera19CCameraBlendedPoint__Fv(&self->m_positions, 2);
    __dt__7CCameraFv(self, flags);
}

void Render__14CBlendedCameraFv(CBlendedCamera* self) { Render__6CActorFv(self); }

void AddPosition__14CBlendedCameraFRC7vector3fQ214CBlendedCamera17ePositionPriorityiPc(CBlendedCamera* self, const vector3& position, float weight, int priority, int isNew, const char* name) {
    if (!self->Ignores(isNew)) {
        self->m_positions.push_back(CCameraPoint(position, weight, priority));
        if (isNew)
            self->m_hasNewPosition = 1;
        if (priority == 4)
            self->m_hasForcedPosition = 1;
    }
}

void fn_801155D4(CBlendedCamera* self) { self->m_positions.clear(); }

void AddLookAtPosition__14CBlendedCameraFRC7vector3fQ214CBlendedCamera17ePositionPriorityiPCc(CBlendedCamera* self, const vector3& position, float weight, int priority, int isNew, const char* name) {
    if (!self->Ignores(isNew)) {
        self->m_lookAts.push_back(CCameraPoint(position, weight, priority));
        if (name)
            x_strcpy__FPcPCc(self->m_lookAts[self->m_lookAts.size() - 1].m_name, name);
        else
            x_strcpy__FPcPCc(self->m_lookAts[self->m_lookAts.size() - 1].m_name, lbl_8026D31C);
        if (isNew)
            self->m_hasNewLookAt = 1;
        if (priority == 4)
            self->m_hasForcedLookAt = 1;
    }
}

void ClearLookAtPositions__14CBlendedCameraFv(CBlendedCamera* self) { self->m_lookAts.clear(); }

// Limits the weight of the positions with a priority.
void SetPriorityAttenuation__14CBlendedCameraFQ214CBlendedCamera17ePositionPriorityf(CBlendedCamera* self, int priority, float weight) {
    if (priority == 1)
        self->m_positionWeights[0] = Smallest(self->m_positionWeights[0], weight);
    else if (priority == 2)
        self->m_positionWeights[1] = Smallest(self->m_positionWeights[1], weight);
    else if (priority == 3)
        self->m_positionWeights[2] = Smallest(self->m_positionWeights[2], weight);
}

void SetLookAtPriorityAttenuation__14CBlendedCameraFQ214CBlendedCamera17ePositionPriorityf(CBlendedCamera* self, int priority, float weight) {
    if (priority == 1)
        self->m_lookAtWeights[0] *= weight;
    else if (priority == 2)
        self->m_lookAtWeights[1] *= weight;
    else if (priority == 3)
        self->m_lookAtWeights[2] = Smallest(self->m_lookAtWeights[2], weight);
}

void fn_8011582C(CBlendedCamera* self) {
    if (self->m_flags & 1)
        self->m_flags &= ~1;
    else
        self->m_flags |= 1;
}

void ApplyCurrentRoll__14CBlendedCameraFv(CBlendedCamera* self) {
    if (!self->IsLookAtFrozen()) {
        void* view = self->View();
        self->Slot101();
        Pivot__4viewFQ24view6systemQ24view4axisf(view, 1, 2);
    }
}

void UpdateCurrentRoll__14CBlendedCameraFf(CBlendedCamera* self, float dt) {
    if (!self->m_yawBlend.IsOver()) {
        self->m_yawBlend.Update(dt);
        self->m_yaw = x_ModAngle__Ff(self->m_yawBlend.m_value);
    }
}

// Turns to a side by an angle, in some time.
void SetupRoll__14CBlendedCameraFfQ214CBlendedCamera18eRollDirectionTypef(CBlendedCamera* self, int side, float angle, float time) {
    switch (side) {
    case 0:
        Setup__20CCosineInterpolationFfff(&self->m_yawBlend, self->m_yaw, self->m_yaw - angle, time);
        break;
    case 1:
        Setup__20CCosineInterpolationFfff(&self->m_yawBlend, self->m_yaw, self->m_yaw + angle, time);
        break;
    }
}

void UpdateCurrentXFOV__14CBlendedCameraFf(CBlendedCamera* self, float dt) {
    self->m_fovBlend.Update(dt);
    float angle;
    GetXFOV__C4viewRf(self->View(), angle);
    if (self->m_fovBlend.m_value != angle)
        SetXFOV__4viewf(self->View(), self->m_fovBlend.m_value);
}

// Goes to a view angle in degrees; -1 is the default.
void SetupXFOVChange__14CBlendedCameraFff(CBlendedCamera* self, float angle, float time) {
    float current;
    GetXFOV__C4viewRf(self->View(), current);
    if (angle == -1.0f)
        angle = self->m_defaultFov;
    else
        angle *= 0.017453292f;
    Setup__20CCosineInterpolationFfff(&self->m_fovBlend, current, angle, time);
}

// Forgets the last steps of the look-at point.
void ZeroPreviousLookAtMovementsArray__14CBlendedCameraFv(CBlendedCamera* self) {
    for (int i = 0; i < 3; i++)
        self->m_lookAtSteps[i].SetAll(0.0f);
    self->m_lastLookAt = self->LookAtPosition();
}
}

void EnableNoCameraCollisionFaceFlags(CBlendedCamera*) {
    lbl_802A63A4 = NonCollidingFaceFlags__15CollisionOctreev();
    SetNonCollidingFaceFlags__15CollisionOctreeUc(lbl_802A63A4 | _g_Game->m_cameraSettings->m_noCollisionFaceFlags);
}

extern "C" {
void fn_80115C4C(CBlendedCamera*) { SetNonCollidingFaceFlags__15CollisionOctreeUc(lbl_802A63A4); }

// While it is locked, the camera ignores new wishes.
void fn_80115C74(CBlendedCamera* self, int isLocked) {
    if (isLocked)
        self->m_flags |= 32;
    else
        self->m_flags &= ~32;
}

void HandleCollisionToActor__14CBlendedCameraFR6CActorR10CCollisionR18CCollisionResponse(CBlendedCamera* self) { self->m_value1744++; }
}
