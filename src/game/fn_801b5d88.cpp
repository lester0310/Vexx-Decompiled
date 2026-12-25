// Vexx (GJXP51) - fn_801b5d88
// Address: 0x801B5D88 - 0x801B5FE0 (size 0x258)
// Symbol: Begin__Q26Bosses9CBaseYabuFv
//
// Boss level setup: finds the named marker actors and stores their positions.
// Member and class names are descriptive, not confirmed.

struct CActor;
struct CLevel;

struct vector3 {
    float x, y, z;
};

struct safe_ptr {
    int m_links[2];
    CActor* m_actor; // 8
};

struct CActorList {
    CActor* m_first; // 0
    int m_4;
    int m_count;     // 8
};

struct CActorIterator;

extern "C" {
void Begin__9CCreatureFv(CActor*); // base class setup
void fn_802256C0(CActorIterator*); // advance
int x_strcmp__FPCcT0(const char*, const char*);
void SetPosition__6CActorFRC7vector3(CActor*, const vector3&);
void link__t8safe_ptr1Z6CActorP6CActor(safe_ptr*, CActor*);

extern const char* lbl_802A7C38;
extern const char* lbl_802A7C3C;
extern const char* lbl_802A7C40;
extern const char* lbl_802A7C44;
extern const char* lbl_802A7C48;
extern const char* lbl_802A7C4C;
extern const char* lbl_802A7C50;
extern safe_ptr lbl_8031EB48;
}

struct CLevel {
    char pad0[172];
    CActorList* m_actors; // 172
};

// Walks the actors of a level.
struct CActorIterator {
    CActor* m_actor;

    CActorIterator(const CLevel* level) {
        CActorList* list = level->m_actors;
        m_actor = list->m_count != 0 ? list->m_first : 0;
    }
    void operator++() { fn_802256C0(this); }
    CActor* operator->() const { return m_actor; }
    CActor* operator*() const { return m_actor; }
    bool IsValid() const { return m_actor != 0; }
};

struct CActor {
    char pad0[72];
    vector3 m_position; // 72
    char pad54[88 - 84];
    CLevel* m_level;    // 88
    char pad5C[116 - 92];
    const char* m_name; // 116
    char pad78[1408 - 120];

    const vector3& Position() const { return m_position; }
    bool IsNamed(const char* name) const { return x_strcmp__FPCcT0(m_name, name) == 0; }
};

struct CBoss : CActor {
    vector3 m_home;   // 1408
    vector3 m_point1; // 1420
    vector3 m_point2; // 1432
    vector3 m_point3; // 1444
    vector3 m_point4; // 1456
    vector3 m_point5; // 1468
    int m_pointCount; // 1480
};

// The first marker is also where the boss starts, at its own height.
extern "C" void Begin__Q26Bosses9CBaseYabuFv(CBoss* self) {
    Begin__9CCreatureFv(self);
    for (CActorIterator it(self->m_level); it.IsValid(); ++it) {
        if (it->IsNamed(lbl_802A7C38)) {
            self->m_home = it->Position();
            vector3 position = it->Position();
            position.y = self->Position().y;
            SetPosition__6CActorFRC7vector3(self, position);
        } else if (it->IsNamed(lbl_802A7C3C)) {
            self->m_point1 = it->Position();
        } else if (it->IsNamed(lbl_802A7C40)) {
            self->m_point2 = it->Position();
        } else if (it->IsNamed(lbl_802A7C44)) {
            self->m_pointCount = 3;
            self->m_point3 = it->Position();
        } else if (it->IsNamed(lbl_802A7C48)) {
            self->m_point4 = it->Position();
        } else if (it->IsNamed(lbl_802A7C4C)) {
            self->m_point5 = it->Position();
        } else if (it->IsNamed(lbl_802A7C50)) {
            link__t8safe_ptr1Z6CActorP6CActor(&lbl_8031EB48, *it);
        }
    }
}
