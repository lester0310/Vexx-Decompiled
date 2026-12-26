#ifndef GAME_CREATURE_BOSSES_HPP
#define GAME_CREATURE_BOSSES_HPP

// The boss Mummy and the forms of the boss Yabu. Class names: the symbols of the PS2 build. Fields: the constructors, the property
// tables and the functions that use them; the names are INFERRED. Each class declares its destructor first, as in creature_species.hpp.
#include "game/creature_species.hpp"

namespace x_std {
template <class T1, class T2> struct pair {
    T1 first;
    T2 second;
    pair() : first(T1()), second(T2()) {}
    pair(const T1& a, const T2& b) : first(a), second(b) {}
};
}

// A reference to an actor that is linked when it is made
class CLinkedActorRef : public ActorRef {
public:
    CLinkedActorRef(CActor* actor) __asm__("__ct__17safe_ptr_6CActor_FP6CActor");
};

// Measures the angle when it is asked for the first time.
class CAngleBetween {
public:
    CAngleBetween() : m_actor(0), m_angle(-1.0f) {}
    float ComputeAngleBetween() const;
    float Angle() const { return m_angle < 0.0f ? ComputeAngleBetween() : m_angle; }

    CLinkedActorRef m_actor;
    float m_angle;  // 12: negative until it is computed
};

// A period with a random variation. Reset picks the next length and clears the elapsed time.
class CRandomPeriod {
public:
    CRandomPeriod() : m_period(-1.0f), m_variation(-1.0f), m_length(-1.0f), m_elapsed(-1.0f) {}
    CRandomPeriod(float period, float variation)
        : m_period(period), m_variation(variation), m_length(-1.0f), m_elapsed(-1.0f) { Reset(); }
    void Reset() __asm__("fn_80254C58");
    // The same as Reset, expanded in place
    void Restart() {
        m_length = m_period + x_frand__Fff(-m_variation, m_variation);
        m_length = maxFloat(m_length, 0.0f);
        m_elapsed = 0.0f;
    }

    float m_period;
    float m_variation;
    float m_length;
    float m_elapsed;
};

// The turning limits of the head
struct CHeadTurn {
    CHeadTurn(const vector3& low, const vector3& high)
        : m_low(low), m_high(high), unknown24(0.0f, 0.0f, 0.0f), unknown36(0.0f, 0.0f, 0.0f) {}

    vector3 m_low;
    vector3 m_high;
    vector3 unknown24;
    vector3 unknown36;
};

// One value for each health point that is left
template <int N>
struct CHealthTable {
    float At(int index) const { return m_values[index]; }
    float& operator[](int index) { return m_values[index]; }

    float m_values[N];
};

// The same, filled when it is made
extern "C" void fn_80226014(float* first, float* last, const float& value);  // x_std::fill
template <int N>
struct CFilledTable {
    CFilledTable(float value) { fn_80226014(m_values, m_values + N, value); }

    float m_values[N];
};

// Counts the fireballs of a boss.
struct CFireballCounter {
    bool HasRoom() const { return m_count <= m_limit; }

    int unknown0;
    unsigned int m_limit;  // 4
    unsigned int m_count;  // 8
};

namespace Bosses {

class CMummyBall;

// What the mummy and its ball share
class CBaseMummy : public CBossCreature {
public:
    CBaseMummy(const char* name, const char* className, const char* geometryFileName)
        : CBossCreature(name, className, geometryFileName), m_playerIsInArena(0), m_arena(0) {
        m_reportsFailedSteps = 0;
        m_hasFixedNudges = 1;
    }
    virtual ~CBaseMummy();
    virtual void Update(float time);
    virtual void HandleHey(CActor& caller, CActor* other, const char* message, float range);
    virtual void Setup();
    virtual void HandleBeingHurt();
    virtual void EnterModeAfterCollisionWithPlayer(CActor& player);
    virtual void DetectAndTargetPlayer();

    // The bodies of Update, HandleHey and Setup. The compiler expanded them in the functions of the derived classes too.
    void UpdateInArena(float time);
    void NoticePlayer(CActor* other, const char* message);
    void SetupBase();

    int m_playerIsInArena;  // 1408: the region says "Entered" and "Exited"
    CRegion* m_arena;       // 1412: the region "ArenaBounds"
};

// Jumps on the player, and rolls up into a ball.
class CMummy : public CBaseMummy {
public:
    CMummy(const char* name, const char* className, const char* geometryFileName);
    virtual ~CMummy();
    virtual void Update(float time);
    virtual void HandleHey(CActor& caller, CActor* other, const char* message, float range);
    virtual int ParseProperty(CTextFileParser& parser);
    virtual void Setup();
    virtual void HandleDamage(CDamageInfo& damage, int option);
    virtual void HandleDeath();
    virtual const CActorModeInfo* ModeTable() const;
    virtual const CActorModeInfoList* ModeHierarchy() const;
    virtual int BounceAndDamagePlayerOnCollision() const;
    virtual void HandleAttackFromPlayer(CPlayerObject& player, CPlayerAttack::PlayerAttackType attack, float& damage);
    virtual void AdvanceIdleMode(float time);
    virtual void EnterStunnedMode();
    virtual void AdvanceStunnedMode(float time);
    void ExitStunnedMode();  // slot 179, fn_801CEBB8 in CCreature
    virtual void EnterRecoverMode();
    virtual void AdvanceRecoverMode(float time);
    virtual void EnterTauntMode();
    virtual void AdvanceTauntMode(float time);
    virtual void ExitTauntMode();

