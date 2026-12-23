// Vexx (GJXP51) - CCameraBehavior: the base of the behaviors that move the camera or its view while they are on
// Range: 0x80115CAC - 0x80117064 (5048 bytes, 28 functions). Built with -mps-float.
#include "game/camera_behaviors.hpp"

class CCollision {
public:
    vector3 SourcePosition() const __asm__("SourcePosition__10CCollisionCFv");

    int m_words[26];
};

class CThirdPersonCamera : public CBlendedCamera {
public:
    vector3 FocusPosition() const __asm__("fn_80119A34");
    void ResetFollowCoordinates(int now) __asm__("fn_8011A308");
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

struct CCameraSettings {
    char pad0[16];
    unsigned char m_noCollisionFaceFlags; // 16
};
struct CGame {
    char pad0[156];
    CCameraSettings* m_cameraSettings; // 156
};

struct CProperty {
    const char* m_name;
    int m_kind;
    int m_offset;
    const float* m_scale;
};

extern "C" {
extern const TypeInfo lbl_802A6388; // CBlendedCamera
extern const TypeInfo lbl_802A63C0; // CCameraBehavior
extern unsigned char lbl_802A63C4;  // face flags of the octree before EnableNoCameraCollisionFaceFlags()
extern CGame* _g_Game;
extern const CProperty lbl_8026D514[];

void x_sincos__FfRfRf(float angle, float& sine, float& cosine);
CActor* Camera__6CLevelCFi(CLevel* level, int number);
int FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(
    CLevel* level, CCollision& collision, const CActor* actor, int mask, const vector3& start, const vector3& motion, float radius);
unsigned char NonCollidingFaceFlags__15CollisionOctreev();
void SetNonCollidingFaceFlags__15CollisionOctreeUc(unsigned char flags);
void __ct__6CActorFPCcPCcPCc_800BA2D4(CActor* self, const char* a, const char* b, const char* c);
void Setup__6CActorFv(CActor* self);
void End__6CActorFv(CActor* self);
void Update__6CActorFf(CActor* self, float dt);
void SetRendered__6CActorFi(CActor* self, int rendered);
void AddPublicSetting__6CActorFQ26CActor17PublicSettingType(CActor* self, int setting);
void RemovePublicSetting__6CActorFQ26CActor17PublicSettingType(CActor* self, int setting);
int fn_800C9194(CActor* self, CTextFileParser* parser);                       // CActor::ParseProperty
int fn_800D3F30(CActor* self, CActor* sender, int message, const float* value); // CActor: receives a message
void fn_800CBFD4(CActor* self);                                               // CActor::TurnOn
void fn_800CC3E0(CActor* self);                                               // CActor::TurnOff
int fn_801175B0(CCosineInterpolation* self, float from, float to, float duration);
void fn_80116FC0(CCameraBehavior* self);
void fn_80116EF0(CCameraBehavior* self, float dt);
void fn_80116A70(CCameraBehavior* self);
void fn_80115CAC(CCameraBehavior* self);
void fn_8011701C(CCameraBehavior* self);
void EnableNoCameraCollisionFaceFlags(CCameraBehavior* self);
}

inline float Smallest(float a, float b) { return a <= b ? a : b; }
inline float Largest(float a, float b) { return a >= b ? a : b; }

// Keeps a value between 0 and 1.
inline void LimitToOne(float& value) {
    value = Smallest(value, 1.0f);
    value = Largest(value, 0.0f);
}

inline vector3 Cross(const vector3& a, const vector3& b) {
    return vector3(a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x);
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

inline CBlendedCamera* BlendedCamera(const CCameraBehavior* self) {
    CBlendedCamera* camera = 0;
    if (self->m_level)
        camera = ActorCast<CBlendedCamera, &lbl_802A6388>(Camera__6CLevelCFi(self->m_level, 0));
    return camera;
}

extern "C" {
// Starts to turn off. The strength goes down in the time of TimeToTurnOff.
void fn_80115CAC(CCameraBehavior* self) {
    self->m_flags &= ~2;
    if (self->Camera() && !self->m_blend.EndsAtZero()) {
        bool isFull = true;
        if (self->Weight() < 1.0f)
            isFull = false;
        if (self->m_timeToTurnOff < 0.0f) {
            fn_801175B0(&self->m_blend, self->Slot61(), 0.0f, 0.0f);
            self->m_strength = 0.0f;
            if (self->m_affectsTarget)
                self->Camera()->m_flags |= 16;
            else
                self->Camera()->m_flags |= 8;
        } else {
            fn_801175B0(&self->m_blend, self->Slot61(), 0.0f, self->m_timeToTurnOff);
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

CBlendedCamera* fn_80115E50(const CCameraBehavior* self) {
    return ActorCast<CThirdPersonCamera, &lbl_802A6460>(BlendedCamera(self));
}
}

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
    vector3 up(0.0f, 1.0f, 0.0f);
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
void fn_801162D0(CCameraBehavior* self, const vector3& wanted, int priority, int a, const char* name) {
    vector3 position = wanted;
    if (self->m_flags & 4)
        position = self->m_lastPosition;
    BlendedCamera(self)->AddPosition(position, self->Weight(), priority, a, name);
}

// Turns a point around a centre, at the same distance.
vector3 fn_80116400(const CCameraBehavior*, const vector3& point, const vector3& centre, const float& angle) {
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

void fn_8011657C(CCameraBehavior* self, float dt) {
    if (self->m_flags & 2)
        fn_80115CAC(self);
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
    self->m_updateNumber = self->m_level->m_updateNumber;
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
    fn_80116EF0(self, dt);
}

const TypeInfo* fn_801169C0() { return &lbl_802A63C0; }

void fn_801169CC(CCameraBehavior* self, int flags) {
    SetVirtualFunctions(self, lbl_802AFC40);
    __dt__6CActorFv(self, flags);
}

float fn_801169FC(const CCameraBehavior* self) { return self->m_strength; }

int fn_80116A04() { return 0; }

void* fn_80116A0C(void* object, const char* a, const char* b, const char* c) {
    CCameraBehavior* self = static_cast<CCameraBehavior*>(object);
    __ct__6CActorFPCcPCcPCc_800BA2D4(self, a, b, c);
    SetVirtualFunctions(self, lbl_802AFC40);
    self->m_blend.Reset();
    fn_80116A70(self);
    return self;
}

void fn_80116A70(CCameraBehavior* self) {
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
int fn_80116B10(CCameraBehavior* self, CActor* sender, int message, const float* value) {
    if (message == 1)
        self->m_weight = *value;
    else
        fn_800D3F30(self, sender, message, value);
    return 0;
}

int fn_80116B48(void* object, CTextFileParser* parser) {
    int found = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, object, lbl_8026D514))
        found = 1;
    else if (fn_800C9194(static_cast<CActor*>(object), parser))
        found = 1;
    return found;
}

// Turns on
void fn_80116BB0(CCameraBehavior* self) {
    fn_801175B0(&self->m_blend, 0.0f, self->m_maxStrength, self->m_timeToReachMaxStrength);
    RemovePublicSetting__6CActorFQ26CActor17PublicSettingType(self, 0x4000);
    AddPublicSetting__6CActorFQ26CActor17PublicSettingType(self, 0x80000);
    if (self->m_timeToReachMaxStrength == 0.0f)
        self->m_flags |= 8;
    self->m_flags &= ~6;
    fn_80116FC0(self);
    fn_800CBFD4(self);
}

// Turns off; the next update does the work.
void fn_80116C40(CCameraBehavior* self) {
    if (self->m_isOn) {
        self->m_flags |= 2;
        fn_800CC3E0(self);
    }
    fn_80116FC0(self);
}

// Is off, and does not turn on
int fn_80116C8C(const CCameraBehavior* self) {
    if (self->Slot61() <= 0.0f && self->m_blend.EndsAtZero() && self->m_blend.IsOver())
        return 1;
    return 0;
}

// Turns off now
int fn_80116D0C(const CCameraBehavior* self) {
    if ((self->m_blend.EndsAtZero() && !self->m_blend.IsOver()) || (self->m_flags & 2))
        return 1;
    return 0;
}

// Turns on now
int fn_80116D60(const CCameraBehavior* self) {
    if (!self->m_blend.EndsAtZero() && !self->m_blend.IsOver())
        return 1;
    return 0;
}

CBlendedCamera* fn_80116DA4(const CCameraBehavior* self) { return BlendedCamera(self); }

int fn_80116E4C(const CCameraBehavior* self) {
    if (self->m_affectsTarget && self->m_horizontalOffset > 0.0f && self->m_verticalOffset > 0.0f) {
        CThirdPersonCamera* camera = static_cast<CThirdPersonCamera*>(self->ThirdPersonCamera());
        if (camera)
            return camera->HasFocusActor();
    }
    return 0;
}

// Starts the countdown of TurnBackOnCountdown when Stop() asked for it.
void fn_80116EC0(CCameraBehavior* self) {
    if (self->m_startsCountdown) {
        self->m_startsCountdown = 0;
        if (self->m_turnBackOnTime != -1.0f)
            self->m_countdown = self->m_turnBackOnTime;
    }
}

// Counts down and turns on again.
void fn_80116EF0(CCameraBehavior* self, float dt) {
    if (self->m_countdown > 0.0f) {
        self->m_countdown -= dt;
        if (self->m_countdown < 0.0f && !self->m_isOn)
            self->Slot65();
    }
}

// Turns off, and on again after some time.
void fn_80116F58(CCameraBehavior* self) {
    if (self->m_isOn) {
        self->Slot67();
        if (self->m_turnBackOnTime != -1.0f)
            self->m_startsCountdown = 1;
    }
}

void fn_80116FC0(CCameraBehavior* self) {
    self->m_startsCountdown = 0;
    self->m_countdown = -1.0f;
}

void EnableNoCameraCollisionFaceFlags(CCameraBehavior*) {
    lbl_802A63C4 = NonCollidingFaceFlags__15CollisionOctreev();
    SetNonCollidingFaceFlags__15CollisionOctreeUc(lbl_802A63C4 | _g_Game->m_cameraSettings->m_noCollisionFaceFlags);
}

void fn_8011701C(CCameraBehavior*) { SetNonCollidingFaceFlags__15CollisionOctreeUc(lbl_802A63C4); }

void fn_80117044(CCameraBehavior* self) { End__6CActorFv(self); }
}
