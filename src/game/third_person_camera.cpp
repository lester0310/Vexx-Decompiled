// Vexx (GJXP51) - CThirdPersonCamera: the camera behind the player, with its passage through portals
// Range: 0x80119140 - 0x8011A498 (4952 bytes, 22 functions). Built with -mps-float.
//
// Owns .rodata 0x8026DB98-0x8026DBE8, so the constants of those functions must stay literals. The constants of the later functions are
// external: a string that no function here reads comes in between.
#include "game/camera_behaviors.hpp"
#include "game/follow_camera_parameters.hpp"

struct matrix4 {
    float m[4][4];

    void SetIdentity() {
        m[0][1] = m[0][2] = m[0][3] = m[1][0] = m[1][2] = m[1][3] = m[2][0] = m[2][1] = m[2][3] = m[3][0] = m[3][1] = m[3][2] = 0.0f;
        m[0][0] = m[1][1] = m[2][2] = m[3][3] = 1.0f;
    }
};
inline vector3 operator*(const matrix4& t, const vector3& v) {
    return vector3(t.m[0][0] * v.x + t.m[1][0] * v.y + t.m[2][0] * v.z + t.m[3][0],
                   t.m[0][1] * v.x + t.m[1][1] * v.y + t.m[2][1] * v.z + t.m[3][1],
                   t.m[0][2] * v.x + t.m[1][2] * v.y + t.m[2][2] * v.z + t.m[3][2]);
}
inline vector3 operator*(const vector3& v, float scale) { return vector3(v.x * scale, v.y * scale, v.z * scale); }
inline vector3 operator-(const vector3& a, const vector3& b) { return vector3(a.x - b.x, a.y - b.y, a.z - b.z); }

class CPortal : public CActor {
public:
    matrix4 ToOtherSide() const { return m_toOtherSide; }
    matrix4 FromOtherSide() const { return m_fromOtherSide; }

    char pad612[124];
    matrix4 m_toOtherSide;   // 736
    matrix4 m_fromOtherSide; // 800
    float m_yawChange;       // 864
};

extern "C" {
extern const TypeInfo lbl_802A6310;
extern const void* const __vt__18CThirdPersonCamera[]; // virtual functions
extern const float lbl_8026DC10;         // 0.0
extern const float lbl_8026DC14;         // 0.9
extern const float lbl_8026DC18;         // -1.0
extern const float lbl_8026DC1C;         // 0.0
extern const float lbl_8026DC24;         // 1.0
extern const float lbl_8026DC28;         // -1.0
extern const float lbl_8026DC2C;         // 0.7
extern const float lbl_8026DC30;         // 0.0
extern const float lbl_8026DC34;         // 0.8
int x_rand2__Fii(int low, int high);
float FloatCosBlend__Fffff(float from, float to, float time, float duration);
const float& max__H1Zf_5x_stdRCX01T1_RCX01(const float&, const float&);
vector3 BuildAngles__15CSchizoRotationFRC10quaternion(const quaternion&);
vector3 BackwardInWorld__6CActorCFv(const CActor*);
vector3 UnscaledWorldPosition__6CActorCFRC7vector3(const CActor*, const vector3&);
vector3 UnscaledLocalPosition__6CActorCFRC7vector3(const CActor*, const vector3&);
void __t8safe_ptr1Z6CActor(ActorPtr*);
void safe_ptr_dtor(ActorPtr*, int) __asm__("_._t8safe_ptr1Z6CActor");
void link__t8safe_ptr1Z6CActorP6CActor(ActorPtr*, CActor*);
CActor* __rf__17safe_ptrCFv(const ActorPtr*);
void SetLookAtPosition__14CBlendedCameraFRC7vector3(void*, const vector3&);
void ClearLookAtPositions__14CBlendedCameraFv(void*);
void fn_800E77EC(CActor* portal, CActor* camera);
void fn_80113518(void* self, const char*, const char*, const char*);
void Setup__14CBlendedCameraFv(void* self);
void Update__14CBlendedCameraFf(void* self, float dt);
void PutCameraInfluencersOnStandby__14CBlendedCameraFv(void* self);
void __dt__14CBlendedCameraFv(void* self, int flags);
void fn_801155D4(void* self);
}

template <const TypeInfo* Type>
inline bool IsKindOf(const CActor* actor) {
    bool result = false;
    const TypeInfo* type = actor->Type();
    const TypeInfo* wanted = Type;
    if (wanted == type ||
        (type && dynamic_cast_type_is_in_hierarchy__6CActorFPCQ26CActor22dynamic_cast_info_typePCQ26CActor22dynamic_cast_info_type(
                     wanted, type->m_base)))
        result = true;
    return result;
}

