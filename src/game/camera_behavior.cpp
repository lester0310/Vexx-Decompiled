// Vexx (GJXP51) - CCameraBehavior: the base of the behaviors that move the camera or its view while they are on
// Range: 0x80115CAC - 0x80117064 (5048 bytes, 28 functions). Built with -mps-float.
#include "game/camera_core.hpp"

#include "game/collision_record.hpp"

class CThirdPersonCamera : public CBlendedCamera {
public:
    vector3 FocusPosition() const __asm__("FocusActorPosition__18CThirdPersonCameraCFv");
    void ResetFollowCoordinates(int now) __asm__("ResetFollowCoordinates__18CThirdPersonCameraFi");
    int HasFocusActor() const {
        if (static_cast<CActor*>(m_focusActor))
            return 1;
        return 0;
    }
};

struct CColor {
    unsigned char r, g, b, a;

    CColor(unsigned char r_, unsigned char g_, unsigned char b_, unsigned char a_) {
        a = a_;
        r = r_;
        g = g_;
        b = b_;
    }
};

extern "C" {
extern unsigned char lbl_802A63C4;  // face flags of the octree before EnableNoCameraCollisionFaceFlags()

void x_sincos__FfRfRf(float angle, float& sine, float& cosine);
CActor* Camera__6CLevelCFi(CLevel* level, int number);
int FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(
    CLevel* level, CCollision& collision, const CActor* actor, int mask, const vector3& start, const vector3& motion, float radius);
void __ct__6CActorFPCcPCcPCc_800BA2D4(CActor* self, const char* a, const char* b, const char* c);
void End__6CActorFv(CActor* self);
int ParseProperty__6CActorFR15CTextFileParser(CActor* self, CTextFileParser* parser);                       // CActor::ParseProperty
int HandleMessage__6CActorFP6CActoriPCvPCv(CActor* self, CActor* sender, int message, const float* value); // CActor: receives a message
void TurnOn__6CActorFv(CActor* self);                                               // CActor::TurnOn
void TurnOff__6CActorFv(CActor* self);                                               // CActor::TurnOff
int Setup__20CCosineInterpolationFfff(CCosineInterpolation* self, float from, float to, float duration);
void ClearStandbyState__15CCameraBehaviorFv(CCameraBehavior* self);
void UpdateStandbyState__15CCameraBehaviorFf(CCameraBehavior* self, float dt);
void Initialize__15CCameraBehaviorFv(CCameraBehavior* self);
void CameraBehaviorTurnOff__15CCameraBehaviorFv(CCameraBehavior* self);
void fn_8011701C(CCameraBehavior* self);
void EnableNoCameraCollisionFaceFlags(CCameraBehavior* self);
}


// Keeps a value between 0 and 1.
inline void LimitToOne(float& value) {
    value = Smallest(value, 1.0f);
    value = Largest(value, 0.0f);
}

inline vector3 Cross(const vector3& a, const vector3& b) {
    return vector3(a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x);
}


inline CBlendedCamera* BlendedCamera(const CCameraBehavior* self) {
    CBlendedCamera* camera = 0;
    if (self->m_level)
        camera = ActorCast<CBlendedCamera, &m_dynamic_cast_info__14CBlendedCamera>(Camera__6CLevelCFi(self->m_level, 0));
    return camera;
}