    static CActor* Make(const char* name, const char* className, const char* geometryFileName);

    // The functions of the mode table
    static void EnterRollUp(CActor& actor);
    static void AdvanceRollUp(CActor& actor, float time);
    static void ExitRollUp(CActor& actor);
    static void EnterUnroll(CActor& actor);
    static void AdvanceUnroll(CActor& actor, float time);
    static void ExitUnroll(CActor& actor);
    static void EnterSlamAttackJump(CActor& actor);
    static void AdvanceSlamAttackJump(CActor& actor, float time);
    static void ExitSlamAttackJump(CActor& actor);
    static void EnterSlamAttackLand(CActor& actor);
    static void AdvanceSlamAttackLand(CActor& actor, float time);
    static void ExitSlamAttackLand(CActor& actor);

    void EnterRollUpMode();
    void AdvanceRollUpMode(float time);
    void ExitRollUpMode();
    void EnterUnrollMode();
    void AdvanceUnrollMode(float time);
    void ExitUnrollMode();
    void EnterSlamAttackJumpMode();
    void AdvanceSlamAttackJumpMode(float time);
    void ExitSlamAttackJumpMode();
    void EnterSlamAttackLandMode();
    void AdvanceSlamAttackLandMode(float time);
    void ExitSlamAttackLandMode();

    CMummyBall* SpawnBall();  // INFERRED

    CMummyBall* m_ball;       // 1416
    int m_stunCountInRow;     // 1420
    float m_timeOverTarget;   // 1424: since it moved over the place where it lands; negative before that
    int m_startsFadeIn;       // 1428: the ball must appear now
    int m_ignoresNextHit;     // 1432: changes with each hit while it is stunned or recovers
};

// The mummy as a ball: rolls at the player and bounces.
class CMummyBall : public CBaseMummy {
public:
    CMummyBall(const char* name, const char* className, const char* geometryFileName);
    virtual ~CMummyBall();
    virtual void Update(float time);
    virtual const matrix4& RenderMatrix(matrix4& matrix) const;
    virtual int ParseProperty(CTextFileParser& parser);
    virtual void Begin();
    virtual const CActorModeInfo* ModeTable() const;
    virtual const CActorModeInfoList* ModeHierarchy() const;
    virtual void HandleAttackFromPlayer(CPlayerObject& player, CPlayerAttack::PlayerAttackType attack, float& damage);
    virtual void HandleCollisionWithPlayer(CActor& player, const CCollision& collision);
    virtual void TurnOnCollisionWithPlayer();
    virtual void TurnOffCollisionWithPlayer(float time);
    virtual float MovingSpeed() const;
    virtual float TurningSpeed() const;
    virtual void EnterAttackMode();
    virtual void AdvanceAttackMode(float time);
    virtual void ExitAttackMode();
    virtual void AdvanceDieMode(float time);

    static CActor* Make(const char* name, const char* className, const char* geometryFileName);

    // The functions of the mode table
    static void EnterBounce(CActor& actor);
    static void AdvanceBounce(CActor& actor, float time);
    static void ExitBounce(CActor& actor);
    static void EnterLockedOn(CActor& actor);
    static void AdvanceLockedOn(CActor& actor, float time);
    static void ExitLockedOn(CActor& actor);

    void TransformBackIntoMummy();
    void EnterBounceMode();
    void AdvanceBounceMode(float time);
    void ExitBounceMode();
    void EnterLockedOnMode();
    void AdvanceLockedOnMode(float time);
    void ExitLockedOnMode();

    // The number of the last health point of the mummy, as an index of the values below
    int HealthLevel() const;

    CMummy* m_mummy;              // 1416
    CActor* m_shadow;             // 1420: shows where the ball lands
    float m_ballTime;             // 1424: how long it stays a ball; negative until it is picked
    float m_ballElapsed;          // 1428
    mutable float m_rollAngle;    // 1432
    int m_hasHitPlayer;           // 1436
    int m_keepsDirection;         // 1440: the next target is straight ahead
    int m_bounces;                // 1444
    CFilledTable<3> m_movingSpeeds;         // 1448: properties "is", "sah1", "sah2"
    CFilledTable<3> m_turningSpeeds;        // 1460: properties "its", "tsah1", "tsah2"
    CFilledTable<3> m_ballTimes;            // 1472: properties "ibat", "batfh", "batsh"
    CFilledTable<3> m_ballTimeVariations;   // 1484: properties "irat", "ratfh", "ratsh"
};

class CBaseYabu : public CBossCreature {
public:
    CBaseYabu(const char* name, const char* className, const char* geometryFileName)
        : CBossCreature(name, className, geometryFileName), m_point(0) {
        m_collidesWithPlayer = 0;
        m_hasFixedNudges = 1;
    }
    virtual ~CBaseYabu();
    virtual void Begin();