template <class T, const TypeInfo* Type>
inline T* ActorCast(CActor* actor) {
    return actor && IsKindOf<Type>(actor) ? static_cast<T*>(actor) : 0;
}

struct CRotation {
    int word0;
    int m_isQuaternion;       // 4
    quaternion m_quaternion;  // 8
    vector3 m_angles;         // 24

    vector3 Angles() const {
        if (m_isQuaternion)
            return BuildAngles__15CSchizoRotationFRC10quaternion(m_quaternion);
        return m_angles;
    }
};
inline const CRotation& Rotation(const CActor* actor) {
    return *reinterpret_cast<const CRotation*>(reinterpret_cast<const char*>(actor) + 240);
}

class CThirdPersonCamera : public CBlendedCamera {
public:
    vector3 FocusPosition() const __asm__("FocusActorPosition__18CThirdPersonCameraCFv");
    matrix4 PortalMatrix() const __asm__("FocusActorPortalUntransformMatrix__18CThirdPersonCameraCFv");
    void SetPositionWhenFocusActorThroughPortal(float dt) __asm__("SetPositionWhenFocusActorThroughPortal__18CThirdPersonCameraFf");
    void AdvancePortalSettlingState(float dt) __asm__("AdvancePortalSettlingState__18CThirdPersonCameraFf");
    void SetupAdjustingForPortalSettlingState(const CActor& portal)
        __asm__("SetupAdjustingForPortalSettlingState__18CThirdPersonCameraFRC6CActor");
    void ResetFollowCoordinates(int now) __asm__("ResetFollowCoordinates__18CThirdPersonCameraFi");
    float PortalYaw() const {
        float yaw = 0.0f;
        if (m_portal)
            yaw += m_portal->m_yawChange;
        return yaw;
    }

    bool CanTakeControl() const {
        bool result = false;
        if (m_controlTime <= 0 || (m_flags & 32))
            result = true;
        return result;
    }

    float m_height;           // 1796
    vector3 m_focusPosition;  // 1800
    int m_followFlags;        // 1812
    CPortal* m_portal;        // 1816
    int m_portalState;        // 1820
    float m_stateTime;        // 1824
    float m_settleDuration;   // 1828
    float m_settleTime;       // 1832
    vector3 m_settleTo;       // 1836
    vector3 m_settleFrom;     // 1848
    float m_portalDistance;   // 1860
    float m_portalTime;       // 1864
    CActor* m_yawActor;       // 1868

    virtual void Slot101();
    virtual void Slot102();
    virtual void Slot103();
    virtual void Slot104();
    virtual void Slot105();
    virtual void Slot106();
    virtual void Slot107();
    virtual void Slot108();
    virtual void Slot109();
    virtual void Slot110();
    virtual void ResetFollow();   // 111
    virtual void PortalPassed();  // 112
};

// Moves `position` along `offset` so that it gets there in `time` seconds, but not slower than 3 units per second
inline bool MoveBy(vector3& position, const vector3& offset, float time, float dt) {
    float distance = offset.Length();
    bool arrived = distance <= dt * 3.0f;
    if (!arrived)
        position += offset * (1.0f / distance * max__H1Zf_5x_stdRCX01T1_RCX01(3.0f, distance / time) * dt);
    return arrived;
}

