// Vexx (GJXP51) - Bosses: Yabu finds its points in the level
// Address: 0x801B5D88 - 0x801B5FE0 (size 0x258)
#include "game/creature_bosses.hpp"

struct CActorIterator;
struct CActorList {
    CActor* m_first; // 0
    int unknown4;
    int m_count;     // 8
};

extern "C" {
void fn_802256C0(CActorIterator*); // advance
int x_strcmp__FPCcT0(const char*, const char*);

extern const char* lbl_802A7C38;
extern const char* lbl_802A7C3C;
extern const char* lbl_802A7C40;
extern const char* lbl_802A7C44;
extern const char* lbl_802A7C48;
extern const char* lbl_802A7C4C;
extern const char* lbl_802A7C50;
extern ActorRef m_pCitadelRegion__Q26Bosses9CBaseYabu;
}

// CLevel has no field for it yet: 172
inline CActorList* ActorsOf(const CLevel* level) { return *reinterpret_cast<CActorList* const*>(&level->unknown40[132]); }

// Walks the actors of a level.
struct CActorIterator {
    CActor* m_actor;

    CActorIterator(const CLevel* level) {
        CActorList* list = ActorsOf(level);
        m_actor = list->m_count != 0 ? list->m_first : 0;
    }
    void operator++() { fn_802256C0(this); }
    CActor* operator->() const { return m_actor; }
    CActor* operator*() const { return m_actor; }
    bool IsValid() const { return m_actor != 0; }
};

inline bool IsNamed(const CActor* actor, const char* name) { return x_strcmp__FPCcT0(actor->m_name, name) == 0; }

namespace Bosses {

// The actors with these names mark the points. Yabu starts at the first one, at its own height.
void CBaseYabu::Begin() {
    CCreature::Begin();
    for (CActorIterator it(m_level); it.IsValid(); ++it) {
        if (IsNamed(*it, lbl_802A7C38)) {
            m_points[0] = PositionOf(*it);
            vector3 position = PositionOf(*it);
            position.y = Position().y;
            SetPosition(position);
        } else if (IsNamed(*it, lbl_802A7C3C)) {
            m_points[1] = PositionOf(*it);
        } else if (IsNamed(*it, lbl_802A7C40)) {
            m_points[2] = PositionOf(*it);
        } else if (IsNamed(*it, lbl_802A7C44)) {
            m_point = 3;
            m_points[3] = PositionOf(*it);
        } else if (IsNamed(*it, lbl_802A7C48)) {
            m_points[4] = PositionOf(*it);
        } else if (IsNamed(*it, lbl_802A7C4C)) {
            m_points[5] = PositionOf(*it);
        } else if (IsNamed(*it, lbl_802A7C50)) {
            m_pCitadelRegion__Q26Bosses9CBaseYabu.Link(*it);
        }
    }
}

}
