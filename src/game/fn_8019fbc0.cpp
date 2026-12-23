// Vexx (GJXP51) - Span Area 1: fn_8019fbc0
// Address: 0x8019FBC0 - 0x8019FE00 (size 0x240)
// Symbol: fn_8019FBC0
// PS2 name: MiniGame::CRingsGameReferee::CalculateRingsClosestToPlayers

struct vector3 {
    float x, y, z;

    vector3() {}
    vector3(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}
    vector3 operator-(const vector3& v) const { return vector3(x - v.x, y - v.y, z - v.z); }
    void Set(float x_, float y_, float z_) {
        x = x_;
        y = y_;
        z = z_;
    }
    void Subtract(const vector3& a, const vector3& b) {
        x = a.x - b.x;
        y = a.y - b.y;
        z = a.z - b.z;
    }
    vector3& operator-=(const vector3& v) {
        x -= v.x;
        y -= v.y;
        z -= v.z;
        return *this;
    }
    float LengthSquared() const { return x * x + y * y + z * z; }
};

struct CActor;
struct CLevel;
struct CActorIterator;

struct safe_ptr {
    int m_links[2];
    CActor* m_actor; // 8

    CActor* Get() const { return m_actor; }
};

struct CActorNode {
    CActor* m_actor; // 0
};

struct CActorList {
    CActor* m_first; // 0
    int m_4;
    int m_count;     // 8
};

extern "C" {
CActor* Player__6CLevelCFi(const CLevel*, int);
void fn_802256C0(CActorIterator*); // advance
void link__t8safe_ptr1Z6CActorP6CActor(safe_ptr*, CActor*);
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
    CActor* operator*() const { return m_actor; }
    bool IsValid() const { return m_actor != 0; }
};

// Reserves ten vtable slots.
#define SLOTS10(n) \
    virtual void slot##n##0(); \
    virtual void slot##n##1(); \
    virtual void slot##n##2(); \
    virtual void slot##n##3(); \
    virtual void slot##n##4(); \
    virtual void slot##n##5(); \
    virtual void slot##n##6(); \
    virtual void slot##n##7(); \
    virtual void slot##n##8(); \
    virtual void slot##n##9();

struct CActor {
    char pad0[48];
    unsigned char m_hidden;    // 48
    char pad31[52 - 49];
    unsigned int m_categories; // 52
    char pad38[72 - 56];
    vector3 m_position;        // 72
    char pad54[88 - 84];
    CLevel* m_level;           // 88
    char pad5C[608 - 92];

    SLOTS10(1_)
    SLOTS10(11_)
    SLOTS10(21_)
    SLOTS10(31_)
    SLOTS10(41_)
    SLOTS10(51_)
    SLOTS10(61_)
    SLOTS10(71_)
    SLOTS10(81_)
    virtual void slot91();
    virtual void slot92();
    virtual void slot93();
    virtual void slot94();
    virtual void slot95();
    virtual void slot96();
    virtual void slot97();
    virtual void slot98();
    virtual int IsCollected(CActor* ring); // +792

    const vector3& Position() const { return m_position; }
    bool HasCategory(unsigned int mask) const { return (m_categories & mask) != 0; }
};

struct CPlayerObject : CActor {
    char pad264[648 - 612];
    int m_playing;       // 648
    char pad28C[1468 - 652];
    int m_index;         // 1468

    bool IsPlaying() const { return m_playing != 0; }
};

struct CRingsGameReferee : CActor {
    char pad264[684 - 612];
    int m_lastPlayer;      // 684
    char pad2B0[984 - 688];
    safe_ptr m_closest[4]; // 984
    CActor* m_goldRing;    // 1032

    int PlayerCount() const { return m_lastPlayer + 1; }
    CActor* Closest(int i) const { return m_closest[i].m_actor; }
    CActor* Closest(const CPlayerObject* player) const { return m_closest[player->m_index].m_actor; }
    const safe_ptr& ClosestRing(const CPlayerObject* player) const { return m_closest[player->m_index]; }
    CPlayerObject* Player(int i) const { return (CPlayerObject*)Player__6CLevelCFi(m_level, i); }
};

static inline float DistanceSquared(const vector3& a, const vector3& b) {
    vector3 delta(a.x - b.x, a.y - b.y, a.z - b.z);
    return delta.LengthSquared();
}

static inline bool IsFree(CRingsGameReferee* self, CPlayerObject* player, CActor* ring, int i, int count) {
    bool free = true;
    for (int j = 0; j < count; j++) {
        CPlayerObject* other = self->Player(i);
        if (player != other && other->IsPlaying() && self->m_closest[other->m_index].Get() == ring) {
            free = false;
            break;
        }
    }
    return free;
}

extern "C" void fn_8019FBC0(CRingsGameReferee* self) {
    int count = self->PlayerCount();
    for (int i = 0; i < count; i++) {
        float range = 5000.0f;
        CPlayerObject* player = self->Player(i);
        CActor* closest = 0;
        float best = range * range;
        for (CActorIterator it(player->m_level); it.IsValid(); ++it) {
            CActor* ring = *it;
            if (ring->HasCategory(512) && !ring->m_hidden && ring->Position().y < 3.0f && !self->IsCollected(ring) && ring != self->m_goldRing) {
                float distance = DistanceSquared(player->Position(), ring->Position());
                if (distance < best) {
                    if (player->IsPlaying()) {
                        if (IsFree(self, player, ring, i, count)) {
                            closest = ring;
                            best = distance;
                        }
                    } else {
                        closest = ring;
                        best = distance;
                    }
                }
            }
        }
        link__t8safe_ptr1Z6CActorP6CActor(&self->m_closest[player->m_index], closest);
    }
}
