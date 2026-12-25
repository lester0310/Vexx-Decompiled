// Vexx (GJXP51) - Span Area 1: fn_8019c024
// Address: 0x8019C024 - 0x8019C2AC (size 0x288)
// Symbol: Update__Q28MiniGame20CFallAwayGameRefereeFf
// PS2 counterpart (suggested): MiniGame::CFallAwayGameReferee::Update(float)
//
// Built with -mps-float (each saved FPR takes 16 bytes). Owns .rodata
// 0x8027D650-0x8027D654 (0.0f), so that constant must stay a literal.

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

struct CLevelActor {
    char pad0[116];
    const char* m_typeName; // 116
    char pad78[608 - 120];

    SLOTS10(1_)
    SLOTS10(11_)
    SLOTS10(21_)
    SLOTS10(31_)
    SLOTS10(41_)
    virtual void slot51();
    virtual void slot52();
    virtual void slot53();
    virtual void slot54();
    virtual void Activate(); // +440
};

struct CActorIterator {
    CLevelActor* m_node;
    bool HasMore() const { return m_node != 0; }
};

struct CActorTree {
    CLevelActor* m_root;
    int pad4;
    int m_count;
    CLevelActor* Root() const { return m_count != 0 ? m_root : 0; }
};

extern "C" {
extern const char lbl_8027D648[]; // "region"
extern const float lbl_8027D730;  // 3.0f

void Update__Q28MiniGame16CMiniGameRefereeFf(void*);                      // CMiniGameReferee::Update
int fn_8019E9F4(void*);
int x_strcmp__FPCcT0(const char*, const char*);
void fn_802256C0(void*);                      // iterator ++
void ResetPlatforms__Q38MiniGame20CFallAwayGameReferee14CFallAwayArenaFv(void*);
void fn_8019C594(void*, float);
struct CMiniGameAI* GetMiniGameAI__13CPlayerObjectCFv(void*);                     // CPlayerObject::GetMiniGameAI
void fn_8024EC04(void*);
void fn_801F039C(void*);
void SetRendered__6CActorFi(void*, int);
void fn_8019EC60(void*, void*);
}

struct CLevel {
    char pad0[172];
    CActorTree* m_actors; // 172
};

struct CHealth {
    char pad0[4];
    float m_health; // 4
};

struct CPathQueue {
    int m_0;
    unsigned int m_begin; // 4
    unsigned int m_end;   // 8
};

struct CMiniGameAI {
    char pad0[688];
    CPathQueue m_path; // 688
};

struct CMiniGameActor {
    char pad0[512];
    CHealth* m_health;    // 512
    char pad204[132];
    void* m_ai;           // 648
    char pad28C[816];
    int m_index;          // 1468

    bool IsDead() const { return m_health == 0 || m_health->m_health <= 0.0f; }
    bool HasAI() const { return m_ai != 0; }
};

struct CRefereeBase {
    char pad0[88];
    CLevel* m_level;            // 88
    char pad5C[516];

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
    virtual int IsPlaying(CMiniGameActor* actor); // +792
    virtual void slot100();
    virtual void slot101();
    virtual void slot102();
    virtual void slot103();
    virtual void slot104();
    virtual void slot105();
    virtual int IsOut(CMiniGameActor* actor); // +848
};

struct CReferee : CRefereeBase {
    char pad264[64];
    int m_numActors;            // 676
    char pad2A8[28];
    int m_active;               // 708
    char pad2C8[76];
    CMiniGameActor* m_actors[17]; // 788
    CMiniGameActor* m_marked;   // 856
    void* m_marker;             // 860
    char pad360[16];
    float m_timers[5];          // 880
    void* m_arena;              // 900
    int m_finished;             // 904
};

extern "C" void Update__Q28MiniGame20CFallAwayGameRefereeFf(CReferee* self, float dt) {
    Update__Q28MiniGame16CMiniGameRefereeFf(self);
    if (self->m_active == 0) {
        return;
    }

    int over = fn_8019E9F4(self);
    if (over) {
        if (self->m_finished == 0) {
            self->m_finished = 1;
            CActorIterator it;
            it.m_node = self->m_level->m_actors->Root();
            while (it.HasMore()) {
                if (x_strcmp__FPCcT0(it.m_node->m_typeName, lbl_8027D648) != 0) {
                    fn_802256C0(&it);
                } else {
                    it.m_node->Activate();
                    break;
                }
            }
            ResetPlatforms__Q38MiniGame20CFallAwayGameReferee14CFallAwayArenaFv(self->m_arena);
        }
        return;
    }

    fn_8019C594(self->m_arena, dt);
    int count = self->m_numActors;
    for (int i = 0; i < count; i++) {
        CMiniGameActor* actor = self->m_actors[i];
        if (!over && !actor->IsDead() && self->IsPlaying(actor)) {
            int idx = actor->m_index;
            if (self->m_timers[idx] < 0.0f) {
                self->m_timers[idx] = 0.0f;
                if (actor->HasAI()) {
                    CPathQueue* path = &GetMiniGameAI__13CPlayerObjectCFv(actor)->m_path;
                    if (path->m_end > path->m_begin) {
                        fn_8024EC04(path);
                    }
                    fn_801F039C(actor->m_ai);
                }
                if (actor == self->m_marked) {
                    SetRendered__6CActorFi(self->m_marker, 0);
                }
            }
            self->m_timers[idx] += dt;
            if (self->m_timers[idx] >= lbl_8027D730 && self->IsOut(actor)) {
                if (actor == self->m_marked) {
                    SetRendered__6CActorFi(self->m_marker, 1);
                }
                fn_8019EC60(self, actor);
            }
        }
    }
}
