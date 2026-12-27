// Vexx (GJXP51) - PredefinedLinkEvents: the events that a link can start in every level
// The file name is from the PS2 build. Range: 0x800614B8 - 0x800708D8 (308 functions).
// The order of the functions, the property tables and their texts must stay: the compiler writes the texts in the order of the file.
#pragma implementation "predefined_link_events.hpp"
#include "game/predefined_link_events_parts.hpp"

// INFERRED: nothing reads it. Retail has it here, perhaps of a source file that is otherwise gone.
static int lbl_802A4AB8[2] __attribute__((aligned(8))) = {0x00FFFFFF, 0};

extern "C" {
// Strings of the shared headers
extern const char lbl_8025D470[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_8025D49C[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_8025D4B8[] = "Filename not saved in release builds.";
extern const char lbl_8025D4E0[] = "";
extern const char kEmptyText[] __asm__("lbl_8025D4E0");  // a second name: the compiler makes a copy of a text when it knows the value
}

static const char kFingeredLevel[] = "<finger>";  // the level name that stands for the one that was chosen before
static const float kRadiansPerDegree = 0.017453292f;

extern "C" {
extern const float lbl_80268ACC, lbl_80268AD0, lbl_80268AD4, lbl_80268AD8;                // of CLightning: the values of a new one
extern const int DEFAULT_MIN_BLEND_FRAMES__10CLightning, DEFAULT_SPAWNED_BRANCH_MIN_LIFETIME__10CLightning, DEFAULT_SPAWNED_BRANCH_MAX_LIFETIME__10CLightning, DEFAULT_SPAWNED_BRANCH_MIN_SEGMENTS__10CLightning, DEFAULT_SPAWNED_BRANCH_MAX_SEGMENTS__10CLightning;

void x_format__Q25x_std6stringFPCce(x_std::string* result, const char* format, ...);
void* AAA_GetDefaultAudioInstance(int soundId);
int AAA_SetInstanceVariance(void* instance, int variable, int value);
void AAA_SetSpeakerConfiguration(int configuration, int headphones);
void OSSetSoundMode(int stereo);
void __sinit_PredefinedLinkEvents_cpp(int initialize, int priority);
extern struct {
    char unknown0[32];
    int m_showsShadows;  // 32
} Rendering__13DebugSettings;
}

extern "C" {
void x_sincos__FfRfRf(float angle, float& sine, float& cosine);
float x_atan2__Fff(float y, float x);
float x_1oversqrt__Ff(float value);
float x_sin__Ff(float angle);
void __pp__Q210CActorTree14CConstIteratorFv(CActor**);  // CActorTree::CDeepIterator::operator++
void AddActorToMonitor__7CPortalFP6CActorf(CPortal*, CActor*, float);
void RemoveActorToMonitor__7CPortalFP6CActor(CPortal*, CActor*);
}

static inline void operator+=(radian3& a, const radian3& b) {
    a.x += b.x;
    a.y += b.y;
    a.z += b.z;
}

// A matrix with the position in the last row
struct CEventMatrix : public matrix4 {
    vector3 Position() const { return vector3(M[3][0], M[3][1], M[3][2]); }
    void Identity() {
        M[0][1] = M[0][2] = M[0][3] = M[1][0] = M[1][2] = M[1][3] = M[2][0] = M[2][1] = M[2][3] = M[3][0] = M[3][1] = M[3][2] = 0.0f;
        M[0][0] = M[1][1] = M[2][2] = M[3][3] = 1.0f;
    }
    void SetTranslation(const vector3& v) {
        M[3][0] = v.x;
        M[3][1] = v.y;
        M[3][2] = v.z;
    }
    void Translate(const vector3& v) {
        M[3][0] += v.x;
        M[3][1] += v.y;
        M[3][2] += v.z;
    }
    void PreMultiply(const CEventMatrix& other);
    void SetRotation(const radian3& angles);
    void RotateX(float angle);
    void RotateY(float angle);
    void RotateZ(float angle);
};

extern "C" CEventMatrix __ml__FRC7matrix4RC7matrix4(const CEventMatrix&, const CEventMatrix&);  // the product

inline void CEventMatrix::PreMultiply(const CEventMatrix& other) { *this = __ml__FRC7matrix4RC7matrix4(other, *this); }

inline void CEventMatrix::SetRotation(const radian3& angles) {
    float sx, cx, sy, cy, sz, cz;
    x_sincos__FfRfRf(angles.x, sx, cx);
    x_sincos__FfRfRf(angles.y, sy, cy);
    x_sincos__FfRfRf(angles.z, sz, cz);
    float sxsz = sx * sz;
    float sxcz = sx * cz;
    M[0][0] = cy * cz + sy * sxsz;
    M[0][1] = cx * sz;
    M[0][2] = cy * sxsz - sy * cz;
    M[1][0] = sy * sxcz - sz * cy;
    M[1][1] = cx * cz;
    M[1][2] = sy * sz + sxcz * cy;
    M[2][0] = cx * sy;
    M[2][1] = -sx;
    M[2][2] = cx * cy;
    M[0][3] = M[1][3] = M[2][3] = M[3][0] = M[3][1] = M[3][2] = 0.0f;
    M[3][3] = 1.0f;
}

inline void CEventMatrix::RotateX(float angle) {
    if (angle != 0.0f) {
        float s, c;
        x_sincos__FfRfRf(angle, s, c);
        CEventMatrix turn;
        turn.M[0][1] = turn.M[0][2] = turn.M[0][3] = turn.M[1][0] = turn.M[1][3] = turn.M[2][0] = turn.M[2][3] = turn.M[3][0] =
            turn.M[3][1] = turn.M[3][2] = 0.0f;
        turn.M[0][0] = turn.M[3][3] = 1.0f;
        turn.M[1][1] = c;
        turn.M[2][1] = -s;
        turn.M[1][2] = s;
        turn.M[2][2] = c;
        *this = __ml__FRC7matrix4RC7matrix4(turn, *this);
    }
}

inline void CEventMatrix::RotateY(float angle) {
    if (angle != 0.0f) {
        float s, c;
        x_sincos__FfRfRf(angle, s, c);
        CEventMatrix turn;
        turn.M[0][1] = turn.M[0][3] = turn.M[1][0] = turn.M[1][2] = turn.M[1][3] = turn.M[2][1] = turn.M[2][3] = turn.M[3][0] =
            turn.M[3][1] = turn.M[3][2] = 0.0f;
        turn.M[1][1] = turn.M[3][3] = 1.0f;
        turn.M[0][0] = c;
        turn.M[2][0] = s;
        turn.M[0][2] = -s;
        turn.M[2][2] = c;
        *this = __ml__FRC7matrix4RC7matrix4(turn, *this);
    }
}

inline void CEventMatrix::RotateZ(float angle) {
    if (angle != 0.0f) {
        float s, c;
        x_sincos__FfRfRf(angle, s, c);
        CEventMatrix turn;
        turn.M[0][2] = turn.M[0][3] = turn.M[1][2] = turn.M[1][3] = turn.M[2][0] = turn.M[2][1] = turn.M[2][3] = turn.M[3][0] =
            turn.M[3][1] = turn.M[3][2] = 0.0f;
        turn.M[2][2] = turn.M[3][3] = 1.0f;
        turn.M[0][0] = c;
        turn.M[1][0] = -s;
        turn.M[0][1] = s;
        turn.M[1][1] = c;
        *this = __ml__FRC7matrix4RC7matrix4(turn, *this);
    }
}

// Draws lines in debug builds
struct CDebugLines {
    int m_isEnabled;
    int unknown4;
    int m_isReady;

    bool IsOn() const { return m_isReady && m_isEnabled; }
};

extern "C" CDebugLines Show__13DebugSettings;

static inline bool HasAny(unsigned int bits, unsigned int mask) { return (bits & mask) != 0; }

static inline radian3 Angles(const CActor* actor) { return actor->m_rotation.Angles(); }

// The angles of an actor, ready for a change
static inline radian3& EditAngles(CActor* actor) {
    actor->m_oldParts |= CActor::kRotated;
    return actor->m_rotation.EditAngles();
}

static inline const vector3& Velocity(const CActor* actor) { return actor->m_physics ? actor->m_physics->m_velocity : CActor::m_ZeroVector; }

static inline bool IsLoose(const CParticle* particle) { return HasAny(particle->m_flags, 1); }

static inline float Clamp(float value, float low, float high) { return value <= low ? low : value >= high ? high : value; }

static inline bool HasNoSpecialties(const CActor* actor) { return actor->m_specialties.Get() == 0; }

static inline const void* SpawnedType(const CActor* actor) { return HasNoSpecialties(actor) ? 0 : actor->m_specialties->m_trackingId; }

static inline int HistoryOf(const CActor* actor) { return HasNoSpecialties(actor) ? 0 : actor->m_specialties->m_defaultHistory[0]; }

static inline CPathFollower* PathFollowerOf(const CActor* actor) { return HasNoSpecialties(actor) ? 0 : actor->m_specialties->m_pathFollower; }

static inline void SetColor(color& value, int red, int green, int blue, int alpha) {
    value.a = alpha;
    value.r = red;
    value.g = green;
    value.b = blue;
}

struct CLetterSize {
    void Set(float width, float height) {
        m_width = width;
        m_height = height;
    }
    float m_width, m_height;
};

static inline CLetterSize& LetterSizeOf(CWidget* widget) { return reinterpret_cast<CLetterSize&>(widget->m_letterWidth); }

// A history item as a number, or as its two parts
union CHistoryNumber {
    unsigned int value;
    struct {
        unsigned short file;
        unsigned short number;
    } part;
};

extern "C" const CActor::dynamic_cast_info_type m_dynamic_cast_info__7CPortal;  // of CPortal

// Defines the test whether an actor is of a class, as the original wrote for each class.
#define DEFINE_TYPE_TEST(Name, wanted) \
    inline bool Name(const CActor* actor) { \
        bool result = false; \
        const CActor::dynamic_cast_info_type* type = actor->dynamic_cast_info(); \
        const CActor::dynamic_cast_info_type* target = &wanted; \
        if (target == type || (type && CActor::dynamic_cast_type_is_in_hierarchy(target, type->m_parent))) \
            result = true; \
        return result; \
    }

DEFINE_TYPE_TEST(IsThirdPersonCamera, CThirdPersonCamera::m_dynamic_cast_info)

DEFINE_TYPE_TEST(IsPortal, m_dynamic_cast_info__7CPortal)

DEFINE_TYPE_TEST(IsWidget, CWidget::m_dynamic_cast_info)

// Replaces the name kFingeredLevel by the level that was chosen before.
static inline const char* LevelName(const char* text) {
    const char* name = text;
    if (x_stricmp(name, kFingeredLevel) == 0) {
        name = _g_Game->FingeredLevelFileName();
        if (!*name) _g_Game->LogWarning("Special level name %s was specified but there was no fingered level.", kFingeredLevel);
    }
    return name;
}

static inline void SetVector(vector3& v, float x, float y, float z) {
    v.x = x;
    v.y = y;
    v.z = z;
}

static inline void SetVector(radian3& v, float x, float y, float z) {
    v.x = x;
    v.y = y;
    v.z = z;
}

static inline void Clear(vector3& v) { v.x = v.y = v.z = 0.0f; }

static inline void SetAll(vector3& v, float value) { v.x = v.y = v.z = value; }

const float& LargestFloat(const float& a, const float& b) __asm__("max__H1Zf_5x_stdRCX01T1_RCX01");
const float& SmallestFloat(const float& a, const float& b) __asm__("min_f___5x_stdFRCfRCf");

static inline float LargerOf(const float& a, const float& b) { return a >= b ? a : b; }

static inline void SetLimits(CShadowManager* shadows, float upper, float lower) {
    shadows->m_upperLimit = upper;
    shadows->m_lowerLimit = lower;
}

static inline bool HasMode(const CActor* actor) {
    bool has = true;
    if (!actor->m_mode.Get())
        has = false;
    return has;
}

static inline bool IsModeLocked(const CActor* actor) {
    bool locked = false;
    if (HasMode(actor) && actor->m_mode->m_isLocked)
        locked = true;
    return locked;
}

static inline bool CanMerge(const CActor* actor) {
    bool can = true;
    if (!(actor->m_kinds & 0x80))
        can = false;
    return can;
}

static inline const char* TextOrNull(const x_std::string& text) {
    if (text.length() == 0) return 0;
    return text.c_str();
}

static inline bool IsAWidget(CActor* actor) {
    const CActor::dynamic_cast_info_type* type = actor->dynamic_cast_info();
    const CActor::dynamic_cast_info_type* wanted = &CWidget::m_dynamic_cast_info;
    return wanted == type || (type && CActor::dynamic_cast_type_is_in_hierarchy(wanted, type->m_parent));
}

extern "C" void __pp__Q210CActorTree18CConstDeepIteratorFv(CActor**);

static inline CActor* FirstOf(const CActorSiblings& actors) {
    CActor* first = 0;
    if (actors.m_count) first = actors.m_first;
    return first;
}

struct LinkActorIterator {
    CActor* actor;
    LinkActorIterator(const CLevel* level) { actor = FirstOf(level->m_actors->m_actors); }
    bool HasMore() const { return actor != 0; }
    CActor* operator*() const { return actor; }
    void operator++() { __pp__Q210CActorTree14CConstIteratorFv(&actor); }
};

struct LinkOffset : vector3 {
    LinkOffset(float x_, float y_, float z_) { x = x_; y = y_; z = z_; }
};

// 0x8006A300 (892 bytes)
// What the callback needs.
struct MemoryUnitCall {
    CLevel* level;
    int action;

    MemoryUnitCall() {
        level = 0;
        action = 0;
    }
};

// Walks over all actors of a level, children included.
struct ConstDeepIterator {
    CActor* actor;

    ConstDeepIterator(const CActorTree* actors) : actor(FirstOf(actors->m_actors)) {}
    bool HasMore() const {
        bool more = true;
        if (!actor)
            more = false;
        return more;
    }
    void operator++() { __pp__Q210CActorTree18CConstDeepIteratorFv(&actor); }
    CActor* operator->() const { return actor; }
};

// The compiler puts the inline functions of the classes behind the static initializer when their file implements the classes.
#pragma implementation
#pragma interface

// The factory of the game calls these
// Name INFERRED (not recovered): describes what the code does.
inline CLinkEvent* CLinkEventToDestroy::Make() { return new CLinkEventToDestroy; }
// Name INFERRED (not recovered): describes what the code does.
inline CLinkEvent* CLinkEventToIntroduce::Make() { return new CLinkEventToIntroduce; }
// Name INFERRED (not recovered): describes what the code does.
inline CLinkEvent* CTextLinkEvent::Make() { return new CTextLinkEvent; }
// Name INFERRED (not recovered): describes what the code does.
inline CLinkEvent* CTimerLinkEvent::Make() { return new CTimerLinkEvent; }
// Name INFERRED (not recovered): describes what the code does.
inline CLinkEvent* CLinkEventToReset::Make() { return new CLinkEventToReset; }
// Name INFERRED (not recovered): describes what the code does.
inline CLinkEvent* CLinkEventToPlayAnimation::Make() { return new CLinkEventToPlayAnimation(-1); }
// Name INFERRED (not recovered): describes what the code does.
inline CLinkEvent* CLinkEventToPlaySound::Make() { return new CLinkEventToPlaySound; }
// Name INFERRED (not recovered): describes what the code does.
inline CLinkEvent* CLinkEventToChangeMode::Make() { return new CLinkEventToChangeMode; }
// Name INFERRED (not recovered): describes what the code does.
inline CLinkEvent* CLinkEventToTriggerName::Make() { return new CLinkEventToTriggerName; }
// Name INFERRED (not recovered): describes what the code does.
inline CLinkEvent* CLinkEventToSetShadowParameters::Make() { return new CLinkEventToSetShadowParameters; }
// Name INFERRED (not recovered): describes what the code does.
inline CLinkEvent* CLinkEventToDisplayMessage::Make() { return new CLinkEventToDisplayMessage; }
// Name INFERRED (not recovered): describes what the code does.
inline CLinkEvent* CLinkEventToChangeMesh::Make() { return new CLinkEventToChangeMesh(0); }
// Name INFERRED (not recovered): describes what the code does.
inline CLinkEvent* CLinkEventToChangeCounter::Make() { return new CLinkEventToChangeCounter; }
// Name INFERRED (not recovered): describes what the code does.
inline CLinkEvent* CInstanceValueLinkEvent::Make() { return new CInstanceValueLinkEvent; }
// Name INFERRED (not recovered): describes what the code does.
inline CLinkEvent* CLinkEventToChangeTimeOfDay::Make() { return new CLinkEventToChangeTimeOfDay; }
// Name INFERRED (not recovered): describes what the code does.
inline CLinkEvent* CLinkEventToMerge::Make() { return new CLinkEventToMerge; }
// Name INFERRED (not recovered): describes what the code does.
inline CLinkEvent* CLinkEventToConnectChannels::Make() { return new CLinkEventToConnectChannels; }
// Name INFERRED (not recovered): describes what the code does.
inline CLinkEvent* CLinkEventToDisconnectChannels::Make() { return new CLinkEventToDisconnectChannels; }
// Name INFERRED (not recovered): describes what the code does.
inline CLinkEvent* CLinkEventToAttach::Make() { return new CLinkEventToAttach; }
// Name INFERRED (not recovered): describes what the code does.
inline CLinkEvent* CLinkEventToChangeChannel::Make() { return new CLinkEventToChangeChannel; }
// Name INFERRED (not recovered): describes what the code does.
inline CLinkEvent* CLinkEventToSpawnActor::Make() { return new CLinkEventToSpawnActor; }
// Name INFERRED (not recovered): describes what the code does.
inline CLinkEvent* CLinkEventToSpawnParticle::Make() { return new CLinkEventToSpawnParticle; }
// Name INFERRED (not recovered): describes what the code does.
inline CLinkEvent* CLinkEventToBounceParticle::Make() { return new CLinkEventToBounceParticle; }
// Name INFERRED (not recovered): describes what the code does.
inline CLinkEvent* CLinkEventToShakeScreen::Make() { return new CLinkEventToShakeScreen; }
// Name INFERRED (not recovered): describes what the code does.
inline CLinkEvent* CLinkEventToRumble::Make() { return new CLinkEventToRumble; }
// Name INFERRED (not recovered): describes what the code does.
inline CLinkEvent* CLinkEventToActivateRumbles::Make() { return new CLinkEventToActivateRumbles; }
// Name INFERRED (not recovered): describes what the code does.
inline CLinkEvent* CLinkEventToDamage::Make() { return new CLinkEventToDamage; }
// Name INFERRED (not recovered): describes what the code does.
inline CLinkEvent* CLinkEventToFlashScreen::Make() { return new CLinkEventToFlashScreen; }
// Name INFERRED (not recovered): describes what the code does.
inline CLinkEvent* CLinkEventToForceImpulse::Make() { return new CLinkEventToForceImpulse; }
// Name INFERRED (not recovered): describes what the code does.
inline CLinkEvent* CLinkEventToSetHotPoint::Make() { return new CLinkEventToSetHotPoint; }
// Name INFERRED (not recovered): describes what the code does.
inline CLinkEvent* CLinkEventToChangeTexture::Make() { return new CLinkEventToChangeTexture; }
// Name INFERRED (not recovered): describes what the code does.
inline CLinkEvent* CCopyHistoryLinkEvent::Make() { return new CCopyHistoryLinkEvent; }
// Name INFERRED (not recovered): describes what the code does.
inline CLinkEvent* CLinkEventToGotoAnimationFrame::Make() { return new CLinkEventToGotoAnimationFrame; }
// Name INFERRED (not recovered): describes what the code does.
inline CLinkEvent* CPerformanceGroupLinkEvent::Make() { return new CPerformanceGroupLinkEvent; }
// Name INFERRED (not recovered): describes what the code does.
inline CLinkEvent* CLinkEventToFinger::Make() { return new CLinkEventToFinger; }
// Name INFERRED (not recovered): describes what the code does.
inline CLinkEvent* CLinkEventToNotify::Make() { return new CLinkEventToNotify; }
// Name INFERRED (not recovered): describes what the code does.
inline CLinkEvent* CLinkEventToChangePath::Make() { return new CLinkEventToChangePath; }
// Name INFERRED (not recovered): describes what the code does.
inline CLinkEvent* CLinkEventToChangeCamera::Make() { return new CLinkEventToChangeCamera; }
// Name INFERRED (not recovered): describes what the code does.
inline CLinkEvent* CPortalLinkEvent::Make() { return new CPortalLinkEvent; }
// Name INFERRED (not recovered): describes what the code does.
inline CLinkEvent* CLinkEventToChangeLevel::Make() { return new CLinkEventToChangeLevel; }
// Name INFERRED (not recovered): describes what the code does.
inline CLinkEvent* CActorGroupLinkEvent::Make() { return new CActorGroupLinkEvent; }
// Name INFERRED (not recovered): describes what the code does.
inline CLinkEvent* CTimeWarpLinkEvent::Make() { return new CTimeWarpLinkEvent; }
// Name INFERRED (not recovered): describes what the code does.
inline CLinkEvent* CLinkEventToChangeController::Make() { return new CLinkEventToChangeController; }
// Name INFERRED (not recovered): describes what the code does.
inline CLinkEvent* CFocusLinkEvent::Make() { return new CFocusLinkEvent; }
// Name INFERRED (not recovered): describes what the code does.
inline CLinkEvent* CLinkEventToMove::Make() { return new CLinkEventToMove; }
// Name INFERRED (not recovered): describes what the code does.
inline CLinkEvent* CLinkEventToTurn::Make() { return new CLinkEventToTurn; }
// Name INFERRED (not recovered): describes what the code does.
inline CLinkEvent* CPublicSettingsLinkEvent::Make() { return new CPublicSettingsLinkEvent; }
// Name INFERRED (not recovered): describes what the code does.
inline CLinkEvent* CMaterialLinkEvent::Make() { return new CMaterialLinkEvent; }
// Name INFERRED (not recovered): describes what the code does.
inline CLinkEvent* CLinkEventToChangeFog::Make() { return new CLinkEventToChangeFog; }
// Name INFERRED (not recovered): describes what the code does.
inline CLinkEvent* CLinkEventToProcessSound::Make() { return new CLinkEventToProcessSound; }
// Name INFERRED (not recovered): describes what the code does.
inline CLinkEvent* CLinkEventToChangeSoundProperties::Make() { return new CLinkEventToChangeSoundProperties; }
// Name INFERRED (not recovered): describes what the code does.
inline CLinkEvent* CLinkEventToChangeKeySequence::Make() { return new CLinkEventToChangeKeySequence; }
// Name INFERRED (not recovered): describes what the code does.
inline CLinkEvent* CLinkEventRegisterToSpringManager::Make() { return new CLinkEventRegisterToSpringManager; }
// Name INFERRED (not recovered): describes what the code does.
inline CLinkEvent* CVideoStreamLinkEvent::Make() { return new CVideoStreamLinkEvent; }
// Name INFERRED (not recovered): describes what the code does.
inline CLinkEvent* CCalculatorLinkEvent::Make() { return new CCalculatorLinkEvent; }
// Name INFERRED (not recovered): describes what the code does.
inline CLinkEvent* CVelocityLinkEvent::Make() { return new CVelocityLinkEvent; }
// Name INFERRED (not recovered): describes what the code does.
inline CLinkEvent* CWidgetLinkEvent::Make() { return new CWidgetLinkEvent; }
// Name INFERRED (not recovered): describes what the code does.
inline CLinkEvent* CWidgetSubstitutionLinkEvent::Make() { return new CWidgetSubstitutionLinkEvent; }
// Name INFERRED (not recovered): describes what the code does.
inline CLinkEvent* CMemoryUnitLinkEvent::Make() { return new CMemoryUnitLinkEvent; }
// Name INFERRED (not recovered): describes what the code does.
inline CLinkEvent* CLanguageLinkEvent::Make() { return new CLanguageLinkEvent; }
// Name INFERRED (not recovered): describes what the code does.
inline CLinkEvent* CLinkEventToSetSoundMode::Make() { return new CLinkEventToSetSoundMode; }
// Name INFERRED (not recovered): describes what the code does.
inline CLinkEvent* CLinkEventMorphExpression::Make() { return new CLinkEventMorphExpression; }
// Name INFERRED (not recovered): describes what the code does.
inline CLinkEvent* CFollowingParticlesLinkEvent::Make() { return new CFollowingParticlesLinkEvent; }

const CProperty CLinkEventToCallFunction::m_MemberProperties[] = {
    {"P1F", 13, 60, 0}, {0, 0, 0, 0},
};

const CProperty CLinkEventToDestroy::m_MemberProperties[] = {
    {"F", 4, 44, 0}, {0, 0, 0, 0},
};

inline CLinkEventToCallFunction::CLinkEventToCallFunction(ActorCall call) {
    Initialize();
    m_call = call;
}

inline CLinkEventToCallFunction::CLinkEventToCallFunction(ActorCallWithValue call) {
    Initialize();
    m_callWithValue = call;
}

inline void CLinkEventToCallFunction::Initialize() {
    m_call = 0;
    m_callWithValue = 0;
}

inline int CLinkEventToCallFunction::ParseProperty(CTextFileParser& parser) {
    int result = 0;
    if (parser.GetProperty(this, m_MemberProperties))
        result = 1;
    else
        result = CLinkEvent::ParseProperty(parser);
    return result;
}

inline void CLinkEventToCallFunction::Apply(CActor*, CActor*, CActor* target) const {
    if (m_call != 0) (target->*m_call)();
    if (m_callWithValue != 0) (target->*m_callWithValue)(m_value);
}

inline void CLinkEventToDestroy::Apply(CActor*, CActor*, CActor* target) const {
    _g_Game->NarrateLink(target, "Remove");
    if (HasAny(target->m_kinds, 0x4000))
        _g_Game->LogWarning("You must not remove a portal from a level: %s", target->m_name.c_str());
    else
        target->End();
}

extern const char lbl_8025D5AC[] = "Remove (particle)";

inline void CLinkEventToDestroy::Apply(CParticle* particle) const {
    if (m_flags & 1)
        particle->SetIsAlive(0);
    else
        particle->KillButWaitForChildren();
}

inline void CLinkEventToIntroduce::Apply(CActor*, CActor* source, CActor* target) const {
    _g_Game->NarrateLink(target, "Introduce from %s", source->m_name.c_str());
    source->SendMessageTo(target, 2, 0, 0);
}

inline CLinkEventToStartOrStopTimer::CLinkEventToStartOrStopTimer(int starts) {
    m_starts = starts;
    m_seconds = 0.0f;
}

inline void CLinkEventToStartOrStopTimer::Apply(CActor*, CActor*, CActor* target) const {
    float seconds = 0.0f;
    if (m_starts) {
        _g_Game->NarrateLink(target, "Start timer: %6.3fS", m_seconds);
        seconds = LargerOf(m_seconds, 0.0001f);
    } else {
        _g_Game->NarrateLink(target, "Stop timer");
    }
    target->SetTimer(seconds);
}

const CProperty CTimerLinkEvent::m_MemberProperties[] = {
    {"A", 14, 44, 0}, {"T", 13, 48, 0}, {0, 0, 0, 0},
};

static inline float RemainingTime(const CActor& actor) { return actor.m_timers.Get() ? actor.m_timers->m_time : 0.0f; }

// 0x800614B8 (420 bytes)
void CTimerLinkEvent::Apply(CActor*, CActor*, CActor* target) const {
    const float shortest = 0.0001f;     // `float(...)` below gives each call its own copy, as in retail
    float current = RemainingTime(*target);
    float seconds = current;
    switch (m_action) {
    case kSet:
        seconds = LargestFloat(m_seconds, float(shortest));
        _g_Game->NarrateLink(target, "Timer set-> %6.2f", seconds);
        break;
    case kStop:
        seconds = 0.0f;
        _g_Game->NarrateLink(target, "Timer reset-> %6.2f", seconds);
        break;
    case kAdd:
        seconds += m_seconds;
        _g_Game->NarrateLink(target, "Timer add-> %6.2f", seconds);
        break;
    case kSubtract:
        seconds = LargestFloat(seconds - m_seconds, float(shortest));
        _g_Game->NarrateLink(target, "Timer sub.-> %6.2f", seconds);
        break;
    case kAtLeast:
        seconds = LargestFloat(current, m_seconds);
        _g_Game->NarrateLink(target, "Timer at least-> %6.2f", seconds);
        break;
    case kAtMost:
        seconds = SmallestFloat(current, m_seconds);
        _g_Game->NarrateLink(target, "Timer at most-> %6.2f", seconds);
        break;
    }
    target->SetTimer(seconds);
}

const CProperty CLinkEventToActivate::m_MemberProperties[] = {
    {"T", 13, 48, 0}, {"F", 4, 52, 0}, {0, 0, 0, 0},
};

inline int CLinkEventToStartOrStopTimer::ParseProperty(CTextFileParser& parser) {
    int result = 0;
    if (CLinkEvent::ParseProperty(parser)) {
        result = 1;
        // The base class reads the time as the delay of the event.
        if (delay != 0.0f) {
            m_seconds = delay;
            delay = 0.0f;
        }
    }
    return result;
}

inline CTimerLinkEvent::CTimerLinkEvent() {
    m_action = kSet;
    m_seconds = 0.0f;
}

inline int CTimerLinkEvent::ParseProperty(CTextFileParser& parser) {
    int result = 0;
    if (parser.GetProperty(this, m_MemberProperties))
        result = 1;
    else
        result = CLinkEvent::ParseProperty(parser);
    return result;
}

inline CLinkEventToActivate::CLinkEventToActivate(int isActive) {
    m_isActive = isActive;
    m_seconds = 0.0f;
    m_continuesPending = 0;
}

inline int CLinkEventToActivate::ParseProperty(CTextFileParser& parser) {
    int result;
    if (parser.GetProperty(this, m_MemberProperties)) {
        result = 1;
        if (parser == "F" && m_continuesPending) _g_Game->LogWarning("Hide event has 'continue with pending events' flag - this is no longer supported.");
    } else {
        result = CLinkEvent::ParseProperty(parser);
    }
    return result;
}

inline void CLinkEventToActivate::Apply(CActor*, CActor*, CActor* target) const {
    if (m_isActive) {
        _g_Game->NarrateLink(target, "Unhide");
        target->SetActive(1);
    } else {
        _g_Game->NarrateLink(target, "Hide");
        if (m_seconds > 0.0f)
            target->SetHideTime(m_seconds);
        else
            target->SetHideTime(-1.0f);
    }
}

inline CLinkEventToChangeVisibility::CLinkEventToChangeVisibility(int isVisible) { m_isVisible = isVisible; }

inline void CLinkEventToChangeVisibility::Apply(CActor*, CActor*, CActor* target) const {
    _g_Game->NarrateLink(target, m_isVisible ? "Visible on" : "Visible off");
    target->SetRendered(m_isVisible);
}

inline CLinkEventToChangeCollision::CLinkEventToChangeCollision(int collides) { m_collides = collides; }

inline void CLinkEventToChangeCollision::Apply(CActor*, CActor*, CActor* target) const {
    _g_Game->NarrateLink(target, m_collides ? "Collision on" : "Collision off");
    target->SetCollides(m_collides);
}

inline CLinkEventToTurnOnOrOff::CLinkEventToTurnOnOrOff(int isOn) { m_isOn = isOn; }

inline void CLinkEventToTurnOnOrOff::Apply(CActor*, CActor*, CActor* target) const {
    if (m_isOn) {
        _g_Game->NarrateLink(target, "On");
        target->TurnOn();
    } else {
        _g_Game->NarrateLink(target, "Off");
        target->TurnOff();
    }
}

inline CLinkEventToReset::CLinkEventToReset() {}

inline void CLinkEventToReset::Apply(CActor*, CActor*, CActor* target) const {
    _g_Game->NarrateLink(target, "Reset");
    target->Reset();
}

inline CLinkEventToPlayAnimation::CLinkEventToPlayAnimation(int animation) { m_animation = animation; }

inline void CLinkEventToPlayAnimation::Apply(CActor*, CActor*, CActor* target) const {
    _g_Game->NarrateLink(target, "Play animation %i", m_animation);
    target->SetAnimation(m_animation, 1.0f, Anim::kDefaultPlayMode, CMesh::kDefaultBlend, 0.0f, 0, 0);
}

inline int CLinkEventToPlayAnimation::ParseProperty(CTextFileParser& parser) {
    int result = 0;
    if (parser.Get("Animation", &m_animation))
        result = 1;
    else
        result = CLinkEvent::ParseProperty(parser);
    return result;
}

// 0x8006165C (212 bytes)
CLinkEventToPlaySound::CLinkEventToPlaySound() {
    ++m_TotalSoundEvents.m_count;
    if (m_TotalSoundEvents.m_count > m_TotalSoundEvents.m_highest) m_TotalSoundEvents.m_highest = m_TotalSoundEvents.m_count;
    m_placement = 0;
    m_actions = kPlay;
    m_slot = 0;
    m_owner = kTarget;
    m_fadeIn = 0.0f;
    m_fadeOut = -1.0f;
    m_volume = 0.0f;
    m_pitch = 0.0f;
    m_pan = 0.0f;
    m_volumeMode = 0;
    m_pitchMode = 0;
    m_panMode = 0;
    SetVector(m_offset, 0.0f, 0.0f, 0.0f);
    m_distance = 30;
}

// 0x80061730 (2832 bytes)
struct SoundSwitch {
    int unknown00;
    int disabled;
};

extern SoundSwitch SubsystemControl__13DebugSettings;

void RemoveAllSounds__7CSoundsFv(CSounds* sounds);                                          // stops every sound

void __pp__Q210CActorTree14CConstIteratorFv(CActor**);                                              // CActorTree::CDeepIterator::operator++

// Walks over all actors of a level, children included.

static inline CSounds* GlobalSounds() { return _g_Game->m_sounds->m_sounds; }

#define PLACE_SOUND(sounds, where) \
    if (m_slot == 0) \
        sounds->SetPosition(m_sound, where); \
    else \
        sounds->SetPosition(m_slot, where);

#define SET_SOUND_DISTANCE(sounds, special) \
    if (m_slot == 0) \
        sounds->SetSoundDistance(m_sound, m_distance, special); \
    else \
        sounds->SetSoundDistance(m_slot, m_distance, special);

#define SET_SOUND_OFFSET(sounds, vector) \
    if (m_slot == 0) \
        sounds->SetOffset(m_sound, vector); \
    else \
        sounds->SetOffset(m_slot, vector);

#define SET_SOUND_MATERIAL(sounds, value) \
    if (m_slot == 0) \
        sounds->SetMaterialType(m_sound, value); \
    else \
        sounds->SetMaterialType(m_slot, value);

// The ground under the actor: it decides about the sound of the steps, for example
static inline CGroundInfo* GroundOf(const CActor* actor) { return actor->m_specialties.IsNull() ? 0 : actor->m_specialties->m_groundInfo; }

static inline int CanPlay(const CActor* actor, const CSoundInfo& sound) { return actor->ShouldPlaySound(sound.m_number); }

void CLinkEventToPlaySound::Apply(CActor*, CActor*, CActor* target) const {
    vector3 position = target->m_position;
    int special = 0;
    if (m_placement & 8)
        special = 1;
    if (SubsystemControl__13DebugSettings.disabled || m_actions == 0)
        return;
    if (m_actions & 0x100) {
        if (target->m_sounds.Get())
            target->m_sounds->SuppressSound(CSounds::kSuppressedByEvent);
    } else if (m_actions & 0x200) {
        if (target->m_sounds.Get())
            target->m_sounds->UnSuppressSound();
    } else if (m_actions & 0x400) {
        _g_Game->m_sounds->PauseAll();
    } else if (m_actions & 0x800) {
        _g_Game->m_sounds->ResumeAll();
    } else if (m_actions & 0x4000) {
        if (target->m_level) {
            for (LinkActorIterator it(target->m_level); it.HasMore(); ++it) {
                if (it.actor->m_sounds.Get())
                    RemoveAllSounds__7CSoundsFv(it.actor->m_sounds.Get());
            }
            if (target->m_level->m_sounds)
                RemoveAllSounds__7CSoundsFv(target->m_level->m_sounds);
        }
    }
    switch (m_owner) {
    case 0: {
        if ((m_actions & 0x1001) && !SubsystemControl__13DebugSettings.disabled) {
            target->LoadSound(m_sound, m_slot);
            if (!CanPlay(target, m_sound))
                return;
            PLACE_SOUND(target->m_sounds.Get(), position)
            SET_SOUND_DISTANCE(target->m_sounds.Get(), special)
            if (m_placement & 1) {
                const CCollision* collision = target->m_level->m_collision;
                if (!collision)
                    return;
                vector3 offset = collision->m_contact.m_touchPoint - position;
                SET_SOUND_OFFSET(target->m_sounds.Get(), offset)
            }
            if (m_placement & 2) {
                const CCollision* collision = target->m_level->m_collision;
                if (!collision)
                    return;
                SET_SOUND_MATERIAL(target->m_sounds.Get(), collision->m_materialTypes)
            }
            if (m_placement & 4) {
                unsigned int kind = 0;
                LinkOffset offset(0.0f, 0.0f, 0.0f);
                if (!target->GetInformationAboutSoundToBePlayed(kind, offset, m_sound))
                    return;
                if (m_slot == 0) {
                    target->m_sounds->SetMaterialType(m_sound, kind);
                    target->m_sounds->SetOffset(m_sound, offset);
                } else {
                    target->m_sounds->SetMaterialType(m_slot, kind);
                    target->m_sounds->SetOffset(m_slot, offset);
                }
            }
        }
        if (!m_hotPoint.empty()) {
            int hotPoint = target->m_typeInfo->FindHotPointIndex(m_hotPoint.c_str());
            if (hotPoint != -1) {
                matrix4 matrix;
                target->GetHotPoint(hotPoint, matrix);
                LinkOffset at(matrix.M[3][0], matrix.M[3][1], matrix.M[3][2]);
                if (target->m_sounds.Get()) {
                    if (m_slot == 0) {
                        target->m_sounds->SetPosition(m_sound, at);
                        target->m_sounds->SetHotPoint(m_sound, hotPoint);
                    } else {
                        target->m_sounds->SetPosition(m_slot, at);
                        target->m_sounds->SetHotPoint(m_slot, hotPoint);
                    }
                } else {
                    _g_Game->LogWarning(
                        "Sound on hot point index '%d' (?) but actor '%s' does not have sounds pointer. offset(%5.3f, %5.3f, %5.3f)",
                        hotPoint, target->IdText(), at.x, at.y, at.z);
                }
            } else {
                _g_Game->LogWarning("Sound hotpoint '%s' on %s not found!", m_hotPoint.c_str(), target->IdText());
            }
        } else if (target->m_sounds.Get() && !(m_placement & 5)) {
            SET_SOUND_OFFSET(target->m_sounds.Get(), m_offset)
        }
        DoApply(target->m_sounds.Get(), target->m_level, target);
        break;
    }
    case 1: {
        CLevel* level = target->m_level;
        if (!level)
            return;
        if ((m_actions & 0x1001) && !SubsystemControl__13DebugSettings.disabled) {
            level->m_sounds->LoadSound(m_sound, m_slot, 1);
            if (!CanPlay(target, m_sound))
                return;
            PLACE_SOUND(level->m_sounds, position)
            SET_SOUND_DISTANCE(level->m_sounds, special)
            if (m_placement) {
                if (m_placement & 1) {
                    if (!level->m_collision)
                        return;
                    vector3 offset = level->m_collision->m_contact.m_touchPoint - position;
                    SET_SOUND_OFFSET(level->m_sounds, offset)
                }
                if (m_placement & 2) {
                    if (!level->m_collision)
                        return;
                    SET_SOUND_MATERIAL(level->m_sounds, level->m_collision->m_materialTypes)
                }
                if ((m_placement & 4) && GroundOf(target)) {
                    if (!GroundOf(target)->m_isValid)
                        return;
                    vector3 offset = GroundOf(target)->TouchPoint() - position;
                    if (m_slot == 0) {
                        level->m_sounds->SetMaterialType(m_sound, GroundOf(target)->m_soundKind);
                        level->m_sounds->SetOffset(m_sound, offset);
                    } else {
                        level->m_sounds->SetMaterialType(m_slot, GroundOf(target)->m_soundKind);
                        level->m_sounds->SetOffset(m_slot, offset);
                    }
                }
            }
        }
        DoApply(level->m_sounds, level, 0);
        break;
    }
    case 2: {
        CLevel* level = target->m_level;
        if (!level)
            return;
        if ((m_actions & 0x1001) && !SubsystemControl__13DebugSettings.disabled) {
            GlobalSounds()->LoadSound(m_sound, m_slot, 1);
            if (!CanPlay(target, m_sound))
                return;
            PLACE_SOUND(GlobalSounds(), position)
            SET_SOUND_DISTANCE(GlobalSounds(), special)
            if (m_placement) {
                if (m_placement & 1) {
                    if (!level->m_collision)
                        return;
                    vector3 offset = level->m_collision->m_contact.m_touchPoint - position;
                    SET_SOUND_OFFSET(GlobalSounds(), offset)
                }
                if (m_placement & 2) {
                    if (!level->m_collision)
                        return;
                    SET_SOUND_MATERIAL(GlobalSounds(), level->m_collision->m_materialTypes)
                }
                if ((m_placement & 4) && GroundOf(target)) {
                    if (!GroundOf(target)->m_isValid)
                        return;
                    vector3 offset = GroundOf(target)->TouchPoint() - position;
                    if (m_slot == 0) {
                        GlobalSounds()->SetMaterialType(m_sound, GroundOf(target)->m_soundKind);
                        GlobalSounds()->SetOffset(m_sound, offset);
                    } else {
                        GlobalSounds()->SetMaterialType(m_slot, GroundOf(target)->m_soundKind);
                        GlobalSounds()->SetOffset(m_slot, offset);
                    }
                }
            }
        }
        DoApply(GlobalSounds(), level, 0);
        break;
    }
    }
}

// 0x80062240 (1824 bytes)

static inline const vector3& TouchPointOf(const CCollision* collision) { return collision->m_contact.m_touchPoint; }

void CLinkEventToPlaySound::Apply(CParticle* particle) const {
    vector3 position = particle->Position();
    int special = 0;
    if (m_placement & 8)
        special = 1;
    if (!particle || m_actions == 0 || SubsystemControl__13DebugSettings.disabled)
        return;
    if (m_actions & 0x100) {
        if (particle->m_sounds)
            particle->m_sounds->SuppressSound(CSounds::kSuppressedByEvent);
    } else if (m_actions & 0x200) {
        if (particle->m_sounds)
            particle->m_sounds->UnSuppressSound();
    } else if (m_actions & 0x400) {
        if (particle->Level())
            particle->Level()->SuppressSounds(1);
    } else if (m_actions & 0x800) {
        if (particle->Level())
            particle->Level()->SuppressSounds(0);
    } else if (m_actions & 0x4000) {
        if (particle->Level()) {
            for (LinkActorIterator it(particle->Level()); it.HasMore(); ++it) {
                if (it.actor->m_sounds.Get())
                    RemoveAllSounds__7CSoundsFv(it.actor->m_sounds.Get());
            }
            if (particle->Level()->m_sounds)
                RemoveAllSounds__7CSoundsFv(particle->Level()->m_sounds);
        }
    }
    switch (m_owner) {
    case 0:
        if ((m_actions & 0x1001) && !SubsystemControl__13DebugSettings.disabled) {
            particle->PlaySound(m_sound, m_slot);
            PLACE_SOUND(particle->m_sounds, position)
            SET_SOUND_DISTANCE(particle->m_sounds, special)
            if (m_placement & 1) {
                const CCollision* collision = particle->Level()->m_collision;
                if (!collision)
                    return;
                vector3 offset = TouchPointOf(collision) - position;
                SET_SOUND_OFFSET(particle->m_sounds, offset)
            }
            if (m_placement & 2) {
                const CCollision* collision = particle->Level()->m_collision;
                if (!collision)
                    return;
                SET_SOUND_MATERIAL(particle->m_sounds, collision->m_materialTypes)
            }
        }
        if ((m_placement & 1) == 0) {
            SET_SOUND_OFFSET(particle->m_sounds, m_offset)
        }
        DoApply(particle->m_sounds, particle->Level(), 0);
        break;
    case 1: {
        CLevel* level = particle->Level();
        if (!level)
            return;
        if ((m_actions & 0x1001) && !SubsystemControl__13DebugSettings.disabled) {
            unsigned int* handle = level->m_sounds->LoadSound(m_sound, m_slot, 1);
            if (m_slot == 0)
                level->m_sounds->SetPosition(handle, position);
            else
                level->m_sounds->SetPosition(m_slot, position);
            SET_SOUND_DISTANCE(level->m_sounds, special)
            if (m_placement) {
                if (m_placement & 1) {
                    if (!level->m_collision)
                        return;
                    vector3 offset = TouchPointOf(level->m_collision) - position;
                    if (m_slot == 0)
                        level->m_sounds->SetOffset(handle, offset);
                    else
                        level->m_sounds->SetOffset(m_slot, offset);
                }
                if (m_placement & 2) {
                    if (!level->m_collision)
                        return;
                    if (m_slot == 0)
                        level->m_sounds->SetMaterialType(handle, level->m_collision->m_materialTypes);
                    else
                        level->m_sounds->SetMaterialType(m_slot, level->m_collision->m_materialTypes);
                }
            }
        }
        DoApply(level->m_sounds, level, 0);
        break;
    }
    case 2: {
        CLevel* level = particle->Level();
        if (!level)
            return;
        if ((m_actions & 0x1001) && !SubsystemControl__13DebugSettings.disabled) {
            GlobalSounds()->LoadSound(m_sound, m_slot, 1);
            PLACE_SOUND(GlobalSounds(), position)
            SET_SOUND_DISTANCE(GlobalSounds(), special)
            if (m_placement) {
                if (m_placement & 1) {
                    if (!level->m_collision)
                        return;
                    vector3 offset = TouchPointOf(level->m_collision) - position;
                    SET_SOUND_OFFSET(GlobalSounds(), offset)
                }
                if (m_placement & 2) {
                    if (!level->m_collision)
                        return;
                    SET_SOUND_MATERIAL(GlobalSounds(), level->m_collision->m_materialTypes)
                }
            }
        }
        DoApply(GlobalSounds(), level, 0);
        break;
    }
    }
}

extern "C" {
// 0x80062960 (932 bytes)
}

void CLinkEventToPlaySound::DoApply(CSounds* sounds, CLevel* level, CActor* actor) const {
    int special = (m_placement & 8) != 0;
    if (!sounds)
        return;
    if (m_slot == 0) {
        if (m_actions & 2)
            sounds->StopSound(m_sound, m_fadeOut);
        else if (m_actions & 4)
            sounds->PauseSound(m_sound);
        else if (m_actions & 8)
            sounds->ResumeSound(m_sound);
        else if (m_actions & 0x10)
            sounds->RemoveSound(m_sound, m_fadeOut);
        if (m_actions & 0x20) {
            if (m_volumeMode == 0)
                sounds->ChangeVolume(m_sound, m_volume, 1, 0.0f);
            else
                sounds->ChangeVolume(m_sound, m_volume, 0, 0.0f);
        }
        if (m_actions & 0x80) {
            if (m_panMode == 0)
                sounds->ChangePan(m_sound, m_pan, 1, 0.0f);
            else
                sounds->ChangePan(m_sound, m_pan, 0, 0.0f);
        }
        if (m_actions & 0x40) {
            if (m_pitchMode == 0)
                sounds->ChangePitch(m_sound, m_pitch, 1, 0.0f);
            else
                sounds->ChangePitch(m_sound, m_pitch, 0, 0.0f);
        }
        if (m_actions & 0x2001) {
            sounds->PlayASound(m_sound, level);
            if (actor)
                actor->HandlePlayedSound(m_sound, m_slot, m_distance, special);
        }
    } else {
        if (m_actions & 2)
            sounds->StopSound(m_slot, m_fadeOut);
        else if (m_actions & 4)
            sounds->PauseSound(m_slot);
        else if (m_actions & 8)
            sounds->ResumeSound(m_slot);
        else if (m_actions & 0x10)
            sounds->RemoveSound(m_slot, m_fadeOut);
        if (m_actions & 0x20) {
            if (m_volumeMode == 0)
                sounds->ChangeVolume(m_slot, m_volume, 1, 0.0f);
            else
                sounds->ChangeVolume(m_slot, m_volume, 0, 0.0f);
        }
        if (m_actions & 0x80) {
            if (m_panMode == 0)
                sounds->ChangePan(m_slot, m_pan, 1, 0.0f);
            else
                sounds->ChangePan(m_slot, m_pan, 0, 0.0f);
        }
        if (m_actions & 0x40) {
            if (m_pitchMode == 0)
                sounds->ChangePitch(m_slot, m_pitch, 1, 0.0f);
            else
                sounds->ChangePitch(m_slot, m_pitch, 0, 0.0f);
        }
        if (m_actions & 0x2001) {
            sounds->PlayASound(m_slot, level);
            if (actor)
                actor->HandlePlayedSound(m_sound, m_slot, m_distance, special);
        }
    }
}

const CProperty CLinkEventToPlaySound::m_MemberProperties[] = {
    {"F", 4, 44, 0}, {"A", 4, 48, 0}, {"SC", 4, 52, 0}, {"LG", 4, 56, 0},
    {"FI", 13, 60, 0}, {"FO", 13, 64, 0}, {"VV", 13, 68, 0}, {"VT", 4, 80, 0},
    {"PiP", 13, 72, 0}, {"PiT", 4, 84, 0}, {"PaP", 13, 76, 0}, {"PaT", 4, 88, 0},
    {"HPN", 15, 92, 0}, {"OX", 13, 96, 0}, {"OY", 13, 100, 0}, {"OZ", 13, 104, 0},
    {"DV", 4, 108, 0}, {0, 0, 0, 0},
};

// 0x80062D04 (380 bytes)
int CLinkEventToPlaySound::ParseProperty(CTextFileParser& parser) {
    int result = 0;
    if (parser.GetProperty(this, CLinkEventToPlaySound::m_MemberProperties)) {
        result = 1;
        if (parser == "DV") {
            if (m_distance == 0)
                m_distance = _g_Game->DefaultSoundUpdateDistance();
            else if (m_distance < 0)
                m_distance = 0;
        } else if (parser == "FO") {
            if (m_fadeOut == 0.0f)
                m_fadeOut = -1.0f;
        }
    } else if (parser == "SoundFile") {
        if (m_sound.Parse(parser.Value()))
            result = 1;
    } else {
        result = CLinkEvent::ParseProperty(parser);
    }
    return result;
}

extern "C" {
int NumberOfTimesToGiveWarning_2675 = 2;            // how many more times each warning appears
int NumberOfTimesToGiveWarning_2681 = 2;
int NumberOfTimesToGiveWarning_2687 = 2;
}

static inline int ModeOf(const CActor* actor) { return actor->m_mode.Get() ? actor->m_mode->m_current : 0; }

static inline bool HasMode(const CActor* actor, const char* name) { return actor->ModeInfo(name) != 0; }

void CLinkEventToChangeMode::Apply(CActor*, CActor*, CActor* target) const {
    switch (m_who) {
    case 0:
    case 1:
        break;
    case 2:
        target = target->m_level->Player(0);
        break;
    }
    if (m_usesParent == 0) {
        if (target) {
            const char* old = m_oldMode.c_str();
            if (m_oldMode.empty() || x_stricmp(target->ModeName(), old) == 0) {
                if (m_newMode.empty()) {
                    if (ModeOf(target))
                        target->PlayAnyModeAnimation();
                } else {
                    target->SetMode(m_newMode.c_str());
                }
            }
        }
    } else {
        _g_Game->NarrateLink(target, "Change mode");
        CActor* child = target->DrivingMachinePart();
        if (child) {
            const char* mode = m_defaultMode.c_str();
            if (HasMode(target, child->ModeName()))
                mode = child->ModeName();
            if (mode && *mode) {
                if (!target->SetMode(mode) && NumberOfTimesToGiveWarning_2675 > 0) {
                    NumberOfTimesToGiveWarning_2675--;
                    _g_Game->LogWarning("Could not set the child's mode to '%s' (for actor '%s').", mode, target->m_name.c_str());
                }
            } else if (NumberOfTimesToGiveWarning_2681 > 0) {
                NumberOfTimesToGiveWarning_2681--;
                _g_Game->LogWarning("Could not find a valid parent or child mode to change to (for actor '%s').",
                                        target->m_name.c_str());
            }
        } else if (NumberOfTimesToGiveWarning_2687 > 0) {
            NumberOfTimesToGiveWarning_2687--;
            _g_Game->LogWarning("This child does NOT appear to have a parent (for actor '%s').", target->m_name.c_str());
        }
    }
}

const CProperty CLinkEventToChangeMode::m_MemberProperties[] = {
    {"Old", 15, 48, 0}, {"New", 15, 52, 0}, {"SpTa", 14, 44, 0}, {"UseP", 8, 56, 0},
    {"DefM", 15, 60, 0}, {0, 0, 0, 0},
};

inline CLinkEventToPlaySound::~CLinkEventToPlaySound() { --m_TotalSoundEvents.m_count; }

inline CLinkEventToChangeMode::CLinkEventToChangeMode() {
    m_who = 0;
    m_usesParent = 0;
    m_defaultMode = kEmptyText;
}

inline int CLinkEventToChangeMode::ParseProperty(CTextFileParser& parser) {
    int result = 0;
    if (parser.GetProperty(this, m_MemberProperties))
        result = 1;
    else
        result = CLinkEvent::ParseProperty(parser);
    return result;
}

inline CLinkEventToTriggerName::CLinkEventToTriggerName() {}

inline void CLinkEventToTriggerName::Apply(CActor*, CActor* source, CActor* target) const {
    const char* name = m_name.c_str();
    _g_Game->NarrateLink(target, "Name: '%s'", name);
    target->HandleCause(6, source, name);
}

const CProperty CLinkEventToTriggerName::m_MemberProperties[] = {
    {"Name", 15, 44, 0}, {0, 0, 0, 0},
};

inline int CLinkEventToTriggerName::ParseProperty(CTextFileParser& parser) {
    int result = 0;
    if (parser.GetProperty(this, m_MemberProperties))
        result = 1;
    else
        result = CLinkEvent::ParseProperty(parser);
    return result;
}

inline CLinkEventToSetShadowParameters::CLinkEventToSetShadowParameters() {
    m_action = 0;
    m_upperLimit = 0.0f;
    m_lowerLimit = 0.0f;
}

inline void CLinkEventToSetShadowParameters::Apply(CActor*, CActor*, CActor* target) const {
    CShadowManager* shadows = _g_pMaterialManager->m_shadows;
    if (!shadows)
        return;
    switch (m_action) {
    case 0:
        SetLimits(shadows, m_upperLimit, m_lowerLimit);
        _g_Game->NarrateLink(target, "ShadowParams Set");
        break;
    case 1:
        shadows->ResetLimits();
        _g_Game->NarrateLink(target, "ShadowParams Reset");
        break;
    case 2:
        Rendering__13DebugSettings.m_showsShadows = 1;
        _g_Game->NarrateLink(target, "Shadows On");
        break;
    case 3:
        Rendering__13DebugSettings.m_showsShadows = 0;
        _g_Game->NarrateLink(target, "Shadows Off");
        break;
    }
}

const CProperty CLinkEventToSetShadowParameters::m_MemberProperties[] = {
    {"A", 14, 44, 0}, {"UL", 13, 48, 0}, {"LL", 13, 52, 0}, {0, 0, 0, 0},
};

inline int CLinkEventToSetShadowParameters::ParseProperty(CTextFileParser& parser) {
    int result = 0;
    if (parser.GetProperty(this, m_MemberProperties))
        result = 1;
    else
        result = CLinkEvent::ParseProperty(parser);
    return result;
}

inline CLinkEventToDisplayMessage::CLinkEventToDisplayMessage() {
    m_time = 5.0f;
    m_scale = 1.0f;
    m_screenX = 0.0f;
    m_screenY = 0.0f;
    m_horizontal = 0;
    m_vertical = 0;
}

inline void CLinkEventToDisplayMessage::Apply(CActor*, CActor*, CActor* target) const {
    _g_Game->NarrateLink(target, "Display message for %5.2fS: '%s'", m_time, m_text.c_str());
    CLevel* level = target->m_level;
    level->SpawnActor(new CTextMessage(m_text.c_str(), m_time, m_scale, m_font, m_horizontal,
                    m_screenX, m_screenY, m_vertical), 0);
}

inline void CLinkEventToDisplayMessage::Apply(CParticle* particle) const {
    _g_Game->NarrateLink(0, "Display particle message for %5.2fS: '%s'", m_time, m_text.c_str());
    CLevel* level = particle->Level();
    level->SpawnActor(new CTextMessage(m_text.c_str(), m_time, m_scale, m_font, m_horizontal, m_screenX, m_screenY, m_vertical), 0);
}

const CProperty CLinkEventToDisplayMessage::m_MemberProperties[] = {
    {"Text", 15, 44, 0}, {"Time", 13, 48, 0}, {"Scale", 13, 52, 0}, {"ScrX", 13, 60, 0},
    {"ScrY", 13, 64, 0}, {"Horz", 1, 68, 0}, {"Vert", 1, 72, 0}, {0, 0, 0, 0},
};

inline int CLinkEventToDisplayMessage::ParseProperty(CTextFileParser& parser) {
    int result = 0;
    if (parser.GetProperty(this, m_MemberProperties)) {
        result = 1;
    } else {
        if (parser == "Font") {
            result = 1;
            CFonts* fonts = _g_Game->m_fonts;
            m_font = fonts->Add(parser.Value());
        } else {
            result = CLinkEvent::ParseProperty(parser);
        }
    }
    return result;
}

inline CLinkEventToChangeMesh::CLinkEventToChangeMesh(const char* fileName) {
    m_fileName = fileName;
}

inline void CLinkEventToChangeMesh::Apply(CActor*, CActor*, CActor* target) const {
    if (!IsModeLocked(target)) {
        _g_Game->NarrateLink(target, "Change mesh to %s", m_fileName.c_str());
        target->LoadGeometry(m_fileName.c_str(), 1);
    } else {
        _g_Game->NarrateLink(target, "Mesh change to %s ignored, target mode locked.", m_fileName.c_str());
    }
}

inline int CLinkEventToChangeMesh::ParseProperty(CTextFileParser& parser) {
    int result = 0;
    if (parser.Get("Fi", &m_fileName))
        result = 1;
    else
        result = CLinkEvent::ParseProperty(parser);
    return result;
}

// 0x800630B8 (772 bytes)
static inline CCounters* CountersOf(const CActor* actor) { return actor->m_specialties.IsNull() ? 0 : actor->m_specialties->m_counters; }

static inline int RoundToInt(float value) { return static_cast<int>(value < 0.0f ? value - 0.5f : value + 0.5f); }

void CLinkEventToChangeCounter::Apply(CActor*, CActor*, CActor* target) const {
    if (!CountersOf(target))
        return;
    const CCounters* counters = CountersOf(target);
    int number = m_counter;
    int first = number ? number : 1;
    int last = number;
    if (last == 0)
        last = counters->m_counters.Size();
    switch (m_action) {
    case 1:
        _g_Game->NarrateLink(target, "Counter %i: set to %i", number, m_value);
        for (int i = first; i <= last; i++)
            target->SetCounter(i, m_value);
        break;
    case 2:
        _g_Game->NarrateLink(target, "Counter %i: add %i", number, m_value);
        for (int i = first; i <= last; i++)
            target->AddToCounter(i, m_value);
        break;
    case 3:
        _g_Game->NarrateLink(target, "Counter %i: toggle", number);
        for (int i = first; i <= last; i++)
            target->ToggleCounter(i);
        break;
    case 4:
        _g_Game->NarrateLink(target, "Counter %i: hold", number);
        target->HoldCounter(m_counter);
        break;
    case 5:
        _g_Game->NarrateLink(target, "Counter %i: release %i", number);
        target->ReleaseCounter(m_counter);
        break;
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
        if (first == last) {
            _g_Game->NarrateLink(target, "Counter %i: copy into m1..m5", number);
            int channel = m_action - 5;
            target->m_level->m_calculator->m_channels[channel] = counters->At(m_counter).m_value;
        }
        break;
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
        if (first == last) {
            _g_Game->NarrateLink(target, "Counter %i: copy from m1..m5", m_counter);
            int channel = m_action - 10;
            int value = RoundToInt(target->m_level->m_calculator->m_channels[channel]);
            target->SetCounter(m_counter, value);
        }
        break;
    }
}

const CProperty CLinkEventToChangeCounter::m_MemberProperties[] = {
    {"A", 14, 44, 0}, {"N", 4, 48, 0}, {"V", 4, 52, 0}, {0, 0, 0, 0},
};

// 0x800633BC (372 bytes)
void CLinkEventToChangeTimeOfDay::Apply(CActor*, CActor* source, CActor*) const {
    CLevel* level = source->m_level;
    CGeneralClock* clock = level->m_clock;
    CGeneralClockTime before = clock->m_time;
    switch (m_action) {
    case 0:
        _g_Game->NarrateLink(0, "Time of day: add");
        if (m_days)
            clock->AddDays(m_days);
        if (m_hours)
            clock->AddHours(m_hours);
        if (m_minutes)
            clock->AddMinutes(m_minutes);
        if (m_seconds != 0.0f)
            clock->AddSeconds(m_seconds);
        level->TriggerClockEvents(&before);
        break;
    case 1:
        _g_Game->NarrateLink(0, "Time of day: set");
        if (m_days > 0)
            clock->SetDays(m_days);
        if (m_hours > 0)
            clock->SetHours(m_hours);
        if (m_minutes > 0)
            clock->SetMinutes(m_minutes);
        if (m_seconds > 0.0f)
            clock->SetSeconds(m_seconds);
        level->TriggerClockEvents(&before);
        break;
    }
}

const CProperty CLinkEventToChangeTimeOfDay::m_MemberProperties[] = {
    {"A", 14, 44, 0}, {"D", 4, 48, 0}, {"H", 4, 52, 0}, {"M", 4, 56, 0},
    {"S", 13, 60, 0}, {0, 0, 0, 0},
};

inline CLinkEventToChangeCounter::CLinkEventToChangeCounter() {
    m_action = 0;
    m_counter = 0;
    m_value = 0;
}

inline int CLinkEventToChangeCounter::ParseProperty(CTextFileParser& parser) {
    int result = 0;
    if (parser.GetProperty(this, m_MemberProperties)) {
        result = 1;
        if (parser == "A")
            m_action++;
    } else {
        result = CLinkEvent::ParseProperty(parser);
    }
    return result;
}

inline CLinkEventToChangeTimeOfDay::CLinkEventToChangeTimeOfDay() {
    m_action = 0;
    m_days = 0;
    m_hours = 0;
    m_minutes = 0;
    m_seconds = 0.0f;
}

inline int CLinkEventToChangeTimeOfDay::ParseProperty(CTextFileParser& parser) {
    int result = 0;
    if (parser.GetProperty(this, m_MemberProperties))
        result = 1;
    else
        result = CLinkEvent::ParseProperty(parser);
    return result;
}

inline CLinkEventToMerge::CLinkEventToMerge() {
    m_type = 0;
}

inline void CLinkEventToMerge::Apply(CActor*, CActor* source, CActor* target) const {
    if (source && target && CanMerge(source)) {
        _g_Game->NarrateLink(target, "Region merge into: %s", source->m_name.c_str());
        static_cast<CRegion*>(source)->Merge(target, m_type == 0);
    }
}

inline int CLinkEventToMerge::ParseProperty(CTextFileParser& parser) {
    int result = 0;
    int type = 0;
    if (parser.Get("Type", &type)) {
        m_type = type;
        result = 1;
    } else {
        result = CLinkEvent::ParseProperty(parser);
    }
    return result;
}

const CProperty CLinkEventToConnectChannels::m_MemberProperties[] = {{0, 0, 0, 0}};     // no parameters

inline CLinkEventToConnectChannels::CLinkEventToConnectChannels() {}

inline void CLinkEventToConnectChannels::Apply(CActor*, CActor* source, CActor* target) const {
    if (source && target) {
        _g_Game->NarrateLink(target, "Channel connect from %s", source->m_name.c_str());
        CMachineConnection::ConnectMachineParts(*source, *target, -1, -1, CMachineConnection::kChannels, m_formula);
    }
}

const CProperty CLinkEventToDisconnectChannels::m_MemberProperties[] = {
    {"Co", 4, 44, 0}, {"Ch", 14, 48, 0}, {0, 0, 0, 0},
};

// 0x80063530 (608 bytes)
static inline void RemoveConnections(CActor* from, CActor* to, int channel) {
    for (int i = 0; i < from->ChannelConnectionCount(); i++) {
        CMachineConnection* connection = from->ChannelConnection(i);
        if ((to == 0 || connection->m_actor.Get() == to) &&
            (channel == 0 || connection->m_formula.m_channel == channel)) {
            from->RemoveChannelConnection(i);
            i--;
        }
    }
}

void CLinkEventToDisconnectChannels::Apply(CActor*, CActor* source, CActor* target) const {
    _g_Game->NarrateLink(target, "Channel: Disconnect");
    if (m_actions & 1)
        RemoveConnections(source, target, m_channel);
    if (m_actions & 2)
        RemoveConnections(target, source, m_channel);
    if (m_actions & 4) {
        for (int i = 0; i < target->ChannelDriverCount(); i++)
            RemoveConnections(target->ChannelDriver(i), target, m_channel);
    }
    if (m_actions & 8)
        RemoveConnections(target, 0, m_channel);
}

const CProperty CLinkEventToAttach::m_MemberProperties[] = {
    {"Shp", 15, 48, 0}, {"Thp", 15, 52, 0}, {"F", 4, 56, 0}, {"A", 14, 60, 0},
    {0, 0, 0, 0},
};

// 0x80063790 (632 bytes)
void CLinkEventToAttach::Apply(CActor*, CActor* source, CActor* target) const {
    switch (m_action) {
    case 0:
    case 4: {
        CActor* oldSource = source;
        if (source && target) {
            const char* sourcePoint = m_sourceHotPoint.c_str();
            const char* oldPoint = sourcePoint;
            const char* targetPoint = m_targetHotPoint.c_str();
            if (m_action == 4) {
                source = target;
                sourcePoint = targetPoint;
                target = oldSource;
                targetPoint = oldPoint;
            }
            _g_Game->NarrateLink(target, "Attach %s to %s", target->m_name.c_str(), source->m_name.c_str());
            int sourceIndex = -1;
            int targetIndex = -1;
            if (*targetPoint && target->m_typeInfo) {
                targetIndex = target->m_typeInfo->FindHotPointIndex(targetPoint);
                if (targetIndex < 0)
                    _g_Game->LogWarning("Attach event could not find target hot point '%s'", targetPoint);
            }
            if (m_options & 1)
                EditAngles(target) = Angles(source);
            if (*sourcePoint && source->m_typeInfo) {
                sourceIndex = source->m_typeInfo->FindHotPointIndex(sourcePoint);
                if (sourceIndex < 0)
                    _g_Game->LogWarning("Attach event could not find Source hot point '%s'", sourcePoint);
            }
            int mode = m_type;
            CMachinePartFormula formula;
            CMachineConnection::ConnectMachineParts(*source, *target, sourceIndex, targetIndex, CMachineConnection::ConnectionType(mode), formula);
        }
        break;
    }
    case 1:
        _g_Game->NarrateLink(target, "Detach");
        if (target) {
            CActor* parent = target->DrivingMachinePart();
            if (parent && parent->RemoveDrivenMachinePart(target))
                target->SetDrivingMachinePart(0);
        }
        break;
    case 2:
    case 3:
        break;
    }
}

const CProperty CLinkEventToChangeChannel::m_MemberProperties[] = {
    {"RV", 13, 88, 0},
    {"M", 4, 92, 0},
    {0, 0, 0, 0},
};

// 0x80063A08 (552 bytes)
static inline float FromCalculator(const CLevel* level, float value, int channel) {
    if (channel)
        value *= level->m_calculator->Channel(channel);
    return value;
}

void CLinkEventToChangeChannel::Apply(CActor*, CActor*, CActor* target) const {
    CLevel* level = target->m_level;
    float value = FromCalculator(level, m_change.m_value + (m_random != 0.0f ? x_frand__Fff(-m_random, m_random) : 0.0f), m_calculatorChannel);
    _g_Game->NarrateLink(target, "Channel change");
    if (!target)
        return;
    if (m_change.m_duration != 0.0f) {
        CChannelChangeBehaviour* behaviour = new CChannelChangeBehaviour(m_change);
        behaviour->m_info.m_value = value;
        target->AddBehaviour(behaviour, 1);
        return;
    }
    float scale = m_change.m_isPerSecond ? _g_Game->m_frameTime : 1.0f;
    switch (m_change.m_kind) {
    case 0: {
        float limited = m_change.m_minimum < m_change.m_maximum
                            ? Clamp(value * scale, m_change.m_minimum, m_change.m_maximum)
                            : value;
        CMachinePartFormula::SetChannel(*target, m_change.m_channel, limited);
        break;
    }
    case 1:
        if (m_change.m_minimum < m_change.m_maximum)
            CMachinePartFormula::AddToChannel(*target, m_change.m_channel, value * scale, m_change.m_minimum, m_change.m_maximum);
        else
            CMachinePartFormula::AddToChannel(*target, m_change.m_channel, value * scale);
        break;
    case 2: {
        float current = CMachinePartFormula::ChannelValue(*target, m_change.m_channel);
        if (m_change.m_minimum < m_change.m_maximum)
            current = Clamp(current * value * scale, m_change.m_minimum, m_change.m_maximum);
        else
            current = current * value;
        CMachinePartFormula::SetChannel(*target, m_change.m_channel, current);
        break;
    }
    }
}

const CProperty CLinkEventToSpawnActor::m_MemberProperties[] = {
    {"PKind", 14, 44, 0},
    {"OffsetX", 13, 48, 0},
    {"OffsetY", 13, 52, 0},
    {"OffsetZ", 13, 56, 0},
    {"RKind", 14, 60, 0},
    {"RotP", 13, 64, &kRadiansPerDegree},
    {"RotY", 13, 68, &kRadiansPerDegree},
    {"RotR", 13, 72, &kRadiansPerDegree},
    {"Actor", 15, 96, 0},
    {"Name", 15, 92, 0},
    {"VKind", 14, 76, 0},
    {"VX", 13, 80, 0},
    {"VY", 13, 84, 0},
    {"VZ", 13, 88, 0},
    {"F", 4, 100, 0},
    {0, 0, 0, 0},
};

// 0x80063C30 (304 bytes)
// Turns a new actor and gives it its first velocity.
void CLinkEventToSpawnActor::DoAdditionalSpawnedActorSetup(CActor* spawned, const CActor* source, const CActor* target) const {
    {
        radian3 angles(0.0f, 0.0f, 0.0f);
        ApplyRotation(angles, source, target);
        EditAngles(spawned) = angles;
    }
    vector3 velocity(0.0f, 0.0f, 0.0f);
    ApplyVelocity(velocity, source, target, spawned);
    if (!spawned->m_physics)
        spawned->AddPhysics();
    spawned->m_physics->m_velocity += velocity;
}

// 0x80063D60 (600 bytes)
void CLinkEventToSpawnActor::ApplyVelocity(vector3& velocity, const CActor* source, const CActor* target,
                 const CActor* spawned) const {
    switch (m_velocityKind) {
    case 0:
        velocity += m_velocity;
        break;
    case 1:
        if (source)
            velocity += source->UnscaledWorldDirection(m_velocity);
        break;
    case 2:
        if (spawned)
            velocity += spawned->UnscaledWorldDirection(m_velocity);
        break;
    case 3:
        if (target && spawned) {
            vector3 other = Velocity(target);
            other.x *= m_velocity.x;
            other.y *= m_velocity.y;
            other.z *= m_velocity.z;
            velocity += other;
        }
        break;
    case 4:
        if (target && spawned) {
            vector3 other = target->UnscaledLocalDirection(Velocity(target));
            other.x *= m_velocity.x;
            other.y *= m_velocity.y;
            other.z *= m_velocity.z;
            velocity += spawned->UnscaledWorldDirection(other);
        }
        break;
    }
}

// 0x80063FB8 (460 bytes)
void CLinkEventToSpawnActor::ApplyRotation(radian3& angles, const CActor* source, const CActor* target) const {
    switch (m_angleKind) {
    case 0:
        if (source) {
            angles += Angles(source);
            angles += source->m_orientation;
            angles += m_angles;
        }
        break;
    case 1:
        break;
    case 3:
        if (target) {
            angles += Angles(target);
            angles += target->m_orientation;
            angles += m_angles;
        }
        break;
    case 2:
        angles = m_angles;
        break;
    }
}

// 0x80064184 (844 bytes)
static inline const char* SpawnNickname(const x_std::string& name) { return name.empty() ? "<spawned>" : name.c_str(); }

static inline const char* SpawnedName(CActor* target, const char* name) {
    return target ? target->ChooseActorTypeName(name) : name;
}

// The spawn event
void CLinkEventToSpawnActor::Apply(CActor*, CActor* source, CActor* target) const {
    CActor* place = target ? target : source;
    const char* name = SpawnedName(target, m_actor.c_str());
    if (!name || !*name)
        return;
    CLevel* level = place->m_level;
    vector3 position = place->m_position;
    if (hotPoint >= 0 && source->m_typeInfo->HasHotPoints()) {
        const CHotPoint* point = source->m_typeInfo->HotPoint(hotPoint);
        if (point) {
            if (point->m_bone) {
                CEventMatrix matrix;
                if (source->m_geometry)
                    source->m_geometry->GetHotPoint(hotPoint, matrix);
                position = matrix.Position();
            } else {
                position += source->WorldDirection(point->m_position);
            }
        }
    }
    switch (m_offsetKind) {
    case 0:
        position += m_offset;
        break;
    case 1:
        if (source)
            position += source->UnscaledWorldDirection(m_offset);
        break;
    case 2:
        position = m_offset;
        break;
    }
    if (m_options & 1) {
        if (level->m_collision)
            position = level->m_collision->m_contact.m_touchPoint;
    }
    const char* nickname = SpawnNickname(m_name);
    CActor* spawned =
        level->SpawnActor(SpawnedType(target), nickname, m_actor.c_str(), position, 0);
    if (spawned) {
        DoAdditionalSpawnedActorSetup(spawned, source, target);
        target->HandleSpawnedActor(*spawned);
        _g_Game->NarrateLink(target, "Actor spawn: %s", name);
    } else {
        target->AddAssociatesIntermediate()->m_spawned.Link(0);
        _g_Game->LogWarning("Could not spawn actor %s", m_actor.c_str());
    }
}

// 0x800644D0 (676 bytes)
static inline void SetAngles(CActor* actor, float x, float y, float z) {
    radian3& angles = EditAngles(actor);
    angles.x = x;
    angles.y = y;
    angles.z = z;
}

static inline void Assign(vector3& a, const vector3& b) { a = b; }

// The spawn event for a particle
void CLinkEventToSpawnActor::Apply(CParticle* particle) const {
    vector3 start = particle->Position();
    vector3 position = start;
    CLevel* level = particle->Level();
    const char* name = m_actor.c_str();
    if (!name || !*name)
        return;
    const char* nickname = SpawnNickname(m_name);
    if (m_options & 1) {
        if (level->m_collision)
            position = level->m_collision->m_contact.m_touchPoint;
    }
    switch (m_offsetKind) {
    case 0:
        position += m_offset;
        break;
    case 1:
        break;
    case 2:
        Assign(position, m_offset);
        break;
    }
    CActor* spawned = level->SpawnActor(particle->GetTrackingId(), nickname, name, position, 0);
    if (spawned) {
        DoAdditionalSpawnedActorSetup(spawned, 0, 0);
        if (m_options & 2) {
            vector3 normal;
            if (particle->Direction(normal)) {
                float zero = 0.0f;
                float length = x_sqrt__Ff(normal.x * normal.x + normal.z * normal.z);
                float pitch = x_atan2__Fff(normal.y, length);
                float yaw = x_atan2__Fff(normal.x, normal.z) + 3.1415927f;
                SetAngles(spawned, pitch, yaw, zero);
            }
        }
        _g_Game->NarrateLink(0, "Actor spawn(particle): %s", name);
    } else {
        _g_Game->LogWarning("Could not spawn actor %s", m_actor.c_str());
    }
}

const CProperty CLinkEventToSpawnParticle::m_MemberProperties[] = {
    {"FollowActor", 8, 44, 0},
    {"UseOffset", 8, 48, 0},
    {"OffsetX", 13, 68, 0},
    {"OffsetY", 13, 72, 0},
    {"OffsetZ", 13, 76, 0},
    {"OffsetPitch", 13, 80, &kRadiansPerDegree},
    {"OffsetYaw", 13, 84, &kRadiansPerDegree},
    {"OffsetRoll", 13, 88, &kRadiansPerDegree},
    {"MimmicSource", 8, 60, 0},
    {"AddSourceVelocity", 8, 64, 0},
    {"Name", 15, 92, 0},
    {"OffsetRelative", 8, 56, 0},
    {"HPName", 15, 100, 0},
    {"KillAfter", 8, 104, 0},
    {"F", 4, 108, 0},
    {"NN", 15, 96, 0},
    {"AR", 14, 112, 0},
    {0, 0, 0, 0},
};

// 0x80064774 (172 bytes)

CLinkEventToSpawnParticle::CLinkEventToSpawnParticle() {
    Clear(m_offset);
    m_follows = 0;
    m_hasOffset = 0;
    unknown52 = 0;
    m_isOffsetRelative = 0;
    m_killsAfter = 0;
    m_mimicsSource = 0;
    m_addsSourceVelocity = 0;
    m_options = 0;
    Clear(m_offset);
    SetVector(m_angles, 0.0f, 0.0f, 0.0f);
    m_relationship = CActor::kDefaultRelationship;
}

// 0x80064820 (724 bytes)
// The particle event
void CLinkEventToSpawnParticle::Apply(CActor*, CActor* source, CActor* target) const {
    CActor* original = target;
    if (!target)
        target = source;
    const char* name = m_particle.c_str();
    if (original)
        name = original->ChooseParticleName(name);
    if (!target || target->m_hasEnded || !name || !*name)
        return;
    if (m_options & 1) {
        CLevel* level = source->m_level;
        const CCollision* collision = level->m_collision;
        if (!collision)
            return;
        vector3 position = collision->m_contact.m_touchPoint;
        level->m_particles->SpawnParticle(SpawnedType(target), m_particle.c_str(), position);
    } else {
        int second = (m_options & 2) != 0;
        if (hotPoint == -1 && !m_hotPointName.empty())
            hotPoint = target->m_typeInfo->FindHotPointIndex(m_hotPointName.c_str());
        const char* type = m_particle.c_str();
        unsigned int none = 0;
        int hotPoint = this->hotPoint;
        CParticle* particle = target->SpawnParticle(type, m_relationship, m_follows, second, m_hasOffset, m_isOffsetRelative, m_offset, m_angles, hotPoint, none);
        if (particle) {
            if (m_mimicsSource) {
                if (IsLoose(particle))
                    static_cast<CEmit*>(particle)->Place(source->m_position, Angles(source), source->m_scale.z);
                else
                    particle->Place(source->m_position, Angles(source), source->m_scale.z);
            }
            if (m_addsSourceVelocity) {
                if (IsLoose(particle))
                    static_cast<CEmit*>(particle)->AddVelocity(Velocity(source));
                else
                    particle->AddVelocity(Velocity(source));
            }
            if (!m_nickname.empty())
                target->HandleSpawnedParticle(*particle, m_nickname.c_str());
        }
    }
}

static inline const char* ParticleNameFor(CActor* actor, const char* name) { return actor ? actor->ChooseParticleName(name) : name; }

static inline void GetAngles(const vector3& way, float& x, float& y) {
    float distance = x_sqrt__Ff(way.x * way.x + way.z * way.z);
    float pitch = -x_atan2__Fff(way.y, distance);
    float yaw = x_atan2__Fff(way.x, way.z);
    x = pitch;
    y = yaw;
}

static inline void ScaleBy(vector3& v, float scale) {
    v.x *= scale;
    v.y *= scale;
    v.z *= scale;
}

static inline vector3 Way(const vector3& to, const vector3& from) { return vector3(to.x - from.x, to.y - from.y, to.z - from.z); }

// The particle event for a particle
void CLinkEventToSpawnParticle::Apply(CParticle* particle) const {
    CActor* owner = particle->GetActorFromRoot();
    const char* name = ParticleNameFor(owner, m_particle.c_str());
    if (!name || !*name)
        return;
    CEventMatrix matrix;
    if (m_isOffsetRelative) {
        static_cast<matrix4&>(matrix) = particle->m_base;
    } else {
        matrix.Identity();
        matrix.Translate(particle->Position());
    }
    if (m_hasOffset) {
        matrix.Translate(m_offset);
        CEventMatrix rotation;
        rotation.SetRotation(m_angles);
        matrix.PreMultiply(rotation);
    }
    CSpawnParticleVars vars;
    vars.Clear();
    if (m_relationship != 1)
        vars.m_actor.Link(owner);
    vars.m_trackingId = particle->GetTrackingId();
    vars.m_gameSpecificData = particle->m_gameSpecificData;
    CParticle* spawned;
    CParticleContainer* world;
    CActor* player;
    if ((m_options & 4) && (world = particle->m_container, player = world->m_surfaceActor)) {
        if (player->m_hasEnded)
            return;
        vector3 offset;
        radian3 angles;
        offset = Way(particle->Position(), player->m_position);
        GetAngles(world->m_surfaceNormal, angles.x, angles.y);
        radian3& turn = angles;
        turn.z = 0.0f;
        if (player == player->m_level->m_worldActor) {
            int hotPoint = this->hotPoint;
            spawned = player->SpawnParticle(m_particle.c_str(), m_relationship, 0, (m_options & 2) != 0, 1, m_isOffsetRelative, offset, turn, hotPoint, 0);
        } else {
            vars.m_actor.Link(player);
            vars.unknown4 = 1;
            vars.m_hotPoint = -1;
            ScaleBy(offset, 1.0f / player->m_scale.x);
            matrix.Identity();
            matrix.SetRotation(angles);
            matrix.SetTranslation(offset);
            matrix.RotateY(-Angles(player).y);
            matrix.RotateX(-Angles(player).x);
            matrix.RotateZ(-Angles(player).z);
            spawned = particle->Level()->m_particles->SpawnParticle(m_particle.c_str(), 1, matrix, &vars);
        }
        if (spawned && spawned->ClipToCollisionSurface())
            spawned->UnlinkFollowers();
    } else {
        spawned = particle->Level()->m_particles->SpawnParticle(m_particle.c_str(), 1, matrix, &vars);
    }
    if (spawned) {
        if (m_mimicsSource) {
            if (IsLoose(spawned))
                static_cast<CEmit*>(spawned)->Place(particle->m_newPosition, particle->m_angles, particle->m_scale);
            else
                spawned->Place(particle->m_newPosition, particle->m_angles, particle->m_scale);
        }
        if (m_addsSourceVelocity) {
            if (IsLoose(spawned))
                static_cast<CEmit*>(spawned)->AddVelocity(particle->m_velocity);
            else
                spawned->AddVelocity(particle->m_velocity);
        }
    }
    if (m_killsAfter)
        particle->SetIsAlive(0);
}

const CProperty CLinkEventToBounceParticle::m_MemberProperties[] = {
    {"NormM", 13, 44, 0},
    {"TangM", 13, 48, 0},
    {0, 0, 0, 0},
};

const CProperty CLinkEventToShakeScreen::m_MemberProperties[] = {
    {"Time", 13, 44, 0},
    {"InTime", 13, 48, 0},
    {"OutTime", 13, 52, 0},
    {"ShakeType", 1, 56, 0},
    {"ShakeDirections", 1, 60, 0},
    {"Magnitude", 13, 64, 0},
    {"Radius", 13, 68, 0},
    {"EdgeMagnitude", 13, 72, 0},
    {"Affect", 1, 76, 0},
    {"Freq", 13, 80, 0},
    {0, 0, 0, 0},
};

inline int CLinkEventToConnectChannels::ParseProperty(CTextFileParser& parser) {
    if (parser.GetProperty(this, m_MemberProperties)
        || m_formula.ParseProperty(parser))
        return 1;
    return CLinkEvent::ParseProperty(parser);
}

inline CLinkEventToDisconnectChannels::CLinkEventToDisconnectChannels() {
    m_actions = 0;
    m_channel = 0;
}

inline int CLinkEventToDisconnectChannels::ParseProperty(CTextFileParser& parser) {
    int result = 0;
    if (parser.GetProperty(this, m_MemberProperties)) {
        result = 1;
        if (m_actions == 0)
            m_actions = 4;
    } else {
        result = CLinkEvent::ParseProperty(parser);
    }
    return result;
}

inline CLinkEventToAttach::CLinkEventToAttach() {
    m_action = 0;
    m_type = 0;
    m_options = 0;
}

inline int CLinkEventToAttach::ParseProperty(CTextFileParser& parser) {
    int result = 0;
    int type = 0;
    if (parser.GetProperty(this, m_MemberProperties)) {
        result = 1;
    } else {
        if (parser.Get("Type", &type)) {
            result = 1;
            m_type = type + 1;
        } else {
            result = CLinkEvent::ParseProperty(parser);
        }
    }
    return result;
}

inline CLinkEventToChangeChannel::CLinkEventToChangeChannel() {
    m_random = 0.0f;
    m_calculatorChannel = 0;
}

inline int CLinkEventToChangeChannel::ParseProperty(CTextFileParser& parser) {
    if (parser.GetProperty(this, m_MemberProperties)
        || m_change.ParseProperty(parser))
        return 1;
    return CLinkEvent::ParseProperty(parser);
}

inline CLinkEventToSpawnActor::CLinkEventToSpawnActor() {
    m_offsetKind = 0;
    Clear(m_offset);
    m_angleKind = 0;
    SetVector(m_angles, 0.0f, 0.0f, 0.0f);
    m_velocityKind = 0;
    Clear(m_velocity);
    m_options = 0;
}

inline int CLinkEventToSpawnActor::ParseProperty(CTextFileParser& parser) {
    int result = 0;
    if (parser.GetProperty(this, m_MemberProperties))
        result = 1;
    else
        result = CLinkEvent::ParseProperty(parser);
    return result;
}

inline int CLinkEventToSpawnParticle::ParseProperty(CTextFileParser& parser) {
    int result = 0;
    if (parser.GetProperty(this, m_MemberProperties))
        result = 1;
    else
        result = CLinkEvent::ParseProperty(parser);
    return result;
}

inline CLinkEventToBounceParticle::CLinkEventToBounceParticle() {
    m_normalFactor = 0.0f;
    m_tangentFactor = 0.0f;
}

// CLinkEventToBounceParticle::Apply: only particles bounce.
inline void CLinkEventToBounceParticle::Apply(CActor*, CActor*, CActor*) const {}

inline void CLinkEventToBounceParticle::Apply(CParticle* particle) const {
    if (particle) {
        const CCollision* collision = particle->Level()->m_collision;
        if (collision)
            particle->BounceEvent(collision, m_normalFactor, m_tangentFactor);
    }
}

inline int CLinkEventToBounceParticle::ParseProperty(CTextFileParser& parser) {
    int result = 0;
    if (parser.GetProperty(this, m_MemberProperties))
        result = 1;
    else
        result = CLinkEvent::ParseProperty(parser);
    return result;
}

inline CLinkEventToShakeScreen::CLinkEventToShakeScreen() {
    m_time = 1.0f;
    m_inTime = 0.0f;
    m_outTime = 0.0f;
    m_magnitude = 0.5f;
    m_radius = 0.0f;
    m_edgeMagnitude = 0.0f;
    m_frequency = 1.0f;
}

inline void CLinkEventToShakeScreen::Apply(CActor*, CActor* source, CActor* target) const {
    _g_Game->NarrateLink(target, "Screen shake");
    if (source)
        source->m_level->ActivateScreenShake(m_time, m_kind, m_directions, m_magnitude, m_edgeMagnitude, m_radius, source->m_position, m_frequency, m_inTime, m_outTime);
}

inline void CLinkEventToShakeScreen::Apply(CParticle* particle) const {
    _g_Game->NarrateLink(0, "Screen shake (particle)");
    if (particle) {
        CLevel* level = particle->Level();
        level->ActivateScreenShake(m_time, m_kind, m_directions, m_magnitude, m_edgeMagnitude, m_radius, particle->Position(), m_frequency, m_inTime, m_outTime);
    }
}

const CProperty CLinkEventToRumble::m_MemberProperties[] = {
    {"Time", 13, 44, 0},
    {"Ints", 13, 48, 0},
    {"Rad", 13, 52, 0},
    {"EMlt", 13, 56, 0},
    {"Who", 1, 60, 0},
    {0, 0, 0, 0},
};

// 0x80065668 (256 bytes)
// The rumble event for a particle
void CLinkEventToRumble::Apply(CParticle* particle) const {
    _g_Game->NarrateLink(0, "Rumble");
    if (!particle)
        return;
    switch (m_who) {
    case 0:
        particle->Level()->ActivateRumble(m_intensity, m_time, m_radius, m_edgeFactor, particle->Position());
        break;
    case 1: {
        CActor* player = particle->m_container->m_surfaceActor;
        if (player)
            player->ActivateRumble(m_intensity, m_time);
        break;
    }
    case 2: {
        int player = CControllerButtonLinkCause::m_LastControllerNumberThatTriggeredCause;
        if (player > 0)
            particle->Level()->ActivateRumble(player - 1, m_intensity, m_time);
        break;
    }
    }
}

const CProperty CLinkEventToActivateRumbles::m_MemberProperties[] = {
    {"Actn", 1, 44, 0},
    {0, 0, 0, 0},
};

// 0x80065768 (292 bytes)
void CLinkEventToActivateRumbles::Apply(CActor*, CActor*, CActor* target) const {
    switch (m_action) {
    case 0:
        _g_Game->NarrateLink(target, "Rumbles Activated");
        _g_Game->m_controllers->EnableAllRumbles();
        break;
    case 1:
        _g_Game->NarrateLink(target, "Rumbles Deactivated");
        _g_Game->m_controllers->DisableAllRumbles();
        break;
    case 2:
        _g_Game->NarrateLink(target, "Rumbles Killed");
        _g_Game->m_controllers->KillAllRumbles();
        break;
    case 3:
        _g_Game->NarrateLink(target, "Rumbles Paused");
        _g_Game->m_controllers->PauseAllRumbles();
        break;
    case 4:
        _g_Game->NarrateLink(target, "Rumbles Resumed");
        _g_Game->m_controllers->ResumeAllRumbles();
        break;
    }
}

const CProperty CLinkEventToDamage::m_MemberProperties[] = {
    {"Damage", 13, 44, 0},
    {"Types", 1, 48, 0},
    {"Radius", 13, 52, 0},
    {"EdgeDamage", 13, 56, 0},
    {"Who", 1, 60, 0},
    {"Kind", 4, 64, 0},
    {"HPN", 15, 68, 0},
    {0, 0, 0, 0},
};

// 0x8006588C (960 bytes)
static inline bool CanBeDamaged(const CActor* actor) { return (actor->m_settings & 0x2000) == 0; }

static inline bool IsActive(const CActor* actor) { return HasAny(actor->m_settings, 2); }

// The damage event
void CLinkEventToDamage::Apply(CActor*, CActor* source, CActor* target) const {
    CActor* attacker = source;
    if (!attacker)
        attacker = target;
    CActor* only = 0;
    _g_Game->NarrateLink(target, "Damage");
    if (!attacker || !IsActive(attacker))
        return;
    CLevel* level = source->m_level;
    if (m_who == 7) {
        if (target && CanBeDamaged(target)) {
            CDamageInfo info(m_damage, m_kind, attacker, 0);
            target->HandleDamage(info, 1);
        }
    } else if (m_who == 6) {
        if (CanBeDamaged(attacker)) {
            CDamageInfo info(m_damage, m_kind, attacker, 0);
            attacker->HandleDamage(info, 1);
        }
    } else {
        if (m_who >= 3 && m_who <= 5) {
            const CCollision* collision = level->m_collision;
            CActor* player = 0;
            if (collision)
                player = collision->m_target;
            if (player == target) {
                player = 0;
                if (collision)
                    player = collision->m_source;
            }
            if (player && CanBeDamaged(player)) {
                CDamageInfo info(m_damage, m_kind, source, 0);
                info.SetCollision(collision);
                player->HandleDamage(info, 1);
                // The original drew the damage here in debug builds.
                if (Show__13DebugSettings.IsOn())
                    color white(255, 255, 255, 255);
            }
            if (m_who == 4 || m_who == 5)
                only = player;
        }
        if (m_who == 3)
            return;
        if (m_who == 0)
            only = attacker;
        if (m_radius > 0.0f) {
            int index = -1;
            if (!m_hotPointName.empty()) {
                index = target->m_typeInfo->FindHotPointIndex(m_hotPointName.c_str());
                if (index == -1)
                    _g_Game->LogWarning("Damage event hotpoint '%s' on %s not found!", m_hotPointName.c_str(), target->IdText());
            }
            int hotPoint = index == -1 ? this->hotPoint : index;
            level->DamageActorsWithinRadiusOfActor(attacker, m_radius, m_damage, m_edgeDamage, m_types, m_who != 1, m_who != 0, hotPoint, m_kind, only);
            if (Show__13DebugSettings.IsOn())
                color white(255, 255, 255, 255);
        } else {
            level->DamageActors(attacker, m_damage, m_types, m_who != 1, m_who != 0, m_kind, only);
            if (Show__13DebugSettings.IsOn())
                color white(255, 255, 255, 255);
        }
    }
}

// 0x80065C4C (924 bytes)
// The damage event for a particle
void CLinkEventToDamage::Apply(CParticle* particle) const {
    CActor* only = 0;
    _g_Game->NarrateLink(0, "Damage (particle)");
    if (!particle)
        return;
    CLevel* level = particle->Level();
    CActor* owner = particle->GetActorFromRoot();
    if (owner)
        owner = owner->RootOwner();
    if (m_who == 7) {
        CActor* player = 0;
        if (level->m_collision)
            player = level->m_collision->m_target;
        if (player && CanBeDamaged(player)) {
            CDamageInfo info(m_damage, m_kind, owner, 0);
            player->HandleDamage(info, 1);
        }
    } else if (m_who == 6) {
        if (CanBeDamaged(owner)) {
            CDamageInfo info(m_damage, m_kind, owner, 0);
            owner->HandleDamage(info, 1);
        }
    } else {
        if (m_who >= 3 && m_who <= 5) {
            const CCollision* collision = level->m_collision;
            CActor* player = 0;
            if (collision)
                player = collision->m_target;
            if (player && CanBeDamaged(player)) {
                CDamageInfo info(m_damage, m_kind, owner, particle);
                info.SetCollision(collision);
                player->HandleDamage(info, 1);
                if (Show__13DebugSettings.IsOn())
                    color white(255, 255, 255, 255);
            }
            if (m_who == 4 || m_who == 5)
                only = player;
        }
        if (m_who == 3)
            return;
        if (m_who == 0)
            only = owner;
        if (m_radius > 0.0f) {
            level->DamageActorsWithinRadiusOfParticle(particle, m_radius, m_damage, m_edgeDamage, m_types, m_who != 1, m_who != 0, m_kind, only);
            if (Show__13DebugSettings.IsOn()) {
                vector3 center = particle->Position();
                color white(255, 255, 255, 255);
            }
        } else {
            level->DamageActors(owner, m_damage, m_types, m_who != 1, m_who != 0, m_kind, only);
            if (Show__13DebugSettings.IsOn()) {
                vector3 center = particle->Position();
                color white(255, 255, 255, 255);
            }
        }
    }
}

const CProperty CLinkEventToFlashScreen::m_MemberProperties[] = {
    {"Time", 13, 44, 0},
    {"Red", 13, 56, 0},
    {"Green", 13, 60, 0},
    {"Blue", 13, 64, 0},
    {"Alpha", 13, 68, 0},
    {"FadeInTime", 13, 48, 0},
    {"FadeOutTime", 13, 52, 0},
    {"Radius", 13, 72, 0},
    {"Affect", 1, 76, 0},
    {0, 0, 0, 0},
};

inline int CLinkEventToShakeScreen::ParseProperty(CTextFileParser& parser) {
    int result = 0;
    if (parser.GetProperty(this, m_MemberProperties))
        result = 1;
    else
        result = CLinkEvent::ParseProperty(parser);
    return result;
}

inline CLinkEventToRumble::CLinkEventToRumble() {
    m_time = 1.0f;
    m_who = 0;
}

inline void CLinkEventToRumble::Apply(CActor*, CActor* source, CActor* target) const {
    _g_Game->NarrateLink(target, "Rumble");
    if (!source)
        return;
    switch (m_who) {
    case 0:
        source->m_level->ActivateRumble(source, m_intensity, m_time, m_radius, m_edgeFactor);
        break;
    case 1:
        source->ActivateRumble(m_intensity, m_time);
        break;
    case 2:
        if (CControllerButtonLinkCause::m_LastControllerNumberThatTriggeredCause > 0)
            source->m_level->ActivateRumble(CControllerButtonLinkCause::m_LastControllerNumberThatTriggeredCause - 1, m_intensity, m_time);
        break;
    }
}

inline int CLinkEventToRumble::ParseProperty(CTextFileParser& parser) {
    int result = 0;
    if (parser.GetProperty(this, m_MemberProperties))
        result = 1;
    else
        result = CLinkEvent::ParseProperty(parser);
    return result;
}

inline CLinkEventToActivateRumbles::CLinkEventToActivateRumbles() {
    m_action = 0;
}

inline int CLinkEventToActivateRumbles::ParseProperty(CTextFileParser& parser) {
    int result = 0;
    if (parser.GetProperty(this, m_MemberProperties))
        result = 1;
    else
        result = CLinkEvent::ParseProperty(parser);
    return result;
}

inline CLinkEventToDamage::CLinkEventToDamage() {
    m_damage = 1.0f;
    m_who = 0;
    m_kind = 0;
}

inline int CLinkEventToDamage::ParseProperty(CTextFileParser& parser) {
    int result = 0;
    if (parser.GetProperty(this, m_MemberProperties))
        result = 1;
    else
        result = CLinkEvent::ParseProperty(parser);
    return result;
}

inline CLinkEventToFlashScreen::CLinkEventToFlashScreen() {
    m_time = 1.0f;
    m_inTime = 0.1f;
    m_outTime = 0.1f;
    m_radius = 0.0f;
}

inline void CLinkEventToFlashScreen::Apply(CActor*, CActor* source, CActor* target) const {
    _g_Game->NarrateLink(target, "Screen flash");
    if (source)
        source->m_level->ActivateScreenFlash(m_red, m_green, m_blue, m_alpha, m_time, m_inTime, m_outTime, m_radius, source->m_position, 0);
}

inline void CLinkEventToFlashScreen::Apply(CParticle* particle) const {
    _g_Game->NarrateLink(0, "Screen flash (particle)");
    if (particle) {
        CLevel* level = particle->Level();
        level->ActivateScreenFlash(m_red, m_green, m_blue, m_alpha, m_time, m_inTime, m_outTime, m_radius, particle->Position(), 0);
    }
}

const CProperty CLinkEventToForceImpulse::m_MemberProperties[] = {
    {"FrcX", 13, 44, 0},
    {"FrcY", 13, 48, 0},
    {"FrcZ", 13, 52, 0},
    {"Types", 1, 56, 0},
    {"Rad", 13, 60, 0},
    {"Cntr", 13, 68, 0},
    {"Edge", 13, 72, 0},
    {"Kind", 1, 64, 0},
    {"VDir", 1, 76, 0},
    {"NudK", 4, 80, 0},
    {"NudP", 13, 84, 0},
    {0, 0, 0, 0},
};

// 0x80065FE8 (1448 bytes)

static inline vector3 Cross(const vector3& a, const vector3& b) {
    return vector3(a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x);
}

static inline float LengthSquared(const vector3& v) { return v.x * v.x + v.y * v.y + v.z * v.z; }

static inline bool Normalize(vector3& v) {
    float squared = LengthSquared(v);
    bool valid = squared >= 1e-25f;
    if (valid) {
        float scale = x_1oversqrt__Ff(squared);
        v.x *= scale;
        v.y *= scale;
        v.z *= scale;
    }
    return valid;
}

// Pushes the actors around a point. Used by the force events of actors and of particles.
void CLinkEventToForceImpulse::Apply(CActor* source, CLevel* level, const vector3& center) const {
    float limit = m_radius * m_radius;
    for (LinkActorIterator it(level); it.HasMore(); ++it) {
        CActor* actor = *it;
        if (actor == source)
            continue;
        if (m_types && !HasAny(actor->m_kinds, m_types))
            continue;
        if (!actor->m_isActive || HasAny(actor->m_kinds, 2) || HasAny(actor->m_kinds, 0x80) || HasAny(actor->m_kinds, 0x1000))
            continue;
        vector3 distance = center - actor->m_position;
        float squared = LengthSquared(distance);
        if (m_radius != 0.0f && !(squared <= limit))
            continue;
        float strength = m_centerFactor;
        if (m_radius != 0.0f && m_edgeFactor != strength) {
            if (m_edgeFactor < strength)
                strength = (strength - m_edgeFactor) * ((limit - squared) / limit) + m_edgeFactor;
            else
                strength = (m_edgeFactor - strength) * (squared / limit) + strength;
        }
        vector3 forward = actor->m_position - center;
        if (m_direction == 1)
            forward.y = 0.0f;
        if (!Normalize(forward))
            SetVector(forward, 1.0f, 0.0f, 0.0f);
        vector3 force, side, up;
        side = Cross(forward, CLevel::YAxis());
        if (!Normalize(side))
            SetVector(side, 1.0f, 0.0f, 0.0f);
        up = Cross(side, forward);
        if (!Normalize(up))
            SetVector(up, 0.0f, 1.0f, 0.0f);
        force = forward * m_force.x + up * m_force.y + side * m_force.z;
        force *= strength;
        if (m_kind == 2)
            force *= 100.0f;
        actor->HandleForceEvent(m_kind, source, force);
        if (m_nudge)
            actor->HandleNudge(m_nudge, m_nudgeStrength);
    }
}

inline int CLinkEventToFlashScreen::ParseProperty(CTextFileParser& parser) {
    int result = 0;
    if (parser.GetProperty(this, m_MemberProperties))
        result = 1;
    else
        result = CLinkEvent::ParseProperty(parser);
    return result;
}

inline CLinkEventToForceImpulse::CLinkEventToForceImpulse() {
    m_force.x = 10.0f;
    m_force.y = 10.0f;
    m_force.z = 0.0f;
    m_radius = 0.0f;
    m_centerFactor = 1.0f;
    m_edgeFactor = 0.0f;
    m_types = 0;
    m_direction = 0;
    m_nudge = 0;
    m_nudgeStrength = 0.0f;
}

inline void CLinkEventToForceImpulse::Apply(CActor*, CActor* source, CActor* target) const {
    _g_Game->NarrateLink(target, "Force");
    if (source)
        Apply(source, source->m_level, source->m_position);
}

inline void CLinkEventToForceImpulse::Apply(CParticle* particle) const {
    _g_Game->NarrateLink(0, "Force (particle)");
    if (particle)
        Apply(0, particle->Level(), particle->Position());
}

const CProperty CLinkEventToSetHotPoint::m_MemberProperties[] = {
    {"Name", 15, 48, 0},
    {"State", 1, 44, 0},
    {0, 0, 0, 0},
};

inline int CLinkEventToForceImpulse::ParseProperty(CTextFileParser& parser) {
    int result = 0;
    if (parser.GetProperty(this, m_MemberProperties))
        result = 1;
    else
        result = CLinkEvent::ParseProperty(parser);
    return result;
}

inline CLinkEventToSetHotPoint::CLinkEventToSetHotPoint() {}

inline void CLinkEventToSetHotPoint::Apply(CActor*, CActor*, CActor* target) const {
    _g_Game->NarrateLink(target, "Hotpoint %s = %s", m_name.c_str(), m_isOn ? "on" : "off");
    x_std::string message;
    x_format__Q25x_std6stringFPCce(&message, "Hotpoint %s turned %s", m_name.c_str(), m_isOn ? "ON" : "OFF");
    target->m_level->SpawnActor(new CTimedDebugMessage(message.c_str(), 2.0f), 0);
}

const CProperty CLinkEventToChangeTexture::m_MemberProperties[] = {
    {0, 0, 0, 0},
};

inline int CLinkEventToSetHotPoint::ParseProperty(CTextFileParser& parser) {
    int result = 0;
    if (parser.GetProperty(this, m_MemberProperties))
        result = 1;
    else
        result = CLinkEvent::ParseProperty(parser);
    return result;
}

inline CLinkEventToChangeTexture::CLinkEventToChangeTexture() {}

inline void CLinkEventToChangeTexture::Apply(CActor*, CActor*, CActor* target) const {
    _g_Game->NarrateLink(target, "Texture");
    _g_Game->LogWarning("Texture change is not supported");
}

const CProperty CLinkEventToChangeHistoryItem::m_MemberProperties[] = {
    {"Val", 1, 56, 0},
    {"Fnc", 1, 44, 0},
    {"F", 5, 60, 0},
    {0, 0, 0, 0},
};

// 0x80066590 (1004 bytes)

// The history event
void CLinkEventToChangeHistoryItem::Apply(CActor*, CActor* source, CActor* target) const {
    unsigned int id = m_item.m_id;
    if (id == 0)
        id = HistoryOf(target);
    CLevel* level = 0;
    int notify = (m_options & 1) == 0;
    if (m_options & 2)
        level = target->m_level;
    switch (m_action) {
    case 0:
    case 2:
        if (id) {
            _g_Game->NarrateLink(target, "History: set #%i[%s] to %i", id & 0xFFFF, _g_Game->m_histories->ItemName(id), m_value);
            _g_Game->SetHistoryItem(id, m_value, m_action == 2, 0, notify, level);
        } else if (m_action == 2) {
            _g_Game->NarrateLink(target, "History: clear");
            _g_Game->ResetHistories(0);
        } else {
            _g_Game->LogWarning("Set History event triggered by %s with no history file defined.", source->IdText());
        }
        break;
    case 1:
        if (id) {
            _g_Game->NarrateLink(target, "History: Add %i to item #%i [%s]", m_value, id & 0xFFFF, _g_Game->m_histories->ItemName(id));
            _g_Game->AddToHistoryItem(id, m_value, notify, level);
        } else {
            _g_Game->LogWarning("Add to History event triggered by %s with no history file defined.", source->IdText());
        }
        break;
    case 3:
    case 4:
    case 5:
    case 6:
    case 7: {
        int channel = m_action - 2;
        if (id) {
            int value = _g_Game->m_histories->Value(id);
            _g_Game->NarrateLink(target, "History: copy into M%i, value:%i", channel, value);
            target->m_level->m_calculator->m_channels[channel] = value;
        } else {
            _g_Game->LogWarning("History event (copy to calculator memory) with no history file defined");
        }
        break;
    }
    case 8:
    case 9:
    case 10:
    case 11:
    case 12: {
        int channel = m_action - 7;
        int value = RoundToInt(target->m_level->m_calculator->Channel(channel));
        if (id) {
            _g_Game->SetHistoryItem(id, value, 0, 0, notify, level);
            _g_Game->NarrateLink(target, "History: copy from M%i, new value:%i", channel, value);
        } else {
            _g_Game->LogWarning("History event (copy from calculator memory) with no history file defined");
        }
        break;
    }
    case 13:
        if (id) {
            _g_Game->NarrateLink(target, "History: change default for target to %08x", id);
            target->SetDefaultHistory(id);
        }
        break;
    case 14:
        _g_Game->NarrateLink(target, "History: reset excluding saved/persistent.");
        _g_Game->ResetHistories(1);
        break;
    }
}

// 0x8006697C (388 bytes)
// The history event for a particle
// Name INFERRED (not recovered): describes what the code does.
void CLinkEventToChangeHistoryItem::Apply(CParticle* particle) const {
    unsigned int id = m_item.m_id;
    int notify = (m_options & 1) == 0;
    CLevel* level = m_options & 2 ? particle->Level() : 0;
    switch (m_action) {
    case 0:
    case 2:
        if (id)
            _g_Game->SetHistoryItem(id, m_value, m_action == 2, 0, notify, level);
        else if (m_action == 2)
            _g_Game->ResetHistories(0);
        else
            _g_Game->LogWarning("Set History event triggered by %s with no history file defined.", particle->m_definition->m_name);
        break;
    case 1:
        if (id)
            _g_Game->AddToHistoryItem(id, m_value, notify, level);
        else
            _g_Game->LogWarning("Add to History event triggered by %s with no history file defined.", particle->m_definition->m_name);
        break;
    case 14:
        _g_Game->ResetHistories(1);
        break;
    }
}

inline int CLinkEventToChangeTexture::ParseProperty(CTextFileParser& parser) {
    int result = 0;
    if (parser.GetProperty(this, m_MemberProperties))
        result = 1;
    else
        result = CLinkEvent::ParseProperty(parser);
    return result;
}

inline CLinkEventToChangeHistoryItem::CLinkEventToChangeHistoryItem() {
    m_action = 0;
    m_value = 0;
    m_options = 0;
}

inline int CLinkEventToChangeHistoryItem::ParseProperty(CTextFileParser& parser) {
    if (parser.GetProperty(this, m_MemberProperties)
        || m_item.ParseProperty(parser, "HstF", "Itm"))
        return 1;
    return CLinkEvent::ParseProperty(parser);
}

const CProperty CCopyHistoryLinkEvent::m_MemberProperties[] = {
    {"S2", 1, 52, 0},
    {0, 0, 0, 0},
};

// 0x80066B00 (244 bytes)
static inline unsigned short Next(unsigned short number) { return number + 1; }

// Copies a range of history items.
void CCopyHistoryLinkEvent::Apply(CActor*, CActor*, CActor* target) const {
    CGame* game = _g_Game;
    CHistories* histories = game->m_histories;
    unsigned int first = m_first.m_id;
    if (first == 0)
        first = HistoryOf(target);
    unsigned int last = m_last;
    unsigned int second = m_to.m_id;
    if (second == 0)
        second = HistoryOf(target);
    game->NarrateLink(target, "History copy: [%i..%i] -> [%i]", first, last, second);
    CHistoryNumber from, to;
    from.value = first;
    to.value = second;
    while (from.part.number <= last) {
        game->SetHistoryItem(to.value, histories->Value(from.value), 0, 0, 1, 0);
        from.part.number = Next(from.part.number);
        to.part.number = Next(to.part.number);
    }
}

inline CCopyHistoryLinkEvent::CCopyHistoryLinkEvent() {
    m_last = 0;
}

inline int CCopyHistoryLinkEvent::ParseProperty(CTextFileParser& parser) {
    if (parser.GetProperty(this, m_MemberProperties)
        || m_first.ParseProperty(parser, "SF", "S1")
        || m_to.ParseProperty(parser, "TF", "T1"))
        return 1;
    return CLinkEvent::ParseProperty(parser);
}

const CProperty CLinkEventToGotoAnimationFrame::m_MemberProperties[] = {
    {"Time", 13, 44, 0},
    {0, 0, 0, 0},
};

inline CLinkEventToGotoAnimationFrame::CLinkEventToGotoAnimationFrame() {
    m_time = 0.0f;
}

inline void CLinkEventToGotoAnimationFrame::Apply(CActor*, CActor*, CActor* target) const {
    _g_Game->NarrateLink(target, "Animation");
}

inline int CLinkEventToGotoAnimationFrame::ParseProperty(CTextFileParser& parser) {
    int result = 0;
    if (parser.GetProperty(this, m_MemberProperties))
        result = 1;
    else
        result = CLinkEvent::ParseProperty(parser);
    return result;
}

inline CPerformanceGroupLinkEvent::CPerformanceGroupLinkEvent() {
    m_action = 0;
}

inline CPerformanceGroupLinkEvent::~CPerformanceGroupLinkEvent() {}

inline void CPerformanceGroupLinkEvent::Apply(CActor*, CActor*, CActor* target) const {
    CLevel* level = target->m_level;
    CGame* game = _g_Game;
    switch (m_action) {
    case 0:
        game->NarrateLink(target, "Perf. group: play %s", m_name.c_str());
        level->PlayPerformanceGroup(m_name.c_str());
        break;
    case 1:
        game->NarrateLink(target, "Perf. group: stop %s", m_name.c_str());
        level->StopPerformanceGroup(m_name.c_str());
        break;
    }
}

const CProperty CPerformanceGroupLinkEvent::m_MemberProperties[] = {
    {"Name", 15, 44, 0},
    {"A", 14, 48, 0},
    {0, 0, 0, 0},
};

// 0x80066BF4 (496 bytes)
// Fingers an actor, also one of another level.
void CLinkEventToFinger::Apply(CActor*, CActor* source, CActor* target) const {
    if (!m_actor.empty() || !m_level.empty()) {
        if (m_actor.empty())
            _g_Game->LogWarning("Finger (cross-level): missing actor name");
        if (m_level.empty())
            _g_Game->LogWarning("Finger (cross-level): missing level name");
        target = 0;
        const char* name = LevelName(m_level.c_str());
        CLevel* level = _g_Game->FindLevelByFileName(name);
        if (!level) {
            _g_Game->LogWarning("Finger (cross-level): Could not find level '%s'", name);
        } else {
            target = level->m_actors->FirstActorByName(m_actor.c_str()).m_actor;
            if (!target)
                _g_Game->LogWarning("Finger (cross-level): Could not find target actor '%s'", m_actor.c_str());
        }
    }
    if (!target)
        return;
    _g_Game->NarrateLink(target, "Finger");
    CLevel* level = target->m_level;
    switch (m_kind) {
    case 0:
        if (m_options & 1)
            target->HandleFingeredActor(source);
        else
            source->HandleFingeredActor(target);
        break;
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
        level->SetFingeredActor(m_kind, target);
        break;
    }
}

const CProperty CLinkEventToFinger::m_MemberProperties[] = {
    {"K", 14, 44, 0},
    {"F", 4, 48, 0},
    {"N", 15, 52, 0},
    {"L", 15, 56, 0},
    {0, 0, 0, 0},
};

inline int CPerformanceGroupLinkEvent::ParseProperty(CTextFileParser& parser) {
    int result = 0;
    if (parser.GetProperty(this, m_MemberProperties))
        result = 1;
    else
        result = CLinkEvent::ParseProperty(parser);
    return result;
}

inline CLinkEventToFinger::CLinkEventToFinger() {
    m_options = 0;
    m_kind = 0;
}

inline CLinkEventToFinger::~CLinkEventToFinger() {}

inline int CLinkEventToFinger::ParseProperty(CTextFileParser& parser) {
    int result = 0;
    if (parser.GetProperty(this, m_MemberProperties)) {
        result = 1;
        if (parser == "L")
            _g_Game->ChangeToDataFileName(m_level);
    } else {
        result = CLinkEvent::ParseProperty(parser);
    }
    return result;
}

inline CLinkEventToNotify::CLinkEventToNotify() {
    m_kind = 0;
    m_range = 0.0f;
}

inline CLinkEventToNotify::~CLinkEventToNotify() {}

inline void CLinkEventToNotify::Apply(CActor* sender, CActor* source, CActor* target) const {
    CActor* subject = 0;
    switch (m_kind) {
    case 0:
        subject = sender;
        break;
    case 1:
        if (source->m_associates.Get()) subject = source->m_associates->m_fingered.Get();
        break;
    }
    _g_Game->NarrateLink(target, "Hey!");
    const char* message = TextOrNull(m_message);
    target->HandleHey(*source, subject, message, m_range);
}

const CProperty CLinkEventToNotify::m_MemberProperties[] = {
    {"K", 14, 44, 0},
    {"M", 15, 52, 0},
    {"V", 13, 48, 0},
    {0, 0, 0, 0},
};

// 0x80066DE4 (468 bytes)
// The path event
void CLinkEventToChangePath::Apply(CActor*, CActor*, CActor* target) const {
    _g_Game->NarrateLink(target, "Path");
    unsigned int actions = m_actions;
    CPathFollower* found;
    if (actions & 2) {
        if (PathFollowerOf(target)) {
            CPathFollower* follower;
            if (!target->m_specialties.IsNull()) {
                found = target->m_specialties->m_pathFollower;
                follower = found;
            } else {
                follower = 0;
            }
            follower->SetPathByName(m_path.c_str(), *target->m_level);
            target->SetPath(reinterpret_cast<const CPath*>(follower->m_path));
            follower->Start(*target);
        } else {
            CPath* path = target->m_level->m_paths->PathWithName(m_path.c_str());
            if (!path)
                _g_Game->LogWarning("Change to path '%s': path not found", m_path.c_str());
            else
                target->SetupPath(path);
        }
        actions &= ~6;
    }
    if (actions && PathFollowerOf(target)) {
        CPathFollower* follower;
        if (!target->m_specialties.IsNull()) {
            found = target->m_specialties->m_pathFollower;
            follower = found;
        } else {
            follower = 0;
        }
        int point;
        if (m_node == -1 && follower->m_path)
            point = follower->m_path->LastIndex();
        else
            point = m_node ? m_node - 1 : -1;
        follower->DoActions(actions, point);
    }
}

const CProperty CLinkEventToChangePath::m_MemberProperties[] = {
    {"Do", 4, 44, 0},
    {"Node", 4, 48, 0},
    {"New", 15, 52, 0},
    {0, 0, 0, 0},
};

// 0x80066FB8 (196 bytes)
CLinkEventToChangeCamera::CLinkEventToChangeCamera() {
    m_actions = 0;
    m_priority = 0;
    m_weight = 1.0f;
    m_radii[0] = -1.0f;
    m_radii[1] = -1.0f;
    m_radii[2] = -1.0f;
    m_radii[3] = -1.0f;
    m_lowest = -1.0f;
    m_highest = -1.0f;
    m_fieldOfView = -1.0f;
    m_fieldOfViewTime = 1.0f;
    m_roll = 0.0f;
    m_rollTime = 0.0f;
    m_height = 0.0f;
    m_direction.x = 0.0f;
    m_rollDirection = 0;
    m_followOption = 1;
    m_direction.y = 0.0f;
    m_direction.z = -1.0f;
    m_directionValues[0] = 0.1f;
    m_directionValues[2] = 1.0f;
    m_directionValues[1] = 90.0f;
}

extern "C" {
}

// 0x8006707C (1112 bytes)
// INFERRED: that this was a function: its texts stand before those of its caller
static inline bool RadiiAreInOrder(float first, float second, float third, float fourth) {
    bool valid = true;
    if (second < first) {
        _g_Game->LogWarning("Radius 2 < Radius 1 in Camera(Set Follow Radius) Event.");
        valid = false;
    }
    if (third < second) {
        _g_Game->LogWarning("Radius 3 < Radius 2 in Camera(Set Follow Radius) Event.");
        valid = false;
    }
    if (fourth < third) {
        _g_Game->LogWarning("Radius 4 < Radius 3 in Camera(Set Follow Radius) Event.");
        valid = false;
    }
    return valid;
}

static inline CThirdPersonCamera* AsThirdPersonCamera(CActor* actor) {
    return actor && IsThirdPersonCamera(actor) ? static_cast<CThirdPersonCamera*>(actor) : 0;
}

// The camera event
void CLinkEventToChangeCamera::Apply(CActor*, CActor*, CActor* target) const {
    _g_Game->NarrateLink(target, "Camera");
    CThirdPersonCamera* camera = AsThirdPersonCamera(target->m_level->Camera(0));
    if (!camera) {
        _g_Game->LogWarning("Camera event can only apply to CThirdPersonCamera");
        return;
    }
    if (m_actions & 1)
        camera->AddActorToKeepInView(target, m_followOption, 1, 0);
    else if (m_actions & 2)
        camera->RemoveActorToKeepInView(target);
    if (m_actions & 0x20)
        camera->SetFocusActor(target, 0);
    else if (m_actions & 0x40)
        camera->SetFocusActor(0, 0);
    if ((m_actions & 4) && RadiiAreInOrder(m_radii[0], m_radii[1], m_radii[2], m_radii[3]))
        camera->SetFollowRadii(m_radii[0], m_radii[1], m_radii[2], m_radii[3]);
    if (m_actions & 8)
        camera->SetFollowVerticalDifferenceRangeOverride(m_lowest, m_highest);
    if (m_actions & 0x10)
        camera->SetupXFOVChange(m_fieldOfView, m_fieldOfViewTime);
    if (m_actions & 0x100)
        camera->m_yaw = 0.0f;
    else if (m_actions & 0x80)
        camera->SetupRoll(m_roll * 0.017453293f, CBlendedCamera::eRollDirectionType(m_rollDirection), m_rollTime);
    if (m_actions & 0x200)
        camera->m_height = m_height;
    if (m_actions & 0x400)
        camera->m_yawActor = target;
    else if (m_actions & 0x800)
        camera->m_yawActor = 0;
    if (m_actions & 0x1000)
        camera->SetMicrophoneActor(target);
    else if (m_actions & 0x2000)
        camera->SetMicrophoneActor(0);
    if (m_actions & 0x4000)
        camera->m_followFlags &= ~2;
    else if (m_actions & 0x8000)
        camera->m_followFlags |= 2;
    if (m_actions & 0x10000) {
        vector3 direction(m_direction.x, m_direction.y, m_direction.z);
        if (LengthSquared(direction) == 0.0f)
            direction.z = 4.0f;
        camera->FollowMaintainRelativeVectorToFocusActor(direction, m_directionValues[0], m_directionValues[1], m_directionValues[2]);
    } else if (m_actions & 0x20000) {
        camera->EndFollowMaintainRelativeVectorToFocusActor();
    }
}

const CProperty CLinkEventToChangeCamera::m_MemberProperties[] = {
    {"Do", 4, 44, 0},
    {"Wt", 13, 52, 0},
    {"Pri", 4, 48, 0},
    {"FR1", 13, 56, 0},
    {"FR2", 13, 60, 0},
    {"FR3", 13, 64, 0},
    {"FR4", 13, 68, 0},
    {"FVL", 13, 72, 0},
    {"FVU", 13, 76, 0},
    {"RDT", 13, 88, 0},
    {"RDR", 4, 92, 0},
    {"RTM", 13, 96, 0},
    {"AYO", 13, 100, 0},
    {"TFV", 13, 80, 0},
    {"FVCT", 13, 84, 0},
    {"TGTA", 8, 104, 0},
    {"FV3X", 13, 108, 0},
    {"FV3Y", 13, 112, 0},
    {"FV3Z", 13, 116, 0},
    {"FV3MB", 13, 120, 0},
    {"FV3MT", 13, 124, 0},
    {"FV3MYO", 13, 128, 0},
    {0, 0, 0, 0},
};

const CProperty CPortalLinkEvent::m_MemberProperties[] = {
    {"Do", 4, 44, 0},
    {0, 0, 0, 0},
};

// 0x800674D4 (396 bytes)
void AddActorToMonitor__7CPortalFP6CActorf(CPortal*, CActor*, float);

void RemoveActorToMonitor__7CPortalFP6CActor(CPortal*, CActor*);

static inline CPortal* AsPortal(CActor* actor) {
    return actor && IsPortal(actor) ? reinterpret_cast<CPortal*>(actor) : 0;
}

// The portal event
void CPortalLinkEvent::Apply(CActor* actor, CActor*, CActor* target) const {
    _g_Game->NarrateLink(target, "Portal");
    if (m_actions & 1)
        actor->m_level->m_portalManager->AddCrossPortalActor(actor);
    else if (m_actions & 2)
        actor->m_level->m_portalManager->RemoveCrossPortalActor(actor);
    if (m_actions & 4) {
        CPortal* portal = AsPortal(target);
        if (portal)
            AddActorToMonitor__7CPortalFP6CActorf(portal, actor, 0.0f);
    } else if (m_actions & 8) {
        CPortal* portal = AsPortal(target);
        if (portal)
            RemoveActorToMonitor__7CPortalFP6CActor(portal, actor);
    }
}

// 0x80067660 (3100 bytes)
// The level event
void CLinkEventToChangeLevel::Apply(CActor*, CActor*, CActor* target) const {
    CGame* game = _g_Game;
    CLevel* current = target->m_level;
    int option2000 = (m_options & 0x2000) != 0;
    int alone = (m_options & 2) != 0;
    int option400 = (m_options & 0x400) != 0;
    int saves = (m_options & 1) != 0;
    int option200 = (m_options & 0x200) == 0;
    if (m_actions & 0x8000) {
        game->NarrateLink(target, "Level: finger %s", m_level.c_str());
        if (!m_level.empty())
            game->SetFingeredLevelFileName(m_level.c_str());
        else
            game->SetFingeredLevelFileName(current->m_name);
    }
    if (m_actions & 0x10000) {
        game->NarrateLink(target, "Level: clean", m_level.c_str());
        game->CleanLevels();
    }
    if (m_actions & 8) {
        game->ClearPendingLevels();
        game->NarrateLink(target, "Level: clear stack");
    }
    if (m_actions & 4) {
        game->PushPendingLevel(current->m_name, saves, alone);
        game->NarrateLink(target, "Level: push current");
    }
    if (m_actions & 2) {
        if (m_level.empty()) {
            game->PushPendingLevel(current->m_name, saves, alone);
            game->NarrateLink(target, "Level: push %s", current->m_name);
        } else {
            const char* name = LevelName(m_level.c_str());
            game->PushPendingLevel(name, saves, alone);
            game->NarrateLink(target, "Level: push %s", name);
        }
    }
    if (m_actions & 0x81) {
        if (m_actions & 0x80)
            game->PopLevels();
        else
            game->PopLevel();
        if (m_level.empty()) {
            game->NarrateLink(target, "Level: change pending");
            game->UsePendingLevel(option200);
        } else {
            const char* name = LevelName(m_level.c_str());
            game->NarrateLink(target, "Level: change %s", name);
            CGame::CLevelCreationInfo info;
            info.m_level = name;
            info.m_saves = saves;
            info.m_isAlone = alone;
            info.m_entry = m_entry.c_str();
            info.unknown32 = option200;
            info.unknown36 = option2000;
            info.unknown20 = option400;
            game->PushLevelSoon(info);
        }
    }
    if (m_actions & 0x10) {
        if (m_level.empty()) {
            game->NarrateLink(target, "Level: run empty");
            game->UsePendingLevel(option200);
        } else {
            const char* name = LevelName(m_level.c_str());
            game->NarrateLink(target, "Level: run %s", name);
            CGame::CLevelCreationInfo info;
            info.m_level = name;
            info.m_isHidden = (m_options & 0x40) == 0;
            info.m_isPaused = (m_options & 0x80) == 0;
            info.m_isAlone = alone;
            info.m_saves = saves;
            info.unknown24 = (m_options & 0x100) != 0;
            info.unknown28 = (m_options & 0x800) != 0;
            info.m_entry = m_entry;
            info.unknown20 = option400;
            info.unknown32 = option200;
            info.unknown36 = option2000;
            game->PushLevelSoon(info);
        }
    }
    if ((m_actions & 0x20) && !m_level.empty()) {
        const char* name = LevelName(m_level.c_str());
        game->NarrateLink(target, "Level: add hud %s", name);
        current->AddChild(name);
    }
    if (m_actions & 0x100) {
        const char* name = LevelName(m_level.c_str());
        CLevel* level = *name ? game->FindLevelByFileName(name) : current;
        if (level) {
            game->NarrateLink(target, "Level: modify %s", name);
            if (m_options & 1)
                level->SetDead(1);
            if (m_options & 2)
                level->SetAllowsOthersToUpdate(1);
            if (m_options & 4)
                level->SetDead(0);
            if (m_options & 8)
                level->SetAllowsOthersToUpdate(0);
            if (m_options & 0x10)
                level->SetPendingReload(1);
            if (m_options & 0x20)
                level->SetUpdated(1);
            if (m_options & 0x40)
                level->SetPendingReload(0);
            if (m_options & 0x80)
                level->SetUpdated(0);
            if (option2000)
                level->SetRendered(1);
        } else {
            game->NarrateLink(target, "Level: modify [not found] %s", name);
        }
    }
    if (m_actions & 0x40) {
        const char* name = LevelName(m_level.c_str());
        game->NarrateLink(target, "Level: load stand-by %s", name);
        if (*name)
            game->PrepareStandbyLevel(name, (m_options & 0x1000) != 0, option200, target, target->m_level->m_id);
        else
            game->LogWarning("Level: load stand-by with empty name.");
    }
    if (m_actions & 0x200) {
        if (!m_level.empty()) {
            const char* name = LevelName(m_level.c_str());
            game->NarrateLink(target, "Level: unload stand-by %s", name);
            game->DeleteStandbyLevel(name);
        } else if (m_type || m_subtype) {
            game->NarrateLink(target, "Level: unload stand-by type=%x subtype=%x", m_type, m_subtype);
            game->DeleteStandbyLevels(m_type, m_subtype);
        } else {
            game->LogWarning("Unload stand-by levels: no level specified");
        }
    }
    if (m_actions & 0x400) {
        if (!m_level.empty()) {
            const char* name = LevelName(m_level.c_str());
            game->NarrateLink(target, "Level: move to stand-by %s", name);
            game->MoveLevelToStandby(name);
        } else if (m_type || m_subtype) {
            game->NarrateLink(target, "Level: move to stand-by type=%x subtype=%x", m_type, m_subtype);
            game->MoveLevelsToStandby(m_type, m_subtype);
        } else {
            game->NarrateLink(target, "Level: move top level to stand-by");
            game->MoveLevelToStandby(0);
        }
    }
    if (m_actions & 0x800) {
        const char* name = LevelName(m_level.c_str());
        game->NarrateLink(target, "Level: cancel load %s", name);
        game->CancelLevelLoad(name);
    }
    if (m_actions & 0x1000) {
        game->NarrateLink(target, "Level: delete others except current");
        game->RemoveLevelsExcept(current);
    }
    if (m_actions & 0x2000) {
        if (m_actions & ~0x2000) {
            game->LogWarning("Level event:PREPARE_FOR_PLAYER_ENTRY flag cannot be set with others.");
        } else {
            const char* name = LevelName(m_level.c_str());
            CLevel* level = *name ? game->FindLevelByFileName(name) : current;
            if (level) {
                game->NarrateLink(target, "Level: prepare for player entry %s", name);
                static_cast<CLevel*>(level)->PrepareForPlayerEntry(0);
            } else {
                game->NarrateLink(target, "Level: prepare for player entry [not found] %s", name);
            }
        }
    }
    if (m_actions & 0x4000) {
        if (m_actions & ~0x4000) {
            game->LogWarning("Level event:PREPARE_FOR_PLAYER_ENTRY_THROUGH_PORTAL flag cannot be set with others.");
        } else {
            const char* name = LevelName(m_level.c_str());
            CLevel* level = *name ? game->FindLevelByFileName(name) : current;
            if (level) {
                game->NarrateLink(target, "Level: prepare for player entry %s", name);
                static_cast<CLevel*>(level)->PrepareForPlayerEntry(1);
            } else {
                game->NarrateLink(target, "Level: prepare for player entry [not found] %s", name);
            }
        }
    }
}

const CProperty CLinkEventToChangeLevel::m_MemberProperties[] = {
    {"Do", 4, 44, 0},
    {"LN", 15, 48, 0},
    {"EN", 15, 52, 0},
    {"F", 4, 56, 0},
    {"Ty", 4, 60, 0},
    {"Su", 4, 64, 0},
    {0, 0, 0, 0},
};

// 0x8006827C (292 bytes)
class CLevelFragment;

void CActorGroupLinkEvent::Apply(CActor*, CActor*, CActor* target) const {
    const char* name = m_group.c_str();
    CLevel* level = target->m_level;
    if (m_group.empty())
        name = target->m_name;
    CLevelFragment* fragment = level->m_fragments->FindByNickName(name);
    _g_Game->NarrateLink(target, "Actor group");
    if (m_actions & 5) {
        if (fragment)
            fragment->SetUpdated(1);
    } else if (m_actions & 10) {
        if (fragment)
            fragment->SetUpdated(0);
    }
    if (m_actions & 17) {
        if (fragment)
            fragment->SetRendered(1);
    } else if (m_actions & 34) {
        if (fragment)
            fragment->SetRendered(0);
    }
    if (m_actions & 64) {
        if (fragment)
            fragment->Load();
    }
    if (m_actions & 128) {
        if (fragment)
            fragment->Unload();
    }
}

const CProperty CActorGroupLinkEvent::m_MemberProperties[] = {
    {"A", 4, 44, 0},
    {"G", 15, 48, 0},
    {0, 0, 0, 0},
};

inline int CLinkEventToNotify::ParseProperty(CTextFileParser& parser) {
    int result = 0;
    if (parser.GetProperty(this, m_MemberProperties))
        result = 1;
    else
        result = CLinkEvent::ParseProperty(parser);
    return result;
}

inline CLinkEventToChangePath::CLinkEventToChangePath() {
    m_actions = 0;
    m_node = 0;
}

inline CLinkEventToChangePath::~CLinkEventToChangePath() {}

inline int CLinkEventToChangePath::ParseProperty(CTextFileParser& parser) {
    int result = 0;
    if (parser.GetProperty(this, m_MemberProperties))
        result = 1;
    else
        result = CLinkEvent::ParseProperty(parser);
    return result;
}

inline CLinkEventToChangeCamera::~CLinkEventToChangeCamera() {}

inline int CLinkEventToChangeCamera::ParseProperty(CTextFileParser& parser) {
    int result = 0;
    if (parser.GetProperty(this, m_MemberProperties))
        result = 1;
    else
        result = CLinkEvent::ParseProperty(parser);
    return result;
}

inline CPortalLinkEvent::CPortalLinkEvent() {
    m_actions = 0;
}

inline CPortalLinkEvent::~CPortalLinkEvent() {}

inline int CPortalLinkEvent::ParseProperty(CTextFileParser& parser) {
    int result = 0;
    if (parser.GetProperty(this, m_MemberProperties))
        result = 1;
    else
        result = CLinkEvent::ParseProperty(parser);
    return result;
}

inline CLinkEventToChangeLevel::CLinkEventToChangeLevel() {
    m_actions = 0;
    m_options = 0;
}

inline CLinkEventToChangeLevel::~CLinkEventToChangeLevel() {}

inline int CLinkEventToChangeLevel::ParseProperty(CTextFileParser& parser) {
    int result = 0;
    if (parser.GetProperty(this, m_MemberProperties)) {
        result = 1;
        if (parser == "LN")
            _g_Game->ChangeToDataFileName(m_level);
    } else {
        result = CLinkEvent::ParseProperty(parser);
    }
    return result;
}

inline CActorGroupLinkEvent::CActorGroupLinkEvent() {
    m_actions = 0;
}

inline CActorGroupLinkEvent::~CActorGroupLinkEvent() {}

inline int CActorGroupLinkEvent::ParseProperty(CTextFileParser& parser) {
    int result = 0;
    if (parser.GetProperty(this, m_MemberProperties))
        result = 1;
    else
        result = CLinkEvent::ParseProperty(parser);
    return result;
}

inline CTimeWarpLinkEvent::CTimeWarpLinkEvent() {
    m_duration = 0.0f;
    m_change = 0.0f;
    m_offset = 0.0f;
}

inline CTimeWarpLinkEvent::~CTimeWarpLinkEvent() {}

inline void CTimeWarpLinkEvent::Apply(CActor*, CActor* source, CActor*) const {
    _g_Game->NarrateLink(0, "Time warp");
    source->m_level->ActivateTimeWarp(m_duration, m_change, m_offset);
}

const CProperty CTimeWarpLinkEvent::m_MemberProperties[] = {
    {"D", 13, 44, 0},
    {"C", 13, 48, 0},
    {"O", 13, 52, 0},
    {0, 0, 0, 0},
};

const CProperty CLinkEventToChangeController::m_MemberProperties[] = {
    {"TAct", 14, 44, 0},
    {"PAct", 14, 48, 0},
    {"CNum", 4, 52, 0},
    {0, 0, 0, 0},
};

// 0x800683A0 (1008 bytes)
static inline bool UsesOneController(const CActor* actor) {
    bool uses = false;
    if (actor->m_joystick && actor->JoystickIsActive())
        uses = true;
    return uses;
}

void CLinkEventToChangeController::Apply(CActor*, CActor*, CActor* target) const {
    CGame* game = _g_Game;
    CActor* player = target->m_level->Player(0);
    int number;
    if (m_controller)
        number = m_controller;
    else if (player && UsesOneController(player))
        number = player->m_joystick->m_joystick.m_number + 1;
    else if (player && player->LastJoystickId() != 8)
        number = player->LastJoystickId() + 1;
    else {
        int found = game->m_controllers->FindController();
        number = found != 8 ? found + 1 : 1;
    }
    switch (m_action) {
    case 0:
        break;
    case 1:
        game->NarrateLink(target, "Controller: use #%i", number);
        if (number < 0)
            target->SetJoysticks();
        else
            target->SetJoystickNumber(number);
        break;
    case 2:
        game->NarrateLink(target, "Controller: release");
        target->ReleaseJoystick();
        break;
    case 3:
        game->NarrateLink(target, "Controller: restore");
        target->RestoreJoystick();
        break;
    case 4:
        game->NarrateLink(target, "Controller: disable %i (-1 for all)", number);
        if (number > 0)
            game->m_controllers->Disable(number - 1, 1);
        else if (number < 0)
            game->m_controllers->DisableAll();
        break;
    case 5:
        game->NarrateLink(target, "Controller: enable %i (-1 for all)", number);
        if (number > 0)
            game->m_controllers->Enable(number - 1, 1);
        else if (number < 0)
            game->m_controllers->EnableAll();
        break;
    case 6:
        game->NarrateLink(target, "Controller: mark not-in-use %i (-1 for all)", number);
        if (number > 0)
            game->m_controllers->SetUsed(number - 1, 0);
        else if (number < 0)
            game->m_controllers->SetAllNotUsed();
        break;
    case 7:
        game->NarrateLink(target, "Controller: mark in-use %i (-1 for all)", number);
        if (number > 0)
            game->m_controllers->SetUsed(number - 1, 1);
        else if (number < 0)
            game->m_controllers->SetAllUsed();
        break;
    case 8: {
        int last = CControllerButtonLinkCause::m_LastControllerNumberThatTriggeredCause;
        game->NarrateLink(target, "Controller: use last controller (%i)", last);
        if (last > 0)
            game->m_controllers->SetUsed(last - 1, 1);
        break;
    }
    case 9:
        game->NarrateLink(target, "Controller: use in-use");
        target->SetInUseJoysticks();
        break;
    }
    if (player) {
        switch (m_playerAction) {
        case 0:
            break;
        case 1:
            _g_Game->NarrateLink(target, "Controller: player use #%i", number);
            player->SetJoystickNumber(number);
            break;
        case 2:
            _g_Game->NarrateLink(target, "Controller: player release");
            player->ReleaseJoystick();
            break;
        case 3:
            _g_Game->NarrateLink(target, "Controller: player restore");
            player->RestoreJoystick();
            break;
        }
    }
}

const CProperty CFocusLinkEvent::m_MemberProperties[] = {
    {"A", 14, 44, 0},
    {"F", 4, 48, 0},
    {"mt", 13, 52, 0},
    {"CN", 4, 56, 0},
    {0, 0, 0, 0},
};

// 0x80068790 (1360 bytes)
static inline bool UsesAnyController(const CActor* actor) {
    bool uses = false;
    if (actor->m_joystick && actor->JoysticksAreActive())
        uses = true;
    return uses;
}

static inline bool UsesControllersInUse(const CActor* actor) {
    bool uses = false;
    if (actor->m_joystick && actor->InUseJoysticksAreActive())
        uses = true;
    return uses;
}

static inline CWidget* AsWidget(CActor* actor) { return actor && IsWidget(actor) ? static_cast<CWidget*>(actor) : 0; }

void CFocusLinkEvent::Apply(CActor*, CActor*, CActor* target) const {
    CLevel* level = target->m_level;
    CActor* focus = reinterpret_cast<const ActorRef&>(level->m_focus[0]).Get();
    bool multiple = (m_options & 4) != 0;
    _g_Game->NarrateLink(target, "Focus");
    CActor* old = focus;
    switch (m_action) {
    case 0:
        focus = target;
        break;
    case 1:
        focus = 0;
        if (multiple) {
            if (m_controller)
                old = reinterpret_cast<const ActorRef&>(level->m_focus[m_controller]).Get();
            else
                old = 0;
        }
        break;
    case 2:
    case 3:
    case 4:
    case 5: {
        CWidget* widget = AsWidget(target);
        if (widget) {
            bool wrap = (m_options & 2) != 0;
            int controller;
            if (multiple) {
                if (UsesOneController(target))
                    controller = target->Joystick().m_number + 1;
                else
                    controller = 0;
                if (!controller)
                    _g_Game->LogWarning("Focus event with multifocus tried to move focus from widget without controller");
                else
                    old = reinterpret_cast<const ActorRef&>(level->m_focus[controller]).Get();
            } else {
                if (UsesOneController(target))
                    controller = target->Joystick().m_number + 1;
                else
                    controller = 0;
            }
            CWidget* found = 0;
            switch (m_action) {
            case 2:
                found = widget->FindFocusAbove(m_tolerance, wrap, controller);
                break;
            case 3:
                found = widget->FindFocusBelow(m_tolerance, wrap, controller);
                break;
            case 4:
                found = widget->FindFocusLeft(m_tolerance, wrap, controller);
                break;
            case 5:
                found = widget->FindFocusRight(m_tolerance, wrap, controller);
                break;
            }
            if (found)
                focus = found;
        } else {
            _g_Game->LogWarning("Target of event 'Focus' was not a widget.");
        }
        break;
    }
    case 6: {
        CWidget* widget = AsWidget(target);
        if (widget)
            widget->m_state |= 1;
        else
            _g_Game->LogWarning("Target of event 'Focus' was not a widget.");
        break;
    }
    case 7: {
        CWidget* widget = AsWidget(target);
        if (widget)
            widget->m_state &= ~1;
        else
            _g_Game->LogWarning("Target of event 'Focus' was not a widget.");
        break;
    }
    }
    if (old != focus) {
        int controller = m_controller;
        if (old && (m_options & 1) == 0) {
            if (UsesOneController(old)) {
                if (!controller)
                    controller = old->m_joystick->m_joystick.m_number + 1;
                old->ReleaseJoystick();
            } else if (UsesAnyController(old)) {
                if (!controller)
                    controller = -1;
                old->ReleaseJoystick();
            } else if (UsesControllersInUse(old)) {
                if (!controller)
                    controller = -2;
                old->ReleaseJoystick();
            }
        }
        if (focus) {
            if (controller > 0)
                focus->SetJoystickNumber(controller);
            else if (controller == -1)
                focus->SetJoysticks();
            else if (controller == -2)
                focus->SetInUseJoysticks();
        }
        if (multiple && controller)
            level->SetFocus(controller, focus, 1);
        else
            level->SetFocus(focus, 1);
    }
}

// 0x80068CE0 (316 bytes)
void CLinkEventToMove::Apply(CActor* actor, CActor* source, CActor* receiver) const {
    _g_Game->NarrateLink(receiver, "Move");
    int targetHotPoint = -1;
    CActor* who;
    CActor* target;
    m_move.GetActors(who, target, actor, source, receiver);
    if (!m_hotPoint.empty() && target && target->m_typeInfo) {
        targetHotPoint = target->m_typeInfo->FindHotPointIndex(m_hotPoint.c_str());
        if (targetHotPoint < 0)
            _g_Game->LogWarning("Move event could not find target hot point '%s'", m_hotPoint.c_str());
    }
    if (who) {
        if (m_move.m_time <= 0.0f && m_move.m_speed == 0.0f) {
            vector3 position = m_move.Destination(*who, target, targetHotPoint);
            who->SetPosition(position);
        } else {
            CMoveBehaviour* behaviour = new CMoveBehaviour(m_move, who, target, targetHotPoint);
            who->AddBehaviour(behaviour, 1);
        }
    }
}

const CProperty CLinkEventToMove::m_MemberProperties[] = {
    {"HP", 15, 88, 0},
    {0, 0, 0, 0},
};

// 0x80068E1C (1636 bytes)
extern "C" vector3 FindLaunchForTime__10TrajectoryFR7vector3RC7vector3ff(const vector3& way, float time, float gravity); // the speed for an arc

static inline CActor* FingeredBy(const CActor* actor) { return actor->m_associates.Get() ? actor->m_associates->m_fingered.Get() : 0; }

static inline CActor* SelectActor(int which, const CLevel* level, CActor* itself, CActor* source, CActor* target) {
    CActor* actor;
    switch (which) {
    case 1:
        actor = source;
        break;
    case 2:
        actor = target;
        break;
    case 3:
        actor = itself;
        break;
    case 4:
        actor = FingeredBy(source);
        break;
    case 5:
        actor = FingeredBy(target);
        break;
    case 6:
        actor = level->Player(0);
        break;
    case 0:
        actor = 0;
        break;
    default:
        actor = 0;
        break;
    }
    return actor;
}

static inline float Length(const vector3& v) { return x_sqrt__Ff(LengthSquared(v)); }

static inline float HorizontalDistance(const vector3& a, const vector3& b) {
    vector3 way = a - b;
    return x_sqrt__Ff(way.x * way.x + way.z * way.z);
}

static inline vector3& EditVelocity(CActor* actor) {
    if (!actor->m_physics)
        actor->AddPhysics();
    return actor->m_physics->m_velocity;
}

static inline float GravityEffect(const CActor* actor) { return actor->m_physics ? actor->m_physics->m_gravity : 0.0f; }

static inline const vector3& Gravity(const CLevel* level) { return level->m_properties.m_gravity; }

void CVelocityLinkEvent::Apply(CActor* actor, CActor* source, CActor* target) const {
    CLevel* level = target->m_level;
    _g_Game->NarrateLink(target, "Velocity");
    CActor* who = SelectActor(m_who, level, actor, source, target);
    if (!who)
        return;
    CActor* to = SelectActor(m_target, level, actor, source, target);
    vector3 position;
    SetVector(position, 0.0f, 0.0f, 0.0f);
    switch (m_space) {
    case 0:
        position = m_offset;
        break;
    case 1:
        if (to)
            position = to->UnscaledWorldPosition(m_offset);
        break;
    case 2:
        if (to)
            position = to->UnscaledWorldPosition(m_offset);
        break;
    }
    float speed = m_speed != 0.0f ? m_speed : m_time == 0.0f ? Length(*who->CurrentVelocity()) : 0.0f;
    float time = m_speed == 0.0f ? m_time : 0.0f;
    if (speed < 0.001f)
        speed = 0.0f;
    if (time < 0.001f)
        time = 0.0f;
    vector3 way = position - who->m_position;
    float length = Length(way);
    if (length <= 0.001f)
        return;
    way *= 1.0f / length;
    if (m_options & 1) {
        float angle = x_atan2__Fff(way.x, way.z) + 3.14159265f;
        EditAngles(who).y = angle;
    }
    if (speed == 0.0f && time == 0.0f) {
        _g_Game->LogWarning("Velocity event: speed and duration are both to small.");
        return;
    }
    if (m_kind == 0) {
        if (speed == 0.0f)
            speed = length / time;
        EditVelocity(who) = way;
        EditVelocity(who) *= speed;
    } else if (m_kind == 1) {
        float gravity = -Gravity(level).y * GravityEffect(who);
        if (gravity <= 0.0f) {
            _g_Game->LogWarning("Velocity event: actor has no gravity effect, can't move in parabolic arc.");
        } else if (time > 0.0f) {
            vector3 velocity = FindLaunchForTime__10TrajectoryFR7vector3RC7vector3ff(position - who->m_position, time, gravity);
            EditVelocity(who) = velocity;
        }
    } else if (m_kind == 2) {
        float gravity = -Gravity(level).y * GravityEffect(who);
        if (gravity <= 0.0f) {
            _g_Game->LogWarning("Velocity event: actor has no gravity effect, can't move in parabolic arc.");
        } else if (time > 0.0f) {
            time = time * x_sqrt__Ff(HorizontalDistance(who->m_position, position)) * 0.2f;
            vector3 velocity = FindLaunchForTime__10TrajectoryFR7vector3RC7vector3ff(position - who->m_position, time, gravity);
            EditVelocity(who) = velocity;
        }
    }
}

const CProperty CVelocityLinkEvent::m_MemberProperties[] = {
    {"Ac", 14, 44, 0},
    {"To", 14, 48, 0},
    {"P", 14, 52, 0},
    {"T", 13, 56, 0},
    {"S", 13, 60, 0},
    {"ok", 14, 64, 0},
    {"F", 4, 80, 0},
    {"X", 13, 68, 0},
    {"Y", 13, 72, 0},
    {"Z", 13, 76, 0},
    {0, 0, 0, 0},
};

inline int CTimeWarpLinkEvent::ParseProperty(CTextFileParser& parser) {
    int result = 0;
    if (parser.GetProperty(this, m_MemberProperties))
        result = 1;
    else
        result = CLinkEvent::ParseProperty(parser);
    return result;
}

inline CLinkEventToChangeController::CLinkEventToChangeController() {
    m_action = 0;
    m_playerAction = 0;
    m_controller = 0;
}

inline int CLinkEventToChangeController::ParseProperty(CTextFileParser& parser) {
    int result = 0;
    if (parser.GetProperty(this, m_MemberProperties)) {
        result = 1;
        if (m_controller > 8)
            m_controller = -1;
    } else {
        result = CLinkEvent::ParseProperty(parser);
    }
    return result;
}

inline CFocusLinkEvent::CFocusLinkEvent() {
    m_action = 0;
    m_options = 0;
    m_tolerance = 0.0f;
    m_controller = 0;
}

inline int CFocusLinkEvent::ParseProperty(CTextFileParser& parser) {
    int result = 0;
    if (parser.GetProperty(this, m_MemberProperties))
        result = 1;
    else
        result = CLinkEvent::ParseProperty(parser);
    return result;
}

inline CLinkEventToMove::CLinkEventToMove() {}

inline CLinkEventToMove::~CLinkEventToMove() {}

inline int CLinkEventToMove::ParseProperty(CTextFileParser& parser) {
    if (m_move.ParseProperty(parser)
        || parser.GetProperty(this, m_MemberProperties))
        return 1;
    return CLinkEvent::ParseProperty(parser);
}

inline CVelocityLinkEvent::CVelocityLinkEvent() {
    m_who = 0;
    m_target = 0;
    m_kind = 0;
    m_time = 0.0f;
    m_speed = 0.0f;
    m_space = 0;
    SetAll(m_offset, 0.0f);
    m_options = 0;
}

inline CVelocityLinkEvent::~CVelocityLinkEvent() {}

inline int CVelocityLinkEvent::ParseProperty(CTextFileParser& parser) {
    int result = 0;
    if (parser.GetProperty(this, m_MemberProperties)) {
        result = 1;
        if (parser == "Ac")
            m_who++;
    } else {
        result = CLinkEvent::ParseProperty(parser);
    }
    return result;
}

inline CLinkEventToTurn::CLinkEventToTurn() {}

inline CLinkEventToTurn::~CLinkEventToTurn() {}

inline void CLinkEventToTurn::Apply(CActor* sender, CActor* source, CActor* target) const {
    CActor* actor;
    CActor* towards;
    _g_Game->NarrateLink(target, "Turn");
    m_turn.GetActors(actor, towards, sender, source, target);
    if (actor) {
        if (m_turn.m_time <= 0.0f) {
            m_turn.Turn(*actor, towards);
        } else {
            CTurnBehaviour* behaviour = new CTurnBehaviour(m_turn, actor, towards);
            actor->AddBehaviour(behaviour, 1);
        }
    }
}

const CProperty CLinkEventToTurn::m_MemberProperties[] = {
    {0, 0, 0, 0},
};

inline int CLinkEventToTurn::ParseProperty(CTextFileParser& parser) {
    if (m_turn.ParseProperty(parser)
        || parser.GetProperty(this, m_MemberProperties))
        return 1;
    return CLinkEvent::ParseProperty(parser);
}

inline CPublicSettingsLinkEvent::CPublicSettingsLinkEvent() {}

inline CPublicSettingsLinkEvent::~CPublicSettingsLinkEvent() {}

inline void CPublicSettingsLinkEvent::Apply(CActor*, CActor*, CActor* target) const {
    unsigned int settings = target->m_settings;
    _g_Game->NarrateLink(target, "Settings");
    if (m_on)
        settings |= m_on;
    if (m_off)
        settings &= ~m_off;
    target->SetPublicSettings(settings);
}

const CProperty CPublicSettingsLinkEvent::m_MemberProperties[] = {
    {"on", 14, 44, 0},
    {"off", 14, 48, 0},
    {0, 0, 0, 0},
};

const CProperty CMaterialLinkEvent::m_MemberProperties[] = {
    {"MN", 15, 44, 0},
    {"A", 4, 48, 0},
    {"Al", 13, 52, 0},
    {"fn", 4, 56, 0},
    {0, 0, 0, 0},
};

inline int CPublicSettingsLinkEvent::ParseProperty(CTextFileParser& parser) {
    int result = 0;
    if (parser.GetProperty(this, m_MemberProperties))
        result = 1;
    else
        result = CLinkEvent::ParseProperty(parser);
    return result;
}

inline CMaterialLinkEvent::CMaterialLinkEvent() {
    m_actions = 0;
    m_alpha = 0.0f;
    m_frame = 0;
}

inline void CMaterialLinkEvent::Apply(CActor*, CActor*, CActor* target) const {
    _g_Game->NarrateLink(target, "Material %s", m_material.c_str());
    int material = target->MaterialIndex(m_material.c_str());
    if (material < 0) {
        _g_Game->LogWarning("Material change: '%s' not found", m_material.c_str());
        return;
    }
    if (m_actions & 1)
        target->SetMaterialVisibility(material, m_alpha);
    if (m_actions & 2)
        target->SetMaterialPlayAndHoldAtFrame(material, m_frame);
}

// 0x80069480 (276 bytes)

// CLinkEventToChangeFog::Apply
void CLinkEventToChangeFog::Apply(CActor*, CActor*, CActor* target) const {
    CLevel* level = target->m_level;
    _g_Game->NarrateLink(target, "Fog");
    CFog* fog = &level->m_properties.m_fog;
    if (m_changes & 1) {
        fog->SetFlags(m_fog.m_flags);
    }
    if (m_changes & 2) {
        fog->SetFlags(fog->m_flags | m_fog.m_flags);
    }
    if (m_changes & 4) {
        fog->SetFlags(fog->m_flags & ~m_fog.m_flags);
    }
    if (m_changes & 8) {
        fog->SetDesiredDistances(m_fog.m_nearest, fog->m_farthest);
    }
    if (m_changes & 0x10) {
        fog->SetDesiredDistances(fog->m_nearest, m_fog.m_farthest);
    }
    if (m_changes & 0x20) {
        fog->SetDesiredThickness(m_fog.m_thickness);
    }
    if (m_changes & 0x40) {
        fog->SetDesiredColor(reinterpret_cast<const color&>(m_fog.m_packedColor));
    }
}

const CProperty CLinkEventToChangeFog::m_MemberProperties[] = {
    {"A", 4, 44, 0},
    {0, 0, 0, 0},
};

const CProperty CLinkEventToProcessSound::m_MemberProperties[] = {
    {"C", 4, 44, 0},
    {"V", 13, 48, 0},
    {"Fnc", 1, 52, 0},
    {0, 0, 0, 0},
};

// 0x80069594 (372 bytes)
void CLinkEventToProcessSound::Apply(CActor*, CActor*, CActor* target) const {
    if (target == 0 || m_categories == 0) {
        return;
    }
    CLevel* level = target->m_level;
    if (level == 0) {
        return;
    }
    float value = m_volume.Get(target);
    if (m_categories & 2) {
        level->m_sounds->SetCategoryValue(CSounds::eCategoryIndex(1), 0, value);
    }
    if (m_categories & 4) {
        level->m_sounds->SetCategoryValue(CSounds::eCategoryIndex(2), 0, value);
    }
    if (m_categories & 8) {
        level->m_sounds->SetCategoryValue(CSounds::eCategoryIndex(3), 0, value);
    }
    if (m_categories & 1) {
        level->m_sounds->SetCategoryValue(CSounds::eCategoryIndex(0), 0, value);
    }
    if (m_categories & 0x10) {
        level->m_sounds->SetCategoryValue(CSounds::eCategoryIndex(4), 0, value);
    }
    if (m_categories & 0x20) {
        level->m_sounds->SetCategoryValue(CSounds::eCategoryIndex(5), 0, value);
    }
}

const CProperty CLinkEventToChangeSoundProperties::m_MemberProperties[] = {
    {"Id", 4, 44, 0},
    {"Vr", 4, 48, 0},
    {"Vl", 4, 52, 0},
    {0, 0, 0, 0},
};

inline int CMaterialLinkEvent::ParseProperty(CTextFileParser& parser) {
    int result = 0;
    if (parser.GetProperty(this, m_MemberProperties))
        result = 1;
    else
        result = CLinkEvent::ParseProperty(parser);
    return result;
}

inline CLinkEventToChangeFog::CLinkEventToChangeFog() {
    m_changes = 0;
}

inline int CLinkEventToChangeFog::ParseProperty(CTextFileParser& parser) {
    if (parser.GetProperty(this, m_MemberProperties)
        || m_fog.ParseProperty(parser))
        return 1;
    return CLinkEvent::ParseProperty(parser);
}

inline CLinkEventToProcessSound::CLinkEventToProcessSound() {
    m_categories = 2;
    m_volume.m_value = 0.0f;
    m_volume.m_channel = 0;
}

inline int CLinkEventToProcessSound::ParseProperty(CTextFileParser& parser) {
    int result = 0;
    if (parser.GetProperty(this, m_MemberProperties))
        result = 1;
    else
        result = CLinkEvent::ParseProperty(parser);
    return result;
}

inline CLinkEventToChangeSoundProperties::CLinkEventToChangeSoundProperties() {
    m_soundId = 0;
    m_variable = 0;
    m_value = 0;
}

inline void CLinkEventToChangeSoundProperties::Apply(CActor*, CActor*, CActor*) const {
    void* instance = AAA_GetDefaultAudioInstance(m_soundId);
    if (instance) {
        int code = AAA_SetInstanceVariance(instance, m_variable, m_value);
        if (code < 0)
            _g_Game->LogWarning("Cound not Change sound property: ID=%d; Var=%d; Val=%d (return code = %d)", m_soundId, m_variable, m_value, code);
    }
}

// 0x80069708 (348 bytes)

// CLinkEventToChangeKeySequence::Apply
void CLinkEventToChangeKeySequence::Apply(CActor* source, CActor*, CActor* target) const {
    CActorKeySequence* found;
    if (target->m_specialties.Get())
        found = static_cast<CActorKeySequence*>(target->m_specialties->m_keySequence);
    else
        found = 0;
    if (found == 0) {
        _g_Game->LogWarning("Target of 'Key sequence' event was not set up with a key sequence.");
        return;
    }
    _g_Game->NarrateLink(target, "Key sequence");
    int completed = 0;
    CActorKeySequence* keys;
    if (target->m_specialties.Get()) {
        found = static_cast<CActorKeySequence*>(target->m_specialties->m_keySequence);
        keys = found;
    } else {
        keys = 0;
    }
    if (m_changes & 2) {
        keys->SetSequence(0);
    }
    if (m_changes & 1) {
        completed = keys->AddToSequence(m_sequence.c_str());
    }
    if (m_changes & 4) {
        keys->SetSequence(m_sequence.c_str());
    }
    if (m_changes & 0x10) {
        keys->SetTriggerSequence(0);
    }
    if (m_changes & 8) {
        keys->AddToTriggerSequence(m_sequence.c_str());
    }
    if (m_changes & 0x20) {
        keys->SetTriggerSequence(m_sequence.c_str());
    }
    if (completed) {
        target->HandleCause(27, source, 0);
    }
}

const CProperty CLinkEventToChangeKeySequence::m_MemberProperties[] = {
    {"A", 4, 44, 0},
    {"S", 15, 48, 0},
    {0, 0, 0, 0},
};

const CProperty CLinkEventRegisterToSpringManager::m_MemberProperties[] = {
    {"Id", 1, 44, 0},
    {"Mass", 13, 48, 0},
    {"Damping", 13, 52, 0},
    {0, 0, 0, 0},
};

inline int CLinkEventToChangeSoundProperties::ParseProperty(CTextFileParser& parser) {
    int result = parser.GetProperty(this, m_MemberProperties);
    if (!result)
        result = CLinkEvent::ParseProperty(parser);
    return result;
}

inline CLinkEventToChangeKeySequence::CLinkEventToChangeKeySequence() {
    m_changes = 0;
}

inline int CLinkEventToChangeKeySequence::ParseProperty(CTextFileParser& parser) {
    int result = 0;
    if (parser.GetProperty(this, m_MemberProperties))
        result = 1;
    else
        result = CLinkEvent::ParseProperty(parser);
    return result;
}

inline CLinkEventRegisterToSpringManager::CLinkEventRegisterToSpringManager() {
    m_mass = 1.0f;
    m_damping = 0.4f;
    m_springId = 0;
}

inline void CLinkEventRegisterToSpringManager::Apply(CActor*, CActor* source, CActor* target) const {
    _g_Game->NarrateLink(target, "Spring manager");
    CSpringManager::RegisterActor(target, source, m_springId, m_damping, m_mass);
}

// 0x80069864 (360 bytes)
extern CStreamingVideoManager* g_pStreamingVideoManager;

void Pause__22CStreamingVideoManagerFv(CStreamingVideoManager*);

void Resume__22CStreamingVideoManagerFv(CStreamingVideoManager*);

// CVideoStreamLinkEvent::Apply
void CVideoStreamLinkEvent::Apply(CActor*, CActor*, CActor* target) const {
    _g_Game->NarrateLink(target, "Video");
    CStreamingVideoManager* videos = g_pStreamingVideoManager;
    if (videos == 0) {
        return;
    }
    switch (m_action) {
    case 0: {
        float volume = m_volume.Get(target);
        if (m_fileName.empty()) {
            Resume__22CStreamingVideoManagerFv(videos);
        } else {
            videos->m_stream = _g_Game->m_files->OpenStream(_g_Game->m_language, m_fileName.c_str());
            if (videos->Play(m_fileName.c_str(), volume)) {
                target->m_level->SetHandlerForEndOfVideoStream();
            } else {
                _g_Game->LogWarning("Could not play video: %s", m_fileName.c_str());
            }
        }
        break;
    }
    case 1:
        videos->Stop();
        break;
    case 2:
        Pause__22CStreamingVideoManagerFv(videos);
        break;
    }
}

const CProperty CVideoStreamLinkEvent::m_MemberProperties[] = {
    {"A", 14, 44, 0},
    {"VN", 15, 48, 0},
    {"V", 13, 52, 0},
    {"Fnc", 1, 56, 0},
    {0, 0, 0, 0},
};

// 0x800699CC (368 bytes)

// CCalculatorLinkEvent::Apply
void CCalculatorLinkEvent::Apply(CActor*, CActor*, CActor* target) const {
    CCalculator* calculator = target->m_level->m_calculator;
    float input;
    switch (m_input) {
    case 1: {
        unsigned int history = m_item.m_id;
        if (history == 0) {
            history = HistoryOf(target);
        }
        if (history == 0) {
            input = 0.0f;
        } else {
            input = _g_Game->m_histories->Value(history);
        }
        break;
    }
    case 2: {
        int found;
        CCounters* counters;
        if (target->m_specialties.Get()) {
            found = reinterpret_cast<int>(target->m_specialties->m_counters);
            counters = reinterpret_cast<CCounters*>(found);
        } else {
            counters = 0;
        }
        if (counters == 0 || (found = m_counter, found > counters->m_counters.Size())) {
            _g_Game->LogWarning("Calculation uses non-existent counter %i", m_counter);
            input = 0.0f;
        } else {
            input = counters->At(found).m_value;
        }
        break;
    }
    case 3:
        input = CMachinePartFormula::ChannelValue(*target, CMachinePartFormula::InputChannelType(m_channel));
        break;
    case 0:
        input = 0.0f;
        break;
    default:
        input = 0.0f;
        break;
    }
    calculator->Calculate(m_calculation, input);
}

const CProperty CCalculatorLinkEvent::m_MemberProperties[] = {
    {"x", 14, 52, 0},
    {"co", 4, 64, 0},
    {"ch", 14, 68, 0},
    {0, 0, 0, 0},
};

// 0x80069B3C (288 bytes)
int CCalculatorLinkEvent::ParseProperty(CTextFileParser& parser) {
    int parsed = 0;
    if (parser.GetProperty(this, CCalculatorLinkEvent::m_MemberProperties)) {
        parsed = 1;
    } else if (parser == "F") {
        if (!m_calculation.AddOpcodesAndConstants(parser.Value())) {
            _g_Game->LogWarning("Cannot compile calculation: %s", parser.Value());
        }
    } else if (m_item.ParseProperty(parser, "hf", "hi")) {
        parsed = 1;
    } else {
        parsed = CLinkEvent::ParseProperty(parser);
    }
    return parsed;
}

// 0x80069C5C (176 bytes)
CWidgetLinkEvent::CWidgetLinkEvent() {
    m_letterWidth = -1.0f;
    m_letterHeight = -1.0f;
    m_font = 0;
    m_alpha = -1.0f;
    SetColor(m_background, 0, 0, 0, 0);
    SetColor(m_color, 0, 0, 0, 0);
    SetColor(m_shadowColor, 0, 0, 0, 0);
}

// 0x80069D0C (704 bytes)
static inline bool IsUnset(color color) { return color.r == 0 && color.g == 0 && color.b == 0; }

void CWidgetLinkEvent::Apply(CActor*, CActor*, CActor* target) const {
    CWidget* widget = AsWidget(target);
    if (!widget) {
        _g_Game->LogWarning("Target of widget event was not a widget");
        return;
    }
    _g_Game->NarrateLink(target, "Widget");
    if (!m_text.empty())
        widget->m_text = m_text;
    if (m_textId.m_id)
        widget->m_textId = m_textId;
    if (m_letterWidth >= 0.0f) {
        CLetterSize* size = &LetterSizeOf(widget);
        size->Set(m_letterWidth, size->m_height);
    }
    if (m_letterHeight >= 0.0f)
        LetterSizeOf(widget).Set(LetterSizeOf(widget).m_width, m_letterHeight);
    if (m_font)
        widget->m_font = m_font;
    if (!IsUnset(m_color))
        widget->m_color = m_color;
    if (!IsUnset(m_shadowColor))
        widget->m_edgeColor = m_shadowColor;
    if (m_alpha >= 0.0f) {
        color background = widget->m_background;
        background.a = static_cast<int>(m_alpha * 255.999f);
        widget->m_background = background;
    }
    if (!IsUnset(m_background)) {
        color background = widget->m_background;
        background.r = m_background.r;
        background.g = m_background.g;
        background.b = m_background.b;
        widget->m_background = background;
    }
    if (!m_sprite.empty()) {
        _g_Game->NarrateLink(target, "Widget: use %s", m_sprite.c_str());
        if (x_stricmp(m_sprite.c_str(), "None") == 0)
            widget->SetSprite(0);
        else
            widget->SetSprite(m_sprite.c_str());
    }
}

const CProperty CWidgetLinkEvent::m_MemberProperties[] = {
    {"w_t", 15, 44, 0},
    {"w_bm", 15, 84, 0},
    {"w_fsx", 13, 56, 0},
    {"w_fsy", 13, 60, 0},
    {"w_ba", 13, 68, 0},
    {0, 0, 0, 0},
};

// 0x80069FCC (820 bytes)
static inline void ReadColor(CTextFileParser& parser, color& value) {
    int packed;
    SetColor(value, 0, 0, 0, 0);
    parser.Get(&packed);
    value = color::FromNumber(packed);
}

// CWidgetLinkEvent::ParseProperty
int CWidgetLinkEvent::ParseProperty(CTextFileParser& parser) {
    int parsed = 0;
    if (parser.GetProperty(this, m_MemberProperties)) {
        parsed = 1;
        if (parser == "w_t")
            CTextId::TranslateEscapeSequences(m_text);
    } else if (m_textId.ParseProperty(parser, "w_tmf", "w_tmn")) {
        parsed = 1;
    } else if (parser == "w_fon") {
        m_font = _g_Game->m_fonts->Add(parser.Value());
    } else if (parser == "w_fc") {
        ReadColor(parser, m_color);
        parsed = 1;
        if (!IsUnset(m_color))
            m_color.a = 255;
    } else if (parser == "w_fbc") {
        ReadColor(parser, m_shadowColor);
        parsed = 1;
        if (!IsUnset(m_color))
            m_shadowColor.a = 255;
    } else if (parser == "w_bc") {
        ReadColor(parser, m_background);
        parsed = 1;
    } else {
        parsed = CLinkEvent::ParseProperty(parser);
    }
    return parsed;
}

void CMemoryUnitLinkEvent::Apply(CActor*, CActor*, CActor* target) const {
    if (_g_Game->m_memoryUnits->m_isReady) {
        int unit = 0;
        switch (m_source) {
        case 0:
            unit = m_unit;
            break;
        case 1: {
            unsigned int history = m_item.m_id;
            if (!history)
                history = HistoryOf(target);
            unit = _g_Game->m_histories->Value(history);
            break;
        }
        }
        CMemoryUnitData request;
        request.m_unit = unit;
        request.m_name = m_fileName;
        switch (m_action) {
        case 0: request.m_action = 1; break;
        case 1: request.m_action = 2; break;
        case 2: request.m_action = 3; break;
        case 3: request.m_action = 5; break;
        case 4: request.m_action = 4; break;
        case 5: request.m_action = 6; break;
        case 6: request.m_action = 7; break;
        case 7: request.m_action = 8; break;
        }
        _g_Game->AssignMemoryUnitData(request);
        MemoryUnitCall* call = new MemoryUnitCall;
        call->level = target ? target->m_level : 0;
        call->action = m_action;
        switch (m_action) {
        case 0: _g_Game->m_memoryUnits->SaveData(request, MemoryUnitCallback, call); break;
        case 1: _g_Game->m_memoryUnits->LoadData(request, MemoryUnitCallback, call); break;
        case 2: _g_Game->m_memoryUnits->DeleteData(request, MemoryUnitCallback, call); break;
        case 3: _g_Game->m_memoryUnits->CheckAvailableSpace(request, MemoryUnitCallback, call); break;
        case 4: _g_Game->m_memoryUnits->FormatUnit(request, MemoryUnitCallback, call); break;
        case 5: _g_Game->m_memoryUnits->Function5(request, MemoryUnitCallback, call); break;
        case 6: _g_Game->m_memoryUnits->Function6(request, MemoryUnitCallback, call); break;
        case 7: _g_Game->m_memoryUnits->Function7(request, MemoryUnitCallback, call); break;
        default: delete call; break;
        }
    }
}

// 0x8006A67C (520 bytes)
// What the actors get when a memory unit is done: one bit for the action and one for the error.
struct MemoryUnitMessage {
    int action;
    int error;
};

void CMemoryUnitLinkEvent::MemoryUnitCallback(CMemoryUnitData& request, const void* context) {
    MemoryUnitCall* call = static_cast<MemoryUnitCall*>(const_cast<void*>(context));
    int error = 1 << (request.m_error + 2);
    int action = 1 << call->action;
    bool send = true;
    _g_Game->NarrateLink(0, "MemoryUnit: Action:%d  ErrorCode:%d", call->action, request.m_error);
    switch (call->action) {
    case 0:
        _g_Game->HandleSaveDataComplete(request);
        break;
    case 1:
        if (request.m_error == 0)
            _g_Game->HandleLoadDataComplete(request);
        else
            _g_Game->HandleLoadDataFailed(request);
        break;
    case 2:
        _g_Game->HandleDeleteDataComplete(request);
        break;
    case 3:
        _g_Game->HandleCheckSpaceComplete(request);
        break;
    case 4:
        _g_Game->HandleFormatUnitComplete(request);
        break;
    case 5:
        _g_Game->HandleFunction5Complete(request);
        break;
    case 6:
        send = false;
        break;
    case 7:
        send = false;
        break;
    }
    if (send && call->level) {
        MemoryUnitMessage message;
        message.action = action;
        message.error = error;
        for (ConstDeepIterator it(call->level->m_actors); it.HasMore(); ++it)
            it->HandleCause(29, 0, &message);
    }
    delete call;
}

const CProperty CMemoryUnitLinkEvent::m_MemberProperties[] = {
    {"U", 4, 44, 0},
    {"A", 4, 48, 0},
    {"V", 4, 52, 0},
    {"FNam", 15, 64, 0},
    {0, 0, 0, 0},
};

inline int CLinkEventRegisterToSpringManager::ParseProperty(CTextFileParser& parser) {
    int result = 0;
    if (parser.GetProperty(this, m_MemberProperties))
        result = 1;
    else
        result = CLinkEvent::ParseProperty(parser);
    return result;
}

inline CVideoStreamLinkEvent::CVideoStreamLinkEvent() {
    m_action = 0;
    m_volume.m_value = 1.0f;
    m_volume.m_channel = 0;
}

inline int CVideoStreamLinkEvent::ParseProperty(CTextFileParser& parser) {
    int result = 0;
    if (parser.GetProperty(this, m_MemberProperties))
        result = 1;
    else
        result = CLinkEvent::ParseProperty(parser);
    return result;
}

inline CCalculatorLinkEvent::CCalculatorLinkEvent() {
    m_input = 0;
    m_counter = 0;
    m_channel = 0;
}

inline CMemoryUnitLinkEvent::CMemoryUnitLinkEvent() {
    m_source = 0;
    m_action = 0;
    m_unit = 0;
}

inline void CMemoryUnitLinkEvent::SetActions(int action, const char* fileName) {
    m_action = action;
    m_fileName = fileName;
}

// Forgets the action of the memory unit that is still running when the level that asked for it goes away
inline void CMemoryUnitLinkEvent::RemoveMemoryUnitCallbacks(CLevel* level) {
    CMemoryUnitManager* units = _g_Game->m_memoryUnits;
    if (units->m_context && *units->m_context == level) units->m_isPending = 0;
}

inline int CMemoryUnitLinkEvent::ParseProperty(CTextFileParser& parser) {
    if (parser.GetProperty(this, m_MemberProperties)
        || m_item.ParseProperty(parser, "hf", "hi"))
        return 1;
    return CLinkEvent::ParseProperty(parser);
}

inline CWidgetSubstitutionLinkEvent::CWidgetSubstitutionLinkEvent() {
    m_actions = 0;
}

inline void CWidgetSubstitutionLinkEvent::Apply(CActor*, CActor*, CActor* target) const {
    CWidget* widget = target && IsAWidget(target) ? static_cast<CWidget*>(target) : 0;
    if (!widget) {
        _g_Game->LogWarning("Target of widget substitution event was not a widget");
        return;
    }
    _g_Game->NarrateLink(target, "Widget substitution");
    if (m_actions & 2)
        widget->ClearSubstitutions();
    if (m_actions & 1) {
        CTextSubstitution* copy = new CTextSubstitution(m_substitution);
        widget->AddTextSubstitution(copy);
    }
}

const CProperty CWidgetSubstitutionLinkEvent::m_MemberProperties[] = {
    {"A", 4, 44, 0},
    {0, 0, 0, 0},
};

const CProperty CLinkEventLightningStrike::m_MemberProperties[] = {
    {"shpn", 15, 44, 0},
    {"thpn", 15, 48, 0},
    {"pfn", 15, 52, 0},
    {"sws", 13, 56, 0},
    {"sv", 13, 60, 0},
    {"sl", 13, 64, 0},
    {"slv", 13, 68, 0},
    {"mbf", 1, 72, 0},
    {"lt", 1, 76, 0},
    {"minsbl", 1, 80, 0},
    {"maxsbl", 1, 84, 0},
    {"minsbns", 1, 88, 0},
    {"maxsbns", 1, 92, 0},
    {"sb", 8, 96, 0},
    {"turnon", 8, 100, 0},
    {0, 0, 0, 0},
};

// 0x8006A884 (524 bytes)
void CLinkEventLightningStrike::Apply(CActor*, CActor* source, CActor* target) const {
    if (source && target) {
        if (!m_starts) {
            CLightning::CList& instances = m_LightningManager__10CLightning;
            CLightning::CList::iterator it = instances.begin();
            CLightning::CList::iterator end = instances.end();
            while (it != end) {
                CLightning* lightning = *it;
                if (target == lightning->m_from.Get()) {
                    CLightning::CList::iterator next = it;
                    ++next;
                    lightning->End();
                    it = next;
                } else {
                    ++it;
                }
            }
        } else {
            _g_Game->NarrateLink(target, "Lightning from %s to %s", source->m_name.c_str(), target->m_name.c_str());
            int fromHotPoint = -1;
            int toHotPoint = -1;
            if (!m_sourceHotPoint.empty() && source->m_typeInfo)
                fromHotPoint = source->m_typeInfo->FindHotPointIndex(m_sourceHotPoint.c_str());
            if (!m_targetHotPoint.empty() && target->m_typeInfo)
                toHotPoint = target->m_typeInfo->FindHotPointIndex(m_targetHotPoint.c_str());
            CLightning* lightning = CLightning::Make("Lightning", "Lightning", 0);
            lightning->SetActors(source, target);
            lightning->m_fromHotPoint = fromHotPoint;
            lightning->m_toHotPoint = toHotPoint;
            lightning->m_swoosh = m_swoosh;
            lightning->m_waveHeight = m_waveHeight;
            lightning->m_spread = x_sin__Ff(m_spread * 0.017453293f);
            lightning->m_length = m_length;
            lightning->m_lengthSpread = m_lengthSpread;
            lightning->m_minimumSteps = m_minimumSteps;
            lightning->SetLifetime(m_lifetime);
            lightning->SetSpawnedBranchLifetimeRange(m_minimumLifetime, m_maximumLifetime);
            lightning->SetSpawnedBranchNumSegmentRange(m_minimumNodes, m_maximumNodes);
            lightning->m_hasBranches = m_hasBranches;
            source->m_level->SpawnActor(lightning, 0);
        }
    }
}

inline int CWidgetSubstitutionLinkEvent::ParseProperty(CTextFileParser& parser) {
    if (parser.GetProperty(this, m_MemberProperties)
        || m_substitution.ParseProperty(parser))
        return 1;
    return CLinkEvent::ParseProperty(parser);
}

inline CLinkEvent* CLinkEventLightningStrike::Make() { return new CLinkEventLightningStrike; }

inline CLinkEventLightningStrike::CLinkEventLightningStrike() {
    m_waveHeight = lbl_80268ACC;
    m_spread = lbl_80268AD0;
    m_length = lbl_80268AD4;
    m_lengthSpread = lbl_80268AD8;
    m_minimumSteps = DEFAULT_MIN_BLEND_FRAMES__10CLightning;
    m_lifetime = -1;
    m_minimumLifetime = DEFAULT_SPAWNED_BRANCH_MIN_LIFETIME__10CLightning;
    m_maximumLifetime = DEFAULT_SPAWNED_BRANCH_MAX_LIFETIME__10CLightning;
    m_minimumNodes = DEFAULT_SPAWNED_BRANCH_MIN_SEGMENTS__10CLightning;
    m_maximumNodes = DEFAULT_SPAWNED_BRANCH_MAX_SEGMENTS__10CLightning;
    m_hasBranches = 0;
    m_starts = 1;
}

inline int CLinkEventLightningStrike::ParseProperty(CTextFileParser& parser) {
    int result = 0;
    if (parser.GetProperty(this, m_MemberProperties))
        result = 1;
    else
        result = CLinkEvent::ParseProperty(parser);
    return result;
}

inline CLanguageLinkEvent::CLanguageLinkEvent() {
    m_actions = 0;
    m_language = 0;
}

inline CLanguageLinkEvent::~CLanguageLinkEvent() {}

inline void CLanguageLinkEvent::Apply(CActor*, CActor*, CActor* target) const {
    CGame* game = _g_Game;
    if ((m_actions & 1) && m_language) {
        game->NarrateLink(target, "Language: %s", Languages::Info(Languages::LanguageType(m_language))->m_name);
        game->SetLanguage(m_language);
    }
}

const CProperty CLanguageLinkEvent::m_MemberProperties[] = {
    {"A", 4, 44, 0},
    {"L", 14, 48, 0},
    {0, 0, 0, 0},
};

// 0x8006AA90 (312 bytes)
void CInstanceValueLinkEvent::Apply(CActor*, CActor*, CActor* target) const {
    CActorInstanceValues* values = _g_Game->m_instanceValues;
    int value = values->FindValue(*target);
    switch (m_action) {
    case 1:
        _g_Game->NarrateLink(target, "Instance value: set to %i", m_value);
        values->SetValue(*target, m_value);
        break;
    case 2:
        _g_Game->NarrateLink(target, "Instance value: add %i", m_value);
        values->SetValue(*target, value + m_value);
        break;
    case 3:
        _g_Game->NarrateLink(target, "Instance value: toggle");
        values->SetValue(*target, !value);
        break;
    case 4:
        break;
    case 5:
        _g_Game->NarrateLink(target, "Instance values: reset all");
        values->ResetValues();
        break;
    }
}

const CProperty CInstanceValueLinkEvent::m_MemberProperties[] = {
    {"A", 14, 44, 0},
    {"V", 4, 48, 0},
    {0, 0, 0, 0},
};

const CProperty CLinkEventToSetSoundMode::m_MemberProperties[] = {
    {"M", 4, 44, 0},
    {"Fnc", 1, 48, 0},
    {"HpA", 8, 52, 0},
    {0, 0, 0, 0},
};

const CProperty CLinkEventMorphExpression::m_MemberProperties[] = {
    {"N", 15, 48, 0},
    {"M", 13, 60, 0},
    {0, 0, 0, 0},
};

// 0x8006ABC8 (508 bytes)

// CMorphLinkEvent::ParseProperty
int CLinkEventMorphExpression::ParseProperty(CTextFileParser& parser) {
    int parsed = 0;
    if (parser.GetProperty(this, CLinkEventMorphExpression::m_MemberProperties)) {
        parsed = 1;
    } else {
        int mode = 0;
        int frames;
        if (parser.Get("P", &mode)) {
            switch (mode) {
            case 0:
                m_morph.m_mode = 0;
                break;
            case 1:
                m_morph.m_mode = 1;
                break;
            case 2:
                m_morph.m_mode = 2;
                break;
            case 3:
                m_morph.m_mode = 3;
                break;
            case 4:
                m_morph.m_mode = 4;
                break;
            default:
                m_morph.m_mode = 1;
                break;
            }
            parsed = 1;
        } else if (parser.Get("A", &frames)) {
            m_morph.m_times[0] = frames;
        } else if (parser.Get("S", &frames)) {
            m_morph.m_times[1] = frames;
        } else if (parser.Get("R", &frames)) {
            m_morph.m_times[2] = frames;
        } else {
            parsed = CLinkEvent::ParseProperty(parser);
        }
    }
    return parsed;
}

// 0x8006ADC4 (484 bytes)
void CLinkEventMorphExpression::Apply(CActor*, CActor*, CActor* target) const {
    if (target) {
        if (m_isPrepared) {
            if (!target->PlayMorph(m_morph))
                _g_Game->LogWarning("Attempted to change morph expression on Actor: '%s' to Mode: '%s' (index '%d'), but it failed.", target->m_name.c_str(), m_name.c_str(), m_morph.m_morph);
        } else {
            int index = target->GetMorphIndex(m_name.c_str());
            if (index != -1) {
                m_morph.m_morph = index;
                int sampleRate = 30;
                if (target->Mesh()) {
                    sampleRate = target->Mesh()->GetMorphSampleRate(index);
                    if (sampleRate <= 0) {
                        sampleRate = 30;
                        _g_Game->LogWarning("Attempted to change morph expression on an Actor with an invalid sample rate: '%s' to Mode: '%s'; SampleRate: %d.", target->m_name.c_str(), m_name.c_str(), sampleRate);
                    }
                } else {
                    _g_Game->LogWarning("Attempted to change morph expression on an Actor without a mesh: '%s' to Mode: '%s'.", target->m_name.c_str(), m_name.c_str());
                }
                float seconds = 1.0f / sampleRate;
                m_morph.m_times[0] *= seconds;
                m_morph.m_times[1] *= seconds;
                m_morph.m_times[2] *= seconds;
                m_isPrepared = 1;
                if (!target->PlayMorph(m_morph))
                    _g_Game->LogWarning("Attempted to change morph expression on Actor: '%s' to Mode: '%s', but it failed.", target->m_name.c_str(), m_name.c_str());
            } else {
                _g_Game->LogWarning("Attempted to find morph expression on Actor: '%s' for Mode: '%s', but it failed.", target->m_name.c_str(), m_name.c_str());
            }
        }
    } else {
        _g_Game->LogWarning("Attempted to change morph expression without a valid Target (morph mode name == '%s'", m_name.c_str());
    }
}

const CProperty CTextLinkEvent::m_MemberProperties[] = {
    {"A", 4, 44, 0}, {0, 0, 0, 0},
};

const CProperty CFollowingParticlesLinkEvent::m_MemberProperties[] = {
    {"A", 14, 44, 0}, {0, 0, 0, 0},
};

extern "C" {
extern const char lbl_80260664[] = "Blocking on an async load for CRC=%x.\n";  // of the shared header x_debug.hpp
}

inline int CLanguageLinkEvent::ParseProperty(CTextFileParser& parser) {
    int result = 0;
    if (parser.GetProperty(this, m_MemberProperties))
        result = 1;
    else
        result = CLinkEvent::ParseProperty(parser);
    return result;
}

inline CInstanceValueLinkEvent::CInstanceValueLinkEvent() {
    m_action = 0;
    m_value = 0;
}

inline int CInstanceValueLinkEvent::ParseProperty(CTextFileParser& parser) {
    int result = 0;
    if (parser.GetProperty(this, m_MemberProperties)) {
        result = 1;
        if (parser == "A")
            m_action++;
    } else {
        result = CLinkEvent::ParseProperty(parser);
    }
    return result;
}

inline CLinkEventToSetSoundMode::CLinkEventToSetSoundMode() {
    m_mode = 2;
    m_function = 0;
    m_usesHeadphones = 0;
}

inline void CLinkEventToSetSoundMode::Apply(CActor*, CActor*, CActor* target) const {
    if (!target)
        return;
    CLevel* level = target->m_level;
    if (!level)
        return;
    int mode = 2;
    if (m_function == 0)
        mode = m_mode;
    else if (m_function >= 0) {
        if (m_function <= 5)
            mode = static_cast<int>(level->m_calculator->Channel(m_function));
    }
    switch (mode) {
    case 0:
        AAA_SetSpeakerConfiguration(0, m_usesHeadphones != 0);
        OSSetSoundMode(0);
        break;
    case 1:
        AAA_SetSpeakerConfiguration(1, m_usesHeadphones != 0);
        OSSetSoundMode(1);
        break;
    case 2:
        AAA_SetSpeakerConfiguration(2, m_usesHeadphones != 0);
        OSSetSoundMode(1);
        break;
    default:
        AAA_SetSpeakerConfiguration(2, m_usesHeadphones != 0);
        OSSetSoundMode(1);
        break;
    }
}

inline int CLinkEventToSetSoundMode::ParseProperty(CTextFileParser& parser) {
    int result = 0;
    if (parser.GetProperty(this, m_MemberProperties))
        result = 1;
    else
        result = CLinkEvent::ParseProperty(parser);
    return result;
}

inline CLinkEventMorphExpression::CLinkEventMorphExpression() {
    m_morph.Clear();
    m_isPrepared = 0;
    m_morph.m_morph = -1;
    m_morph.m_mode = 1;
    m_morph.m_strength = 0.0f;
    m_morph.m_times[0] = 0.0f;
    m_morph.m_times[1] = 0.0f;
    m_morph.m_times[2] = 0.0f;
}

inline CTextLinkEvent::CTextLinkEvent() {
    m_actions = 0;
}

inline void CTextLinkEvent::Apply(CActor*, CActor*, CActor*) const {
    CTextGroup* group = _g_Game->m_textGroups->Group(m_text.m_group);
    if ((m_actions & 2) && group)
        group->Unload();
    if ((m_actions & 1) && group)
        group->Load(0);
}

inline int CTextLinkEvent::ParseProperty(CTextFileParser& parser) {
    if (parser.GetProperty(this, m_MemberProperties)
        || m_text.ParseProperty(parser, "w_tmf", "w_tmn"))
        return 1;
    return CLinkEvent::ParseProperty(parser);
}

// Name INFERRED (not recovered): describes what the code does.
inline CFollowingParticlesLinkEvent::CFollowingParticlesLinkEvent() {
    m_action = 0;
}

// Name INFERRED (not recovered): describes what the code does.
inline void CFollowingParticlesLinkEvent::Apply(CActor*, CActor*, CActor* target) const {
    if (m_action == 0)
        target->EndFollowingParticles();
}

// Name INFERRED (not recovered): describes what the code does.
inline int CFollowingParticlesLinkEvent::ParseProperty(CTextFileParser& parser) {
    int result = 0;
    if (parser.GetProperty(this, m_MemberProperties))
        result = 1;
    else
        result = CLinkEvent::ParseProperty(parser);
    return result;
}

// The functions below were written in the classes. The compiler puts such functions behind the static initializer.
CActor::CTotalCount CLinkEventToPlaySound::m_TotalSoundEvents;

