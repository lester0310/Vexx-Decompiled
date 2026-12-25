// Vexx (GJXP51) - CCameraCircleBehavior: a camera on a circle around a point
// Range: 0x801175EC - 0x8011852C (3904 bytes, 17 functions). Built with -mps-float.
//
// Owns .rodata 0x8026D910-0x8026D950, so the constants of those functions must stay literals. The other constants are external: the
// property table and a string that no function here reads come in between.
#include "game/camera_behaviors.hpp"

extern "C" {
extern const TypeInfo lbl_802A6448;
extern const void* const __vt__21CCameraCircleBehavior[]; // virtual functions
extern const char MemberProperties__21CCameraCircleBehavior[];        // properties
extern const float lbl_8026D844;         // 0.0
extern const float lbl_8026D848;         // 0.0
extern const float lbl_8026D978;         // 0.0
float x_ModAngle__Ff(float);
float x_ModAngle2__Ff(float);
void x_sincos__FfRfRf(float angle, float& sine, float& cosine);
float FloatCosBlend__Fffff(float from, float to, float time, float duration);
}

inline float Absolute(float value) { return value < 0.0f ? -value : value; }
inline float WithSign(float size, float sign) {
    if (sign < 0.0f)
        size = -size;
    return size;
}
inline float Min(float a, float b) { return a <= b ? a : b; }
inline float Max(float a, float b) { return a >= b ? a : b; }

// Scales to a given length; a zero vector stays zero.
inline vector3& SetLength(vector3& v, float length) {
    float scale = v.Length();
    if (scale > lbl_8026D844)
        scale = length / scale;
    else
        scale = lbl_8026D844;
    return v *= scale;
}

class CCameraCircleBehavior : public CCameraBehavior {
public:
    float Radius() const __asm__("Radius__21CCameraCircleBehaviorCFv");
    float YawTo(const vector3& point) const __asm__("fn_8011843C");
    vector3 PositionAt(float yaw) const __asm__("PositionBasedOnYaw__21CCameraCircleBehaviorCFf");
    void SetStartPosition() __asm__("fn_80117748");
    float MaxYawDifference() const __asm__("MinYawOffset__21CCameraCircleBehaviorCFv");
    float TargetYaw() const __asm__("CurrentlyDesiredYaw__21CCameraCircleBehaviorCFv");
    vector3 NextPosition(float dt) __asm__("CalculateCurrentPosition__21CCameraCircleBehaviorFf");

    float YawOf(const vector3& point) const {
        vector3 offset = point;
        offset -= Position();
        offset.z = -offset.z;
        return -offset.Heading();
    }

    int m_isYLocked;                  // 720
    float m_playerVerticalDifference; // 724
    float m_maxYawDifference;         // 728
    float m_additionalRadius;         // 732
    float m_minimumRadius;            // 736
    vector3 m_start;                  // 740
    vector3 m_current;                // 752
};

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

