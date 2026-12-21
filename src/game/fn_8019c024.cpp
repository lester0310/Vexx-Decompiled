// Vexx (GJXP51) - Span Area 1: fn_8019c024
// Address: 0x8019C024 - 0x8019C2AC (size 0x288)
// Symbol: fn_8019C024
// PS2 counterpart (suggested): MiniGame::CFallAwayGameReferee::Update(float)
//
// Built with -mps-float (each saved FPR takes 16 bytes). Owns .rodata
// 0x8027D650-0x8027D654 (0.0f), so that constant must stay a literal.

struct CActorIterator {
    char* m_node;
    bool HasMore() const { return m_node != 0; }
};

struct CActorTree {
    char* m_root;
    int pad4;
    int m_count;
    char* Root() const { return m_count != 0 ? m_root : 0; }
};

extern "C" {
extern const char lbl_8027D648[]; // "region"
extern const float lbl_8027D730;  // 3.0f

void fn_8019D5DC(void*);                      // CMiniGameReferee::Update
int fn_8019E9F4(void*);
int x_strcmp__FPCcT0(const char*, const char*);
void fn_802256C0(void*);                      // iterator ++
void fn_8019CA44(void*);
void fn_8019C594(void*, float);
void* fn_80198314(void*);                     // CPlayerObject::GetMiniGameAI
void fn_8024EC04(void*);
void fn_801F039C(void*);
void SetRendered__6CActorFi(void*, int);
void fn_8019EC60(void*, void*);
}

struct CMiniGameActor {
    char pad0[512];
    char* m_health;       // 512
    char pad204[132];
    void* m_ai;           // 648
    char pad28C[816];
    int m_index;          // 1468

    bool IsDead() const { return m_health == 0 || *(float*)(m_health + 4) <= 0.0f; }
    bool HasAI() const { return m_ai != 0; }
};

struct CReferee {
    char pad0[88];
    char* m_level;              // 88
    char pad5C[516];
    char* m_vtable;             // 608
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

static inline int CallActor(CReferee* self, int offset, CMiniGameActor* actor) {
    char* entry = self->m_vtable + offset;
    return (*(int (**)(void*, void*))(entry + 4))((char*)self + *(short*)entry, actor);
}

extern "C" void fn_8019C024(CReferee* self, float dt) {
    fn_8019D5DC(self);
    if (self->m_active == 0) {
        return;
    }

    int over = fn_8019E9F4(self);
    if (over) {
        if (self->m_finished == 0) {
            self->m_finished = 1;
            CActorIterator it;
            it.m_node = (*(CActorTree**)(self->m_level + 172))->Root();
            while (it.HasMore()) {
                if (x_strcmp__FPCcT0(*(const char**)(it.m_node + 116), lbl_8027D648) != 0) {
                    fn_802256C0(&it);
                } else {
                    char* node = it.m_node;
                    char* entry = *(char**)(node + 608) + 440;
                    (*(void (**)(void*))(entry + 4))(node + *(short*)entry);
                    break;
                }
            }
            fn_8019CA44(self->m_arena);
        }
        return;
    }

    fn_8019C594(self->m_arena, dt);
    int count = self->m_numActors;
    for (int i = 0; i < count; i++) {
        CMiniGameActor* actor = self->m_actors[i];
        if (!over && !actor->IsDead() && CallActor(self, 792, actor)) {
            int idx = actor->m_index;
            if (self->m_timers[idx] < 0.0f) {
                self->m_timers[idx] = 0.0f;
                if (actor->HasAI()) {
                    char* path = (char*)fn_80198314(actor) + 688;
                    if (*(unsigned int*)(path + 8) > *(unsigned int*)(path + 4)) {
                        fn_8024EC04(path);
                    }
                    fn_801F039C(actor->m_ai);
                }
                if (actor == self->m_marked) {
                    SetRendered__6CActorFi(self->m_marker, 0);
                }
            }
            self->m_timers[idx] += dt;
            if (self->m_timers[idx] >= lbl_8027D730 && CallActor(self, 848, actor)) {
                if (actor == self->m_marked) {
                    SetRendered__6CActorFi(self->m_marker, 1);
                }
                fn_8019EC60(self, actor);
            }
        }
    }
}
