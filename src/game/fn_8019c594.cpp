// Vexx (GJXP51) - CFallAwayGameReferee::CFallAwayArena::Update
// Address: 0x8019C594 - 0x8019C774 (size 0x1E0)
// Symbol: fn_8019C594. Built with -mps-float. Owns .rodata 0x8027D660-0x8027D698.
// Names come from the PS2 build; member names are descriptive.

#include "game/player.hpp"

class CArenaPlatform : public CActor {
public:
    int m_platformIndex;  // 616
};

struct CMiniGameReferee {
    char unk0[680];
    int m_playerCount; // 680
    char unk2AC[804 - 684];
    CPlayerObject* m_players[15];
    int m_playerPlatforms[4]; // 864, the platform under each player, or -1
};

// Holds the referee of the level and converts to a plain pointer. Inferred: the level returns it by value,
// so the compiler does not know that the copied word is a pointer, and that decides four registers.
struct CRefereePtr {
    CMiniGameReferee* m_referee;
    operator CMiniGameReferee*() const { return m_referee; }
};
static inline CRefereePtr Referee(const CLevel* level) { return *reinterpret_cast<const CRefereePtr*>(&static_cast<const CJinxedLevel*>(level)->m_referee); }

struct ArenaPlatform {
    CActor* m_actor;
    CPlayerObject* m_player; // the player that stands on it
    char unk8[24 - 8];
};

struct ArenaPlatforms {
    int unk0;
    ArenaPlatform* m_first;
    ArenaPlatform* m_last;

    ArenaPlatform* begin() { return m_first; }
    ArenaPlatform* end() { return m_last; }
    ArenaPlatform& operator[](int i) { return m_first[i]; }
};

struct CFallAwayArena {
    CLevel* m_level;
    ArenaPlatforms m_platforms;

    CActor* GetNearestPlatform(const vector3& position) {
        CActor* nearest = 0;
        float nearestDistance = 100000.0f;
        ArenaPlatform* platform = m_platforms.begin();
        ArenaPlatform* end = m_platforms.end();
        for (; platform != end; ++platform) {
            CActor* actor = platform->m_actor;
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
};

extern "C" {
extern const char* lbl_802A7B38; // "Game2_Fallaways"
extern const char* lbl_802A7B3C; // "TriggeredPlatform"

int FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(
    const CLevel*, CCollision&, const CActor*, int mask, const vector3& start, const vector3& motion, float radius);
int x_strcmp__FPCcT0(const char*, const char*);

// Finds the platform under each player.
void fn_8019C594(CFallAwayArena* self, float) {
    CMiniGameReferee* referee = Referee(self->m_level);
    ArenaPlatform* platform = self->m_platforms.begin();
    ArenaPlatform* end = self->m_platforms.end();
    for (; platform != end; ++platform) {
        platform->m_player = 0;
    }

    int count = referee->m_playerCount;
    for (int i = 0; i < count; ++i) {
        const CLevel* level = self->m_level;
        CPlayerObject* player = referee->m_players[i];
        CCollision collision;
        vector3 motion;
        CCollision* hit = &collision;
        vector3* down = &motion;
        down->x = 0.0f;
        down->y = -20.0f;
        down->z = 0.0f;

        if (FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(
                level, *hit, player, 256, player->m_position, *down, 0.25f)) {
            if (x_strcmp__FPCcT0(hit->m_target->m_name, lbl_802A7B38) == 0) {
                int index = referee->m_playerPlatforms[player->m_playerIndex] = static_cast<CArenaPlatform*>(hit->m_target)->m_platformIndex;
                self->m_platforms[index].m_player = player;
            } else if (x_strcmp__FPCcT0(hit->m_target->m_name, lbl_802A7B3C) == 0) {
                referee->m_playerPlatforms[player->m_playerIndex] =
                    static_cast<CArenaPlatform*>(self->GetNearestPlatform(hit->m_target->m_position))->m_platformIndex;
            } else {
                referee->m_playerPlatforms[player->m_playerIndex] = -1;
            }
        } else {
            referee->m_playerPlatforms[player->m_playerIndex] = -1;
        }
    }
}
}

// Per-TU copy of a shared header string (223 copies in retail); owning it keeps the unit's .rodata contiguous.
extern const char lbl_8027D670[] = "Blocking on an async load for CRC=%x.\n";