extern "C" {
// Not read by any code
extern const float lbl_8026D440 = 0.0f;

extern const CProperty MemberProperties__15CCameraBehavior[] = {
    {"MaxStrength", 13, 616, 0},
    {"TimeToReachMaxStrength", 13, 620, 0},
    {"TimeToTurnOff", 13, 624, 0},
    {"AffectsTarget", 8, 656, 0},
    {"PlayerCameraHorzOffset", 13, 700, 0},
    {"PlayerCameraVertOffset", 13, 704, 0},
    {"PreventUserCameraControl", 8, 708, 0},
    {"TurnBackOnCountdown", 13, 696, 0},
    {"CinematicPriority", 8, 712, 0},
    {"CamCollisionWhileActive", 8, 716, 0},
    {0, 0, 0, 0},
};

// Starts to turn off. The strength goes down in the time of TimeToTurnOff.
void CameraBehaviorTurnOff__15CCameraBehaviorFv(CCameraBehavior* self) {
    self->m_flags &= ~2;
    if (self->Camera() && !self->m_blend.EndsAtZero()) {
        bool isFull = true;
        if (self->Weight() < 1.0f)
            isFull = false;
        if (self->m_timeToTurnOff < 0.0f) {
            Setup__20CCosineInterpolationFfff(&self->m_blend, self->Slot61(), 0.0f, 0.0f);
            self->m_strength = 0.0f;
            if (self->m_affectsTarget)
                self->Camera()->m_flags |= 16;
            else
                self->Camera()->m_flags |= 8;
        } else {
            Setup__20CCosineInterpolationFfff(&self->m_blend, self->Slot61(), 0.0f, self->m_timeToTurnOff);
            if (!self->m_affectsTarget || self->HasSuggestedPosition()) {
                CThirdPersonCamera* camera = static_cast<CThirdPersonCamera*>(self->ThirdPersonCamera());
                if (camera) {
                    camera->ResetFollowCoordinates(1);
                    if (!isFull) {
                        self->m_flags |= 4;
                        self->m_lastPosition = self->Camera()->Position();
                    }
                }
            }
        }
    }
}

CBlendedCamera* GetThirdPersonCamera__15CCameraBehaviorCFv(const CCameraBehavior* self) {
    return ActorCast<CThirdPersonCamera, &m_dynamic_cast_info__18CThirdPersonCamera>(BlendedCamera(self));
}
}

inline float Zero() { return 0.0f; }

// A position behind the focus actor, on the line from this behavior, that the properties PlayerCameraHorzOffset and
// PlayerCameraVertOffset set.
vector3 CCameraBehavior::SuggestedPosition() const {
    CThirdPersonCamera* camera = static_cast<CThirdPersonCamera*>(ThirdPersonCamera());
    vector3 focus = camera->FocusPosition();
    vector3 away = focus;
    away -= Position();
    away.SetLength(m_horizontalOffset);
    vector3 position = away;
    position += focus;
    vector3 up(Zero(), 1.0f, 0.0f);
    vector3 side = Cross(away, up);
    vector3 above = Cross(side, away);
    above.SetLength(m_verticalOffset);
    vector3 wanted = position;
    wanted += above;
    vector3 result = wanted;
    vector3 start = focus;
    vector3 motion = result;
    motion -= start;
    EnableNoCameraCollisionFaceFlags(const_cast<CCameraBehavior*>(this));
    CCollision collision;
    if (FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(
            m_level, collision, camera->m_focusActor, 258, start, motion, 0.1f))
        result = collision.SourcePosition();
    fn_8011701C(const_cast<CCameraBehavior*>(this));
    return result;
}

