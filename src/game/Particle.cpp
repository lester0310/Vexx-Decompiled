// Vexx (GJXP51) - CParticle: one particle, and the base class of the emitters
// Address: 0x800955A4 - 0x8009FFDC

#pragma implementation "particle.hpp"
#include "game/emit.hpp"

// The inline functions belong to this file: normal globals in .text after the others, not linkonce copies.
#pragma implementation
#pragma interface

// Strings of the inline functions in x_debug.hpp, not used in this build
extern const char lbl_802650A8[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_802650D4[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_802650F0[] = "Filename not saved in release builds.";

extern const float lbl_802653C0[13];
static const vector3 g_ZeroVector(lbl_802653C0[0], lbl_802653C0[0], lbl_802653C0[0]);
CParticle* g_pLastBounced;
int g_IsFirstCollision;
int g_BounceCount;
float g_BounceTime;

// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
inline void CParticle::SetGameSpecificData(unsigned int data) { m_GameSpecificData = data; }

// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
inline void CParticle::SetRenderDisabled(int disabled) {
    if (disabled)
        m_Flags.Set(RenderDisabled);
    else
        m_Flags.Clear(RenderDisabled);
}

// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
inline void CParticle::TellActorWeDied() {}

inline int CParticle::GetChildCount() { return 0; }

inline int CParticle::GetEmittedCount() { return 0; }

inline CActor* CParticle::GetActor() { return 0; }

inline int CParticle::IsFollowingActor() { return 0; }

CParticle::CParticle() {
    m_Flags.bits = Bounces;
    m_pSounds = 0;
    m_pNextRoot = 0;
    m_pPrevRoot = 0;
    m_pDef = 0;
    m_pSystem = 0;
    m_pParent = 0;
    m_pPrevPriority = 0;
    m_pNextPriority = 0;
    m_pSwoosh = 0;
    m_GameSpecificData = 0;
    m_pPrevRender = 0;
    m_pNextRender = 0;
    m_pSharedMatrix = 0;
    m_pParentAlign = 0;
    m_pPrevList = 0;
    m_Texture = 0;
}

inline CParticle::~CParticle() {
    TellSwooshWeDied();
    delete m_pSharedMatrix;
    delete m_pParentAlign;
    delete m_pPrevList;
    delete m_pSounds;
}

inline void CParticle::RemoveParticleReferences() {
    CEmit* parent = m_pParent;
    if (parent) {
        if (Is(HasParent))
            --parent->m_ParticleCount;
        parent->m_ChildCount = parent->GetChildCount() - 1;
        if (parent->m_pChildren == this)
            parent->m_pChildren = m_pNextRoot;
    }
    --m_pDef->m_ParticleCount;
    m_pSystem->RemoveListOne(this);
    if (m_pNextRoot)
        m_pNextRoot->m_pPrevRoot = m_pPrevRoot;
    if (m_pPrevRoot)
        m_pPrevRoot->m_pNextRoot = m_pNextRoot;
    m_pPrevRoot = 0;
    m_pNextRoot = 0;
}

void CParticle::Delete() {
    RemoveParticleReferences();
    m_pSystem->m_pMemory->Delete(this);
}

// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
inline void CParticle::DePro_UpdateDebugAndProfileInfo() {}

inline int CParticle::DePro_GetTypeOfParticle() { return 1; }

// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
inline void CParticle::Virtual64(int*, int* particles, int*, int*) { ++*particles; }

inline void CParticle::Validate() {}

int CParticle::ClipToCollisionSurface() {
    const CCollision* collision = Level()->m_collision;
    CActor* actor = collision->m_target;
    CCollision found;
    vector3 normal = collision->m_contact.m_normal;
    vector3 point = collision->m_contact.m_touchPoint + normal * 0.01f;
    float half = m_Scale.x * m_Scale.z * 0.5f;
    vector3 move, side, opposite, up, down;
    move = -normal * 0.02f;
    side = collision->UnitTangent() * half;
    if (!actor->FindClosestBlockingCollisionFromSphere(found, point + side, move, 0.0f)) {
        if (!actor->FindClosestBlockingCollisionFromSphere(found, point, side, 0.0f))
            return 1;
    }
    opposite = -side;
    if (!actor->FindClosestBlockingCollisionFromSphere(found, point + opposite, move, 0.0f)) {
        if (!actor->FindClosestBlockingCollisionFromSphere(found, point, opposite, 0.0f))
            return 1;
    }
    if (normal.y == 0.0f)
        up.Set(side.x, -side.y, side.z);
    else if (normal.x == 0.0f)
        up.Set(-side.x, side.y, side.z);
    else if (normal.z == 0.0f)
        up.Set(side.x, side.y, -side.z);
    else
        up = Cross(side, collision->m_contact.m_normal);
    if (!actor->FindClosestBlockingCollisionFromSphere(found, point + up, move, 0.0f)) {
        if (!actor->FindClosestBlockingCollisionFromSphere(found, point, up, 0.0f))
            return 1;
    }
    down = -up;
    if (!actor->FindClosestBlockingCollisionFromSphere(found, point + down, move, 0.0f)) {
        if (!actor->FindClosestBlockingCollisionFromSphere(found, point, down, 0.0f))
            return 1;
    }
    return 0;
}

void CParticle::UpdateEffectiveTime() {
    m_EffectiveTime = m_Age * m_TimeScale;
    if (*m_pDef->m_TimeFormula)
        m_EffectiveTime = EvaluateFormulaTime();
    if (m_EffectiveTime < 0.0f)
        m_EffectiveTime = 0.0f;
}

void CParticle::UpdateAlpha() {
    m_Flags.Set(AlphaDone);
    float alpha;
    if (*m_pDef->m_AlphaFormula) {
        alpha = EvaluateFormulaAlpha();
        alpha = Clamp(0.0f, alpha, 1.0f);
    } else {
        alpha = 1.0f;
    }
    float fadeIn;
    if (m_pDef->FadeIn() > 0.0f && EffectiveTime() <= m_pDef->FadeIn()) {
        fadeIn = EffectiveTime() / m_pDef->FadeIn();
        fadeIn = Clamp(0.0f, fadeIn, 1.0f);
    } else {
        fadeIn = 1.0f;
    }
    float fadeOut;
    if (m_pDef->FadeOut() > 0.0f && m_pDef->IsSet(4) && m_pDef->FadeOut() > Lifetime() - EffectiveTime()) {
        fadeOut = (Lifetime() - EffectiveTime()) / m_pDef->FadeOut();
        fadeOut = Clamp(0.0f, fadeOut, 1.0f);
    } else {
        fadeOut = 1.0f;
    }
    if (m_pDef->IsSet(0x400000) && m_pParent)
        fadeOut *= CurrentAlphaFadeOut(m_pParent);
    alpha *= fadeIn * fadeOut;
    m_Color.a = static_cast<unsigned char>(Clamp(0.0f, alpha, 1.0f) * 255.0f);
    if (fadeOut <= m_pSystem->m_MinAlpha)
        m_Flags.Set(IsTransparent);
}

void CParticle::UpdateColor() {
    m_Flags.Set(ColorDone);
    if (m_pDef->ColorPickType() == 0) {
        SetColor(255, 255, 255);
        return;
    }
    if (m_pDef->ColorPickType() == 1) {
        m_Color.r = m_pDef->m_Colors[0].r;
        m_Color.g = m_pDef->m_Colors[0].g;
        m_Color.b = m_pDef->m_Colors[0].b;
        return;
    }
    if (m_pDef->PulsePlayType() == 5 && (m_pDef->ColorPickType() == 2 || m_pDef->ColorPickType() == 3 || m_pDef->ColorPickType() == 4) &&
        Is(IsPlaced))
        return;
    if (!Is(IsPlaced) &&
        (m_pDef->ColorPickType() == 2 || m_pDef->ColorPickType() == 3 || m_pDef->ColorPickType() == 4)) {
        if (m_pDef->ColorPickType() == 4) {
            float fraction = x_frand(0.0f, 1.0f);
            x_color start;
            BlendTo(start, m_pDef->m_Colors[0], m_pDef->m_Colors[1], fraction);
            m_StartRed = start.r;
            m_StartGreen = start.g;
            m_StartBlue = start.b;
            x_color end;
            BlendTo(end, m_pDef->m_Colors[2], m_pDef->m_Colors[3], fraction);
            m_EndRed = end.r;
            m_EndGreen = end.g;
            m_EndBlue = end.b;
        }
        if (m_pDef->PulsePlayType() == 0) {
            if (!m_pDef->IsSet(0x8000))
                m_PulseStart = x_frand(0.0f, 1.0f);
        } else if (m_pDef->PulsePlayType() == 5) {
            m_PulseStart = x_frand(0.0f, 1.0f);
        } else {
            if (m_pDef->IsSet(0x8000))
                m_PulseStart = 0.0f;
            else
                m_PulseStart = x_frand(0.0f, 1.0f / m_pDef->m_PulseTime);
            if (m_pDef->PulsePlayType() == 2 || m_pDef->PulsePlayType() == 4)
                m_PulseRandom = x_frand(0.0f, 1.0f);
        }
    }
    if (m_pDef->IsSet(4) || m_pDef->PulsePlayType() != 0) {
        float time;
        if (m_pDef->IsSet(0x4000))
            time = EffectiveTime();
        else
            time = m_Age;
        int red, green, blue;
        int red1, green1, blue1, red2, green2, blue2;
        int type = m_pDef->ColorPickType();
        const CPartDef* def = m_pDef;
        if (type == 2 || type == 4) {
            if (m_pDef->ColorPickType() == 2) {
                x_color first = def->m_Colors[0];
                x_color second = def->m_Colors[1];
                red1 = first.r;
                green1 = first.g;
                blue1 = first.b;
                red2 = second.r;
                green2 = second.g;
                blue2 = second.b;
            } else {
                red1 = m_StartRed;
                green1 = m_StartGreen;
                blue1 = m_StartBlue;
                red2 = m_EndRed;
                green2 = m_EndGreen;
                blue2 = m_EndBlue;
            }
            red = AdvanceColorSingle(time, red1, red2, 0);
            green = AdvanceColorSingle(time, green1, green2, 0);
            blue = AdvanceColorSingle(time, blue1, blue2, 0);
        } else if (m_pDef->ColorPickType() == 3) {
            x_color first = m_pDef->m_Colors[0];
            x_color second = m_pDef->m_Colors[1];
            // INFERRED: this repeated assignment changes nothing. Without it the compiler keeps the pointer in one register, and retail uses two.
            def = m_pDef;
            x_color third = def->m_Colors[2];
            red1 = first.r;
            green1 = first.g;
            blue1 = first.b;
            red2 = second.r;
            green2 = second.g;
            blue2 = second.b;
            int red3 = third.r, green3 = third.g, blue3 = third.b;
            red = AdvanceColorSingle(time, red1, red2, red3);
            green = AdvanceColorSingle(time, green1, green2, green3);
            blue = AdvanceColorSingle(time, blue1, blue2, blue3);
        } else {
            return;
        }
        if (red != -1)
            m_Color.r = red;
        if (green != -1)
            m_Color.g = green;
        if (blue != -1)
            m_Color.b = blue;
    }
}

int CParticle::AdvanceColorSingle(float time, int first, int second, int third) {
    if (!m_pDef->IsSet(4) && m_pDef->PulsePlayType() == 0)
        return first;
    float rate = m_pDef->m_PulseTime;
    if (rate < 0.0001f)
        rate = 0.0001f;
    float fraction;
    if (m_pDef->PulsePlayType() == 0) {
        if (!m_pDef->IsSet(0x8000))
            fraction = m_PulseStart;
        else
            fraction = time / m_Lifetime;
    } else if (m_pDef->PulsePlayType() == 1 || m_pDef->PulsePlayType() == 2 || m_pDef->PulsePlayType() == 3 ||
               m_pDef->PulsePlayType() == 4) {
        float period = 1.0f / rate;
        time += m_PulseStart;
        if (m_pDef->PulsePlayType() == 2 || m_pDef->PulsePlayType() == 4)
            time += m_PulseRandom * period;
        fraction = x_fmod(time, period) * rate;
        if (m_pDef->PulsePlayType() == 3 || m_pDef->PulsePlayType() == 4) {
            if (static_cast<int>(time * rate) & 1)
                fraction = 1.0f - fraction;
        }
    } else {
        if (Is(IsPlaced))
            return -1;
        fraction = m_PulseStart;
    }
    float from = 0.0f;
    float to = 0.0f;
    int inSecondHalf = 0;
    if (m_pDef->ColorPickType() == 2 || m_pDef->ColorPickType() == 4) {
        from = static_cast<float>(first);
        to = static_cast<float>(second);
    } else if (m_pDef->ColorPickType() == 3) {
        float middle = m_pDef->m_PulseMiddle;
        if (fraction < middle) {
            fraction /= middle;
            from = static_cast<float>(first);
            to = static_cast<float>(second);
        } else {
            fraction = (fraction - middle) / (1.0f - middle);
            from = static_cast<float>(second);
            to = static_cast<float>(third);
            inSecondHalf = 1;
        }
    }
    float value;
    if (m_pDef->ColorRampType() == 0)
        value = from + fraction * (to - from);
    else if (m_pDef->ColorRampType() == 1) {
        if (inSecondHalf)
            value = from + x_sin(fraction * 1.5707964f) * (to - from);
        else
            value = from + (1.0f - x_cos(fraction * 1.5707964f)) * (to - from);
    } else {
        if (inSecondHalf)
            value = from + (1.0f - x_cos(fraction * 1.5707964f)) * (to - from);
        else
            value = from + x_sin(fraction * 1.5707964f) * (to - from);
    }
    return static_cast<int>(Clamp(0.0f, value, 255.0f));
}

void CParticle::UpdateScale() {
    float time = EffectiveTime();
    vector3& scale = m_Scale;
    int hasZ = 0;
    int hasY = 0;
    int hasX = 0;
    const CPartDef* def = m_pDef;
    if (*def->m_XScaleFormula || *def->m_YScaleFormula || *def->m_ZScaleFormula) {
        if (*m_pDef->m_XScaleFormula) {
            scale.x = EvaluateFormulaXScale();
            if (Is(HasExtraScale))
                scale.x += m_ExtraScale.x;
            hasX = 1;
        }
        if (*m_pDef->m_YScaleFormula) {
            scale.y = EvaluateFormulaYScale();
            if (Is(HasExtraScale))
                scale.y += m_ExtraScale.y;
            hasY = 1;
        }
        if (*m_pDef->m_ZScaleFormula) {
            scale.z = EvaluateFormulaZScale();
            if (Is(HasExtraScale))
                scale.z += m_ExtraScale.z;
            hasZ = 1;
        }
    }
    if (!hasX && m_pDef->m_EndScale.x != -1.0f) {
        scale.x = m_pDef->m_StartScale.x + time / m_Lifetime * (m_pDef->m_EndScale.x - m_pDef->m_StartScale.x);
        if (Is(HasExtraScale))
            scale.x += m_ExtraScale.x;
        if (scale.x < 0.0f)
            scale.x = 0.0f;
    }
    if (!hasY && m_pDef->m_EndScale.y != -1.0f) {
        scale.y = m_pDef->m_StartScale.y + time / m_Lifetime * (m_pDef->m_EndScale.y - m_pDef->m_StartScale.y);
        if (Is(HasExtraScale))
            scale.y += m_ExtraScale.y;
        if (scale.y < 0.0f)
            scale.y = 0.0f;
    }
    if (!hasZ && m_pDef->m_EndScale.z != -1.0f) {
        scale.z = m_pDef->m_StartScale.z + time / m_Lifetime * (m_pDef->m_EndScale.z - m_pDef->m_StartScale.z);
        if (Is(HasExtraScale))
            scale.z += m_ExtraScale.z;
        if (scale.z < 0.0f)
            scale.z = 0.0f;
    }
}

void CParticle::AdvancePhysics(float time, const matrix4* parent, const vector3* offset) {
    if (m_pDef->m_AlignType != 3) {
        if (!Is(DidPhysics)) {
            matrix4 matrix;
            radian3f rotation = m_Rotation;
            radian3f extra;
            if ((parent || offset) && !Is(HasLocalMatrix)) {
                extra = radian3f(0.0f, 0.0f, 0.0f);
            } else {
                if (parent || offset)
                    matrix = m_LocalMatrix;
                else
                    matrix = m_Base;
                SetNewPosition(matrix.GetTranslation());
                matrix.SetTranslation(vector3(0.0f, 0.0f, 0.0f));
                SetVelocity(matrix.Transform(Velocity()));
                SetForce(matrix.Transform(Force()));
                extra = matrix.GetRotation();
            }
            const float smallest = 0.00001f;
            if (extra.z < -smallest || extra.z > smallest)
                rotation.z += extra.z;
            if (extra.y < -smallest || extra.y > smallest)
                rotation.y += extra.y;
            if (extra.x < -smallest || extra.x > smallest)
                rotation.x += extra.x;
            SetAngles(rotation);
            if (m_pDef->IsSet(0x40000) && !Is(IsHeld)) {
                if (m_pParent) {
                    if (m_pParent->m_pDef->IsSet(0x1000))
                        SetVelocity(Velocity() + m_pParent->Velocity());
                } else if (GetActor()) {
                    vector3 velocity = ParticleGetActorVelocity(GetActor());
                    SetVelocity(Velocity() + velocity);
                }
            }
            if (Is(HasExtraMatrix))
                m_ExtraMatrix.SetTranslation(vector3(0.0f, 0.0f, 0.0f));
        }
        float step = time - m_Float64;
        if (m_Gravity != 0.0f || m_pDef->m_Drag != 0.0f || Force().x != 0.0f || Force().y != 0.0f || Force().z != 0.0f) {
            vector3 force = Force();
            force.y += m_Gravity;
            if (m_pDef->m_Drag != 0.0f)
                force += m_Velocity * -m_pDef->m_Drag * (1.0f / m_GravityScale);
            m_Move = m_Velocity * step;
            m_Move += force * 0.5f * step * step;
            SetVelocity(Velocity() + force * step);
            float maxSpeed = m_pDef->m_MaxSpeed;
            if (maxSpeed >= 0.0f) {
                float squared = m_Velocity.LengthSquared();
                if (squared > maxSpeed * maxSpeed)
                    SetVelocity(Velocity() * (maxSpeed / x_sqrt(squared)));
            }
        } else {
            SetMove(m_Velocity * step);
        }
        SetNewPhyPos(step);
        radian3f acceleration = m_pDef->RotationAcceleration();
        int accelerates = m_pDef->IsSet(0x20000000);
        bool turnsZ = m_RollSpeed != 0.0f || m_Rotation.z != 0.0f || acceleration.z != 0.0f;
        bool turnsY = m_Float240 != 0.0f || m_Rotation.y != 0.0f || acceleration.y != 0.0f;
        bool turnsX = m_Float236 != 0.0f || m_Rotation.x != 0.0f || acceleration.x != 0.0f;
        if (turnsZ && !turnsY && !turnsX) {
            float turn = m_RollSpeed * step;
            if (accelerates) {
                m_RollSpeed += acceleration.z * step;
                turn += acceleration.z * 0.5f * step * step;
                float maxSpeed = m_pDef->m_MaxRotationSpeed;
                if (maxSpeed >= 0.0f)
                    m_RollSpeed = Clamp(-maxSpeed, m_RollSpeed, maxSpeed);
            }
            const radian3f& rotation = m_Rotation;
            m_Rotation.z = x_ModAngle(rotation.z + turn);
            RotateZ(m_Base, rotation.z);
            if (m_pDef->m_AlignType == 1 || m_pDef->m_AlignType == 3)
                m_Roll = rotation.z;
        } else if (turnsZ || turnsY || turnsX) {
            radian3f turn;
            turn.x = m_Float236 * step;
            turn.y = m_Float240 * step;
            turn.z = m_RollSpeed * step;
            if (accelerates) {
                float half = step * 0.5f * step;
                turn.x += half * acceleration.x;
                turn.y += half * acceleration.y;
                turn.z += half * acceleration.z;
                m_Float236 += m_pDef->RotationAcceleration().x * step;
                m_Float240 += m_pDef->RotationAcceleration().y * step;
                m_RollSpeed += m_pDef->RotationAcceleration().z * step;
                if (m_pDef->m_MaxRotationSpeed >= 0.0f) {
                    float maxSpeed = m_pDef->m_MaxRotationSpeed;
                    m_Float236 = Clamp(-maxSpeed, m_Float236, maxSpeed);
                    m_Float240 = Clamp(-maxSpeed, m_Float240, maxSpeed);
                    m_RollSpeed = Clamp(-maxSpeed, m_RollSpeed, maxSpeed);
                }
            }
            radian3f rotation;
            rotation.x = x_ModAngle(Angles().x + turn.x);
            rotation.y = x_ModAngle(Angles().y + turn.y);
            rotation.z = x_ModAngle(Angles().z + turn.z);
            SetAngles(rotation);
            m_Base.SetRotation(rotation);
            if (m_pDef->m_AlignType == 1)
                m_Roll = rotation.z;
        } else if (!parent && !offset && Is(HasExtraMatrix)) {
            m_Base = m_ExtraMatrix;
        } else {
            m_Base.Identity();
        }
        m_Base.SetTranslation(m_NewPosition);
        if (parent)
            m_Base.PreMultiply(*parent);
        else if (offset)
            m_Base.Translate(*offset);
    }
    m_Flags.Set(DidPhysics);
}

int CParticle::SetNewPhyPos(float time) {
    int hit = 0;
    if (Is(IsHeld) || !m_pDef->IsSet(0x800000)) {
        m_NewPosition = m_NewPosition + m_Move;
        return 0;
    }
    int handled = 0;
    CActor* previous = 0;
    CLinks* links = &m_pDef->m_Links;
    CLevel* level = m_pSystem->m_pLevel;
    CActor* actor = GetActorFromRoot();
    g_IsFirstCollision = 1;
    g_BounceCount = 0;
    g_BounceTime = time;
    while (m_Move.x != 0.0f || m_Move.y != 0.0f || m_Move.z != 0.0f) {
        CCollision collision;
        if (!level->FindClosestBlockingCollisionFromSphere(collision, actor, 0x8003, m_NewPosition, m_Move, m_pDef->m_CollisionRadius * Scale().z, 32))
            break;
        g_pLastBounced = this;
        vector3 old = CopyOfPosition();
        hit = 1;
        vector3 source = collision.SourcePosition();
        SetPosition(source);
        const CCollision* outer = level->m_collision;
        level->m_collision = &collision;
        m_pSystem->m_CollisionPoint = collision.m_contact.m_normal;
        m_Flags.Set(HitGround);
        if (collision.m_target) {
            handled = collision.m_target->HitByParticle(this, &collision);
            m_pSystem->m_pHitActor = collision.m_target;
        }
        m_Flags.Clear(Bounced);
        if (handled) {
            m_Flags.Set(InTrigger);
            Trigger__6CLinksFsR6CLevelP9CParticlePCv(links, 1, level, this, &collision);
            m_Flags.Clear(InTrigger);
        }
        if (!Is(Bounced)) {
            if (collision.m_contact.m_fraction == 0.0f && collision.m_target == previous) {
                m_Velocity.Zero();
                m_Move.Zero();
                m_Float236 = 0.0f;
                m_Float240 = 0.0f;
                m_RollSpeed = 0.0f;
            }
            float part = collision.m_contact.m_fraction;
            part += 0.001f;
            if (part > 1.0f)
                part = 1.0f;
            if (part < 0.0f)
                part = 0.0f;
            vector3 step = m_Move * part;
            m_NewPosition += step;
            m_Move -= step;
            g_BounceTime = NoBounceTime();
        }
        if (Is(HitGround)) {
            previous = actor;
            actor = collision.m_target;
        }
        level->m_collision = outer;
        g_pLastBounced = 0;
        if (!Is(IsAlive) || Is(WaitForChildren))
            return 1;
        g_IsFirstCollision = 0;
        m_pSystem->m_pHitActor = 0;
        m_Position = old;
    }
    m_NewPosition = m_NewPosition + m_Move;
    return hit;
}

void CParticle::BounceEvent(const CCollision* collision, float a, float b) {
    if (!Is(Bounced)) {
        if (g_pLastBounced == this && collision->m_contact.m_fraction <= 0.001f && g_BounceCount > 1) {
            m_Velocity.Zero();
            m_Move.Zero();
            m_Float236 = 0.0f;
            m_Float240 = 0.0f;
            m_RollSpeed = 0.0f;
        } else {
            m_Flags.Set(Bounced);
            m_Flags.Set(HitGround, a < 0.0f);
            m_Flags.Set(Bounced);
            BouncePhysics(collision, a, b, g_BounceTime);
        }
    }
}

void CParticle::BouncePhysics(const CCollision* collision, float restitution, float friction, float& time) {
    ++g_BounceCount;
    bool simple = true;
    float second = 0.0f;
    float first = 0.0f;
    float part = collision->m_contact.m_fraction;
    if (restitution <= 0.0f)
        part += 0.001f;
    else
        part -= 0.001f;
    if (part > 1.0f)
        part = 1.0f;
    if (part < 0.0f)
        part = 0.0f;
    vector3 left, normal, force, start, velocity;
    vector3 step = m_Move * part;
    SetNewPosition(NewPosition() + step);
    if (g_pLastBounced != this) {
        simple = false;
        Bounce(m_Velocity, m_Velocity, collision->Normal(), restitution, friction);
    } else {
        vector3& push = m_Force;
        if (push.x != 0.0f || push.y != 0.0f || push.z != 0.0f || m_Gravity != 0.0f) {
            if (restitution != 1.0f && g_pLastBounced == this && time >= 0.0f) {
                force = m_Force;
                force.y += m_Gravity;
                normal = collision->m_contact.m_normal;
                normal.Normalize();
                float along = force.Dot(normal);
                if (along != 0.0f) {
                    simple = false;
                    start = Velocity() - force * time;
                    if (!QuadraticFormula(along * 50.0f, start.Dot(normal) * 100.0f, step.Dot(normal) * -100.0f, first, second))
                        x_printf("Bad values passed into QuadraticFormula by particle collision.");
                    float hit;
                    if (second < 0.0f)
                        hit = first;
                    else if (first < 0.0f)
                        hit = second;
                    else if (second < first)
                        hit = second;
                    else
                        hit = first;
                    if (hit < 0.0f)
                        hit = 0.0f;
                    velocity.Set(start.x + hit * force.x, start.y + hit * force.y, start.z + hit * force.z);
                    BounceFast(velocity, velocity, collision->m_contact.m_normal, restitution, friction);
                    float rest = time - hit;
                    m_Move = velocity * rest + force * 0.5f * rest * rest;
                    if (m_Move.Dot(collision->m_contact.m_normal) <= 0.0f) {
                        m_Move.Zero();
                        StopMoving();
                        return;
                    }
                    m_Velocity = velocity + force * rest;
                    time = rest;
                }
            }
        }
    }
    if (simple) {
        left = m_Move - step;
        if (left.LengthSquared() < 0.0001f)
            m_Move.Zero();
        else
            Bounce(m_Move, left, collision->m_contact.m_normal, restitution, friction);
        Bounce(m_Velocity, m_Velocity, collision->m_contact.m_normal, restitution, friction);
        time = -1.0f;
    }
    float slow = restitution;
    if (slow < 0.0f)
        slow = -slow;
    m_Float236 *= slow;
    m_Float240 *= slow;
    m_RollSpeed *= slow;
    if (restitution < 1.0f || friction < 1.0f) {
        if (m_Velocity.x < 0.5f && m_Velocity.x > -0.5f && m_Velocity.y < 0.5f && m_Velocity.y > -0.5f &&
            m_Velocity.z < 0.5f && m_Velocity.z > -0.5f)
            StopMoving();
    }
}

void CParticle::AdvanceBaseNotFollow(int& changed) {
    matrix4& base = m_Base;
    if (!Is(IsPlaced)) {
        if (m_pDef->IsSet(0x400)) {
            m_LocalMatrix = m_pDef->m_Matrix;
            m_Flags.Set(HasLocalMatrix);
        }
        if (Is(HasExtraMatrix)) {
            if (Is(HasLocalMatrix)) {
                m_LocalMatrix = Multiply(m_ExtraMatrix, m_LocalMatrix);
            } else {
                m_LocalMatrix = m_ExtraMatrix;
                m_Flags.Set(HasLocalMatrix);
            }
        }
        if (m_pParent) {
            if (Is(HasLocalMatrix)) {
                m_LocalMatrix = Multiply(m_pParent->m_Base, m_LocalMatrix);
            } else {
                m_LocalMatrix = m_pParent->m_Base;
                m_Flags.Set(HasLocalMatrix);
            }
        }
    }
    if (Is(HasLocalMatrix)) {
        if (changed) {
            base = Multiply(m_LocalMatrix, base);
        } else {
            base = m_LocalMatrix;
            changed = 1;
        }
    }
    if (!changed)
        base.Identity();
}

void CParticle::AdvanceBaseFollow(int& changed, const matrix4& parent) {
    bool isPlaced = Is(IsPlaced);
    matrix4& base = m_Base;
    if (!isPlaced) {
        if (m_pDef->IsSet(0x400)) {
            m_LocalMatrix = m_pDef->m_Matrix;
            m_Flags.Set(HasLocalMatrix);
        }
        if (Is(HasExtraMatrix)) {
            if (Is(HasLocalMatrix)) {
                m_LocalMatrix = Multiply(m_ExtraMatrix, m_LocalMatrix);
            } else {
                m_LocalMatrix = m_ExtraMatrix;
                m_Flags.Set(HasLocalMatrix);
            }
        }
    }
    if (Is(HasLocalMatrix)) {
        if (changed) {
            base = Multiply(m_LocalMatrix, base);
        } else {
            base = m_LocalMatrix;
            changed = 1;
        }
    }
    if (changed)
        base = Multiply(parent, base);
    else
        base = parent;
}

void CParticle::AdvanceBaseFollowActor(int& changed) {
    matrix4& base = m_Base;
    bool isPlaced = Is(IsPlaced);
    const CSpawnParticleVars* vars = &static_cast<CEmit*>(this)->m_SpawnVars;
    if (!isPlaced) {
        if (m_pDef->IsSet(0x400)) {
            m_LocalMatrix = m_pDef->m_Matrix;
            m_Flags.Set(HasLocalMatrix);
        }
        if (Is(HasExtraMatrix)) {
            if (Is(HasLocalMatrix)) {
                m_LocalMatrix = Multiply(m_ExtraMatrix, m_LocalMatrix);
            } else {
                m_LocalMatrix = m_ExtraMatrix;
                m_Flags.Set(HasLocalMatrix);
            }
        }
    }
    if (Is(HasLocalMatrix)) {
        if (changed) {
            base = Multiply(m_LocalMatrix, base);
        } else {
            base = m_LocalMatrix;
            changed = 1;
        }
    }
    matrix4 matrix;
    vector3 position;
    int isMatrix = vars->Follow(position, matrix);
    if (changed) {
        if (isMatrix)
            base.PreMultiply(matrix);
        else
            base.Translate(position);
    } else if (isMatrix) {
        base = matrix;
    } else {
        base.Identity();
        base.SetTranslation(position);
    }
}

// INFERRED: the name and the cut. Retail has the string before the constants of SetupAnimation, so the function that prints it stands here.
static inline void SetTexture(CParticle* particle, int texture) {
    if (texture < 0) {
        x_printf("&&&&& CORRUPTED PARTICLE ANIMATION &&&&&  ask steve+Jon\n");
        texture = 0;
    }
    particle->m_Texture = texture;
    if (particle->m_pDef->m_FrameShift != 1)
        particle->m_Texture = texture >> particle->m_pDef->m_FrameShift;
}

void CParticle::SetupAnimation() {
    float start;
    if (m_pDef->IsSet(0x2000))
        start = 0.0f;
    else
        start = static_cast<float>(x_rand()) * 4.6566129e-10f;
    int frame;
    switch (m_pDef->PlayType()) {
    case 4:
    default:
        frame = 0;
        break;
    case 0:
    case 2:
    case 6:
    case 9:
        frame = 0;
        break;
    case 8:
        m_LastFrame = -1;
        frame = 0;
        break;
    case 1:
    case 3:
    case 5:
    case 10:
        if (m_pDef->m_TextureCount <= 1)
            frame = 0;
        else
            frame = x_rand() % m_pDef->m_TextureCount;
        break;
    case 7:
        if (m_pDef->m_TextureCount <= 1)
            frame = 0;
        else
            frame = x_rand() % m_pDef->LastFrame() << 1;
        break;
    }
    if (frame != 0)
        start += static_cast<float>(frame);
    if (m_pDef->PlayType() == 9 || m_pDef->PlayType() == 10) {
        float frames = static_cast<float>(m_pDef->m_TextureCount) - start;
        if (m_Lifetime >= 0.0001f)
            m_FrameRate = frames / m_Lifetime;
        else
            m_FrameRate = frames / 0.0001f;
        m_Flags.Set(PlaysBackwards, m_pDef->FrameRate() < 0.0f);
    } else {
        m_FrameRate = m_pDef->FrameRate() + x_frand(-m_pDef->m_FrameRateRandom, m_pDef->m_FrameRateRandom);
        m_Flags.Set(PlaysBackwards, m_FrameRate < 0.0f);
    }
    m_FrameRate = Abs(m_FrameRate);
    m_AnimationStart = start / (m_FrameRate >= 0.0001f ? m_FrameRate : 0.0001f);
}

void CParticle::UpdateAnimation() {
    m_Flags.Set(AnimationDone);
    if (m_Texture < 0)
        SetupAnimation();
    int frame;
    int count = m_pDef->m_TextureCount;
    if (count <= 1) {
        frame = m_pDef->m_FirstTexture;
    } else {
        frame = static_cast<int>(m_Age * m_FrameRate + m_AnimationStart);
        switch (m_pDef->m_PlayType) {
        case 2:
        case 3:
            if (frame >= count) {
                KillButWaitForChildren();
                frame = m_pDef->m_TextureCount - 1;
            }
            break;
        case 4:
        case 5:
        case 9:
        case 10:
            if (frame > m_pDef->m_TextureCount - 1)
                frame = m_pDef->m_TextureCount - 1;
            break;
        case 0:
        case 1:
            frame %= count;
            break;
        case 6:
        case 7: {
            int length = (count - 1) << 1;
            frame %= length;
            if (frame >= count)
                frame = length - frame;
            break;
        }
        case 8:
            if (frame == m_LastFrame)
                return;
            m_LastFrame = frame;
            frame = x_rand() % m_pDef->m_TextureCount;
            break;
        }
        if (Is(PlaysBackwards))
            frame = m_pDef->LastFrame() - frame;
        frame += m_pDef->m_FirstTexture;
    }
    if (m_LastTexture != frame) {
        SetTexture(this, frame);
        m_LastTexture = frame;
    }
}

void CParticle::Spawn(const CSpawnParticle& spawn) {
    SetIsAlive(1);
    m_pDef = spawn.m_pDef;
    m_pSystem = spawn.m_pSystem;
    ++m_pDef->m_ParticleCount;
    SetGameSpecificData(spawn.m_Vars.m_GameSpecificData);
    m_pParent = spawn.m_pParent;
    if (m_pParent) {
        m_Generation = m_pParent->m_Generation + 1;
        m_pParent->AddChild(this);
    } else {
        m_Generation = 0;
    }
    m_SpawnTime = spawn.m_Time;
    SetEmitIndex(spawn.m_EmitIndex);
    m_TimeScale = RandomAround(m_pDef->m_TimeScale, m_pDef->m_TimeScaleRandom);
    if (m_pDef->IsSet(4))
        m_Lifetime = RandomAround(m_pDef->m_Lifetime, m_pDef->m_LifetimeRandom);
    else
        m_Lifetime = 10000000.0f;
    m_Flags.Set(HasExtraMatrix, spawn.m_HasMatrix);
    if (spawn.m_HasMatrix)
        SetExtraMatrix(spawn.Matrix());
    m_Flags.Set(Bounces, spawn.m_Bounces);
    if (m_pDef->IsSet(0x1000)) {
        m_NewPosition = g_ZeroVector;
        m_Rotation = m_pDef->Rotation() + radian3f(Random(m_pDef->RotationRandom().x), Random(m_pDef->RotationRandom().y), Random(m_pDef->RotationRandom().z));
        m_Float236 = m_pDef->RotationSpeed().x + Random(m_pDef->RotationSpeedRandom().x);
        m_Float240 = m_pDef->RotationSpeed().y + Random(m_pDef->RotationSpeedRandom().y);
        m_RollSpeed = m_pDef->RotationSpeed().z + Random(m_pDef->RotationSpeedRandom().z);
        m_Velocity = m_pDef->Velocity() + vector3(Random(m_pDef->VelocityRandom().x), Random(m_pDef->VelocityRandom().y), Random(m_pDef->VelocityRandom().z));
        m_Force = m_pDef->Force();
    }
    m_GravityScale = RandomAround(m_pDef->m_GravityScale, m_pDef->m_GravityScaleRandom);
    if (m_GravityScale < 0.0f)
        m_GravityScale = 0.0f;
    float unit;
    if (m_pDef->IsSet(0x40))
        unit = spawn.m_pSystem->m_Gravity;
    else
        unit = -9.81f;
    float gravity = unit * m_pDef->m_Gravity;
    if (m_pDef->m_GravityRandom != 0.0f)
        gravity += unit * Random(Abs(m_pDef->m_GravityRandom));
    gravity *= m_GravityScale;
    m_Gravity = gravity;
    vector3 extra(0.0f, 0.0f, 0.0f);
    bool hasExtra = false;
    if (m_pDef->m_ScaleRandom.x != 0.0f) {
        extra.x = Random(m_pDef->m_ScaleRandom.x);
        hasExtra = true;
    }
    if (m_pDef->m_ScaleRandom.y != 0.0f) {
        extra.y = Random(m_pDef->m_ScaleRandom.y);
        hasExtra = true;
    }
    if (m_pDef->m_ScaleRandom.z != 0.0f) {
        extra.z = Random(m_pDef->m_ScaleRandom.z);
        hasExtra = true;
    }
    if (hasExtra) {
        m_ExtraScale = extra;
        SetScale(m_pDef->m_StartScale + extra);
    } else {
        m_Scale = m_pDef->m_StartScale;
    }
    if (m_pDef->IsShared()) {
        m_Flags.Set(Follow);
        delete m_pSharedMatrix;
        m_pSharedMatrix = new matrix4;
    }
    if (m_pDef->m_AlignType == 7) {
        delete m_pParentAlign;
        m_pParentAlign = new CParentAlign;
    }
    if (m_pDef->m_AlignType == 3) {
        if (Is(HasExtraMatrix)) {
            const vector3& normal = m_pSystem->m_CollisionPoint;
            float flat = x_sqrt(normal.x * normal.x + normal.z * normal.z);
            radian3f angles;
            angles.x = -x_atan2(normal.y, flat);
            angles.y = x_atan2(normal.x, normal.z);
            angles.z = m_Rotation.z;
            matrix4& base = m_Base;
            base.SetRotation(angles);
            base.SetTranslation(m_ExtraMatrix.GetTranslation());
        } else {
            lbl_80309C00.Print(0, "[%d] particle is collision aligned but is not spawned from a collision", m_pDef->m_pName);
        }
    }
    if (m_pDef->m_AlignType == 9) {
        if (m_pParentAlign)
            delete m_pParentAlign;
        m_pParentAlign = new CParentAlign;
        Setup_ParentAlign();
    }
    if (m_pDef->m_PrevCount) {
        delete m_pPrevList;
        m_pPrevList = new CPrevList;
        m_pPrevList->m_Current = 0;
    }
    m_Flags.Set(0x1000, m_pParent && Is(Bounces));
    m_Flags.Set(0x800, GetActor() && IsFollowingActor());
    m_Flags.Set(IsHeld, m_Flags.IsSet(0x800) || m_Flags.IsSet(0x1000));
    m_Float64 = 0.0f;
    m_Texture = -1;
    m_LastTexture = -1;
}

unsigned int CParticle::CountSiblings() const {
    if (m_pDef->IsShared())
        return m_pDef->m_Count;
    if (!m_pParent)
        return 0;
    if (m_pParent->m_pEmitDef && m_pParent->m_pEmitDef->m_Count)
        return m_pParent->m_pEmitDef->m_Count;
    if (!m_pParent->GetEmittedCount())
        return m_pParent->GetChildCount();
    return m_pParent->GetEmittedCount();
}

void CParticle::Place(const vector3& position, const radian3f& angles, float scale) {
    if (m_pDef->IsSet(0x1000)) {
        radian3f rotation;
        vector3 scales;
        m_Base = m_pDef->m_Matrix;
        {
            matrix4 turn;
            turn.SetRotation(angles);
            m_Base.PreMultiply(turn);
        }
        rotation = m_Base.GetRotation();
        scales.Set(scale, scale, scale);
        m_Base.Scale(scales);
        m_Base.ScaleTranslation(scale);
        m_Base.Translate(position);
        SetNewPosition(m_Base.GetTranslation());
        m_Rotation = rotation;
        m_Position = m_NewPosition;
        vector3 force = m_Force;
        force.RotateZ(m_pDef->m_Angles.z);
        force.RotateX(m_pDef->m_Angles.x);
        force.RotateY(m_pDef->m_Angles.y);
        force.Rotate(angles);
        SetForce(force);
        vector3 velocity = m_Velocity;
        velocity.RotateZ(m_pDef->m_Angles.z);
        velocity.RotateX(m_pDef->m_Angles.x);
        velocity.RotateY(m_pDef->m_Angles.y);
        velocity.Rotate(angles);
        velocity *= scale;
        SetVelocity(velocity);
        vector3& size = m_Scale;
        if (m_pDef->IsSet(0x20000)) {
            size.x *= scale;
            size.y *= scale;
        }
        size.z *= scale;
        m_Flags.Set(DidPhysics);
        m_Flags.Set(IsPlaced);
        m_Flags.Clear(HasExtraMatrix);
    }
}

void CParticle::Setup_ParentAlign() {
    if (m_pParent) {
        if (m_pParent->m_pParentAlign)
            m_pParentAlign->m_Matrix = m_pParent->m_pParentAlign->m_Matrix;
        else
            m_pParentAlign->m_Matrix = m_pParent->m_Base;
        return;
    }
    CEmit* emit = static_cast<CEmit*>(this);
    if (!emit || !emit->m_SpawnVars.m_Actor)
        return;
    CActor* actor = emit->m_SpawnVars.m_Actor;
    vector3 direction = actor->Velocity();
    if (!direction.Normalize()) {
        if (m_pParentAlign->m_IsFirst) {
            m_pParentAlign->m_Matrix.Identity();
            return;
        }
        direction = m_pParentAlign->m_LastDirection;
    }
    vector3 side;
    if (!m_pParentAlign->m_IsFirst) {
        side = Cross(direction, m_pParentAlign->LastUp());
    } else {
        float x = direction.x;
        if (x < 0.0f)
            x = -x;
        float y = direction.y;
        if (y < 0.0f)
            y = -y;
        float z = direction.z;
        if (z < 0.0f)
            z = -z;
        vector3 axis;
        if (x < y && x < z)
            axis.Set(1.0f, 0.0f, 0.0f);
        else if (y < z)
            axis.Set(0.0f, 1.0f, 0.0f);
        else
            axis.Set(0.0f, 0.0f, 1.0f);
        side = Cross(direction, axis);
    }
    side.Normalize();
    vector3 up = Cross(side, direction);
    m_pParentAlign->m_Matrix.Identity();
    m_pParentAlign->m_Matrix.SetRows(side, up, direction);
    m_pParentAlign->m_Matrix.SetTranslation(actor->CopyOfPosition());
    m_Flags.Clear(Bounces);
    m_pParentAlign->m_LastDirection = direction;
    m_pParentAlign->m_IsFirst = 0;
}

void CParticle::AlignDirection() {
    vector3 direction = CopyOfPosition() - m_pParentAlign->m_LastPosition;
    if (!direction.Normalize()) {
        if (m_pParentAlign->m_IsFirst) {
            m_pParentAlign->m_Matrix.Identity();
            return;
        }
        direction = m_pParentAlign->m_LastDirection;
    }
    vector3 side;
    if (!m_pParentAlign->m_IsFirst) {
        side = Cross(direction, m_pParentAlign->LastUp());
    } else {
        float x = direction.x;
        if (x < 0.0f)
            x = -x;
        float y = direction.y;
        if (y < 0.0f)
            y = -y;
        float z = direction.z;
        if (z < 0.0f)
            z = -z;
        vector3 axis;
        if (x < y && x < z)
            axis.Set(1.0f, 0.0f, 0.0f);
        else if (y < z)
            axis.Set(0.0f, 1.0f, 0.0f);
        else
            axis.Set(0.0f, 0.0f, 1.0f);
        side = Cross(direction, axis);
    }
    if (!side.Normalize()) {
        m_pParentAlign->m_Matrix.Identity();
        return;
    }
    side.Normalize();
    vector3 up = Cross(side, direction);
    m_pParentAlign->m_Matrix.Identity();
    m_pParentAlign->m_Matrix.SetRows(side, up, direction);
    m_pParentAlign->m_Matrix.SetTranslation(CopyOfPosition());
    m_pParentAlign->m_LastDirection = direction;
    m_pParentAlign->m_IsFirst = 0;
}

// Ends the particle when its time is over. Returns 1 if it did.
static inline int CheckLifetime(CParticle* particle, const CPartDef* def) {
    if (particle->Is(CParticle::WaitForChildren) ||
        (!(particle->Is(CParticle::IsParticle) && static_cast<CEmit*>(particle)->m_pEmitDef && def->IsSet(32) && !particle->GetEmittedCount()) &&
         def->IsSet(4) &&
         ((!def->IsSet(2) && particle->m_Age > particle->m_Lifetime) ||
          (def->IsSet(2) && particle->EffectiveTime() > particle->m_Lifetime)))) {
        particle->KillButWaitForChildren();
        return 1;
    }
    return 0;
}

void CParticle::Advance(float time) {
    switch (m_pDef->m_Priority) {
    case 0:
        g_AdvancedPriority0.Add();
        break;
    case 1:
        g_AdvancedPriority1.Add();
        break;
    case 2:
        g_AdvancedPriority2.Add();
        break;
    case 3:
        g_AdvancedPriority3.Add();
        break;
    case 4:
        g_AdvancedPriority4.Add();
        break;
    }
    CPartDef* def = m_pDef;
    bool wasPlaced = Is(IsPlaced);
    m_Flags.Clear(IsReady);
    if (!Is(IsAlive))
        return;
    if (!def->IsSet(0x10000000) && m_pSystem->m_HidesParticles && Is(IsPlaced)) {
        if (def->m_MinDistance != 0.0f || def->m_MaxDistance != 0.0f) {
            vector3 away = CameraPosition() - Base().GetTranslation();
            float distance = away.LengthSquared();
            if (distance < def->m_MinDistance)
                return;
            if (def->m_MaxDistance > 0.0f && distance > def->m_MaxDistance)
                return;
        }
        if (m_pSystem->m_pLevel->m_renderCamera && !m_pDef->IsSet(0x20000)) {
            float radius;
            if (Scale().x > Scale().y)
                radius = Scale().x * 1.4142f;
            else
                radius = Scale().y * 1.4142f;
            radius *= Scale().z;
            if (System()->IsOutside(m_Base.GetTranslation(), radius))
                return;
        }
    }
    m_Flags.Set(IsReady);
    ++m_pSystem->m_Advanced;
    if (def->m_PrevCount)
        ++m_pPrevList->m_Current;
    SetAge(time - m_SpawnTime);
    if (Is(IsPlaced) && CheckLifetime(this, def))
        return;
    m_Flags.Clear(AlphaDone);
    if (!def->IsSet(0x800))
        m_Flags.Clear(ColorDone);
    int changed = 0;
    m_Roll = 0.0f;
    if (def->m_AlignType != 3) {
        if (def->HasNoPhysics()) {
            if (Is(Follow)) {
                changed = 0;
            } else {
                if (*def->m_XFormula || *def->m_YFormula || *def->m_ZFormula || *def->m_XRotFormula || *def->m_YRotFormula ||
                    *def->m_ZRotFormula) {
                    matrix4& base = m_Base;
                    ApplyFormulas(def, base);
                    if (def->IsShared())
                        base.PreMultiply(*m_pSharedMatrix);
                } else {
                    m_Base.Identity();
                }
                changed = 1;
            }
            if (changed && def->IsShared() && !Is(Follow)) {
                SetPosition(m_Base.GetTranslation());
                return;
            }
        } else if (Is(IsPlaced)) {
            if (Is(FollowsParent)) {
                AdvancePhysics(EffectiveTime(), &m_pParent->m_Base, 0);
            } else if (Is(FollowsActor)) {
                CSpawnParticleVars* vars = &static_cast<CEmit*>(this)->m_SpawnVars;
                if (!static_cast<CEmit*>(this)->m_SpawnVars.m_Actor.target_8) {
                    m_Flags.Clear(FollowsActor);
                    AdvancePhysics(EffectiveTime(), 0, 0);
                } else {
                    matrix4 matrix;
                    vector3 position;
                    if (vars->Follow(position, matrix))
                        AdvancePhysics(EffectiveTime(), &matrix, 0);
                    else
                        AdvancePhysics(EffectiveTime(), 0, &position);
                }
            } else {
                AdvancePhysics(EffectiveTime(), 0, 0);
            }
            if (!Is(IsAlive))
                return;
            changed = 1;
        }
    }
    if (def->m_AlignType != 3 && (!def->IsSet(0x1000) || (def->IsSet(0x1000) && !Is(IsPlaced)))) {
        if (Is(FollowsParent))
            AdvanceBaseFollow(changed, m_pParent->m_Base);
        else if (Is(FollowsActor))
            AdvanceBaseFollowActor(changed);
        else
            AdvanceBaseNotFollow(changed);
        if (!def->IsSet(0x1000) && m_Gravity != 0.0f) {
            float age = EffectiveTime();
            if (changed) {
                matrix4& base = m_Base;
                vector3 fall;
                fall.x = 0.0f;
                fall.y = FallDistance(age);
                fall.z = 0.0f;
                base.m[3][0] += fall.x;
                base.m[3][1] += fall.y;
                base.m[3][2] += fall.z;
            } else {
                matrix4& base = m_Base;
                base.Identity();
                changed = 1;
                base.m[3][1] = FallDistance(age);
            }
        }
    }
    if (def->IsSet(0x40000000))
        UpdateScale();
    m_Flags.Clear(IsScaled);
    if (Is(IsPlaced)) {
        if (!def->IsSet(0x1000) || (Is(IsHeld) && def->IsSet(0x1000) && Is(DidPhysics))) {
            if (CollideNonBounce())
                return;
        }
        if (def->m_AlignType == 7) {
            m_pParentAlign->m_LastPosition = CopyOfPosition();
            m_pParentAlign->m_IsReady = 1;
        }
        if (!def->IsShared() && m_pDef->m_PrevCount) {
            unsigned int count = m_pPrevList->m_Matrices.size();
            if (count >= m_pDef->m_PrevCount) {
                for (unsigned int i = 0; i < count - m_pDef->m_PrevCount; ++i)
                    m_pPrevList->m_Matrices.pop_back();
                count = m_pPrevList->m_Matrices.size();
            }
            if (m_pDef->m_PrevCount && m_pPrevList->m_Current % m_pDef->m_PrevStep == 0) {
                if (count == m_pDef->m_PrevCount)
                    m_pPrevList->m_Matrices.pop_back();
                m_pPrevList->m_Matrices.push_front(m_Base);
            }
        }
        m_Flags.Clear(AnimationDone);
        if (!def->IsSet(0x20000) && def->m_PlayType == 2 && !def->IsSet(0x800))
            UpdateAnimation();
    } else {
        if (!def->IsSet(0x800))
            UpdateColor();
        m_Flags.Set(IsPlaced);
    }
    if (def->IsShared() && Is(Follow))
        *m_pSharedMatrix = m_Base;
    m_Float64 = EffectiveTime();
    SetPosition(m_Base.GetTranslation());
    const x_string& swoosh = def->m_SwooshName;
    if (swoosh.length() && !m_pSwoosh && !g_SwooshesDisabled)
        m_pSwoosh = SwooshNew__FP13CSwooshSystemPCcP7vector3PfP7vector3fP6CActor(
            m_pSystem->m_pSwooshes, swoosh.c_str(), &m_Position, &m_Roll, &m_Scale, time, GetActorFromRoot());
    if (m_pDef->m_AlignType == 7)
        AlignDirection();
    if (!wasPlaced) {
        CLinks* links = &def->m_Links;
        if (links->m_Links.size() > 0)
            Trigger__6CLinksFsR6CLevelP9CParticlePCv(links, 39, m_pSystem->m_pLevel, this, 0);
    }
    CSounds* sounds = m_pSounds;
    bool hasSounds = sounds != 0;
    if (hasSounds)
        sounds->Update(Level()->Microphone(0), this);
}

// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
inline void CParticle::ApplyFormulas(CPartDef* def, matrix4& matrix) {
    vector3 position(0.0f, 0.0f, 0.0f);
    radian3f angles(0.0f, 0.0f, 0.0f);
    int moved = 0;
    int rotated = 0;
    if (*def->m_XRotFormula) {
        angles.x = EvaluateFormulaXRot() * 0.017453292f;
        rotated = 1;
    }
    if (*def->m_YRotFormula) {
        angles.y = EvaluateFormulaYRot() * 0.017453292f;
        rotated = 1;
    }
    if (*def->m_ZRotFormula) {
        angles.z = EvaluateFormulaZRot() * 0.017453292f;
        m_Roll = angles.z;
        rotated = 1;
    }
    if (rotated)
        matrix.SetRotation(angles);
    if (*def->m_XFormula) {
        position.x = EvaluateFormulaX();
        moved = 1;
    }
    if (*def->m_YFormula) {
        position.y = EvaluateFormulaY();
        moved = 1;
    }
    if (*def->m_ZFormula) {
        position.z = EvaluateFormulaZ();
        moved = 1;
    }
    if (moved) {
        if (rotated) {
            matrix.Translate(position);
        } else {
            matrix.Identity();
            matrix.SetTranslation(position);
        }
    }
}

inline void CParticle::Remove() { Delete(); }

inline void CParticle::CheckRemove() {}

inline void CParticle::SetEmitIndex(unsigned int index) {
    m_EmitIndex = index;
    unsigned int count = CountSiblings();
    if (count > 1)
        m_EmitFraction = static_cast<float>(m_EmitIndex) / static_cast<float>(count - 1);
    else
        m_EmitFraction = 0.0f;
}

inline void CParticle::AddVelocity(const vector3& velocity) { SetVelocity(Velocity() + velocity); }

inline void CParticle::SetIsAlive(int alive) {
    if (Is(IsAlive)) {
        if (!alive) {
            TellSwooshWeDied();
            m_Flags.Clear(IsAlive);
            CLinks* links = &m_pDef->m_Links;
            if (links->m_Links.size() > 0)
                Trigger__6CLinksFsR6CLevelP9CParticlePCv(links, 22, m_pSystem->m_pLevel, this, 0);
            TellActorWeDied();
            return;
        }
    }
    if (alive)
        m_Flags.Set(IsAlive);
    else
        m_Flags.Clear(IsAlive);
}

inline void CParticle::TellSwooshWeDied() {
    if (m_pSwoosh) {
        SwooshWeDied__FP13CSwooshSystemP7CSwoosh(m_pSystem->m_pSwooshes, m_pSwoosh);
        m_pSwoosh = 0;
    }
}

int CParticle::CollideNonBounce() {
    CLinks* links = &m_pDef->m_Links;
    if (m_pDef->IsSet(0x800000)) {
        CLevel* level = m_pSystem->m_pLevel;
        int isHandled = 0;
        CActor* ignored = GetActorFromRoot();
        CCollision collision;
        vector3 old = CopyOfPosition();
        for (int i = 0; i <= 4; ++i) {
            vector3 move = Base().GetTranslation() - CopyOfPosition();
            if (level->FindClosestBlockingCollisionFromSphere(collision, ignored, 0x8003, CopyOfPosition(), move, m_pDef->m_CollisionRadius * m_Scale.z, 32)) {
                SetPosition(collision.SourcePosition());
                const CCollision* saved = level->m_collision;
                CCollision* hit = &collision;
                level->m_collision = hit;
                m_pSystem->m_CollisionPoint = collision.m_contact.m_normal;
                if (hit->m_target)
                    isHandled = hit->m_target->HitByParticle(this, hit);
                if (isHandled)
                    Trigger__6CLinksFsR6CLevelP9CParticlePCv(links, 1, level, this, hit);
                ignored = hit->m_target;
                level->m_collision = saved;
                if (!Is(IsAlive) || Is(WaitForChildren)) {
                    SetPosition(old);
                    return 1;
                }
            }
        }
        SetPosition(old);
    }
    return 0;
}

void CParticle::KillButWaitForChildren() {
    if (Is(IsParticle) && m_pDef->IsSet(8)) {
        CEmit* emit = static_cast<CEmit*>(this);
        if (GetChildCount() || emit->m_ParticleCount) {
            for (CParticle* child = emit->m_pChildren; child; child = child->m_pNextRoot) {
                if (child->Is(IsParticle))
                    child->KillButWaitForChildren();
            }
            m_Flags.Set(WaitForChildren);
            return;
        }
    }
    SetIsAlive(0);
}

int CParticle::Direction(vector3& direction) {
    int found = 0;
    if (m_pDef->m_AlignType == 7 && m_pParentAlign->m_IsFirst == 0) {
        found = 1;
        vector3 axis;
        m_pParentAlign->m_Matrix.GetAxes(axis, axis, direction);
    } else if (m_pDef->IsSet(0x1000) && !Is(IsHeld)) {
        direction = m_Velocity;
        found = 1;
    }
    if (found && direction.Normalize())
        return 1;
    return 0;
}

int s_TableFullWarnings = 5;
// INFERRED: retail has a zero word here that nothing reads.
int lbl_802A6264 = 0;

// Draws one copy of a particle.
// INFERRED: the name, and that RenderOne only forwards to this function. Retail shows that the body stands before Render: its two strings
// come before the constants of Render, and it calls Rotate2D, Align and CameraPosition, which the compiler expands once it knows them.
// RenderOne itself comes after them.
// Approved exception (see AGENTS.md): the original linker removed the separate copy of this function, which nothing called, but kept its
// constants (0x8026540C). The attribute puts that copy in a section that tools/symfix.py removes after compiling. The game uses the
// expanded copies. A port leaves MATCHING_BUILD undefined and keeps the function.
#ifdef MATCHING_BUILD
#define STRIPPED_BY_LINKER __attribute__((section(".stripped")))
void RenderParticle(CParticle* particle, matrix4& matrix) STRIPPED_BY_LINKER;
#endif
inline void RenderParticle(CParticle* particle, matrix4& matrix) {
    ++particle->m_pSystem->m_Rendered;
    if (particle->m_pDef->IsShared())
        ++particle->m_pSystem->m_RenderedShared;
    if (particle->m_pSystem->m_pRenderTable->IsFull()) {
        ++particle->m_pSystem->m_Overflows;
        if (s_TableFullWarnings-- > 0)
            lbl_80309C00.Print(0, "particle render table fullup, particle not rendered");
        return;
    }
    if (!particle->Is(CParticle::ColorDone))
        particle->UpdateColor();
    if (!particle->Is(CParticle::AlphaDone))
        particle->UpdateAlpha();
    x_color color = particle->m_Color;
    if (color.a == 0)
        return;
    int index;
    CRenderEntry* entry = particle->m_pSystem->m_pRenderTable->NewEntry(index);
    if (!entry)
        return;
    entry->m_pParticle = particle;
    entry->m_Color = color;
    entry->m_Flags |= particle->m_pDef->m_RenderFlags;
    if (particle->m_pDef->IsSet(0x20000)) {
        if (!particle->Is(CParticle::IsScaled)) {
            if (IsNotOne(particle->Scale().x) || IsNotOne(particle->Scale().y) || IsNotOne(particle->Scale().z))
                matrix.PreScale(particle->m_Scale);
            particle->m_Flags.Set(CParticle::IsScaled);
        }
        entry->m_Flags |= 16;
        matrix4& own = entry->m_Matrix;
        if (IsNotOne(particle->Scale().x) || IsNotOne(particle->Scale().y) || IsNotOne(particle->Scale().z))
            own.PreScale(particle->m_Scale);
        particle->Align(own, matrix);
        particle->m_pSystem->m_pRenderTable->m_Models.push_back(index);
        return;
    }
    float scale = particle->Scale().z;
    float nearDistance = particle->m_pDef->m_NearDistance;
    float farDistance = particle->m_pDef->m_FarDistance;
    if (particle->m_pDef->m_NearScale != 1.0f || particle->m_pDef->m_FarScale != 1.0f) {
        float range = farDistance - nearDistance;
        if (range > 0.0f) {
            vector3 away = particle->CameraPosition() - matrix.GetTranslation();
            float distance = x_sqrt(away.x * away.x + away.y * away.y + away.z * away.z);
            if (distance > farDistance)
                distance = farDistance;
            distance -= nearDistance;
            if (distance < 0.0f)
                distance = 0.0f;
            scale *= (particle->m_pDef->m_FarScale - particle->m_pDef->m_NearScale) * distance / range + particle->m_pDef->m_NearScale;
        }
    }
    vector3 size;
    float halfWidth = particle->Scale().x * 0.5f;
    float halfHeight = particle->Scale().y * 0.5f;
    size.x = halfWidth * scale;
    size.y = halfHeight * scale;
    size.z = 0.0f;
    float left, right, top, bottom;
    switch (particle->m_pDef->m_TexAlignType) {
    case 4:
        left = -size.x;
        right = size.x;
        bottom = -size.y;
        top = size.y;
        break;
    case 0:
        left = 0.0f;
        right = size.x * 2.0f;
        bottom = size.y * -2.0f;
        top = 0.0f;
        break;
    case 1:
        left = -size.x;
        right = size.x;
        bottom = size.y * -2.0f;
        top = 0.0f;
        break;
    case 2:
        left = size.x * -2.0f;
        right = 0.0f;
        bottom = size.y * -2.0f;
        top = 0.0f;
        break;
    case 3:
        left = 0.0f;
        right = size.x * 2.0f;
        bottom = -size.y;
        top = size.y;
        break;
    case 5:
        left = size.x * -2.0f;
        right = 0.0f;
        bottom = -size.y;
        top = size.y;
        break;
    case 6:
        left = 0.0f;
        right = size.x * 2.0f;
        bottom = 0.0f;
        top = size.y * 2.0f;
        break;
    case 7:
        left = -size.x;
        right = size.x;
        bottom = 0.0f;
        top = size.y * 2.0f;
        break;
    case 8:
        left = size.x * -2.0f;
        right = 0.0f;
        bottom = 0.0f;
        top = size.y * 2.0f;
        break;
    default:
        left = 0.0f;
        right = 0.0f;
        bottom = 0.0f;
        top = 0.0f;
        break;
    }
    vector2 leftTop, leftBottom, rightTop, rightBottom;
    if (particle->m_Roll < -0.00001f || particle->m_Roll > 0.00001f) {
        float s = 0.0f, c = 0.0f;
        x_sincos(particle->m_Roll, s, c);
        leftTop = particle->Rotate2D(left, top, s, c);
        leftBottom = particle->Rotate2D(left, bottom, s, c);
        if (particle->m_pDef->m_TexAlignType == 4) {
            rightBottom = -leftTop;
            rightTop = -leftBottom;
        } else {
            rightTop = particle->Rotate2D(right, top, s, c);
            rightBottom = particle->Rotate2D(right, bottom, s, c);
        }
    } else {
        leftTop.Set(left, top);
        leftBottom.Set(left, bottom);
        rightTop.Set(right, top);
        rightBottom.Set(right, bottom);
    }
    particle->Align(entry->m_Matrix, matrix);
    entry->m_Corners[0] = leftBottom;
    entry->m_Corners[1] = rightBottom;
    entry->m_Corners[2] = rightTop;
    entry->m_Corners[3] = leftTop;
    if (particle->Texture() < 0 || particle->m_pDef->m_BaseTexture > 100000) {
        _g_Game->LogWarning("Texture index out of range in particle.");
        return;
    }
    particle->m_pSystem->m_pRenderTable->AttachEntry(index, particle->AbsoluteTexture(particle->m_pDef));
}

void CParticle::Render() {
    if (!Is(IsAlive) || !Is(IsPlaced) || m_pDef->IsSet(0x800) || Is(WaitForChildren))
        return;
    if (m_pDef->m_AlignType == 7 && !m_pParentAlign->m_IsReady)
        return;
    if (Is(RenderDisabled))
        return;
    if (!m_pDef->IsSet(0x20000)) {
        float radius;
        if (Scale().x > Scale().y)
            radius = Scale().x * 1.4142f;
        else
            radius = Scale().y * 1.4142f;
        radius *= Scale().z;
        if (System()->IsOutside(m_Base.GetTranslation(), radius))
            return;
    }
    if (!Is(IsReady))
        return;
    if (m_pDef->IsSet(0x10000000) && (m_pDef->m_MinDistance != 0.0f || m_pDef->m_MaxDistance != 0.0f)) {
        vector3 away = m_pSystem->m_Camera.GetTranslation() - Base().GetTranslation();
        float distance = away.LengthSquared();
        if (distance < m_pDef->m_MinDistance)
            return;
        if (m_pDef->m_MaxDistance > 0.0f && distance > m_pDef->m_MaxDistance)
            return;
    }
    if (!m_pDef->IsShared()) {
        RenderOne(m_Base);
        if (m_pDef->m_PrevCount) {
            MatrixIterator it;
            for (it = m_pPrevList->m_Matrices.begin(); it != m_pPrevList->m_Matrices.end(); ++it)
                RenderOne(*it);
        }
    } else {
        m_Flags.Clear(Follow);
        matrix4 base = m_Base;
        vector3 scale = m_Scale;
        unsigned int emitIndex = m_EmitIndex;
        for (unsigned int i = 0; i < m_pDef->m_Count; ++i) {
            SetEmitIndex(i);
            Advance(m_SpawnTime + m_Age);
            RenderOne(m_Base);
        }
        m_Flags.Set(Follow);
        m_Base = base;
        SetPosition(base.GetTranslation());
        SetEmitIndex(emitIndex);
        m_Scale = scale;
    }
}

// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
inline vector2 CParticle::Rotate2D(float x, float y, float s, float c) {
    return vector2(c * x - s * y, c * y + s * x);
}

// Name INFERRED (not recovered): class and method from the PS2 build, argument types are ours.
inline void CParticle::Align(matrix4& result, const matrix4& base) {
    switch (m_pDef->m_AlignType) {
    case 1:
        AlignCamera(result, base);
        break;
    case 2:
        AlignCameraUp(result, base);
        break;
    case 7:
        AlignParent2(result, base);
        break;
    case 4:
        AlignAxis(result, base);
        break;
    case 8:
        AlignWorld(result, base);
        break;
    case 5:
        AlignFlat(result, base);
        break;
    case 6:
        AlignFlatDown(result, base);
        break;
    case 3:
        AlignBase(result, base);
        break;
    case 9:
        AlignParent1(result, base);
        break;
    default:
        AlignDefault(result, base);
        break;
    }
}

// INFERRED: the name and the body. Retail shows only that a second removed function used the constant 1.0 (0x80265424). Same exception as
// RenderParticle.
#ifdef MATCHING_BUILD
bool DiffersFromOne(float value) STRIPPED_BY_LINKER;
#endif
inline bool DiffersFromOne(float value) { return value != 1.0f; }

// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
inline void CParticle::AlignCamera(matrix4& result, const matrix4& base) {
    const vector3& position = base.GetTranslation();
    const matrix4& camera = m_pSystem->m_Camera;
    if (m_pDef->IsSet(0x20000) && (DiffersFromOne(Scale().x) || DiffersFromOne(Scale().y) || DiffersFromOne(Scale().z))) {
        vector3 scale = m_Scale;
        result.m[0][0] = -camera.m[0][0] * scale.x;
        result.m[0][1] = -camera.m[0][1] * scale.x;
        result.m[0][2] = -camera.m[0][2] * scale.x;
        result.m[0][3] = camera.m[0][3];
        result.m[1][0] = camera.m[1][0] * scale.y;
        result.m[1][1] = camera.m[1][1] * scale.y;
        result.m[1][2] = camera.m[1][2] * scale.y;
        result.m[1][3] = camera.m[1][3];
        result.m[2][0] = -camera.m[2][0] * scale.z;
        result.m[2][1] = -camera.m[2][1] * scale.z;
        result.m[2][2] = -camera.m[2][2] * scale.z;
        result.m[2][3] = camera.m[2][3];
        result.SetTranslation(position);
        result.m[3][3] = 1.0f;
    } else {
        result.m[0][0] = -camera.m[0][0];
        result.m[0][1] = -camera.m[0][1];
        result.m[0][2] = -camera.m[0][2];
        result.m[0][3] = camera.m[0][3];
        result.m[1][0] = camera.m[1][0];
        result.m[1][1] = camera.m[1][1];
        result.m[1][2] = camera.m[1][2];
        result.m[1][3] = camera.m[1][3];
        result.m[2][0] = -camera.m[2][0];
        result.m[2][1] = -camera.m[2][1];
        result.m[2][2] = -camera.m[2][2];
        result.m[2][3] = camera.m[2][3];
        result.SetTranslation(position);
        result.m[3][3] = 1.0f;
    }
}

// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
inline void CParticle::AlignCameraUp(matrix4& result, const matrix4& base) {
    result.Identity();
    const vector3& position = base.GetTranslation();
    matrix4 turn = result;
    vector3 forward = CameraPosition() - position;
    forward.Normalize();
    vector3 up(0.0f, 1.0f, 0.0f);
    vector3 upright = up - forward * up.Dot(forward);
    upright.Normalize();
    turn.SetRows(Cross(upright, forward), upright, forward);
    turn.SetTranslation(position);
    result *= turn;
}

// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
inline void CParticle::AlignAxis(matrix4& result, const matrix4& base) {
    const vector3& position = base.GetTranslation();
    vector2 away(CameraPosition().x - position.x, CameraPosition().z - position.z);
    bool isLeft = away.x < 0.0f;
    vector2 axis = isLeft ? vector2(0.0f, -1.0f) : vector2(0.0f, 1.0f);
    float angle = AngleBetween(away, axis);
    if (isLeft)
        RotateY(result, angle + 3.1415927f);
    else
        RotateY(result, angle);
    result.SetTranslation(position);
}

// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
inline void CParticle::AlignFlat(matrix4& result, const matrix4& base) {
    result.SetRotation(radian3f(-1.5707964f, base.GetRotation().y, m_Roll));
    result.SetTranslation(base.GetTranslation());
}

// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
inline void CParticle::AlignFlatDown(matrix4& result, const matrix4& base) {
    result.SetRotation(radian3f(1.5707964f, base.GetRotation().y, m_Roll));
    result.SetTranslation(base.GetTranslation());
}

// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
inline void CParticle::AlignBase(matrix4& result, const matrix4& base) { result = base; }

// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
inline void CParticle::AlignParent1(matrix4& result, const matrix4&) { result = m_pParentAlign->m_Matrix; }

// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
inline void CParticle::AlignParent2(matrix4& result, const matrix4&) { result = m_pParentAlign->m_Matrix; }

// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
inline void CParticle::AlignWorld(matrix4& result, const matrix4& base) {
    result.Identity();
    result.SetTranslation(base.GetTranslation());
}

// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
inline void CParticle::AlignDefault(matrix4& result, const matrix4& base) { result = base; }

// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
inline vector3 CParticle::CameraPosition() const { return m_pSystem->m_Camera.GetTranslation(); }

inline CActor* CParticle::GetActorFromRoot() const {
    if (m_pParent)
        return m_pParent->GetActorFromRoot();
    return 0;
}

inline CLevel* CParticle::Level() const { return m_pSystem->m_pLevel; }

// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
inline void CParticle::RotateZ(matrix4& result, float angle) {
    float s, c;
    result.Identity();
    x_sincos(angle, s, c);
    result.m[0][0] = c;
    result.m[1][0] = -s;
    result.m[0][1] = s;
    result.m[1][1] = c;
}

// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
inline void CParticle::RotateY(matrix4& result, float angle) {
    float s, c;
    result.Identity();
    x_sincos(angle, s, c);
    result.m[0][0] = c;
    result.m[2][0] = s;
    result.m[0][2] = -s;
    result.m[2][2] = c;
}

inline int CParticle::GetTrackingId() const { return static_cast<CEmit*>(GetRoot())->m_SpawnVars.m_TrackingId; }

inline void CParticle::SetTrackingId(int id) { static_cast<CEmit*>(GetRoot())->m_SpawnVars.m_TrackingId = id; }

inline CParticle* CParticle::GetRoot() const {
    CParticle* root = m_pParent;
    if (!root)
        return const_cast<CParticle*>(this);
    while (root->m_pParent)
        root = root->m_pParent;
    return root;
}

// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
inline void CParticle::RenderOne(matrix4& matrix) { RenderParticle(this, matrix); }

inline void CParticle::LoadSound(const void* info, int id) {
    if (!m_pSounds) {
        CSounds* sounds = new CSounds;
        delete m_pSounds;
        m_pSounds = sounds;
    }
    m_pSounds->Load(info, id, 1);
}

inline void CParticle::SetSounds(CSounds* sounds) {
    delete m_pSounds;
    m_pSounds = sounds;
}

// String of the inline functions that wait for a resource.
extern const char lbl_80265398[] = "Blocking on an async load for CRC=%x.\n";
// The first is the zero of g_ZeroVector. No function here reads the others: they belong to functions that the original linker removed.
extern const float lbl_802653C0[13] = {0.0f, 0.0f, -1.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.5f, 0.0f, 1.0f, 0.0f};
