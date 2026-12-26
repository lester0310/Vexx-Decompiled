// Vexx (GJXP51) - CSun: goes round the camera on a tilted ellipse, once a day or with a period of its own
// Range: 0x801AAB50 - 0x801AB340 (2032 bytes, 8 functions). The file name is from the class.
// Built with -mps-float. Owns .rodata 0x80280BE8-0x80280D80, so the constants must stay literals.
// Class and function names are from the PS2 build. Member names are descriptive.
#include "game/actor.hpp"
#include "game/level.hpp"

extern "C" {
// Strings of the inline functions in x_debug.hpp, not used in this build
extern const char lbl_80280BE8[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_80280C14[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_80280C30[] = "Filename not saved in release builds.";
extern const char lbl_80280C58[] = "";

void* __nw__FUi(unsigned int size);
float x_ModAngle__Ff(float angle);
float x_cos__Ff(float);
float x_sin__Ff(float);
float x_atan2__Fff(float y, float x);
float x_1oversqrt__Ff(float);
void x_sincos__FfRfRf(float angle, float& sine, float& cosine);
}

struct CProperty {
    const char* m_name;
    int m_kind;
    int m_offset;
    const float* m_scale;
};

class CTextFileParser {
public:
    int GetProperty(void* object, const CProperty* properties);
};

struct GameTime {
    float m_second;
    int m_minute;
    int m_hour;
    int m_day;
};

class CGeneralClock {
public:
    float SecondsOfDay(const GameTime& time) const {
        return time.m_second + m_secondsPerMinute * (time.m_minute + m_minutesPerHour * time.m_hour);
    }
    int SecondsPerDay() const { return m_secondsPerMinute * m_minutesPerHour * m_hoursPerDay; }
    float FractionOfDay() const { return SecondsOfDay(m_time) / SecondsPerDay(); }

    int m_hoursPerDay;
    int m_minutesPerHour;
    int m_secondsPerMinute;
    int unknown12;
    GameTime m_time;  // 16
};

class CJinxedGame {
public:
    char unknown0[472];
    float m_time;  // 472
};
extern "C" CJinxedGame* _g_JinxedGame;

// An actor that stays around the camera, such as the sky
class CBackdrop : public CActor {
public:
    CBackdrop(const char* name, const char* className, const char* geometryFileName);
    virtual void Render();
    virtual ~CBackdrop();
    virtual void UpdatePosition();  // 98

    void GetCurrentCameraPosition(vector3& position);
};

class CSun : public CBackdrop {
public:
    CSun(const char* name, const char* className, const char* geometryFileName);
    virtual void Update(float time);
    virtual int ParseProperty(CTextFileParser& parser);
    virtual void Setup();
    virtual ~CSun();
    virtual void UpdatePosition();

    static CActor* Make(const char* name, const char* className, const char* geometryFileName);
    void Initialize();

    static const CProperty m_memberProperties[];

    float m_period;     // 616: seconds of one round; 0 for the day of the level
    float m_radiusX;    // 620
    float m_radiusZ;    // 624
    float m_startTime;  // 628: degrees in the property, then seconds (or a part of the day)
    vector3 m_tilt;     // 632: of the ellipse
    vector3 m_offset;   // 644: the place on the ellipse
};

const CProperty CSun::m_memberProperties[] = {
    {"SunO", 13, 616, 0},
    {"SunX", 13, 620, 0},
    {"SunZ", 13, 624, 0},
    {"SunT", 13, 628, 0},
    {"SuPi", 13, 632, 0},
    {"SuYa", 13, 636, 0},
    {"SuRo", 13, 640, 0},
    {0, 0, 0, 0},
};

struct Rotation : quaternion {
    Rotation() { x = y = z = 0.0f; w = 1.0f; }
};

// 0x801AAB50 (288 bytes)
void CSun::Setup() {
    CActor::Setup();
    if (m_level != 0 && m_period <= 0.0f)
        m_startTime = m_startTime * 0.017453292f / 6.2831855f;
    else
        m_startTime = m_startTime * 0.017453292f * m_period / 6.2831855f;
    m_tilt.x *= 0.017453292f;
    m_tilt.y *= 0.017453292f;
    m_tilt.z *= 0.017453292f;

    Rotation rotation;
    SetRotation(rotation);
    radian3 angles(0.0f, 0.0f, 0.0f);
    SetRotations(angles);
    SetOrientation(angles);
}

// A matrix that turns
struct RotationMatrix : matrix4 {
    RotationMatrix(const vector3& angles) {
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
        M[3][0] = M[3][1] = M[3][2] = 0.0f;
        M[0][3] = M[1][3] = M[2][3] = 0.0f;
        M[3][3] = 1.0f;
    }
    void Transform(vector3* v, int count) const {
        for (int i = 0; i < count; i++) {
            float x = v->x;
            float y = v->y;
            float z = v->z;
            v->x = M[0][0] * x + M[1][0] * y + M[2][0] * z + M[3][0];
            v->y = M[0][1] * x + M[1][1] * y + M[2][1] * z + M[3][1];
            v->z = M[0][2] * x + M[1][2] * y + M[2][2] * z + M[3][2];
            v++;
        }
    }
};

// 0x801AAC70 (760 bytes)
void CSun::Update(float time) {
    CActor::Update(time);
    float angle = 0.0f;
    if (m_level != 0 && m_period <= 0.0f)
        angle = x_ModAngle__Ff((m_level->m_clock->FractionOfDay() + m_startTime) * 6.2831855f);
    else
        angle = x_ModAngle__Ff((_g_JinxedGame->m_time + m_startTime) * 6.2831855f / m_period);
    float x = x_cos__Ff(angle) * m_radiusX;
    m_offset.y = 0.0f;
    m_offset.x = x;
    m_offset.z = x_sin__Ff(angle) * m_radiusZ;
    RotationMatrix tilt(m_tilt);
    tilt.Transform(&m_offset, 1);
}

// Scales a very short vector up before the second try. Returns 0 when there is no direction.
static inline int Normalize(vector3& v) {
    float square = v.LengthSquared();
    float scale;
    if (square >= 1e-7f) {
        scale = x_1oversqrt__Ff(square);
        v *= scale;
        return 1;
    }
    float bigX = v.x * 1e6f;
    float bigY = v.y * 1e6f;
    float bigZ = v.z * 1e6f;
    square = bigX * bigX + bigY * bigY + bigZ * bigZ;
    if (square >= 1e-7f) {
        scale = x_1oversqrt__Ff(square);
        v.Set(bigX * scale, bigY * scale, bigZ * scale);
        return 1;
    }
    return 0;
}

// The angles of a direction. INFERRED: the names
static inline float PitchOf(const vector3& v) {
    float flat = x_sqrt__Ff(v.x * v.x + v.z * v.z);
    return -x_atan2__Fff(v.y, flat);
}
static inline float YawOf(const vector3& v) { return x_atan2__Fff(v.x, v.z); }

// 0x801AAF68 (568 bytes): turns the sun to the camera, and gives it the same size on the screen at every distance
void CSun::UpdatePosition() {
    if (m_offset.Length() != 0.0f) {
        vector3 direction = m_offset;
        Normalize(direction);
        float pitch = PitchOf(direction);
        float yaw = YawOf(direction);
        SetRotations(pitch - 1.5707964f, yaw, 0.0f);
    }
    vector3 position;
    GetCurrentCameraPosition(position);
    float distance = m_offset.Length();
    if (distance < 0.05f) distance = 0.05f;
    float scale = 500.0f / distance;
    float size = scale + scale;
    SetScale(size, size, size);
    position += m_offset * scale;
    SetPosition(position);
}

// String of the inline functions that wait for a resource, not used in this build
extern "C" const char lbl_80280D50[] = "Blocking on an async load for CRC=%x.\n";

// 0x801AB1A0 (72 bytes)
CActor* CSun::Make(const char* name, const char* className, const char* geometryFileName) {
    return new CSun(name, className, geometryFileName);
}

// 0x801AB1E8 (68 bytes)
CSun::CSun(const char* name, const char* className, const char* geometryFileName) : CBackdrop(name, className, geometryFileName) {
    Initialize();
}

// 0x801AB22C (72 bytes)
CSun::~CSun() { Initialize(); }

static inline void SetUpdateOrder(CActor* actor, int order) { actor->m_updateOrder = order; }

// 0x801AB274 (112 bytes)
void CSun::Initialize() {
    SetUpdateOrder(this, 161);
    SetRenderOrder(3);
    m_period = 0.0f;
    m_radiusX = 0.0f;
    m_radiusZ = 0.0f;
    m_startTime = 0.0f;
    m_tilt.Set(0.0f, 0.0f, 0.0f);
    vector3& o = m_offset;
    o.x = o.y = o.z = 0.0f;
}

// 0x801AB2E4 (92 bytes)
int CSun::ParseProperty(CTextFileParser& parser) {
    if (parser.GetProperty(this, m_memberProperties)) return 1;
    CActor::ParseProperty(parser);  // retail has no return here; on the GameCube the caller gets the result of this call
}