extern "C" {
void AddPositionToCamera__15CCameraBehaviorFRC7vector3Q214CBlendedCamera17ePositionPriorityiPc(CCameraBehavior* self, const vector3& wanted, int priority, int a, const char* name) {
    vector3 position = wanted;
    if (self->m_flags & 4)
        position = self->m_lastPosition;
    BlendedCamera(self)->AddPosition(position, self->Weight(), priority, a, name);
}

// Not read by any code
extern const float lbl_8026D5D8 = 0.0f;

// Turns a point around a centre, at the same distance.
vector3 RotateAboutPosition__15CCameraBehaviorCFRC7vector3RC7vector3RCf(const CCameraBehavior*, const vector3& point, const vector3& centre, const float& angle) {
    vector3 position = point;
    position -= centre;
    float distance = position.Length();
    float sine, cosine;
    x_sincos__FfRfRf(angle, sine, cosine);
    position.RotateY(sine, cosine);
    position.SetLength(distance);
    position += centre;
    return position;
}

// Not read by any code
extern const float lbl_8026D5E0 = 57.295776f;
extern const float lbl_8026D5E4 = -60.0f;
extern const float lbl_8026D5E8 = 0.0f;
extern const float lbl_8026D5EC = 80.0f;
extern const float lbl_8026D5F0 = 1.0f;
extern const float lbl_8026D5F4 = 0.5f;

void Update__15CCameraBehaviorFf(CCameraBehavior* self, float dt) {
    if (self->m_flags & 2)
        CameraBehaviorTurnOff__15CCameraBehaviorFv(self);
    if (self->m_flags & 8) {
        self->m_flags &= ~8;
        if (BlendedCamera(self)) {
            if (self->m_affectsTarget)
                BlendedCamera(self)->m_flags |= 16;
            else
                BlendedCamera(self)->m_flags |= 8;
        }
    }
    int none = 0;
    self->m_strength = self->m_blend.Update(dt);
    LimitToOne(self->m_strength);
    Update__6CActorFf(self, dt);
    self->m_updateNumber = self->m_level->m_frame;
    if (self->m_isShown)
        CColor color(none, 255, none, 255);
    if (self->Slot99()) {
        if (!self->m_children || self->m_children->IsEmpty()) {
            if (!self->IsWaiting()) {
                AddPublicSetting__6CActorFQ26CActor17PublicSettingType(self, 0x4000);
                RemovePublicSetting__6CActorFQ26CActor17PublicSettingType(self, 0x80000);
            }
        }
    }
    if (BlendedCamera(self) && self->m_preventsUserControl)
        BlendedCamera(self)->m_controlTime++;
    UpdateStandbyState__15CCameraBehaviorFf(self, dt);
}

const TypeInfo* dynamic_cast_info__15CCameraBehaviorCFv() { return &m_dynamic_cast_info__15CCameraBehavior; }

void __dt__15CCameraBehaviorFv(CCameraBehavior* self, int flags) {
    SetVirtualFunctions(self, __vt__15CCameraBehavior);
    __dt__6CActorFv(self, flags);
}

float Strength__15CCameraBehaviorCFv(const CCameraBehavior* self) { return self->m_strength; }

int IsScriptedBehavior__15CCameraBehaviorFv() { return 0; }

// Not read by any code
extern const char lbl_8026D600[] = "Blocking on an async load for CRC=%x.\n";
extern const float lbl_8026D628 = 0.0f;
extern const float lbl_8026D62C = 0.0f;

void* __ct__15CCameraBehaviorFPCcPCcPCc(void* object, const char* a, const char* b, const char* c) {
    CCameraBehavior* self = static_cast<CCameraBehavior*>(object);
    __ct__6CActorFPCcPCcPCc_800BA2D4(self, a, b, c);
    SetVirtualFunctions(self, __vt__15CCameraBehavior);
    self->m_blend.Reset();
    Initialize__15CCameraBehaviorFv(self);
    return self;
}

void Initialize__15CCameraBehaviorFv(CCameraBehavior* self) {
    self->m_maxStrength = 1.0f;
    self->m_timeToReachMaxStrength = 0.0f;
    self->m_timeToTurnOff = 0.0f;
    self->m_affectsTarget = 0;
    self->m_horizontalOffset = 0.0f;
    self->m_verticalOffset = 0.0f;
    self->m_preventsUserControl = 0;
    self->m_turnBackOnTime = 0.0f;
    self->m_hasCinematicPriority = 0;
    self->m_strength = 1.0f;
    self->m_isShown = 0;
    self->m_updateNumber = 0;
    self->m_startsCountdown = 0;
    self->m_collidesWhileActive = 0;
    self->m_weight = 1.0f;
    self->m_value668 = 0.0f;
    self->m_flags = 0;
}
}

void CCameraBehavior_Setup(CCameraBehavior* self) {
    Setup__6CActorFv(self);
    SetRendered__6CActorFi(self, 0);
    self->m_actorFlags |= 1;
}

extern "C" {
// Message 1 sets the weight.
int HandleMessage__15CCameraBehaviorFP6CActoriPCvPCv(CCameraBehavior* self, CActor* sender, int message, const float* value) {
    if (message == 1)
        self->m_weight = *value;
    else
        HandleMessage__6CActorFP6CActoriPCvPCv(self, sender, message, value);
    return 0;
}

int ParseProperty__15CCameraBehaviorFR15CTextFileParser(void* object, CTextFileParser* parser) {
    int found = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, object, MemberProperties__15CCameraBehavior))
        found = 1;
    else if (ParseProperty__6CActorFR15CTextFileParser(static_cast<CActor*>(object), parser))
        found = 1;
    return found;
}

// Not read by any code
extern const float lbl_8026D63C = 1.0f;
extern const float lbl_8026D640 = 0.0f;

