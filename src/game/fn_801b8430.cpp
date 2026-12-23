// Vexx (GJXP51): Bosses::CMonsterYabu::CMonsterYabu
// Address: 0x801B8430 - 0x801B8A18 (size 0x5E8)

struct vector3 {
    float x, y, z;
    vector3() {}
    vector3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
};

namespace x_std {
template <class T1, class T2> struct pair {
    T1 first;
    T2 second;
    pair() : first(T1()), second(T2()) {}
    pair(const T1& a, const T2& b) : first(a), second(b) {}
};
}
typedef x_std::pair<float, float> FloatRange;
FloatRange make_pair(const float& first, const float& second) __asm__("fn_80254DE8");

class CActor {
public:
    char pad_0[608];
    virtual ~CActor();
};

class CActorPtr {
public:
    CActorPtr(CActor* actor);
private:
    CActorPtr* m_next;
    CActorPtr* m_previous;
    CActor* m_actor;
};

// A period with a random variation. Reset() picks the next length and clears the elapsed time.
class CRandomTimer {
public:
    CRandomTimer() : m_period(-1.0f), m_variation(-1.0f), m_length(-1.0f), m_elapsed(-1.0f) {}
    CRandomTimer(float period, float variation)
        : m_period(period), m_variation(variation), m_length(-1.0f), m_elapsed(-1.0f) { Reset(); }
    void Reset() __asm__("fn_80254C58");
private:
    float m_period;
    float m_variation;
    float m_length;
    float m_elapsed;
};

class CCreature : public CActor {
public:
    CCreature(const char* name, const char* type, const char* geometry);
    virtual ~CCreature();
    char pad_612[331];
    unsigned char m_943;
    unsigned char m_944;
    char pad_945[2];
    unsigned char m_947;
    char pad_948[244];
    float m_1192;
    char pad_1196[204];
    int m_1400;
};

namespace Bosses {

class CBaseYabu : public CCreature {
public:
    CBaseYabu(const char* name, const char* type, const char* geometry)
        : CCreature(name, type, geometry), m_1480(0) {
        m_943 = 0;
        m_947 = 1;
    }
    virtual ~CBaseYabu();
    int m_1404;
    vector3 m_1408[6];
    int m_1480;
};

// The turning limits of the head. The two vectors after them start at zero.
struct HeadTurn {
    vector3 m_low;
    vector3 m_high;
    vector3 m_24;
    vector3 m_36;
    HeadTurn(const vector3& low, const vector3& high)
        : m_low(low), m_high(high), m_24(0.0f, 0.0f, 0.0f), m_36(0.0f, 0.0f, 0.0f) {}
};

struct ActorTarget {
    CActorPtr actor;
    float time;
    ActorTarget() : actor(0), time(-1.0f) {}
};

class CMonsterYabu : public CBaseYabu {
public:
    CMonsterYabu(const char* name, const char* type, const char* geometry);
    virtual ~CMonsterYabu();
private:
    char pad_1484[68];
    HeadTurn m_1552;
    CRandomTimer m_1600;
    CRandomTimer m_1616;
    CRandomTimer m_1632;
    CRandomTimer m_1648;
    ActorTarget m_1664;
    float m_1680;
    int m_1684;
    float m_1688;
    int m_1692;
    int m_1696;
    int m_1700;
    int m_1704;
    float m_1708, m_1712, m_1716, m_1720, m_1724;
    float m_1728[5];
    float m_1748, m_1752, m_1756, m_1760, m_1764, m_1768, m_1772, m_1776, m_1780, m_1784;
    FloatRange m_1788[5];
    FloatRange m_1828[5];
    vector3 m_1868;
    unsigned char m_1880, m_1881, m_1882, m_1883;
};

CMonsterYabu::CMonsterYabu(const char* name, const char* type, const char* geometry)
    : CBaseYabu(name, type, geometry),
      m_1552(
        vector3(-20.0f * 0.0174532924f, -60.0f * 0.0174532924f, 0.0f),
        vector3(20.0f * 0.0174532924f, 60.0f * 0.0174532924f, 0.0f)),
      m_1600(7.0f, 2.0f),
      m_1632(10.0f, 5.0f),
      m_1680(0.0f),
      m_1684(-1),
      m_1688(-1.0f),
      m_1692(-1),
      m_1696(0),
      m_1700(-1),
      m_1704(0),
      m_1868(0.0f, 0.0f, 0.0f),
      m_1880(0),
      m_1881(0),
      m_1882(0),
      m_1883(0) {
    m_1192 = -1.0f;
    m_944 = 1;
    m_1708 = 2.25f;
    m_1712 = 2.0f;
    m_1716 = 1.5f;
    m_1720 = 1.25f;
    m_1724 = 1.0f;
    m_1728[0] = 220.0f * 0.0174532924f;
    m_1728[1] = 200.0f * 0.0174532924f;
    m_1728[2] = 180.0f * 0.0174532924f;
    m_1728[3] = 160.0f * 0.0174532924f;
    m_1728[4] = 140.0f * 0.0174532924f;
    m_1748 = 1.5f;
    m_1752 = 1.75f;
    m_1756 = 2.25f;
    m_1760 = 2.5f;
    m_1764 = 4.0f;
    m_1768 = 0.75f;
    m_1772 = 1.0f;
    m_1776 = 1.5f;
    m_1780 = 1.75f;
    m_1784 = 6.0f;
    m_1788[0] = make_pair(3.0f, 1.0f);
    m_1788[1] = make_pair(4.0f, 1.0f);
    m_1788[2] = make_pair(6.0f, 2.0f);
    m_1788[3] = make_pair(7.0f, 2.0f);
    m_1788[4] = make_pair(10.0f, 2.0f);
    m_1828[0] = make_pair(7.0f, 3.0f);
    m_1828[1] = make_pair(10.0f, 3.0f);
    m_1828[2] = make_pair(12.0f, 3.0f);
    m_1828[3] = make_pair(16.0f, 3.0f);
    m_1828[4] = make_pair(18.0f, 5.0f);
}

}
