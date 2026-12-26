// Screen shake, 0x800ECF78 - 0x800ED4F4.
// INFERRED: the file name, from the class.
#pragma implementation "screen_shake.hpp"
#include "game/screen_shake.hpp"
#include "game/camera_class.hpp"

// Strings of the inline functions in x_debug.hpp, not used in this build
extern "C" {
extern const char lbl_80269C88[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_80269CB4[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_80269CD0[] = "Filename not saved in release builds.";
}

extern "C" {
float x_sin__Ff(float);
float x_cos__Ff(float);
float x_frand__Fff(float, float);
}
static inline float DistanceSquared(const vector3& a, const vector3& b) {
    vector3 away = b - a;
    return away.Dot(away);
}

// 0x800ECF78
void CScreenShake::Update(float time) {
    const float frame = 1.0f / 60.0f;
    if (m_duration >= 0.0f && m_elapsedTime >= m_duration) {
        End();
        return;
    }
    float scale = m_duration > 0.0f ? (m_duration - m_elapsedTime) / m_duration : 1.0f;
    switch (m_kind) {
    case kRandomSteps: {
        float step = time / frame * m_frequency;
        if (m_directions & kSideways) {
            m_stepX += m_speedX * step;
            if ((m_stepX > m_limitX && m_speedX > 0.0f) || (m_stepX < -m_limitX && m_speedX < 0.0f)) {
                m_speedX = -m_speedX;
                m_limitX = x_frand__Fff(0.0f, 0.5f);
            }
            m_shiftX = m_stepX;
        }
        if (m_directions & kUpAndDown) {
            m_stepY += m_speedY * step;
            if ((m_stepY > m_limitY && m_speedY > 0.0f) || (m_stepY < -m_limitY && m_speedY < 0.0f)) {
                m_speedY = -m_speedY;
                m_limitY = x_frand__Fff(0.0f, 0.5f);
            }
            m_shiftY = m_stepY;
        }
        break;
    }
    case kWave: {
        float angle = m_elapsedTime * m_frequency;
        angle = (angle - (int)angle) * 3.14159265f * 4.0f;
        if (m_directions & kSideways) m_shiftX = x_sin__Ff(angle) / 4.0f;
        if (m_directions & kUpAndDown) m_shiftY = x_cos__Ff(angle) / 4.0f;
        break;
    }
    }
    m_elapsedTime += time;
    if (m_duration >= 0.0f && m_elapsedTime >= m_duration) {
        m_shiftX = 0.0f;
        m_shiftY = 0.0f;
    }
    for (int i = 0; i < m_level->CameraCount(); ++i) {
        CActor* camera = m_level->Camera(i);
        bool reached = true;
        if (m_reach != 0.0f) {
            float range = m_reach * m_reach;
            float distance = DistanceSquared(camera->m_position, m_position);
            if (distance <= range) {
                float value = m_magnitude;
                if (m_edgeMagnitude != value) {
                    if (m_edgeMagnitude < value) value = m_edgeMagnitude + (value - m_edgeMagnitude) * ((range - distance) / range);
                    else value = value + (m_edgeMagnitude - value) * (distance / range);
                }
                scale *= value;
            } else reached = false;
        } else scale *= m_magnitude;
        if (reached) {
            m_shiftX *= scale;
            m_shiftY *= scale;
            static_cast<CCamera*>(camera)->AddCameraShake(m_shiftX, m_shiftY);
        }
    }
}

// 0x800ED340
CScreenShake::CScreenShake(float time, unsigned int kind, unsigned int directions, float magnitude, float edgeMagnitude, float radius, float frequency,
                           float inTime, float outTime) {
    Initialize(time, kind, directions, magnitude, edgeMagnitude, radius, frequency, inTime, outTime);
}

// 0x800ED404
CScreenShake::~CScreenShake() {}

// String of the inline functions that wait for a resource.
extern "C" const char lbl_80269D1C[] = "Blocking on an async load for CRC=%x.\n";

// 0x800ED434
void CScreenShake::Initialize(float time, unsigned int kind, unsigned int directions, float magnitude, float edgeMagnitude, float radius, float frequency,
                              float, float) {
    m_kind = kind;
    m_directions = directions;
    m_shiftX = 0.0f;
    m_shiftY = 0.0f;
    m_frequency = frequency;
    m_speedX = 0.1f;
    m_speedY = 0.1f;
    m_duration = time;
    m_elapsedTime = 0.0f;
    unknown664 = 0.0f;
    unknown668 = 0.0f;
    m_magnitude = magnitude;
    m_edgeMagnitude = edgeMagnitude;
    m_reach = radius;
    if (m_kind == kRandomSteps) {
        m_limitX = x_frand__Fff(0.0f, 0.5f);
        m_limitY = x_frand__Fff(0.0f, 0.5f);
        m_stepX = 0.0f;
        m_stepY = 0.0f;
    }
    m_updateOrder = -128;
    AddPublicSetting(static_cast<PublicSettingType>(0x80000));
}