    vector3 m_points[6];  // 1408: where it can stand; Begin takes them from actors of the level
    int m_point;          // 1480: number of the point where it is
};

class CBaseNormalYabu : public CBaseYabu {
public:
    CBaseNormalYabu(const char* name, const char* className, const char* geometryFileName);
    virtual ~CBaseNormalYabu();

    void GetReappearPoint(vector3& point);

    int unknown1488[6];
    int unknown1512;
    int unknown1516;
    int unknown1520;
    int unknown1524;
    int unknown1528[6];
    CFireballCounter m_fireballs;  // 1552
};

class CNormalYabu2 : public CBaseNormalYabu {
public:
    CNormalYabu2(const char* name, const char* className, const char* geometryFileName);
    virtual ~CNormalYabu2();
    virtual const CActorModeInfo* ModeTable() const;
    virtual const CActorModeInfoList* ModeHierarchy() const;

    // Follows the player.
    class CYabuBigFireball : public CCreature {
    public:
        CYabuBigFireball(const char* name, const char* className, const char* geometryFileName);
        virtual ~CYabuBigFireball();
        virtual void Setup();
        virtual int BounceAndDamagePlayerOnCollision() const;
        virtual float MovingSpeed() const;

        CActor* m_player;           // 1400
        vector3 m_lastPosition;     // 1404: of the player
        ActorRef m_owner;           // 1416
        unsigned char unknown1428;
        unsigned char m_isFast;     // 1429
        unsigned char unknown1430;
    };
};

class CMonsterYabu : public CBaseYabu {
public:
    typedef x_std::pair<float, float> Range;

    CMonsterYabu(const char* name, const char* className, const char* geometryFileName);
    virtual ~CMonsterYabu();

    void AdvanceAttackLandMode(float time);
    void ExitAttackLandMode();
    void EnterAttackInhaleMode();
    void AdvanceAttackInhaleMode(float time);
    void ExitAttackInhaleMode();
    void EnterAttackFireBreatheMode();
    void AdvanceAttackFireBreatheMode(float time);
    void ExitAttackFireBreatheMode();
    void EnterSlapHitMode();
    void AdvanceSlapHitMode(float time);
    void ExitSlapHitMode();
    void EnterSlapMissMode();
    void ExitSlapMissMode();
    void EnterHitInFaceMode();
    void AdvanceHitInFaceMode(float time);
    void ExitHitInFaceMode();
    void EnterHitInAssMode();
    void AdvanceHitInAssMode(float time);
    void ExitHitInAssMode();
    void EnterOnBackMode();
    void AdvanceOnBackMode(float time);
    void ExitOnBackMode();
    void EnterHitReactionMode();
    void AdvanceHitReactionMode(float time);
    void AdvanceJumpTurnMode(float time);
    void ExitJumpTurnMode();
    void ExitHitReactionMode();

    float FlatDistanceSquaredToPlayer() const {
        CActor* player = Player__6CLevelCFi(m_level, 0);
        float x = m_position.x - player->m_position.x;
        float z = m_position.z - player->m_position.z;
        return x * x + z * z;
    }
    int TryRangedAttack(float maximumAngle);
    int TryCloseAttack();

    char unknown1488[64];
    CHeadTurn m_headTurn;          // 1552
    CRandomPeriod unknown1600;
    CRandomPeriod unknown1616;
    CRandomPeriod unknown1632;
    CRandomPeriod m_attackPeriod;  // 1648
    CAngleBetween m_playerAngle;   // 1664
    float unknown1680;
    int unknown1684;
    float unknown1688;
    int unknown1692;
    int m_hitCount;                // 1696
    int m_repeats;                 // 1700
    int unknown1704;
    CHealthTable<5> m_animationSpeeds;  // 1708
    CHealthTable<5> m_turningSpeeds;    // 1728
    CHealthTable<5> unknown1748;
    CHealthTable<5> m_waitTimes;        // 1768
    Range unknown1788[5];
    Range unknown1828[5];
    vector3 unknown1868;
    unsigned char m_attacksNext;   // 1880
    unsigned char m_wasInterrupted;  // 1881
    unsigned char m_isAlmostDead;  // 1882
    unsigned char m_isCharging;    // 1883
};

}

#ifdef TARGET_GC
#define BOSS_OFFSET(type, member, offset) \
    typedef char type##_##member##_is_at_##offset[(unsigned int)&reinterpret_cast<Bosses::type*>(0)->member == offset ? 1 : -1]
BOSS_OFFSET(CMummy, m_ignoresNextHit, 1432);
BOSS_OFFSET(CMummyBall, m_ballTimeVariations, 1484);
BOSS_OFFSET(CBaseYabu, m_point, 1480);
BOSS_OFFSET(CBaseNormalYabu, m_fireballs, 1552);
BOSS_OFFSET(CMonsterYabu, m_playerAngle, 1664);
BOSS_OFFSET(CMonsterYabu, m_waitTimes, 1768);
BOSS_OFFSET(CMonsterYabu, m_isCharging, 1883);
#undef BOSS_OFFSET
#endif

#endif
