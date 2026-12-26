// Animation timer, 0x800F9D24 - 0x800FA318.
// INFERRED: the file name, from the class.
#pragma implementation "anim_timer.hpp"
#include "game/anim_timer.hpp"

// Strings of the inline functions in x_debug.hpp, not used in this build
extern "C" {
extern const char lbl_8026AAA8[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_8026AAD4[] = "OS HALTED in DebugHalt()\n";
}

float x_sqrt(float value);
float x_sin(float angle);
float x_fmod(float value, float divisor);
int x_rand();

static inline float Larger(float a, float b) { return b >= a ? b : a; }

// 0x800F9D24
float CAnimTimer::GetFrame(float seconds) const {
    int flags = m_isLooping ? m_loopFlags : m_flags;
    float time = seconds - m_start;
    if (m_length > 0.0f && time > m_length) {
        if (m_link) {
            CAnimTimer* next = static_cast<CAnimTimer*>(m_link->GetNext());
            if (next) {
                float frame = next->GetFrame(time - m_length);
                return frame;
            }
        }
        return 1.0f;
    }
    if (m_isHeld) return m_heldFrame;
    if (flags & kRandomFrame) return (float)x_rand() / 32767.0f;
    if (flags & kRepeats) {
        if (flags & kBackAndForth) time = x_fmod(time, 2.0f * m_duration);
        else time = x_fmod(time, m_duration);
    } else if (time > m_duration) {
        if (flags & kBackward) return 0.0f;
        return 1.0f;
    }
    float value = 0.0f;
    if (m_duration > 0.0001f) {
        if ((flags & kBackAndForth) && time > m_duration) value = (2.0f * m_duration - time) / m_duration;
        else value = time / m_duration;
        if (flags & kIsShaped) {
            if ((flags & (kIsShaped | kSine)) == (kIsShaped | kSine)) value = (x_sin(value * 3.1415927f + 1.5707964f) + 1.0f) * 0.5f;
            else if ((flags & (kIsShaped | kSquare)) == (kIsShaped | kSquare)) value *= value;
            else if ((flags & (kIsShaped | kSquareRoot)) == (kIsShaped | kSquareRoot)) value = x_sqrt(value);
            else return 0.0f;
        }
        if (flags & kBackward) value = 1.0f - value;
        value = Larger(0.0f, value);
    }
    return value;
}

// 0x800F9F5C
CAnimTimer::CAnimTimer()
    : m_flags(0), m_rate(24.0f), m_length(-1.0f), m_frameCount(0), m_frameTime(0.0f), m_duration(0.0f), m_isLooping(0), m_loopFrame(0),
      m_loopFlags(0), m_isHeld(0), m_heldFrame(0.0f), unknown56(0.0f), m_start(0.0f) {}

// 0x800F9FE8
CAnimTimer::CAnimTimer(const CAnimTimer& other)
    : CAnimLinkToken(other), m_flags(other.m_flags), m_rate(other.m_rate), m_length(other.m_length),
      m_frameCount(other.m_frameCount), m_frameTime(other.m_frameTime), m_duration(other.m_duration), m_isLooping(other.m_isLooping),
      m_loopFrame(other.m_loopFrame), m_loopFlags(other.m_loopFlags), m_isHeld(other.m_isHeld), m_heldFrame(other.m_heldFrame),
      unknown56(other.unknown56), m_start(other.m_start) {}

// 0x800FA078
CAnimTimer::~CAnimTimer() { Clear(); }

// 0x800FA0D0
void CAnimTimer::Init() {
    m_flags = 0;
    m_rate = 24.0f;
    m_frameCount = 0;
    m_duration = 0.0f;
    m_length = -1.0f;
    m_isHeld = 0;
    m_start = 0.0f;
    unknown56 = 0.0f;
    m_heldFrame = 0.0f;
    m_frameTime = 0.0f;
    m_isLooping = 0;
    m_loopFrame = 0;
    m_loopFlags = 0;
    CAnimLinkToken::Init();
}

// 0x800FA144
void CAnimTimer::Clear() {
    m_rate = 0.0f;
    m_length = 0.0f;
    m_frameCount = 0;
    m_duration = 0.0f;
    m_isHeld = 0;
    m_heldFrame = 0.0f;
    unknown56 = 0.0f;
    m_start = 0.0f;
    CancelLink();
}

// 0x800FA194
// An error of the original game: it makes a CAnimTimer where a CAnimLink belongs (CAnimLinkToken::AddLink makes the right one).
void CAnimTimer::AddLink(CAnimLinkToken* next) {
    if (!m_link) m_link = reinterpret_cast<CAnimLink*>(new CAnimTimer(kInPlace));
    m_link->AddLink(next, 100);
}

// 0x800FA248
void CAnimTimer::LoopAtFrame(int frame) {
    int flags = m_flags;
    m_loopFrame = frame;
    m_loopFlags = flags;
    m_isLooping = 1;
}

extern "C" {
// Constants that no function here reads: they belong to functions that the original linker removed.
extern const float lbl_8026AB3C = 0.0f;
extern const double lbl_8026AB40 = 4503601774854144.0;
extern const float lbl_8026AB48[] = {0.0f, 0.0001f, 0.0f, 0.0001f, 0.0f};
}

// 0x800FA260
void CAnimTimer::UpdateDuration() {
    float frames = m_isLooping ? m_loopFrame : m_frameCount;
    if (m_rate > 0.0001f) m_duration = frames / m_rate;
    else m_duration = 0.0f;
    if (m_frameCount > 0) m_frameTime = 1.0f / m_rate;
}

extern "C" {
// Constants that no function here reads: they belong to functions that the original linker removed.
extern const float lbl_8026AB74[] = {0.0001f, 0.0f};
}

// 0x800FA2F0
float CAnimTimer::GetPrevFrame(float time) const { return GetFrame(time - m_frameTime); }
