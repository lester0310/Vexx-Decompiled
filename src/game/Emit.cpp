// Vexx (GJXP51) - CEmit: a particle that makes other particles, at a point or spread over a shape
// Range: 0x800870E8 - 0x8008E0C0 (28632 bytes, 48 functions). INFERRED: the file name, from the class.
// Built with -mps-float. Owns .rodata 0x802630D0-0x802633B8, so the constants must stay literals.
#pragma implementation "emit.hpp"
#include "game/emit.hpp"
#include "game/particle_matrix.hpp"

extern "C" {
// Strings of the inline functions in x_debug.hpp, not used in this build
extern const char lbl_802630D0[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_802630FC[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_80263118[] = "Filename not saved in release builds.";

void ParticleTellActorWeDied(CEmit* particle, CActor* actor);
// A static record of CEmit::EmitOne. The original has it inside the function; the compiler would then write its cleanup, __tcf_0_Emit_cpp, at another place.
int SpawnVars_1470[8];    // its memory, without a constructor
int init_1472;       // 1 when it is ready
void atexit(void (*function)());   // registers a function for the end of the game
void __tcf_0_Emit_cpp();
CParticle* Spawn__7CEffectFP15CParticleSystemfiRC7matrix4P9CParticleUiPC18CSpawnParticleVars(
    CEffect* effect, CParticleSystem* system, float time, int hasMatrix, const matrix4& matrix, CParticle* parent, unsigned int index, const CSpawnParticleVars* vars);
}
void ParticleAddToActor(CEmit* particle, CActor* actor);
int x_irand(int low, int high);
float x_pow(float base, float exponent);

// The part of CLevel that is used here. The compiler crashes when CLevel itself is defined behind particle_types.hpp.
struct CLevelView {
    char unknown0[364];
    int m_CullsEmitters;    // 364
};

inline void* operator new(unsigned int, void* place) { return place; }
static inline CSpawnParticleVars& EmitVars() { return *reinterpret_cast<CSpawnParticleVars*>(SpawnVars_1470); }
static inline int HasFlag(const CParticle* particle, unsigned int flag) { return (particle->m_Flags.bits & flag) ? 1 : 0; }
static inline float AbsoluteValue(float x) { return (x < 0.0f) ? -x : x; }
static inline float ClampValue(float value, float low, float high) { return (value <= low) ? low : ((value >= high) ? high : value); }
#define EMIT_MIN(a, b) (((a) < (b)) ? (a) : (b))

static inline void PreRotateX(matrix4& matrix, float angle) {
    if (angle != 0.0f) {
        float s, c;
        x_sincos(angle, s, c);
        matrix4 rot;
        rot.m[0][1] = rot.m[0][2] = rot.m[0][3] =
        rot.m[1][0] = rot.m[1][3] =
        rot.m[2][0] = rot.m[2][3] =
        rot.m[3][0] = rot.m[3][1] = rot.m[3][2] = 0.0f;
        rot.m[0][0] = rot.m[3][3] = 1.0f;
        rot.m[1][1] = c;
        rot.m[2][1] = -s;
        rot.m[1][2] = s;
        rot.m[2][2] = c;
        matrix.PreMultiply(rot);
    }
}
static inline void PreRotateY(matrix4& matrix, float angle) {
    if (angle != 0.0f) {
        float s, c;
        x_sincos(angle, s, c);
        matrix4 rot;
        rot.m[0][1] = rot.m[0][3] = rot.m[1][0] = rot.m[1][2] = rot.m[1][3] =
        rot.m[2][1] = rot.m[2][3] = rot.m[3][0] = rot.m[3][1] = rot.m[3][2] = 0.0f;
        rot.m[1][1] = rot.m[3][3] = 1.0f;
        rot.m[0][0] = c;
        rot.m[2][0] = s;
        rot.m[0][2] = -s;
        rot.m[2][2] = c;
        matrix.PreMultiply(rot);
    }
}
static inline void PreRotateZ(matrix4& matrix, float angle) {
    if (angle != 0.0f) {
        float s, c;
        x_sincos(angle, s, c);
        matrix4 rot;
        rot.m[0][2] = rot.m[0][3] =
        rot.m[1][2] = rot.m[1][3] =
        rot.m[2][0] = rot.m[2][1] = rot.m[2][3] =
        rot.m[3][0] = rot.m[3][1] = rot.m[3][2] = 0.0f;
        rot.m[2][2] = rot.m[3][3] = 1.0f;
        rot.m[0][0] = c;
        rot.m[1][0] = -s;
        rot.m[0][1] = s;
        rot.m[1][1] = c;
        matrix.PreMultiply(rot);
    }
}

// 0x800870E8
void CEmit::Spawn(const CSpawnParticle& spawn) {
    m_Flags.bits |= 1;
    m_pEmitDef = spawn.m_pEmitDef;
    m_pParent = spawn.m_pParent;
    m_SpawnTime = spawn.m_Time;
    m_LastEmitTime = spawn.m_Time;
    m_Interval = spawn.m_Delay;
    if (m_pEmitDef != 0 && m_pEmitDef->m_ShapeType != 0)
        m_pShape = new CEmitShapeData;
    m_ChildCount = 0;
    m_EmittedCount = 0;
    m_ParticleCount = 0;
    m_SpawnVars = spawn.m_Vars;
    if (GetActor() != 0 && spawn.m_pParent == 0)
        ParticleAddToActor(this, GetActor());
    CParticle::Spawn(spawn);
}

// 0x800871F0
void CEmit::UpdateAlphaFadeOut() {
    float value = m_pSystem->m_TimeStep - m_SpawnTime;
    if (m_pDef->IsSet(0x4000) != 0)
        value *= m_pDef->m_TimeScale;
    if (m_pDef->m_FadeOut > 0.0f && m_pDef->IsSet(4) != 0 && m_pDef->m_FadeOut > (m_Lifetime - value)) {
        value = (m_Lifetime - value) / m_pDef->m_FadeOut;
        value = ClampValue(value, 0.0f, 1.0f);
    } else {
        value = 1.0f;
    }
    if (m_pDef->IsSet(0x00400000) != 0) {
        CEmit* parent = m_pParent;
        if (parent != 0) {
            if (parent->m_AlphaFadeOut < 0.0f)
                parent->UpdateAlphaFadeOut();
            value *= parent->m_AlphaFadeOut;
        }
    }
    m_AlphaFadeOut = value;
}

// 0x80087348
void CEmit::Advance(float time) {
    CParticle* dead = 0;
    float radius = m_CullRadius;
    m_AlphaFadeOut = -1.0f;
    if (radius > 0.0f) {
        CParticleSystem* system = m_pSystem;
        if (reinterpret_cast<const CLevelView*>(system->m_pLevel)->m_CullsEmitters != 0) {
            if (system->IsOutside(m_Base.GetTranslation(), radius))
                return;
        }
    }
    CParticle::Advance(time);
    m_Flags.bits |= InTrigger;
    CParticle* child = m_pChildren;
    while (child != 0) {
        if (HasFlag(child, IsAlive))
            child->Advance(time);
        else
            dead = child;
        child = child->m_pNextRoot;
        if (dead != 0) {
            dead->Remove();
            dead = 0;
        }
    }
    if (m_pEmitDef != 0 && HasFlag(this, IsAlive) && !HasFlag(this, WaitForChildren))
        CheckEmit(time);
    m_Flags.bits &= ~InTrigger;
}

static inline int HasBit(unsigned int bits, unsigned int mask) {
    int set = 0;
    if (bits & mask)
        set = 1;
    return set;
}
static inline int FreeParticles(const CParticleSystem* system) {
    int used = (int)system->m_Particles;
    return (int)system->m_MaxParticles - used;
}

// 0x80087610
void CEmit::CheckEmit(float time) {
    if (HasBit(m_EmitFlags, IsFinished)) {
        return;
    }
    if (HasFlag(this, WaitForChildren)) {
        return;
    }
    if (m_pEmitDef->Count() != 0) {
        if ((unsigned int)GetEmittedCount() >= m_pEmitDef->Count()) {
            m_EmitFlags |= IsFinished;
            return;
        }
    }
    if ((m_pEmitDef->Total() != 0 && m_ParticleCount >= m_pEmitDef->Total()) ||
        CameraDistanceAcceptable() == 0 ||
        (m_EmitFlags & IsPaused) != 0 ||
        !HasFlag(this, IsReady)) {
        m_LastEmitTime = time;
        return;
    }

    int numToEmit = 0;
    float elapsed = time - m_LastEmitTime;
    if ((unsigned int)GetEmittedCount() == 0) {
        if (elapsed < m_Interval) {
            return;
        }
        elapsed -= m_Interval;
        numToEmit = 1;
        m_Interval = m_pEmitDef->Interval() + x_frand(-m_pEmitDef->m_IntervalRandom, m_pEmitDef->m_IntervalRandom);
        m_LastEmitTime = time - m_Interval;
    }

    float interval = m_Interval;
    if (interval < 0.00001f) {
        int maxByTotal = (m_pEmitDef->Total() != 0) ? (int)(m_pEmitDef->Total() - m_ParticleCount) : 0x7fffffff;
        int maxByActive = (m_pEmitDef->Count() != 0) ? (int)(m_pEmitDef->Count() - (unsigned int)GetEmittedCount()) : 0x7fffffff;
        numToEmit = EMIT_MIN(maxByTotal, maxByActive);
        if (numToEmit == 0x7fffffff) {
            numToEmit = 0;
        }
        if (m_pEmitDef->IsSet(CEmitDef::RandomInterval) != 0 && m_pEmitDef->m_IntervalRandom != 0.0f) {
            numToEmit = 1;
        }
    } else {
        numToEmit += (int)(elapsed / interval);
        if (m_pEmitDef->Count() != 0) {
            numToEmit = EMIT_MIN(numToEmit, (int)(m_pEmitDef->Count() - (unsigned int)GetEmittedCount()));
        }
        if (m_pEmitDef->Total() != 0) {
            numToEmit = EMIT_MIN(numToEmit, (int)(m_pEmitDef->Total() - m_ParticleCount));
        }
    }

    numToEmit = EMIT_MIN(numToEmit, FreeParticles(m_pSystem));
    if (numToEmit > 0) {
        if (m_pEmitDef->IsSet(CEmitDef::NeverCulled) == 0 && m_pSystem->m_CullsEmitters != 0) {
            int culled;
            if (m_pEmitDef->IsSet(CEmitDef::HasMatrix) != 0) {
                CParticleSystem* sys = m_pSystem;
                culled = sys->IsOutside(
                    m_Base.GetTranslation() + m_pEmitDef->m_Matrix.GetTranslation(),
                    m_pDef->m_CollisionRadius * m_Scale.z);
            } else {
                CParticleSystem* sys = m_pSystem;
                culled = sys->IsOutside(
                    m_Base.GetTranslation(),
                    m_pDef->m_CollisionRadius * m_Scale.z);
            }
            if (culled != 0) {
                m_LastEmitTime = time;
                return;
            }
        }
        EmitSome(numToEmit, interval, time);
        if (m_pEmitDef->IsSet(CEmitDef::RandomInterval) != 0) {
            m_Interval = m_pEmitDef->Interval() + x_frand(-m_pEmitDef->m_IntervalRandom, m_pEmitDef->m_IntervalRandom);
        }
    }

    if (time - m_LastEmitTime > interval) {
        m_LastEmitTime = time - interval;
    }
}

// 0x80087CF8
void CEmit::EmitSome(unsigned int count, float interval, float time) {
    float t = time;
    if (interval != 0.0f) {
        t = m_LastEmitTime;
    }
    for (unsigned int i = 0; i < count; i++) {
        matrix4 mat;
        t += interval;
        if (m_pEmitDef->m_ShapeType == CEmitDef::kNoShape && AbsoluteValue(m_pEmitDef->m_Angle) < 0.0001f) {
            EmitOne(t, 0, mat);
        } else {
            mat.Identity();
            if (AbsoluteValue(m_pEmitDef->m_Angle) >= 0.0001f) {
                SetEmitAngle(mat);
            }
            if (m_pEmitDef->m_ShapeType != 0) {
                int done = GetPosFromShape(mat);
                EmitOne(t, 1, mat);
                if (done != 0) {
                    m_EmitFlags |= IsFinished;
                    break;
                }
            } else {
                EmitOne(t, 1, mat);
            }
        }
    }
    m_LastEmitTime = t;
}

// 0x80087EDC
int CEmit::GetPosFromShape(matrix4& matrix) {
    int isDone = 0;
    switch (m_pEmitDef->m_ShapeType) {
    case CEmitDef::kNoShape: break;
    case CEmitDef::kLine: ShapeLine(matrix); break;
    case CEmitDef::kRect: ShapeRect(matrix); break;
    case CEmitDef::kRectEdge: ShapeRectEdge(matrix); break;
    case CEmitDef::kCircle: ShapeCircle(matrix); break;
    case CEmitDef::kCylinder:
    case CEmitDef::kCylinderSide: ShapeCylinder(matrix); break;
    case CEmitDef::kCone:
    case CEmitDef::kConeSide: ShapeCone(matrix); break;
    case CEmitDef::kConic:
    case CEmitDef::kConicSide: ShapeConic(matrix); break;
    case CEmitDef::kPyramid:
    case CEmitDef::kPyramidSide: ShapePyramid(matrix); break;
    case CEmitDef::kEnagon:
    case CEmitDef::kEnagonSide: ShapeEnagon(matrix); break;
    case CEmitDef::kBox: ShapeBox(matrix); break;
    case CEmitDef::kBoxEdge: ShapeBoxEdge(matrix); break;
    case CEmitDef::kSphere: isDone = ShapeSphere(matrix); break;
    case CEmitDef::kSphereEdge: isDone = ShapeSphereEdge(matrix); break;
    case CEmitDef::kTri: ShapeTri(matrix); break;
    case CEmitDef::kTriCenter: ShapeTriCenter(matrix); break;
    case CEmitDef::kTriEdge: ShapeTriEdge(matrix); break;
    }
    return isDone;
}

// 0x80088038
void CEmit::SetEmitAngle(matrix4& matrix) {
    float angleZ = x_frand(-m_pEmitDef->m_Angle, m_pEmitDef->m_Angle);
    float pi = 3.1415927f;
    float angleY = x_frand(-pi, pi);
    PreRotateZ(matrix, angleZ);
    PreRotateY(matrix, angleY);
}

// 0x80088288
int CEmit::EmitOne(float time, int hasMatrix, const matrix4& matrix) {
    if (init_1472 == 0) {
        new (SpawnVars_1470) CSpawnParticleVars;
        init_1472 = 1;
        atexit(__tcf_0_Emit_cpp);
    }

    if (m_pEmitDef->m_Chance > 0.0f) {
        if (x_frand(0.0f, 1.0f) > m_pEmitDef->m_Chance)
            return 1;
    }

    matrix4 place;
    int hasPlace = 0;
    if (m_pEmitDef->IsSet(CEmitDef::HasMatrix) != 0) {
        if (hasMatrix != 0)
            place = Product(m_pEmitDef->m_Matrix, matrix);
        else
            place = m_pEmitDef->m_Matrix;
        hasPlace = 1;
    } else if (hasMatrix != 0) {
        place = matrix;
        hasPlace = 1;
    }

    EmitVars().m_GameSpecificData = m_GameSpecificData;
    CParticle* particle = Spawn__7CEffectFP15CParticleSystemfiRC7matrix4P9CParticleUiPC18CSpawnParticleVars(
        m_pEmitDef->m_pEffect, m_pSystem, time, hasPlace, place, this, GetEmittedCount(), &EmitVars());
    if (particle == 0)
        return 0;

    particle->m_Flags.bits |= HasParent;
    if (HasFlag(this, RenderDisabled)) {
        if (HasFlag(particle, IsParticle))
            static_cast<CEmit*>(particle)->SetRenderDisabled(1);
        else
            particle->SetRenderDisabled(1);
    }

    m_ParticleCount++;
    m_EmittedCount = GetEmittedCount() + 1;
    return 1;
}

// 0x800886C0
int CEmit::CameraDistanceAcceptable() {
    const matrix4& camera = m_pSystem->m_Camera;
    const matrix4& base = m_Base;
    float minimum = m_pEmitDef->m_MinDistance;
    float maximum = m_pEmitDef->m_MaxDistance;
    float ax = camera.m[3][0], ay = camera.m[3][1], az = camera.m[3][2];
    float bx = base.m[3][0], by = base.m[3][1], bz = base.m[3][2];
    float distance = (vector3(ax, ay, az) - vector3(bx, by, bz)).LengthSquared();
    if (distance < minimum)
        return 0;
    if (m_pEmitDef->m_MaxDistance != -1.0f && maximum < distance)
        return 0;
    return 1;
}

// 0x80088778
void CEmit::ShapeLine(matrix4& matrix) {
    float x;
    CEmitShapeData* data = m_pShape;
    unsigned int count = GetEmittedCount();
    unsigned int numPts = m_pEmitDef->m_Points;
    int isRandom = m_pEmitDef->IsSet(CEmitDef::RandomPoint);
    CEmitDef* def = m_pEmitDef;

    if (numPts == 0) {
        x = x_frand(0.0f, 1.0f) * def->m_Size.x;
    } else {
        if (count == 0) {
            data->m_Spacing = def->m_Size.x;
            if (numPts > 1) {
                data->m_Spacing /= (float)(numPts - 1);
            }
            data->m_Point = 0;
            data->m_X = 0.0f;
        }
        if (isRandom != 0) {
            x = data->m_Spacing * (float)(x_rand() % numPts);
        } else {
            if (data->m_Point >= numPts) {
                data->m_Point = 0;
                data->m_X = 0.0f;
            }
            x = data->m_X;
            data->m_Point++;
            data->m_X += data->m_Spacing;
        }
    }
    matrix.SetTranslation(vector3(x, 0.0f, 0.0f));
}

// 0x800888F8
void CEmit::ShapeRect(matrix4& matrix) {
    float x, z;
    CEmitShapeData* data = m_pShape;
    unsigned int count = GetEmittedCount();
    unsigned int numPts = m_pEmitDef->m_Points;
    int isRandom = m_pEmitDef->IsSet(CEmitDef::RandomPoint);
    CEmitDef* def = m_pEmitDef;
    const vector3& size = def->m_Size;

    if (numPts == 0) {
        x = x_frand(-0.5f, 0.5f) * size.x;
        z = x_frand(-0.5f, 0.5f) * size.z;
    } else {
        if (count == 0) {
            data->m_Spacing = x_sqrt((size.x * size.z) / (float)numPts);
            data->m_Column = 0;
            data->m_Row = 0;
            data->m_Columns = (unsigned int)(size.x / data->m_Spacing);
            data->m_Rows = (unsigned int)(size.z / data->m_Spacing);
            data->m_X = -(size.x * 0.5f);
            data->m_Z = -(size.z * 0.5f);
            float stepX = size.x;
            if (data->m_Columns != 1) {
                stepX /= (float)(data->m_Columns - 1);
            }
            data->m_StepX = stepX;
            float stepZ = size.z;
            if (data->m_Rows != 1) {
                stepZ /= (float)(data->m_Rows - 1);
            }
            data->m_StepY = stepZ;
            data->m_Point = 0;
        }
        if (isRandom != 0) {
            x = data->m_X + data->m_StepX * (float)(x_rand() % data->m_Columns);
            z = data->m_Z + data->m_StepY * (float)(x_rand() % data->m_Columns);
        } else {
            if (data->m_Point >= numPts) {
                data->m_Point = 0;
                data->m_Column = 0;
                data->m_Row = 0;
                data->m_X = -(size.x * 0.5f);
                data->m_Z = -(size.z * 0.5f);
            }
            x = data->m_X;
            z = data->m_Z;
            data->m_Column++;
            data->m_Point++;
            if (data->m_Column < data->m_Columns) {
                data->m_X += data->m_StepX;
            } else {
                data->m_Column = 0;
                data->m_X = -(size.x * 0.5f);
                data->m_Row++;
                if (data->m_Row < data->m_Rows) {
                    data->m_Z += data->m_StepY;
                }
            }
        }
    }
    matrix.SetTranslation(vector3(x, 0.0f, z));
}

// 0x80088C90
void CEmit::ShapeRectEdge(matrix4& matrix) {
    float x, z;
    vector3 pos;
    CEmitShapeData* data = m_pShape;
    unsigned int count = GetEmittedCount();
    unsigned int numPts = m_pEmitDef->m_Points;
    int isRandom = m_pEmitDef->IsSet(CEmitDef::RandomPoint);
    CEmitDef* def = m_pEmitDef;
    const vector3& size = def->m_Size;

    if (numPts == 0) {
        int side = x_irand(0, 1);
        if (size.x > x_frand(0.0f, size.x + size.z)) {
            x = x_frand(-0.5f, 0.5f) * size.x;
            z = size.z * 0.5f;
            if (side == 0) {
                z = -z;
            }
        } else {
            x = size.x * 0.5f;
            if (side == 0) {
                x = -x;
            }
            z = x_frand(-0.5f, 0.5f) * size.z;
        }
    } else {
        if (count == 0) {
            data->m_Y = (size.x + size.z) * 2.0f;
            data->m_Spacing = data->m_Y / (float)numPts;
            data->m_Along = 0.0f;
            data->m_X = -(size.x * 0.5f);
            data->m_Z = -(size.z * 0.5f);
            data->m_Point = 0;
        }
        if (isRandom != 0) {
            data->m_Along = (float)(x_rand() % numPts) * data->m_Spacing;
        } else if (data->m_Point >= numPts) {
            data->m_Point = 0;
            data->m_Along = 0.0f;
        }
        if (data->m_Along < size.x) {
            x = data->m_Along;
            z = 0.0f;
        } else if (data->m_Along < size.x + size.z) {
            x = size.x;
            z = data->m_Along - size.x;
        } else if (data->m_Along < size.x + size.z + size.x) {
            x = (size.x + size.z + size.x) - data->m_Along;
            z = size.z;
        } else {
            z = data->m_Y - data->m_Along;
            x = 0.0f;
        }
        float nextT = data->m_Along + data->m_Spacing;
        data->m_Point++;
        data->m_Along = nextT;
        z += data->m_Z;
        x += data->m_X;
    }

    if (m_pEmitDef->IsSet(CEmitDef::AlignToShape) != 0) {
        float yaw = x_atan2(x - size.x * 0.5f, z - size.z * 0.5f);
        PreRotateX(matrix, 1.5707964f);
        PreRotateY(matrix, yaw);
    }
    pos.Set(x, 0.0f, z);
    matrix.SetTranslation(pos);
}

// 0x80089168
void CEmit::ShapeCircle(matrix4& matrix) {
    float theta, r;
    CEmitShapeData* data = m_pShape;
    unsigned int count = GetEmittedCount();
    unsigned int numPts = m_pEmitDef->m_Points;
    int isRandom = m_pEmitDef->IsSet(CEmitDef::RandomPoint);
    CEmitDef* def = m_pEmitDef;
    const vector3& size = def->m_Size;
    float outerR = size.x;
    float innerR = size.z;
    float arcAngle = size.y;

    if (numPts == 0) {
        float halfArc = arcAngle * 0.5f;
        theta = x_frand(-halfArc, halfArc);
        float u = x_frand(0.0f, 1.0f);
        r = (outerR - innerR) * (1.0f - u * u) + innerR;
    } else {
        if (count == 0) {
            float sumR = outerR + innerR;
            r = outerR - innerR;
            data->m_Spacing = x_sqrt((sumR * r * (arcAngle * 0.5f)) / (float)numPts);
            data->m_Point = 0;
            if (AbsoluteValue(data->m_Spacing) < 0.0001f) {
                data->m_Spacing = 0.0001f;
            }
            data->m_Rings = (unsigned int)((r / data->m_Spacing) + 0.5f);
            data->m_Rings = (data->m_Rings != 0) ? data->m_Rings : 1u;
            data->m_PointCount = numPts / data->m_Rings;
            data->m_PointCount = (data->m_PointCount != 0) ? data->m_PointCount : 1u;
            data->m_Angle = -1.5707964f;
            data->m_Index = 0;
            data->m_Radius = outerR;
            data->m_StepX = arcAngle / (float)data->m_PointCount;
        }
        if (isRandom != 0) {
            theta = data->m_StepX * (float)(x_rand() % data->m_PointCount);
            r = outerR - data->m_Spacing * (float)(x_rand() % data->m_Rings);
        } else {
            if (data->m_Index >= numPts) {
                data->m_Radius = outerR;
                data->m_Index = 0;
                data->m_Angle = -1.5707964f;
                data->m_Point = 0;
            }
            data->m_Index++;
            theta = data->m_Angle;
            r = data->m_Radius;
            if (data->m_Point < data->m_PointCount - 1) {
                data->m_Point++;
                data->m_Angle += data->m_StepX;
            } else {
                data->m_Angle = -1.5707964f;
                data->m_Point = 0;
                data->m_Radius -= data->m_Spacing;
            }
        }
    }

    if (m_pEmitDef->IsSet(CEmitDef::AlignToShape) != 0) {
        PreRotateZ(matrix, -1.5707964f);
        matrix.SetTranslation(vector3(r, 0.0f, 0.0f));
        PreRotateY(matrix, theta);
    } else {
        float s, c;
        x_sincos(theta, s, c);
        matrix.SetTranslation(vector3(r * c, 0.0f, r * s));
    }
}

// 0x800896E0
void CEmit::ShapeCylinder(matrix4& matrix) {
    float r, theta, y;
    CEmitShapeData* data = m_pShape;
    unsigned int count = GetEmittedCount();
    unsigned int numPts = m_pEmitDef->m_Points;
    m_pEmitDef->IsSet(CEmitDef::RandomPoint);
    CEmitDef* def = m_pEmitDef;
    const vector3& size = def->m_Size;
    float radius = size.x;
    float arc = size.y;
    float height = size.z;

    if (numPts == 0) {
        y = height * x_frand(0.0f, 1.0f);
        float halfArc = arc * 0.5f;
        theta = x_frand(-halfArc, halfArc);
        r = radius;
        if (m_pEmitDef->m_ShapeType == CEmitDef::kCylinder) {
            float u = x_frand(0.0f, 1.0f);
            r = r * (1.0f - u * u);
        }
    } else {
        if (count == 0) {
            if (def->m_ShapeType == CEmitDef::kCylinder) {
                data->m_Spacing = x_pow((radius * radius * height * arc * 0.5f) / (float)numPts, 1.0f / 3.0f);
                data->m_PointCount = (unsigned int)((arc * (radius * 0.5f)) / data->m_Spacing + 0.5f);
            } else {
                data->m_Spacing = x_sqrt((radius * height * arc) / (float)numPts);
                data->m_PointCount = (unsigned int)((arc * radius) / data->m_Spacing + 0.5f);
            }
            data->m_PointCount = (data->m_PointCount != 0) ? data->m_PointCount : 1u;
            data->m_Layers = (unsigned int)((height / data->m_Spacing) + 0.5f);
            data->m_Layers = (data->m_Layers >= 2u) ? data->m_Layers : 2u;
            data->m_Rings = numPts / (data->m_PointCount * data->m_Layers);
            data->m_Rings = (data->m_Rings != 0) ? data->m_Rings : 1u;
            data->m_StepX = arc / (float)data->m_PointCount;
            data->m_StepY = height / (float)(data->m_Layers - 1);
            data->m_StepRadius = radius / (float)data->m_Rings;
            data->m_Point = 0;
            data->m_Layer = 0;
            data->m_Angle = -1.5707964f;
            data->m_Y = 0.0f;
            data->m_Radius = radius;
        }
        if ((count % numPts) == 0) {
            data->m_Point = 0;
            data->m_Layer = 0;
            data->m_Angle = -1.5707964f;
            data->m_Radius = radius;
            data->m_Y = 0.0f;
        }
        theta = data->m_Angle;
        r = data->m_Radius;
        y = data->m_Y;
        if (data->m_Point < data->m_PointCount - 1) {
            data->m_Point++;
            data->m_Angle += data->m_StepX;
        } else {
            data->m_Angle = -1.5707964f;
            data->m_Point = 0;
            data->m_Layer++;
            if (data->m_Layer < data->m_Layers) {
                data->m_Y += data->m_StepY;
            } else {
                data->m_Layer = 0;
                data->m_Y = 0.0f;
                if (m_pEmitDef->m_ShapeType == CEmitDef::kCylinder) {
                    data->m_Radius -= data->m_StepRadius;
                }
            }
        }
    }

    if (m_pEmitDef->IsSet(CEmitDef::AlignToShape) != 0) {
        PreRotateZ(matrix, -1.5707964f);
        matrix.SetTranslation(vector3(r, y, 0.0f));
        PreRotateY(matrix, theta);
    } else {
        float s, c;
        x_sincos(theta, s, c);
        matrix.SetTranslation(vector3(r * c, y, r * s));
    }
}

// 0x80089D4C
void CEmit::ShapeCone(matrix4& matrix) {
    float theta, r, y;
    CEmitShapeData* data = m_pShape;
    unsigned int count = GetEmittedCount();
    unsigned int numPts = m_pEmitDef->m_Points;
    m_pEmitDef->IsSet(CEmitDef::RandomPoint);
    CEmitDef* def = m_pEmitDef;
    const CShapeSize& size = def->m_Size;
    float baseR = size.x;
    float arc = size.y;
    float height = size.z;

    if (numPts == 0) {
        float u = x_frand(0.0f, 1.0f);
        y = height * (u * u);
        float halfArc = arc * 0.5f;
        theta = x_frand(-halfArc, halfArc);
        float rAtY = baseR * (1.0f - (y / height));
        if (m_pEmitDef->m_ShapeType == CEmitDef::kCone) {
            float v = x_frand(0.0f, 1.0f);
            r = rAtY * (1.0f - v * v);
        } else {
            r = rAtY;
        }
    } else {
        if (count == 0) {
            if (def->m_ShapeType == CEmitDef::kCone) {
                data->m_Spacing = x_pow((baseR * baseR * (1.0f / 3.0f) * height * arc * 0.5f) / (float)numPts, 1.0f / 3.0f);
                data->m_Rings = (unsigned int)((baseR * 0.5f) / data->m_Spacing);
            } else {
                float slant = x_sqrt(baseR * baseR + height * height);
                data->m_Spacing = x_sqrt((baseR * slant * (arc * 0.5f)) / (float)numPts);
                data->m_Rings = 1;
            }
            data->m_Rings = (data->m_Rings != 0) ? data->m_Rings : 1u;
            data->m_Layers = (unsigned int)(height / data->m_Spacing);
            data->m_Layers = (data->m_Layers >= 2u) ? data->m_Layers : 2u;
            data->m_PointCount = numPts / (data->m_Rings * data->m_Layers);
            data->m_PointCount = (data->m_PointCount != 0) ? data->m_PointCount : 1u;
            data->m_StepX = arc / (float)data->m_PointCount;
            data->m_StepY = height / (float)(data->m_Layers - 1);
            data->m_StepRadius = baseR / (float)data->m_Rings;
        }
        if ((count % numPts) == 0) {
            data->m_Point = 0;
            data->m_Layer = 0;
            data->m_Angle = -1.5707964f;
            data->m_Y = 0.0f;
            data->m_Radius = baseR;
            data->m_BaseRadius = baseR;
        }
        theta = data->m_Angle;
        r = data->m_Radius;
        y = data->m_Y;
        if (data->m_Point < data->m_PointCount - 1) {
            data->m_Point++;
            data->m_Angle += data->m_StepX;
        } else {
            data->m_Angle = -1.5707964f;
            data->m_Point = 0;
            data->m_Layer++;
            if (data->m_Layer < data->m_Layers) {
                data->m_Y += data->m_StepY;
            } else {
                data->m_Layer = 0;
                data->m_Y = 0.0f;
                if (m_pEmitDef->m_ShapeType == CEmitDef::kCone) {
                    data->m_BaseRadius -= data->m_StepRadius;
                }
            }
            data->m_Radius = data->m_BaseRadius * (1.0f - (data->m_Y / height));
        }
    }

    if (m_pEmitDef->IsSet(CEmitDef::AlignToShape) != 0) {
        PreRotateZ(matrix, -x_atan2(height, baseR));
        matrix.SetTranslation(vector3(r, y, 0.0f));
        PreRotateY(matrix, theta);
    } else {
        float s, c;
        x_sincos(theta, s, c);
        matrix.SetTranslation(vector3(r * c, y, r * s));
    }
}

// 0x8008A3C8
void CEmit::ShapeConic(matrix4& matrix) {
    const CShapeSize& size = m_pEmitDef->m_Size;
    float bottomR = size.x;
    float topR = size.w;
    float height = size.z;
    float arcAngle = size.y;
    float ratio;
    int flipped;

    if (topR <= bottomR) {
        ratio = topR / bottomR;
        flipped = 0;
    } else {
        ratio = bottomR / topR;
        flipped = 1;
    }

    float t = x_pow(x_frand(0.0f, 1.0f), 2.0f - ratio);
    if (flipped != 0) {
        t = 1.0f - t;
    }

    float y = height * t;
    float halfArc = arcAngle * 0.5f;
    float theta = x_frand(-halfArc, halfArc);
    float rAtY = bottomR - (y / height) * (bottomR - topR);
    float r;
    if (m_pEmitDef->m_ShapeType == CEmitDef::kConic) {
        float u = x_frand(0.0f, 1.0f);
        r = rAtY * (1.0f - u * u);
    } else {
        r = rAtY;
    }

    if (m_pEmitDef->IsSet(CEmitDef::AlignToShape) != 0) {
        PreRotateZ(matrix, -x_atan2(height, bottomR - topR));
        matrix.SetTranslation(vector3(r, y, 0.0f));
        PreRotateY(matrix, theta);
    } else {
        float s, c;
        x_sincos(theta, s, c);
        matrix.SetTranslation(vector3(r * c, y, r * s));
    }
}

// 0x8008A764
void CEmit::ShapePyramid(matrix4& matrix) {
    const CShapeSize& size = m_pEmitDef->m_Size;
    float baseR = size.x;
    float arc = size.y;
    float height = size.z;
    unsigned int numSides = (unsigned int)size.w;

    unsigned int side = (unsigned int)x_irand(0, numSides - 1);
    float u = x_frand(0.0f, 1.0f);
    float y = height * (u * u);
    float sectorAngle = arc / (float)numSides;
    float rAtY = baseR * (1.0f - (y / height));
    vector3 pos;
    float p0x, x1, z1;

    if (m_pEmitDef->m_ShapeType == CEmitDef::kPyramid) {
        float s, c;
        x_sincos(sectorAngle, s, c);
        p0x = rAtY;
        x1 = p0x * c;
        z1 = p0x * s;
        float a = x_frand(0.0f, 1.0f);
        float b = x_frand(0.0f, 1.0f);
        if (a + b > 1.0f) {
            a = 1.0f - a;
            b = 1.0f - b;
        }
        pos.Set(p0x * a + x1 * b, y, z1 * b);
    } else {
        float s, c;
        p0x = rAtY;
        x_sincos(sectorAngle, s, c);
        float z0 = 0.0f;
        x1 = p0x * c;
        z1 = p0x * s;
        float t = x_frand(0.0f, 1.0f);
        pos.Set(p0x + t * (x1 - p0x), y, z0 + t * (z1 - z0));
    }

    if (m_pEmitDef->IsSet(CEmitDef::AlignToShape) != 0) {
        if (m_pEmitDef->m_ShapeType == CEmitDef::kPyramid) {
            PreRotateZ(matrix, -x_frand(0.0f, 3.1415927f));
            PreRotateY(matrix, -x_atan2(pos.z, pos.x));
        } else {
            PreRotateZ(matrix, -x_frand(0.0f, 1.5707964f));
            PreRotateY(matrix, -x_atan2(pos.z, pos.x));
        }
    }

    matrix.SetTranslation(pos);
    PreRotateY(matrix, (float)side * sectorAngle);
}

// 0x8008AE88
void CEmit::ShapeEnagon(matrix4& matrix) {
    const CShapeSize& size = m_pEmitDef->m_Size;
    float radius = size.x;
    float arc = size.y;
    float height = size.z;
    unsigned int numSides = (unsigned int)size.w;

    unsigned int side = (unsigned int)x_irand(0, numSides - 1);
    float y = x_frand(0.0f, height);
    float sectorAngle = arc / (float)numSides;
    vector3 pos;
    float p0x, x1, z1;

    if (m_pEmitDef->m_ShapeType == CEmitDef::kEnagon) {
        float s, c;
        x_sincos(sectorAngle, s, c);
        p0x = radius;
        x1 = p0x * c;
        z1 = p0x * s;
        float a = x_frand(0.0f, 1.0f);
        float b = x_frand(0.0f, 1.0f);
        if (a + b > 1.0f) {
            a = 1.0f - a;
            b = 1.0f - b;
        }
        pos.Set(p0x * a + x1 * b, y, z1 * b);
    } else {
        float s, c;
        p0x = radius;
        x_sincos(sectorAngle, s, c);
        float z0 = 0.0f;
        x1 = p0x * c;
        z1 = p0x * s;
        float t = x_frand(0.0f, 1.0f);
        pos.Set(p0x + t * (x1 - p0x), y, z0 + t * (z1 - z0));
    }

    if (m_pEmitDef->IsSet(CEmitDef::AlignToShape) != 0) {
        if (m_pEmitDef->m_ShapeType == CEmitDef::kEnagon) {
            PreRotateZ(matrix, -1.5707964f);
            PreRotateY(matrix, -x_atan2(pos.z, pos.x));
        } else {
            PreRotateZ(matrix, -1.5707964f);
            PreRotateY(matrix, -x_atan2(pos.z, pos.x));
        }
    }

    matrix.SetTranslation(pos);
    PreRotateY(matrix, (float)side * sectorAngle);
}

// 0x8008B570
void CEmit::ShapeBox(matrix4& matrix) {
    float x, y, z;
    CEmitShapeData* data = m_pShape;
    unsigned int count = GetEmittedCount();
    unsigned int numPts = m_pEmitDef->m_Points;
    int isRandom = m_pEmitDef->IsSet(CEmitDef::RandomPoint);
    CEmitDef* def = m_pEmitDef;
    const vector3& size = def->m_Size;

    if (numPts == 0) {
        x = x_frand(-0.5f, 0.5f) * size.x;
        y = x_frand(-0.5f, 0.5f) * size.y;
        z = x_frand(-0.5f, 0.5f) * size.z;
    } else {
        if (count == 0) {
            data->m_Spacing = x_pow((size.x * size.y * size.z) / (float)numPts, 1.0f / 3.0f);
            data->m_Columns = (unsigned int)(size.x / data->m_Spacing);
            data->m_Columns = (data->m_Columns >= 2u) ? data->m_Columns : 2u;
            data->m_Rows = (unsigned int)(size.z / data->m_Spacing);
            data->m_Layers = (unsigned int)(size.y / data->m_Spacing);
            data->m_X = -(size.x * 0.5f);
            data->m_Z = -(size.z * 0.5f);
            data->m_StepX = size.x / (float)(data->m_Columns - 1);
        }
        if (isRandom != 0) {
            x = (float)(x_rand() % data->m_Columns) * data->m_StepX + data->m_X;
            y = -(size.y * 0.5f) + (float)(x_rand() % data->m_Layers) * data->m_StepX;
            z = (float)(x_rand() % data->m_Rows) * data->m_StepX + data->m_Z;
        } else {
            if ((count % numPts) == 0) {
                data->m_Column = 0;
                data->m_Layer = 0;
                data->m_Row = 0;
                data->m_X = -(size.x * 0.5f);
                data->m_Y = -(size.y * 0.5f);
                data->m_Z = -(size.z * 0.5f);
            }
            x = data->m_X;
            y = data->m_Y;
            z = data->m_Z;
            data->m_Column++;
            if (data->m_Column < data->m_Columns) {
                data->m_X += data->m_StepX;
            } else {
                data->m_Column = 0;
                data->m_X = -(size.x * 0.5f);
                data->m_Row++;
                if (data->m_Row < data->m_Rows) {
                    data->m_Z += data->m_StepX;
                } else {
                    data->m_Row = 0;
                    data->m_Z = -(size.z * 0.5f);
                    data->m_Layer++;
                    if (data->m_Layer < data->m_Layers) {
                        data->m_Y += data->m_StepX;
                    }
                }
            }
        }
    }

    vector3 pos(x, y, z);
    if (m_pEmitDef->IsSet(CEmitDef::AlignToShape) != 0) {
        PreRotateX(matrix, x_frand(0.0f, 6.2831855f));
        PreRotateY(matrix, x_frand(0.0f, 3.1415927f));
    }
    matrix.SetTranslation(pos);
}

// 0x8008BBE0
void CEmit::ShapeBoxEdge(matrix4& matrix) {
    CEmitShapeData* data = m_pShape;
    unsigned int count = GetEmittedCount();
    unsigned int numPts = m_pEmitDef->m_Points;
    m_pEmitDef->IsSet(CEmitDef::RandomPoint);
    CEmitDef* def = m_pEmitDef;
    const vector3& size = def->m_Size;
    float x = 0.0f;
    float y = 0.0f;
    float z = 0.0f;

    if (numPts == 0) {
        int face = x_rand() % 3;
        if (face == 0) {
            x = x_frand(-0.5f, 0.5f) * size.x;
            y = x_frand(-0.5f, 0.5f) * size.y;
            if (x_irand(0, 1) != 0) {
                z = size.z * 0.5f;
            } else {
                z = -(size.z * 0.5f);
            }
        } else if (face == 1) {
            x = x_frand(-0.5f, 0.5f) * size.x;
            if (x_irand(0, 1) != 0) {
                y = size.y * 0.5f;
            } else {
                y = -(size.y * 0.5f);
            }
            z = x_frand(-0.5f, 0.5f) * size.z;
        } else {
            if (x_irand(0, 1) != 0) {
                x = size.x * 0.5f;
            } else {
                x = -(size.x * 0.5f);
            }
            y = x_frand(-0.5f, 0.5f) * size.y;
            z = x_frand(-0.5f, 0.5f) * size.z;
        }
    } else {
        if (count == 0) {
            float area = (size.z * (size.x + size.y) + size.x * size.y) * 2.0f;
            data->m_Spacing = x_sqrt(area / (float)numPts);
            data->m_Columns = (unsigned int)(size.x / data->m_Spacing);
            data->m_Columns = (data->m_Columns >= 2u) ? data->m_Columns : 2u;
            data->m_Rows = (unsigned int)(size.z / data->m_Spacing);
            data->m_Rows = (data->m_Rows >= 2u) ? data->m_Rows : 2u;
            data->m_Layers = 2;
            data->m_StepX = size.x / (float)(data->m_Columns - 1);
        }
        if ((count % numPts) == 0) {
            data->m_Column = 0;
            data->m_Layer = 0;
            data->m_Row = 0;
            data->m_X = -(size.x * 0.5f);
            data->m_Z = -(size.z * 0.5f);
            data->m_Y = -(size.y * 0.5f);
            data->m_Index = 0;
        }
        switch (data->m_Index) {
            case 0:
                x = data->m_X;
                y = data->m_Y;
                z = data->m_Z;
                break;
            case 1:
                x = data->m_Y;
                y = data->m_X;
                z = data->m_Z;
                break;
            case 2:
                x = data->m_X;
                y = data->m_Z;
                z = data->m_Y;
                break;
        }
        data->m_Column++;
        if (data->m_Column < data->m_Columns) {
            data->m_X += data->m_StepX;
        } else {
            data->m_Column = 0;
            data->m_X = -(size.x * 0.5f);
            data->m_Row++;
            if (data->m_Row < data->m_Rows) {
                data->m_Z += data->m_StepX;
            } else {
                data->m_Row = 0;
                data->m_Z = -(size.z * 0.5f);
                data->m_Layer++;
                if (data->m_Layer == 2) {
                    data->m_Layer = 0;
                    data->m_Y = -(size.y * 0.5f);
                    data->m_Index++;
                    if (data->m_Index == 1) {
                        data->m_Columns = (unsigned int)(size.y / data->m_Spacing);
                        data->m_Columns = (data->m_Columns >= 2u) ? data->m_Columns : 2u;
                        data->m_Rows = (unsigned int)(size.z / data->m_Spacing);
                        data->m_Rows = (data->m_Rows >= 2u) ? data->m_Rows : 2u;
                    } else {
                        data->m_Columns = (unsigned int)(size.x / data->m_Spacing);
                        data->m_Columns = (data->m_Columns >= 2u) ? data->m_Columns : 2u;
                        data->m_Rows = (unsigned int)(size.y / data->m_Spacing);
                        data->m_Rows = (data->m_Rows >= 2u) ? data->m_Rows : 2u;
                    }
                } else {
                    switch (data->m_Index) {
                        case 0: data->m_Y = size.y * 0.5f; break;
                        case 1: data->m_Y = size.x * 0.5f; break;
                        case 2: data->m_Y = size.z * 0.5f; break;
                    }
                }
            }
        }
    }

    vector3 pos(x, y, z);
    if (m_pEmitDef->IsSet(CEmitDef::AlignToShape) != 0) {
        PreRotateX(matrix, x_frand(0.0f, 6.2831855f));
        PreRotateY(matrix, x_frand(0.0f, 3.1415927f));
    }
    matrix.SetTranslation(pos);
}

// 0x8008C458
int CEmit::ShapeSphere(matrix4& matrix) {
    float phi, theta, r;
    CEmitShapeData* data = m_pShape;
    unsigned int count = GetEmittedCount();
    unsigned int numPts = m_pEmitDef->m_Points;
    int flag8 = m_pEmitDef->IsSet(CEmitDef::RandomPoint);
    CEmitDef* def = m_pEmitDef;
    const vector3& size = def->m_Size;

    if (numPts == 0) {
        float halfArc = size.y * 0.5f;
        phi = x_frand(-halfArc, halfArc);
        theta = x_frand(0.0f, 3.1415927f);
        float u = x_frand(0.0f, 1.0f);
        r = size.x * (1.0f - u * u * u);
    } else {
        float radius = size.x;
        float arc = size.y;
        if (count == 0) {
            data->m_Spacing = x_pow((radius * radius * radius * (2.0f / 3.0f) * arc) / (float)numPts, 1.0f / 3.0f);
            data->m_StepRadius = x_atan2(data->m_Spacing, radius * 0.5f);
            data->m_PointCount = (unsigned int)((arc * 0.5f) / data->m_StepRadius);
            data->m_Layers = (unsigned int)(6.2831855f / data->m_StepRadius);
            data->m_PointCount = (data->m_PointCount != 0) ? data->m_PointCount : 1u;
            data->m_Layers = (data->m_Layers != 0) ? data->m_Layers : 1u;
            data->m_StepX = (arc * 0.5f) / (float)data->m_PointCount;
            data->m_StepY = 6.2831855f / (float)data->m_Layers;
        }
        if (flag8 == 0 && (count % numPts) == 0) {
            data->m_Radius = radius;
            data->m_Turn = 0.0f;
            data->m_Angle = -arc * 0.5f;
            data->m_Point = 0;
            data->m_Layer = 0;
        }
        phi = data->m_Angle;
        r = data->m_Radius;
        theta = data->m_Turn;
        if (!(AbsoluteValue(phi) < 0.0001f) && !(AbsoluteValue(Abs(phi) - 3.1415927f) < 0.0001f) && data->m_Layer < data->m_Layers - 1) {
            data->m_Layer++;
            data->m_Turn += data->m_StepY;
        } else {
            data->m_Turn = 0.0f;
            data->m_Layer = 0;
            if (data->m_Point < data->m_PointCount) {
                data->m_Point++;
                data->m_Angle += data->m_StepX;
            } else {
                data->m_Point = 0;
                data->m_Angle = -arc * 0.5f;
                data->m_Radius -= data->m_Spacing;
            }
        }
    }

    if (m_pEmitDef->IsSet(CEmitDef::AlignToShape) != 0) {
        matrix.SetTranslation(vector3(0.0f, r, 0.0f));
        PreRotateX(matrix, phi);
        PreRotateY(matrix, theta);
        if (flag8 != 0) {
            if (AbsoluteValue(size.y - 6.2831855f) < 0.0001f) {
                PreRotateX(matrix, x_frand(0.0f, 3.1415927f));
            }
        }
    } else {
        float s, c;
        x_sincos(phi, s, c);
        vector3 pos(0.0f, r * c, r * s);
        x_sincos(theta, s, c);
        matrix.SetTranslation(vector3(pos.z * s, pos.y, pos.z * c));
    }

    return 0;
}

// The number of points on the largest ring
static inline unsigned int RingCount(unsigned int points, float arc) {
    return (unsigned int)x_sqrt((float)points * (12.566371f / arc));
}

// 0x8008CBE8
int CEmit::ShapeSphereEdge(matrix4& matrix) {
    float phi, theta, r;
    CEmitShapeData* data = m_pShape;
    unsigned int count = GetEmittedCount();
    unsigned int numPts = m_pEmitDef->m_Points;
    unsigned int pts = m_pEmitDef->m_Points;
    int flag8 = m_pEmitDef->IsSet(CEmitDef::RandomPoint);
    const vector3& size = m_pEmitDef->m_Size;

    if (numPts == 0) {
        float halfArc = size.y * 0.5f;
        phi = x_frand(-halfArc, halfArc);
        theta = x_frand(0.0f, 3.1415927f);
        r = size.x;
    } else {
        float arc = size.y;
        if (count == 0) {
            float radius = size.x;
            data->m_Layers = RingCount(numPts, arc);
            data->m_Layers = (data->m_Layers != 0) ? data->m_Layers : 1u;
            data->m_PointCount = numPts / data->m_Layers;
            data->m_PointCount = (data->m_PointCount != 0) ? data->m_PointCount : 1u;
            data->m_StepX = (arc * 0.5f) / (float)data->m_PointCount;
            data->m_StepY = 6.2831855f / (float)data->m_Layers;
            data->m_Radius = radius;
        }
        if ((count % numPts) == 0) {
            data->m_Layers = RingCount(pts, arc);
            data->m_Layers = (data->m_Layers != 0) ? data->m_Layers : 1u;
            data->m_Point = 0;
            data->m_Layer = 0;
            data->m_Angle = -arc * 0.5f;
            data->m_Turn = 0.0f;
            data->m_StepY = 6.2831855f / (float)data->m_Layers;
        }
        phi = data->m_Angle;
        r = data->m_Radius;
        theta = data->m_Turn;
        if (!(AbsoluteValue(phi) < 0.0001f) && !(AbsoluteValue(Abs(data->m_Angle) - 3.1415927f) < 0.0001f) && data->m_Layer < data->m_Layers - 1) {
            data->m_Layer++;
            data->m_Turn += data->m_StepY;
        } else {
            float ring = AbsoluteValue(x_sin(data->m_Angle));
            data->m_Layers = (unsigned int)(ring * x_sqrt((float)pts * (12.566371f / arc)));
            data->m_Layers = (data->m_Layers != 0) ? data->m_Layers : 1u;
            data->m_StepY = 6.2831855f / (float)data->m_Layers;
            data->m_Layer = 0;
            data->m_Turn = 0.0f;
            if (data->m_Point < data->m_PointCount) {
                data->m_Point++;
                data->m_Angle += data->m_StepX;
            }
        }
    }

    if (m_pEmitDef->IsSet(CEmitDef::AlignToShape) != 0) {
        matrix.SetTranslation(vector3(0.0f, r, 0.0f));
        PreRotateX(matrix, phi);
        PreRotateY(matrix, theta);
        if (flag8 != 0) {
            if (AbsoluteValue(size.y - 6.2831855f) < 0.0001f) {
                PreRotateX(matrix, x_frand(0.0f, 3.1415927f));
            }
        }
    } else {
        float s, c;
        x_sincos(phi, s, c);
        vector3 pos(0.0f, r * c, r * s);
        x_sincos(theta, s, c);
        matrix.SetTranslation(vector3(pos.z * s, pos.y, pos.z * c));
    }
    return 0;
}

// The size holds the X of both upper corners and the height.
// 0x8008D428
void CEmit::ShapeTriEdge(matrix4& matrix) {
    vector3 pos;
    float t;
    CEmitShapeData* data = m_pShape;
    unsigned int count = GetEmittedCount();
    unsigned int numPts = m_pEmitDef->m_Points;
    unsigned int pts = m_pEmitDef->m_Points;
    int isRandom = m_pEmitDef->IsSet(CEmitDef::RandomPoint);
    const vector3& size = m_pEmitDef->m_Size;

    if (count == 0) {
        data->m_Y = (size.x + size.z) * 2.0f;
        data->m_StepX = size.x;
        data->m_StepY = x_sqrt(size.y * size.y + size.z * size.z);
        data->m_StepRadius = x_sqrt((size.y - size.x) * (size.y - size.x) + size.z * size.z);
        data->m_Y = data->m_StepX + data->m_StepY + data->m_StepRadius;
    }
    if (numPts == 0) {
        t = x_frand(0.0f, data->m_Y);
    } else {
        if (count == 0) {
            data->m_Index = 0;
            data->m_Along = 0.0f;
            data->m_Spacing = data->m_Y / (float)numPts;
        }
        if (isRandom != 0) {
            data->m_Along = data->m_Spacing * (float)(x_rand() % numPts);
        }
        if (data->m_Index >= numPts) {
            data->m_Index = 0;
            data->m_Along = 0.0f;
        }
        t = data->m_Along;
        data->m_Index++;
        data->m_Along += data->m_Spacing;
    }

    if (t < data->m_StepX) {
        pos.Set(t, 0.0f, 0.0f);
    } else if (t > data->m_StepX + data->m_StepRadius) {
        float part = 1.0f - (t - data->m_StepX - data->m_StepRadius) / data->m_StepY;
        pos.Set(part * size.y, 0.0f, part * size.z);
    } else {
        float part = (t - data->m_StepX) / data->m_StepRadius;
        pos.Set(size.x + part * (size.y - size.x), 0.0f, part * size.z);
    }

    if (m_pEmitDef->IsSet(CEmitDef::AlignToShape) != 0) {
        float centerX = (size.x + size.y) / 3.0f;
        float centerZ = size.z / 3.0f;
        float angle = x_atan2(pos.x - centerX, pos.z - centerZ);
        PreRotateX(matrix, 1.5707964f);
        PreRotateY(matrix, angle);
    }
    matrix.SetTranslation(pos);
}

extern "C" {
// A string of an inline function, not used in this build, and constants of functions that the original linker removed
extern const char lbl_80263374[] = "Blocking on an async load for CRC=%x.\n";
extern const float lbl_8026339C[2] = {-1.0f, 0.0f};
}

// The short functions. The compiler writes them behind the others, after those of the class in emit.hpp.
inline CEmit::CEmit() {
    m_Flags.bits |= 1;
    m_ChildCount = 0;
    m_EmittedCount = 0;
    m_pShape = 0;
    m_SpawnVars.m_Actor.link(0);
    SetTrackingId(0);
    m_ParticleCount = 0;
    m_pChildren = 0;
    m_EmitFlags = 0;
}

inline void CEmit::Delete() {
    RemoveParticleReferences();
    m_pSystem->m_pMemory->Delete(this);
}

inline void CEmit::DePro_UpdateDebugAndProfileInfo() {}
inline int CEmit::DePro_GetTypeOfParticle() { return 2; }

// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
inline void CEmit::Virtual64(int* simpleParticles, int* particles, int* emitters, int* simpleEmitters) {
    ++*emitters;
    for (CParticle* child = m_pChildren; child; child = child->m_pNextRoot)
        child->Virtual64(simpleParticles, particles, emitters, simpleEmitters);
}

inline void CEmit::Validate() {}

inline void CEmit::AddVelocity(const vector3& velocity) {
    CParticle::AddVelocity(velocity);
    for (CParticle* child = m_pChildren; child; child = child->m_pNextRoot)
        child->AddVelocity(velocity);
}

inline void CEmit::Place(const vector3& position, const radian3f& angles, float scale) {
    CParticle::Place(position, angles, scale);
    for (CParticle* child = m_pChildren; child; child = child->m_pNextRoot)
        child->Place(position, angles, scale);
}

inline void CEmit::SetGameSpecificData(unsigned int data) {
    m_GameSpecificData = data;
    for (CParticle* child = m_pChildren; child; child = child->m_pNextRoot)
        child->SetGameSpecificData(data);
}

static inline int IsEmitter(const CParticle* particle) {
    int set = 1;
    if ((particle->m_Flags.bits & CParticle::IsParticle) == 0)
        set = 0;
    return set;
}
static inline int IsAliveNow(const CParticle* particle) {
    int set = 1;
    if ((particle->m_Flags.bits & CParticle::IsAlive) == 0)
        set = 0;
    return set;
}

inline void CEmit::DelayEmission(float time) {
    m_LastEmitTime = time;
    for (CParticle* child = m_pChildren; child; child = child->m_pNextRoot)
        if (IsEmitter(child))
            static_cast<CEmit*>(child)->DelayEmission(time);
}

#pragma implementation
#pragma interface
// 0x8008DC94: the cleanup of the static record of EmitOne
extern "C" inline void __tcf_0_Emit_cpp() { EmitVars().~CSpawnParticleVars(); }

inline void CEmit::Remove() {
    while (m_pChildren)
        m_pChildren->Remove();
    CParticle::Remove();
}

inline void CEmit::CheckRemove() {
    CParticle* child = m_pChildren;
    while (child) {
        if (!IsAliveNow(child)) {
            CParticle* dead = child;
            child = child->m_pNextRoot;
            dead->Remove();
        } else {
            if (IsEmitter(child))
                child->CheckRemove();
            child = child->m_pNextRoot;
        }
    }
}

inline void CEmit::AddChild(CParticle* child) {
    m_ChildCount = GetChildCount() + 1;
    if (m_pChildren) {
        m_pChildren->m_pPrevRoot = child;
        child->m_pNextRoot = m_pChildren;
    }
    m_pChildren = child;
}

inline void CEmit::ShapeTri(matrix4& matrix) {
    const vector3& size = m_pEmitDef->m_Size;
    float x0 = size.x;
    float x1 = size.y;
    float z1 = size.z;
    float a = x_frand(0.0f, 1.0f);
    float b = x_frand(0.0f, 1.0f);
    if (a + b > 1.0f) {
        a = 1.0f - a;
        b = 1.0f - b;
    }
    matrix.SetTranslation(vector3(x0 * a + x1 * b, 0.0f, z1 * b));
}

inline void CEmit::ShapeTriCenter(matrix4& matrix) {
    const vector3& size = m_pEmitDef->m_Size;
    matrix.SetTranslation(vector3((size.x + size.y) / 3.0f, 0.0f, size.z / 3.0f));
}

inline CActor* CEmit::GetActorFromRoot() const {
    if (m_pParent)
        return m_pParent->GetActorFromRoot();
    return const_cast<CEmit*>(this)->GetActor();
}

inline void CEmit::SetRenderDisabled(int disabled) {
    if (disabled)
        m_Flags.bits |= RenderDisabled;
    else
        m_Flags.bits &= ~RenderDisabled;
    for (CParticle* child = m_pChildren; child; child = child->m_pNextRoot) {
        if (IsEmitter(child))
            static_cast<CEmit*>(child)->SetRenderDisabled(disabled);
        else
            child->SetRenderDisabled(disabled);
    }
}

inline void CEmit::TellActorWeDied() {
    CActor* actor = GetActor();
    if (actor) {
        ParticleTellActorWeDied(this, actor);
        m_SpawnVars.m_Actor.link(0);
    }
}
