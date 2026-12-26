#ifndef GAME_FALL_AWAY_GAME_HPP
#define GAME_FALL_AWAY_GAME_HPP
// The game with the platforms that fall away: its arena and its referee. FallAwayGameReferee.cpp has the functions, FallAwayGameAI.cpp the opponent.
// Class and function names are from the PS2 build. INFERRED: the names of the fields.
#include "game/player.hpp"
#include "game/minigame_referee.hpp"

// An allocator of x_std, without data
struct Allocator {
    Allocator() {}
};
// An x_std::vector<int>
struct PlatformNumbers {
    PlatformNumbers(const Allocator& allocator = Allocator()) __asm__("__ct__Q25x_std32vector_i_Q25x_std12allocator_i__FRCQ25x_std12allocator_i_");
    PlatformNumbers(unsigned int count, const int& value = 0, const Allocator& allocator = Allocator()) __asm__("__ct__Q25x_std32vector_i_Q25x_std12allocator_i__FUiRCiRCQ25x_std12allocator_i_");
    ~PlatformNumbers();
    int* begin() const { return m_first; }
    int* end() const { return m_last; }
    int& operator[](int i) const { return m_first[i]; }
    void push_back(const int& value) __asm__("push_back__Q25x_std32vector_i_Q25x_std12allocator_i__FRCi");

    int m_allocator;
    int* m_first;
    int* m_last;
    int* m_end;
};

namespace MiniGame {

class CFallAwayArena;

// A platform that falls away. INFERRED: the names of the fields. Method table: 0x802B5B48
class CFallAwayPlatform : public CActor {
public:
    CFallAwayPlatform(const char* name, const char* className, const char* geometry);
    virtual void HandlePassengerEmbarks(CActor* passenger);     // 23
    virtual void HandlePassengerDisembarks(CActor* passenger);  // 24
    virtual int HandleCollisionFromActor(CActor& other, const CCollision& collision);  // 34
    virtual ~CFallAwayPlatform();                               // 91

    int m_number;            // 616: in the arena
    CPlayerObject* m_guest;  // 620: the player who comes back on it. It does not fall for this player.
    CFallAwayArena* m_arena; // 624
    int unknown628;
    int m_givesPoint;        // 632
};

// The platform that starts a player. INFERRED: the name. Method table: 0x802B5830
class CTriggeredPlatform : public CActor {
public:
    CTriggeredPlatform(const char* name, const char* className, const char* geometry);
    virtual int HandleCollisionFromActor(CActor& other, const CCollision& collision);  // 34
    virtual ~CTriggeredPlatform();                              // 91
};

// CFallAwayGameReferee::CFallAwayArena::ArenaPlatform
struct ArenaPlatform {
    ArenaPlatform(CFallAwayPlatform* platform, CPlayerObject* player) : m_platform(platform), m_player(player) {}

    CFallAwayPlatform* m_platform;
    CPlayerObject* m_player;  // 4: who stands on it
    PlatformNumbers m_neighbors;    // 8: the platforms beside it
};
struct ArenaPlatforms {
    ArenaPlatforms(const Allocator& allocator = Allocator()) __asm__("__ct__Q25x_std158vector_Q48MiniGame20CFallAwayGameReferee14CFallAwayArena13ArenaPlatform_Q25x_std75allocator_Q48MiniGame20CFallAwayGameReferee14CFallAwayArena13ArenaPlatform__FRCQ25x_std75allocator_Q48MiniGame20CFallAwayGameReferee14CFallAwayArena13ArenaPlatform_");
    ~ArenaPlatforms();
    void push_back(const ArenaPlatform& platform) __asm__("push_back__Q25x_std158vector_Q48MiniGame20CFallAwayGameReferee14CFallAwayArena13ArenaPlatform_Q25x_std75allocator_Q48MiniGame20CFallAwayGameReferee14CFallAwayArena13ArenaPlatform__FRCQ48MiniGame20CFallAwayGameReferee14CFallAwayArena13ArenaPlatform");
    int size() const { return m_last - m_first; }
    ArenaPlatform* begin() { return m_first; }
    ArenaPlatform* end() { return m_last; }
    ArenaPlatform& operator[](int i) const { return m_first[i]; }

    int m_allocator;
    ArenaPlatform* m_first;
    ArenaPlatform* m_last;
    ArenaPlatform* m_end;
};

class CFallAwayArena {
public:
    CFallAwayArena(CLevel* level);
    void Update(float time);
    void ResetPlatforms();
    CActor* GetNearestPlatform(const vector3& position) {
        CActor* nearest = 0;
        float nearestDistance = 100000.0f;
        ArenaPlatform* platform = m_platforms.begin();
        ArenaPlatform* end = m_platforms.end();
        for (; platform != end; ++platform) {
            CActor* actor = platform->m_platform;
            float x = actor->m_position.x - position.x;
            float z = actor->m_position.z - position.z;
            float distance = x * x + z * z;
            if (distance < nearestDistance) {
                nearest = actor;
                nearestDistance = distance;
            }
        }
        return nearest;
    }

    CLevel* m_level;
    ArenaPlatforms m_platforms;  // 4
};

// Method table: 0x802B5E60
class CFallAwayGameReferee : public CMiniGameReferee {
public:
    // For CTakeAwayUserControlAI: a player who falls cannot move, and then gets the old opponent back.
    struct NoControlWhileFallingBehavior {};
    struct RestorePlayerControl {};

    CFallAwayGameReferee();
    virtual void Update(float time);                     // 2
    virtual int ParseProperty(CTextFileParser& parser);  // 46
    virtual void Begin();                                // 50
    virtual ~CFallAwayGameReferee();                     // 91
    virtual int HasActorFallenOutOfArena(CActor* actor) const;              // 99: HasActorFallenOutOfArena__Q28MiniGame20CFallAwayGameRefereeCFP6CActor
    virtual int RespawnPlayer(CPlayerObject* player);      // 106: RespawnPlayer__Q28MiniGame20CFallAwayGameRefereeFP13CPlayerObject
    virtual void* SpawnAI() const;                       // 109

    int m_platformOf[4];      // 864: the number of the platform under each player, or -1
    float m_timeOut[4];       // 880: for each player; below 0 for a player who is out of the game
    float m_height;           // 896: of the platforms
    CFallAwayArena* m_platformArena;  // 900
    int m_isReset;            // 904: the platforms are back after the round
};

}

#endif