extern "C" {
// Moves the camera to the portal while the focus actor is on the other side: first to 5 units in front of it, then to 0.4 units
void SetPositionWhenFocusActorThroughPortal__18CThirdPersonCameraFf(CThirdPersonCamera* self, float dt) {
    float height = 0.0f;
    self->m_stateTime += dt;
    vector3 position = self->Position();
    switch (self->m_portalState) {
    case 0: {
        float time = 0.7f - self->m_stateTime;
        const float slowest = 3.0f; // the limit in MoveBy; retail's constants show that it was named here
        vector3 target = UnscaledWorldPosition__6CActorCFRC7vector3(self->m_portal, vector3(0.0f, 0.0f, 5.0f));
        target.y += height;
        target.y = self->FocusPosition().y + 1.0f;
        if (time <= 0.001f || MoveBy(position, target - self->Position(), time, dt)) {
            position = target;
            self->m_portalState = 1;
            self->m_stateTime = 0.0f;
        }
        break;
    }
    case 1: {
        float time = 0.6f - self->m_stateTime;
        const float slowest = 3.0f; // the limit in MoveBy; retail's constants show that it was named here
        vector3 target = UnscaledWorldPosition__6CActorCFRC7vector3(self->m_portal, vector3(0.0f, 0.0f, 0.4f));
        target.y += height;
        target.y = self->FocusPosition().y + 1.0f;
        if (time <= 0.001f || MoveBy(position, target - self->Position(), time, dt)) {
            position = target;
            self->m_portalState = 1;
        }
        break;
    }
    }
    self->m_flags |= 12;
    self->AddPosition(position, 1.0f, 2, 1, "Portal");
    self->BlendPosition(1, 0.0f);
}

void HandlePortalCrossed__18CThirdPersonCameraFP7CPortalP6CActor(CThirdPersonCamera* self, CPortal* portal, CActor* other) {
    SetLookAtPosition__14CBlendedCameraFRC7vector3(self, portal->ToOtherSide() * self->LookAtPosition());
    ClearLookAtPositions__14CBlendedCameraFv(self);
    self->m_portal = 0;
    self->m_flags |= 28;
    fn_801155D4(self);
    self->ResetFollow();
    self->SetupAdjustingForPortalSettlingState(*other);
}

void AdvancePortalSettlingState__18CThirdPersonCameraFf(CThirdPersonCamera* self, float dt) {
    if (self->m_settleTime > 0.0f) {
        self->m_settleTime -= dt;
        if (self->m_settleTime < 0.0f) {
            self->ResetFollow();
        } else {
            float part = FloatCosBlend__Fffff(0.0f, 1.0f, self->m_settleDuration - self->m_settleTime, self->m_settleDuration);
            vector3 movement = self->m_settleTo;
            movement -= self->m_settleFrom;
            movement *= part;
            vector3 position = self->m_settleFrom;
            position += movement;
            self->AddPosition(position, 1.0f, 2, 1, "Portal");
            self->BlendPosition(1, 0.0f);
            self->ResetFollow();
            self->m_flags |= 4;
        }
    }
}

void ActorCrossedPortal__18CThirdPersonCameraFP6CActorP7CPortalP6CActor(CThirdPersonCamera* self, CActor* actor, CPortal* portal, CActor* other) {
    if (actor != self && self->m_focusActor == actor) {
        if (!self->m_portal) {
            self->m_portal = portal;
            vector3 offset = UnscaledLocalPosition__6CActorCFRC7vector3(portal, self->Position());
            if (offset.z <= 0.1f)
                self->SetPosition(UnscaledWorldPosition__6CActorCFRC7vector3(portal, vector3(0.0f, 0.0f, 4.0f)));
            offset = self->Position();
            offset -= self->m_portal->Position();
            self->m_portalDistance = offset.Length();
            self->m_portalState = 0;
            self->m_stateTime = 0.0f;
            self->m_portalTime = 0.0f;
            self->m_flags |= 4;
        } else {
            self->m_portal = 0;
            fn_800E77EC(portal, self);
            CPortal* otherPortal = ActorCast<CPortal, &lbl_802A6310>(other);
            if (otherPortal)
                fn_800E77EC(otherPortal, self);
            self->PortalPassed();
        }
    }
}

// The position of the focus actor, seen from this side of the portal
vector3 FocusActorPosition__18CThirdPersonCameraCFv(const CThirdPersonCamera* self) {
    vector3 position(0.0f, 0.0f, 0.0f);
    if (self->m_focusActor) {
        position = static_cast<CActor*>(self->m_focusActor)->Position();
        if (self->m_portal)
            position = self->PortalMatrix() * position;
    }
    return position;
}

vector3 FocusActorTrackingPosition__18CThirdPersonCameraFv(const CThirdPersonCamera* self) {
    vector3 position = self->LookAtPosition();
    if (self->m_focusActor) {
        position = static_cast<CActor*>(self->m_focusActor)->FollowPosition();
        if (self->m_portal)
            position = self->PortalMatrix() * position;
    }
    position.y += self->m_height;
    return position;
}

matrix4 FocusActorPortalUntransformMatrix__18CThirdPersonCameraCFv(const CThirdPersonCamera* self) {
    matrix4 result;
    result.SetIdentity();
    if (self->m_portal)
        result = self->m_portal->FromOtherSide();
    return result;
}

float InputRotationAdjust__18CThirdPersonCameraCFv(const CThirdPersonCamera* self) {
    float yaw = 0.0f;
    if (self->m_yawActor) {
        yaw += Rotation(self->m_yawActor).Angles().y;
        yaw += 3.14159265f;
    } else {
        yaw += Rotation(self).Angles().y;
    }
    return yaw + self->PortalYaw();
}

const TypeInfo* dynamic_cast_info__18CThirdPersonCameraCFv() { return &m_dynamic_cast_info__18CThirdPersonCamera; }

void FocusActorJustCameBackThroughPortal__18CThirdPersonCameraFv() {}

void SetMicrophoneActor__18CThirdPersonCameraFP6CActor() {}

void FollowMaintainRelativeVectorToFocusActor__18CThirdPersonCameraF7vector3fff() {}

void EndFollowMaintainRelativeVectorToFocusActor__18CThirdPersonCameraFv() {}

void Initialize__18CThirdPersonCameraFv(CThirdPersonCamera* self);

void* __ct__18CThirdPersonCameraFPCcPCcPCc(CThirdPersonCamera* self, const char* a, const char* b, const char* c) {
    fn_80113518(self, a, b, c);
    SetVirtualFunctions(self, __vt__18CThirdPersonCamera);
    __t8safe_ptr1Z6CActor(&self->m_focusActor);
    Initialize__18CThirdPersonCameraFv(self);
    return self;
}

void __dt__18CThirdPersonCameraFv(CThirdPersonCamera* self, int flags) {
    SetVirtualFunctions(self, __vt__18CThirdPersonCamera);
    safe_ptr_dtor(&self->m_focusActor, 2);
    __dt__14CBlendedCameraFv(self, flags);
}

void Initialize__18CThirdPersonCameraFv(CThirdPersonCamera* self) {
    link__t8safe_ptr1Z6CActorP6CActor(&self->m_focusActor, 0);
    self->m_height = lbl_8026DC10;
    self->m_portal = 0;
    self->m_focusPosition.SetAll(lbl_8026DC10);
    self->m_followFlags |= 2;
    self->m_settleDuration = lbl_8026DC14;
    self->m_yawActor = 0;
    self->m_portalState = 0;
    self->m_stateTime = lbl_8026DC10;
    self->m_settleTime = lbl_8026DC18;
}

void SetFocusActor__18CThirdPersonCameraFP6CActori(CThirdPersonCamera* self, CActor* actor, int moveNow) {
    link__t8safe_ptr1Z6CActorP6CActor(&self->m_focusActor, actor);
    if (moveNow) {
        vector3 position = BackwardInWorld__6CActorCFv(__rf__17safe_ptrCFv(&self->m_focusActor));
        position *= lbl_8030A0DC.m_radius2;
        position += __rf__17safe_ptrCFv(&self->m_focusActor)->Position();
        self->SetPosition(position);
        self->ResetFollowCoordinates(1);
        SetLookAtPosition__14CBlendedCameraFRC7vector3(self, __rf__17safe_ptrCFv(&self->m_focusActor)->FollowPosition());
        self->m_flags |= 16;
    }
    self->m_height = lbl_8026DC1C;
}

void Setup__18CThirdPersonCameraFv(CThirdPersonCamera* self) { Setup__14CBlendedCameraFv(self); }

void Update__18CThirdPersonCameraFf(CThirdPersonCamera* self, float dt) {
    if (self->m_portal) {
        fn_801155D4(self);
        self->m_portalTime += dt;
        self->SetPositionWhenFocusActorThroughPortal(dt);
    }
    self->AdvancePortalSettlingState(dt);
    Update__14CBlendedCameraFf(self, dt);
    if (self->m_followFlags & 1) {
        self->ResetFollow();
        self->m_followFlags &= ~1;
    }
    if (self->m_focusActor)
        self->m_focusPosition = self->FocusPosition();
}

void ResetFollowCoordinates__18CThirdPersonCameraFi(CThirdPersonCamera* self, int now) {
    if (now)
        self->ResetFollow();
    else
        self->m_followFlags |= 1;
}

void SetupAdjustingForPortalSettlingState__18CThirdPersonCameraFRC6CActor(CThirdPersonCamera* self, const CActor& portal) {
    self->m_flags |= 4;
    self->m_settleFrom = self->Position();
    self->m_settleTime = self->m_settleDuration;
    float side;
    if (x_rand2__Fii(0, 1) == 0)
        side = lbl_8026DC24;
    else
        side = lbl_8026DC28;
    vector3 offset(side * lbl_8026DC2C, lbl_8026DC30, lbl_8026DC34);
    self->m_settleTo = UnscaledWorldPosition__6CActorCFRC7vector3(&portal, offset);
}

void UserTakingControlOfCamera__18CThirdPersonCameraFv(CThirdPersonCamera* self) {
    if (self->CanTakeControl()) {
        PutCameraInfluencersOnStandby__14CBlendedCameraFv(self);
        self->m_userControl = 1;
    }
}
}