// Turns on
void TurnOn__15CCameraBehaviorFv(CCameraBehavior* self) {
    Setup__20CCosineInterpolationFfff(&self->m_blend, 0.0f, self->m_maxStrength, self->m_timeToReachMaxStrength);
    RemovePublicSetting__6CActorFQ26CActor17PublicSettingType(self, 0x4000);
    AddPublicSetting__6CActorFQ26CActor17PublicSettingType(self, 0x80000);
    if (self->m_timeToReachMaxStrength == 0.0f)
        self->m_flags |= 8;
    self->m_flags &= ~6;
    ClearStandbyState__15CCameraBehaviorFv(self);
    TurnOn__6CActorFv(self);
}

// Turns off; the next update does the work.
void TurnOff__15CCameraBehaviorFv(CCameraBehavior* self) {
    if (self->m_isOn) {
        self->m_flags |= 2;
        TurnOff__6CActorFv(self);
    }
    ClearStandbyState__15CCameraBehaviorFv(self);
}

// Not read by any code
extern const float lbl_8026D648 = 0.0f;

// Is off, and does not turn on
int IsInactive__15CCameraBehaviorCFv(const CCameraBehavior* self) {
    if (self->Slot61() <= 0.0f && self->m_blend.EndsAtZero() && self->m_blend.IsOver())
        return 1;
    return 0;
}

// Turns off now
int IsTurningOff__15CCameraBehaviorCFv(const CCameraBehavior* self) {
    if ((self->m_blend.EndsAtZero() && !self->m_blend.IsOver()) || (self->m_flags & 2))
        return 1;
    return 0;
}

// Turns on now
int IsTurningOn__15CCameraBehaviorCFv(const CCameraBehavior* self) {
    if (!self->m_blend.EndsAtZero() && !self->m_blend.IsOver())
        return 1;
    return 0;
}

CBlendedCamera* Camera__15CCameraBehaviorCFv(const CCameraBehavior* self) { return BlendedCamera(self); }

int ShouldGenerateSuggestedPosition__15CCameraBehaviorFv(const CCameraBehavior* self) {
    if (self->m_affectsTarget && self->m_horizontalOffset > 0.0f && self->m_verticalOffset > 0.0f) {
        CThirdPersonCamera* camera = static_cast<CThirdPersonCamera*>(self->ThirdPersonCamera());
        if (camera)
            return camera->HasFocusActor();
    }
    return 0;
}

// Starts the countdown of TurnBackOnCountdown when Stop() asked for it.
void HandleUserControlEnds__15CCameraBehaviorFv(CCameraBehavior* self) {
    if (self->m_startsCountdown) {
        self->m_startsCountdown = 0;
        if (self->m_turnBackOnTime != -1.0f)
            self->m_countdown = self->m_turnBackOnTime;
    }
}

// Counts down and turns on again.
void UpdateStandbyState__15CCameraBehaviorFf(CCameraBehavior* self, float dt) {
    if (self->m_countdown > 0.0f) {
        self->m_countdown -= dt;
        if (self->m_countdown < 0.0f && !self->m_isOn)
            self->Slot65();
    }
}

// Turns off, and on again after some time.
void PutOnStandby__15CCameraBehaviorFv(CCameraBehavior* self) {
    if (self->m_isOn) {
        self->Slot67();
        if (self->m_turnBackOnTime != -1.0f)
            self->m_startsCountdown = 1;
    }
}

void ClearStandbyState__15CCameraBehaviorFv(CCameraBehavior* self) {
    self->m_startsCountdown = 0;
    self->m_countdown = -1.0f;
}

void EnableNoCameraCollisionFaceFlags(CCameraBehavior*) {
    lbl_802A63C4 = NonCollidingFaceFlags__15CollisionOctreev();
    SetNonCollidingFaceFlags__15CollisionOctreeUc(lbl_802A63C4 | _g_Game->m_cameraSettings->m_noCollisionFaceFlags);
}

void fn_8011701C(CCameraBehavior*) { SetNonCollidingFaceFlags__15CollisionOctreeUc(lbl_802A63C4); }

void fn_80117044(CCameraBehavior* self) { End__6CActorFv(self); }

// Not read by any code
extern const char lbl_8026D66C[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_8026D698[] = "OS HALTED in DebugHalt()\n";
extern const int lbl_8026D6B4 = 60;
extern const float lbl_8026D6B8 = 1.0f / 60.0f;
}