extern "C" {
vector3 FocusPosition(const CBlendedCamera* camera) __asm__("FocusActorPosition__18CThirdPersonCameraCFv");

void TurnOn__21CCameraCircleBehaviorFv(CCameraCircleBehavior* self) {
    self->Activate();
    self->SetStartPosition();
    if (self->Camera()) {
        self->m_current = self->PositionAt(self->YawTo(self->Camera()->m_position));
    } else {
        self->m_current = self->ForwardInWorld();
        SetLength(self->m_current, self->Radius());
        self->m_current += self->Position();
    }
}

void CircleSetStartPosition(CCameraCircleBehavior* self) {
    CBlendedCamera* camera = ActorCast<CBlendedCamera, &lbl_802A6460>(self->Camera());
    if (camera) {
        vector3 focus = static_cast<CActor*>(camera->m_focusActor)->m_position;
        self->m_start = self->PositionAt(self->YawTo(focus));
    } else {
        self->m_start = self->m_position;
    }
}

vector3 CirclePositionAt(const CCameraCircleBehavior* self, float yaw) {
    yaw = x_ModAngle__Ff(yaw);
    vector3 position(lbl_8026D848, lbl_8026D848, -self->Radius());
    float sine, cosine;
    x_sincos__FfRfRf(yaw, sine, cosine);
    position.RotateY(sine, cosine);
    position += self->Position();
    if (!self->m_isYLocked) {
        CBlendedCamera* camera = ActorCast<CBlendedCamera, &lbl_802A6460>(self->Camera());
        if (camera->m_focusActor)
            position.y = static_cast<CActor*>(camera->m_focusActor)->m_position.y + self->m_playerVerticalDifference;
        else
            position.y = camera->LookAtPosition().y + self->m_playerVerticalDifference;
    }
    return position;
}

float CircleMaxYawDifference(const CCameraCircleBehavior* self) {
    float result = 0.0f;
    if (!self->m_affectsTarget) {
        vector3 offset = self->Camera()->LookAtPosition();
        offset -= self->Position();
        offset.y = 0.0f;
        float part = self->Radius();
        float distance = Absolute(part - offset.Length());
        float most = 5.0f;
        float additional = self->m_additionalRadius;
        if (most <= additional)
            part = most;
        else
            part = additional;
        if (distance < part) {
            part = distance / part;
            float rest = Min(1.0f, 1.0f - part);
            part = result >= rest ? result : rest; // result is still 0
            part *= part;
            result = Min(0.523598776f, self->m_maxYawDifference) * part;
        }
    }
    return result;
}

float CircleTargetYaw(const CCameraCircleBehavior* self) {
    float difference = 0.0f;
    vector3 target = self->Camera()->LookAtPosition();
    CBlendedCamera* camera = self->ThirdPersonCamera();
    if (camera && camera->m_focusActor)
        target = FocusPosition(camera);
    float targetYaw = self->YawOf(target);
    float yaw = self->YawOf(self->m_current);
    float least = self->MaxYawDifference();
    float most = self->m_maxYawDifference * 0.0174532924f;
    difference = x_ModAngle2__Ff(targetYaw - yaw);
    if (Absolute(difference) > most) {
        yaw = targetYaw;
        if (difference > 0.0f)
            yaw -= most;
        else
            yaw += most;
    } else if (Absolute(difference) < least) {
        yaw = targetYaw;
        if (difference < 0.0f)
            yaw += least;
        else
            yaw -= least;
    }
    return yaw;
}

vector3 CircleNextPosition(CCameraCircleBehavior* self, float dt) {
    CBlendedCamera* camera = self->ThirdPersonCamera();
    if (camera && camera->m_focusActor) {
        float target = self->TargetYaw();
        float yaw = x_ModAngle2__Ff(self->YawOf(self->m_current));
        target = x_ModAngle2__Ff(target);
        float difference = x_ModAngle2__Ff(target - yaw);
        float speed = 1.57079633f;
        if (Absolute(difference) < 0.261799388f)
            speed = FloatCosBlend__Fffff(0.0f, 1.0f, Absolute(difference), 0.261799388f) * speed;
        float step = speed * dt;
        float next;
        if (self->m_hasCinematicPriority) {
            next = target;
            self->Camera()->m_flags |= 8;
        } else if (Absolute(difference) < step) {
            next = target;
        } else {
            next = yaw + WithSign(step, difference);
        }
        self->m_current = self->PositionAt(next);
    }
    return self->m_current;
}

void CCameraCircleBehavior_Update(CCameraCircleBehavior* self, float dt) {
    self->Update(dt);
    if (self->Weight() > 0.0f) {
        float rest = 1.0f - self->Weight();
        self->NextPosition(dt);
        if (self->Camera()) {
            if (self->m_affectsTarget) {
                self->Camera()->AddLookAt(self->m_current, self->Weight(), 2, 1, "Circle");
                self->Camera()->BlendLookAt(1, rest);
                if (self->HasSuggestedPosition()) {
                    self->Camera()->AddPosition(self->SuggestedPosition(), self->Weight(), 2, 1, "Circle");
                    self->Camera()->BlendPosition(1, rest);
                }
            } else {
                self->SuggestPosition(self->m_current, self->m_hasCinematicPriority ? 4 : 3, 1, "Circle");
                if (self->m_hasCinematicPriority)
                    self->Camera()->BlendPosition(3, rest);
                self->Camera()->BlendPosition(2, rest);
                self->Camera()->BlendPosition(1, rest);
            }
            if (!self->m_collidesWhileActive && !self->Slot100())
                self->Camera()->m_flags |= 4;
        }
    }
}

float CircleRadius(const CCameraCircleBehavior* self) {
    float radius = self->m_scale.x * 0.5f;
    if (self->m_additionalRadius > 0.0f) {
        if (self->Camera()) {
            vector3 offset;
            offset = self->Camera()->LookAtPosition();
            offset -= self->Position();
            radius = offset.Length() + self->m_additionalRadius;
        }
        radius = Max(radius, self->m_minimumRadius);
    }
    return radius;
}

const TypeInfo* fn_801182E4() { return &lbl_802A6448; }

void fn_801182F0(CCameraCircleBehavior* self, int flags) {
    SetVirtualFunctions(self, __vt__15CCameraBehavior);
    __dt__6CActorFv(self, flags);
}

void* __ct__21CCameraCircleBehaviorFPCcPCcPCc(CCameraCircleBehavior* self, const char* a, const char* b, const char* c);

void* Make__21CCameraCircleBehaviorFPCcPCcPCc(const char* a, const char* b, const char* c) {
    return __ct__21CCameraCircleBehaviorFPCcPCcPCc(static_cast<CCameraCircleBehavior*>(__nw__FUi(768)), a, b, c);
}

int fn_80118368() { return 1; }

void Initialize__21CCameraCircleBehaviorFv(CCameraCircleBehavior* self);

void* __ct__21CCameraCircleBehaviorFPCcPCcPCc(CCameraCircleBehavior* self, const char* a, const char* b, const char* c) {
    __ct__15CCameraBehaviorFPCcPCcPCc(self, a, b, c);
    SetVirtualFunctions(self, __vt__21CCameraCircleBehavior);
    Initialize__21CCameraCircleBehaviorFv(self);
    return self;
}

void Initialize__21CCameraCircleBehaviorFv(CCameraCircleBehavior* self) {
    self->m_isYLocked = 0;
    self->m_playerVerticalDifference = lbl_8026D978;
    self->m_maxYawDifference = lbl_8026D978;
    self->m_preventsUserControl = 1;
    self->m_current.SetAll(lbl_8026D978);
    self->m_additionalRadius = lbl_8026D978;
    self->m_minimumRadius = lbl_8026D978;
}

void CCameraCircleBehavior_Setup(CCameraCircleBehavior* self) {
    self->Setup();
    if (!self->m_affectsTarget)
        self->CCameraBehavior::m_flags |= 1;
    self->m_kindByte = 126;
}

float CircleYawTo(const CCameraCircleBehavior* self, const vector3& point) {
    vector3 offset = point;
    offset -= self->Position();
    offset.z = -offset.z;
    return -offset.Heading();
}

int ParseProperty__21CCameraCircleBehaviorFR15CTextFileParser(CCameraCircleBehavior* self, CTextFileParser* parser) {
    int found = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, MemberProperties__21CCameraCircleBehavior))
        found = 1;
    else if (ParseProperty__15CCameraBehaviorFR15CTextFileParser(self, parser))
        found = 1;
    return found;
}
}
